#!/usr/bin/env python3
"""Cross-platform OS+architecture binary, C89/OCaml SDK, Python wheel/sdist, and source release bundler."""

from __future__ import annotations

import argparse
import fnmatch
import hashlib
import os
import shutil
import stat
import subprocess
import sys
import tarfile
import tempfile
import zipfile
from collections.abc import Sequence
from pathlib import Path

METADATA_FILES: tuple[str, ...] = (
    "README.md",
    "USAGE.md",
    "ARCHITECTURE.md",
    "LICENSE-APACHE",
    "LICENSE-MIT",
    "ocaml-orm.opam",
)

WINDOWS_RUNTIME_DLL_PATTERNS: tuple[str, ...] = (
    "libsqlite3*.dll",
    "libgcc_s*.dll",
    "libwinpthread*.dll",
    "libffi*.dll",
    "zlib1.dll",
)


def compute_sha256(file_path: Path) -> str:
    """Compute the lowercase hexadecimal SHA-256 digest of ``file_path``.

    @param file_path Path to the file to hash.
    @return 64-character lowercase hex SHA-256 digest string.
    """
    hasher = hashlib.sha256()
    with open(file_path, "rb") as fh:
        while True:
            chunk = fh.read(65536)
            if not chunk:
                break
            hasher.update(chunk)
    return hasher.hexdigest()


def write_sha256_sidecar(archive_path: Path) -> Path:
    """Write ``<archive_path>.sha256`` in GNU coreutils ``sha256sum`` format.

    @param archive_path Built release archive path.
    @return Path to the written ``.sha256`` checksum sidecar file.
    """
    digest = compute_sha256(archive_path)
    sidecar = Path(f"{archive_path}.sha256")
    sidecar.write_text(f"{digest}  {archive_path.name}\n", encoding="utf-8")
    return sidecar


def locate_cli_binary(repo_root: Path, os_name: str) -> Path:
    """Locate the compiled ``ocaml-orm`` native CLI executable inside ``repo_root``.

    @param repo_root Repository root directory.
    @param os_name Normalized OS identifier (``linux``, ``macos``, or ``windows``).
    @return Path to the built CLI executable.
    """
    exe_names = (
        ("ocaml-orm.exe", "main.exe")
        if os_name == "windows"
        else ("ocaml-orm", "main.exe")
    )
    search_dirs = (
        repo_root / "_build" / "install" / "default" / "bin",
        repo_root / "_build" / "default" / "bin",
    )
    for directory in search_dirs:
        for name in exe_names:
            cand = directory / name
            if cand.is_file():
                return cand
    raise FileNotFoundError(
        f"Compiled ocaml-orm CLI binary not found under {repo_root / '_build'}"
    )


def smoke_test_binary(binary_path: Path) -> None:
    """Execute ``--version`` and ``--help`` against ``binary_path`` to verify native execution.

    @param binary_path Path to the staged ``ocaml-orm`` executable.
    @return ``None``.
    """
    ver_out = subprocess.check_output(
        [str(binary_path), "--version"], text=True
    ).strip()
    if not ver_out.startswith("ocaml-orm "):
        raise RuntimeError(f"Unexpected --version output: {ver_out!r}")
    help_out = subprocess.check_output([str(binary_path), "--help"], text=True).strip()
    if "Usage: ocaml-orm" not in help_out:
        raise RuntimeError(f"Unexpected --help output: {help_out!r}")


def stage_runtime_dlls(
    runtime_dll_dirs: Sequence[Path],
    bin_dst_dir: Path,
    patterns: Sequence[str] = WINDOWS_RUNTIME_DLL_PATTERNS,
) -> list[Path]:
    """Copy matching runtime ``.dll`` dependencies into ``bin_dst_dir`` for standalone Windows bundles.

    @param runtime_dll_dirs Directories searched for runtime DLLs (e.g. MSYS2 MinGW ``bin``).
    @param bin_dst_dir Staged ``bin/`` directory inside the release bundle.
    @param patterns Filename glob patterns selecting runtime DLLs to bundle.
    @return Sorted list of copied destination DLL paths.
    """
    copied: list[Path] = []
    for dll_dir in runtime_dll_dirs:
        if not dll_dir.is_dir():
            continue
        for entry in sorted(dll_dir.iterdir()):
            if not entry.is_file():
                continue
            lower_name = entry.name.lower()
            if any(fnmatch.fnmatch(lower_name, pat.lower()) for pat in patterns):
                dst = bin_dst_dir / entry.name
                shutil.copy2(entry, dst)
                copied.append(dst)
    return copied


def write_archive(stage_dir: Path, bundle_name: str, out_dir: Path, fmt: str) -> Path:
    """Create a deterministic ``.tar.gz`` or ``.zip`` archive from ``stage_dir / bundle_name``.

    @param stage_dir Temporary parent directory containing ``bundle_name``.
    @param bundle_name Top-level directory name inside the archive.
    @param out_dir Output directory receiving the archive.
    @param fmt Archive format: ``"tar.gz"`` or ``"zip"``.
    @return Path to the generated archive file.
    """
    out_dir.mkdir(parents=True, exist_ok=True)
    root_entry = stage_dir / bundle_name
    if fmt == "zip":
        archive_path = out_dir / f"{bundle_name}.zip"
        with zipfile.ZipFile(
            archive_path, mode="w", compression=zipfile.ZIP_DEFLATED
        ) as zf:
            for item in sorted(root_entry.rglob("*")):
                if item.is_file():
                    zf.write(item, arcname=item.relative_to(stage_dir).as_posix())
        return archive_path

    archive_path = out_dir / f"{bundle_name}.tar.gz"
    with tarfile.open(archive_path, mode="w:gz") as tf:
        tf.add(root_entry, arcname=bundle_name)
    return archive_path


def package_binary_bundle(
    repo_root: Path,
    version: str,
    os_name: str,
    arch: str,
    build_dir: Path,
    out_dir: Path,
    skip_smoke: bool = False,
    runtime_dll_dirs: Sequence[Path] = (),
) -> tuple[Path, Path]:
    """Assemble and verify an OS+arch binary & SDK release archive + SHA-256 sidecar.

    @param repo_root Repository root directory.
    @param version Version or Git tag string (e.g. ``v0.1.0``).
    @param os_name Normalized OS identifier (``linux``, ``macos``, ``windows``).
    @param arch Normalized CPU architecture (``x86_64``, ``aarch64``).
    @param build_dir CMake build directory containing compiled C89 libraries.
    @param out_dir Destination directory for generated release artifacts.
    @param skip_smoke Skip executing the binary when cross-compiling.
    @param runtime_dll_dirs Optional directories containing runtime DLLs to bundle into ``bin/``.
    @return Tuple ``(archive_path, sha256_path)``.
    """
    cli_src = locate_cli_binary(repo_root, os_name)
    bundle_name = f"ocaml-orm-{version}-{os_name}-{arch}"
    fmt = "zip" if os_name == "windows" else "tar.gz"

    with tempfile.TemporaryDirectory(prefix="ocaml_orm_pkg_") as tmp_str:
        stage_parent = Path(tmp_str)
        bundle_root = stage_parent / bundle_name
        bin_dst_dir = bundle_root / "bin"
        lib_c_dst_dir = bundle_root / "lib"
        inc_dst_dir = bundle_root / "include"
        bin_dst_dir.mkdir(parents=True, exist_ok=True)
        lib_c_dst_dir.mkdir(parents=True, exist_ok=True)
        inc_dst_dir.mkdir(parents=True, exist_ok=True)

        bin_name = "ocaml-orm.exe" if os_name == "windows" else "ocaml-orm"
        staged_bin = bin_dst_dir / bin_name
        shutil.copy2(cli_src, staged_bin)
        staged_bin.chmod(
            staged_bin.stat().st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH
        )

        # Copy C89 shared and static libraries from build/lib and build/bin
        for sub in ("lib", "bin"):
            cand_dir = build_dir / sub
            if cand_dir.is_dir():
                for item in sorted(cand_dir.iterdir()):
                    if item.is_file() and item.suffix in {
                        ".a",
                        ".so",
                        ".dylib",
                        ".dll",
                        ".lib",
                    }:
                        target_dir = (
                            bin_dst_dir if item.suffix == ".dll" else lib_c_dst_dir
                        )
                        shutil.copy2(item, target_dir / item.name)

        if runtime_dll_dirs:
            stage_runtime_dlls(runtime_dll_dirs, bin_dst_dir)

        # Copy public C89 headers
        inc_src = repo_root / "include"
        if inc_src.is_dir():
            for hdr in sorted(inc_src.glob("*.h")):
                shutil.copy2(hdr, inc_dst_dir / hdr.name)

        # Copy installed OCaml 5.5 SDK artifacts (_build/install/default/lib/ocaml-orm)
        ocaml_sdk_src = (
            repo_root / "_build" / "install" / "default" / "lib" / "ocaml-orm"
        )
        if ocaml_sdk_src.is_dir():
            shutil.copytree(ocaml_sdk_src, lib_c_dst_dir / "ocaml" / "ocaml-orm")

        for meta_name in METADATA_FILES:
            meta_src = repo_root / meta_name
            if meta_src.is_file():
                shutil.copy2(meta_src, bundle_root / meta_name)

        if not skip_smoke:
            smoke_test_binary(staged_bin)

        archive_path = write_archive(stage_parent, bundle_name, out_dir, fmt)
        sha_path = write_sha256_sidecar(archive_path)
        return archive_path, sha_path


def package_source_bundle(
    repo_root: Path,
    version: str,
    out_dir: Path,
) -> tuple[Path, Path]:
    """Create a clean reproducible source archive ``ocaml-orm-<version>-src.tar.gz`` + ``.sha256``.

    @param repo_root Repository root directory.
    @param version Version or Git tag string (e.g. ``v0.1.0``).
    @param out_dir Destination directory for generated release artifacts.
    @return Tuple ``(archive_path, sha256_path)``.
    """
    bundle_name = f"ocaml-orm-{version}-src"
    skip_dirs = {
        ".git",
        "_build",
        "_opam",
        "_coverage",
        "build",
        "dist",
        "__pycache__",
        ".mypy_cache",
        ".pytest_cache",
        ".ruff_cache",
    }
    with tempfile.TemporaryDirectory(prefix="ocaml_orm_src_") as tmp_str:
        stage_parent = Path(tmp_str)
        bundle_root = stage_parent / bundle_name
        bundle_root.mkdir(parents=True, exist_ok=True)

        for dirpath, dirnames, filenames in os.walk(repo_root):
            dirnames[:] = sorted(
                d
                for d in dirnames
                if d not in skip_dirs
                and not d.startswith("build_")
                and not d.endswith(".egg-info")
            )
            rel_dir = Path(dirpath).relative_to(repo_root)
            dst_dir = bundle_root / rel_dir
            dst_dir.mkdir(parents=True, exist_ok=True)
            for fn in sorted(filenames):
                if fn.endswith((".coverage", ".pyc", ".DS_Store")) or fn in {
                    "coverage.xml",
                    "coverage.summary",
                    "UNDERCOVERED.md",
                    ".coverage",
                }:
                    continue
                shutil.copy2(Path(dirpath) / fn, dst_dir / fn)

        archive_path = write_archive(stage_parent, bundle_name, out_dir, "tar.gz")
        sha_path = write_sha256_sidecar(archive_path)
        return archive_path, sha_path


def package_python_distributions(
    repo_root: Path,
    out_dir: Path,
    python_exe: str | None = None,
) -> list[tuple[Path, Path]]:
    """Build PEP 517 Python wheel & sdist packages into ``out_dir`` with ``.sha256`` sidecars.

    @param repo_root Repository root directory containing ``pyproject.toml``.
    @param out_dir Destination directory for built ``.whl``, ``.tar.gz``, and ``.sha256`` files.
    @param python_exe Optional Python interpreter executable invoking ``-m build``.
    @return Non-empty list of ``(artifact_path, sha256_path)`` pairs.
    """
    if not (repo_root / "pyproject.toml").is_file():
        raise FileNotFoundError(f"pyproject.toml not found in {repo_root}")
    resolved_exe = python_exe if python_exe is not None else sys.executable
    out_dir.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="ocaml_orm_pydist_") as tmp_out:
        subprocess.check_call(
            [
                resolved_exe,
                "-I",
                "-m",
                "build",
                "--no-isolation",
                "--sdist",
                "--wheel",
                "--outdir",
                tmp_out,
                str(repo_root),
            ]
        )
        results: list[tuple[Path, Path]] = []
        for built in sorted(Path(tmp_out).iterdir()):
            if built.is_file() and (
                built.name.endswith(".whl") or built.name.endswith(".tar.gz")
            ):
                dst = out_dir / built.name
                shutil.copy2(built, dst)
                results.append((dst, write_sha256_sidecar(dst)))
        if not results:
            raise RuntimeError("python -m build produced no wheel or sdist artifacts")
        return results


def run(argv: Sequence[str] | None = None) -> int:
    """Parse CLI arguments and build an OS+arch binary bundle, Python wheel/sdist, or source tarball.

    @param argv Optional CLI argument list excluding executable name.
    @return Exit code ``0`` on success, ``1`` on packaging or smoke-test error.
    """
    parser = argparse.ArgumentParser(
        description="Package ocaml-orm OS+arch binaries, SDK libraries, Python wheels, or source release archives."
    )
    parser.add_argument(
        "--mode",
        choices=("binary", "source", "python"),
        default="binary",
        help="Bundle mode: 'binary' (OS+arch CLI & SDK), 'source', or 'python' (wheel+sdist)",
    )
    parser.add_argument(
        "--version",
        required=True,
        help="Release version or tag label (e.g. v0.1.0)",
    )
    parser.add_argument(
        "--os",
        dest="os_name",
        choices=("linux", "macos", "windows"),
        default="linux",
        help="Normalized target OS name for binary mode",
    )
    parser.add_argument(
        "--arch",
        choices=("x86_64", "aarch64"),
        default="x86_64",
        help="Normalized CPU architecture for binary mode",
    )
    parser.add_argument(
        "--repo-root",
        default=".",
        help="Repository root directory",
    )
    parser.add_argument(
        "--build-dir",
        default="build",
        help="CMake build directory containing libocaml_orm_c",
    )
    parser.add_argument(
        "--out-dir",
        default="dist",
        help="Output directory for archives and .sha256 checksums",
    )
    parser.add_argument(
        "--runtime-dll-dir",
        dest="runtime_dll_dirs",
        action="append",
        default=[],
        help="Optional directory searched for Windows runtime DLLs (repeatable)",
    )
    parser.add_argument(
        "--skip-smoke",
        action="store_true",
        help="Skip executing staged CLI binary (when cross-compiling)",
    )
    ns = parser.parse_args(list(argv) if argv is not None else None)

    repo_root = Path(ns.repo_root).resolve()
    out_dir = Path(ns.out_dir).resolve()

    try:
        if ns.mode == "source":
            archive, sha = package_source_bundle(repo_root, ns.version, out_dir)
            sys.stdout.write(f"[PACKAGE OK] Built {archive} (checksum: {sha})\n")
        elif ns.mode == "python":
            pairs = package_python_distributions(repo_root, out_dir)
            for art, sha in pairs:
                sys.stdout.write(f"[PACKAGE OK] Built {art} (checksum: {sha})\n")
        else:
            build_dir = Path(ns.build_dir).resolve()
            dll_dirs = [Path(d).resolve() for d in ns.runtime_dll_dirs]
            archive, sha = package_binary_bundle(
                repo_root=repo_root,
                version=ns.version,
                os_name=ns.os_name,
                arch=ns.arch,
                build_dir=build_dir,
                out_dir=out_dir,
                skip_smoke=ns.skip_smoke,
                runtime_dll_dirs=dll_dirs,
            )
            sys.stdout.write(f"[PACKAGE OK] Built {archive} (checksum: {sha})\n")
    except (OSError, RuntimeError, subprocess.SubprocessError) as exc:
        sys.stderr.write(f"[PACKAGE ERROR] {exc}\n")
        return 1

    return 0


def main() -> None:
    """CLI entrypoint exiting with :func:`run` status code.

    @return ``None``.
    """
    raise SystemExit(run())


if __name__ == "__main__":
    main()
