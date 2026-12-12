#!/usr/bin/env python3
"""Deterministic macOS CI dependency and GPG-verified OPAM/OCaml 5.5+ provisioner."""

from __future__ import annotations

import argparse
import contextlib
import os
import platform
import re
import shutil
import stat
import subprocess
import sys
import tempfile
import urllib.error
import urllib.request
from collections.abc import Mapping, Sequence
from enum import Enum
from pathlib import Path

DEFAULT_OPAM_VERSION: str = "2.6.1"
OPAM_DEV_PUBKEY_URL: str = "https://opam.ocaml.org/opam-dev-pubkey.pgp"
OPAM_DEV_PUBKEY_FINGERPRINT: str = "92C526AE50DF39470EB2911BED4CF1CA67CBAA92"
OPAM_DEFAULT_REPO_URL: str = "https://opam.ocaml.org"

BREW_NON_UPGRADE_ENV: dict[str, str] = {
    "HOMEBREW_NO_AUTO_UPDATE": "1",
    "HOMEBREW_NO_INSTALL_CLEANUP": "1",
    "HOMEBREW_NO_INSTALLED_DEPENDENTS_CHECK": "1",
    "HOMEBREW_NO_ENV_HINTS": "1",
}

ANSI_CSI_RE = re.compile(r"\x1b\[[0-9;]*[A-Za-z]")
STABLE_SEMVER_RE = re.compile(r"^(\d+)\.(\d+)\.(\d+)$")
RANGE_WILDCARD_RE = re.compile(r"^(\d+)\.(\d+)(?:\.x)?$")


class CiSetupErrorKind(str, Enum):
    """Unified algebraic error discriminator for macOS CI setup failures."""

    UNSUPPORTED_ARCH = "unsupported_arch"
    DOWNLOAD_FAILED = "download_failed"
    GPG_VERIFICATION = "gpg_verification"
    COMMAND_FAILED = "command_failed"
    COMPILER_RESOLUTION = "compiler_resolution"
    INVALID_ARGUMENT = "invalid_argument"


class CiSetupError(Exception):
    """Typed exception carrying a :class:`CiSetupErrorKind` category and diagnostic message."""

    def __init__(self, kind: CiSetupErrorKind, message: str) -> None:
        """Initialize a structured :class:`CiSetupError`.

        @param kind Algebraic error category discriminator.
        @param message Human-readable diagnostic message.
        """
        super().__init__(f"[{kind.value}] {message}")
        self.kind: CiSetupErrorKind = kind
        self.message: str = message


def normalize_macos_arch(arch: str) -> str:
    """Translate a host CPU architecture name into the official ``opam`` macOS release suffix.

    @param arch Raw architecture identifier (e.g. ``arm64``, ``aarch64``, ``x86_64``, ``amd64``).
    @return Official ``opam`` release binary suffix (``arm64-macos`` or ``x86_64-macos``).
    """
    cleaned = arch.strip().lower()
    if cleaned in {"arm64", "aarch64"}:
        return "arm64-macos"
    if cleaned in {"x86_64", "amd64"}:
        return "x86_64-macos"
    raise CiSetupError(
        CiSetupErrorKind.UNSUPPORTED_ARCH,
        f"Unsupported macOS architecture: {arch!r}",
    )


def run_checked(
    cmd: Sequence[str],
    env: Mapping[str, str] | None = None,
    capture: bool = True,
) -> str:
    """Execute ``cmd`` and raise :class:`CiSetupError` on non-zero exit or missing binary.

    @param cmd Command vector starting with the executable name or path.
    @param env Optional full environment dictionary passed to :func:`subprocess.run`.
    @param capture Whether to capture and return UTF-8 ``stdout`` (else stream directly).
    @return Stripped ``stdout`` text when ``capture`` is ``True``, else ``""``.
    """
    try:
        proc = subprocess.run(
            list(cmd),
            env=dict(env) if env is not None else None,
            check=False,
            text=True,
            capture_output=capture,
        )
    except OSError as exc:
        raise CiSetupError(
            CiSetupErrorKind.COMMAND_FAILED,
            f"Failed to execute {cmd[0]!r}: {exc}",
        ) from exc
    if proc.returncode != 0:
        detail = (proc.stderr or proc.stdout or "").strip() if capture else ""
        suffix = f": {detail}" if detail else ""
        raise CiSetupError(
            CiSetupErrorKind.COMMAND_FAILED,
            f"Command {list(cmd)!r} exited with status {proc.returncode}{suffix}",
        )
    return proc.stdout.strip() if capture else ""


def append_github_env(github_env_path: Path | None, values: Mapping[str, str]) -> None:
    """Append ``KEY=VALUE`` lines to the GitHub Actions ``GITHUB_ENV`` file when configured.

    @param github_env_path Optional path to ``$GITHUB_ENV``.
    @param values Mapping of environment variable names to single-line values.
    @return ``None``.
    """
    if github_env_path is None:
        return
    github_env_path.parent.mkdir(parents=True, exist_ok=True)
    with open(github_env_path, "a", encoding="utf-8") as fh:
        for key, val in values.items():
            fh.write(f"{key}={val}\n")


def append_github_path(github_path_file: Path | None, dirs: Sequence[Path]) -> None:
    """Append directory entries to the GitHub Actions ``GITHUB_PATH`` file when configured.

    @param github_path_file Optional path to ``$GITHUB_PATH``.
    @param dirs Ordered sequence of directories to add to ``PATH`` for subsequent steps.
    @return ``None``.
    """
    if github_path_file is None:
        return
    github_path_file.parent.mkdir(parents=True, exist_ok=True)
    with open(github_path_file, "a", encoding="utf-8") as fh:
        for directory in dirs:
            fh.write(f"{directory}\n")


def download_bytes(url: str, timeout_sec: float = 60.0) -> bytes:
    """Download raw bytes from an HTTPS URL, raising :class:`CiSetupError` on failure.

    @param url Target HTTPS URL to fetch.
    @param timeout_sec Socket timeout in seconds.
    @return Downloaded response payload bytes.
    """
    if not url.startswith("https://"):
        raise CiSetupError(
            CiSetupErrorKind.INVALID_ARGUMENT,
            f"Refusing non-HTTPS download URL: {url!r}",
        )
    req = urllib.request.Request(url, headers={"User-Agent": "ocaml-orm-ci/0.1.0"})
    try:
        with urllib.request.urlopen(req, timeout=timeout_sec) as resp:
            data: bytes = resp.read()
            return data
    except (urllib.error.URLError, OSError) as exc:
        raise CiSetupError(
            CiSetupErrorKind.DOWNLOAD_FAILED,
            f"Failed to download {url!r}: {exc}",
        ) from exc


def verify_gpg_signature(
    binary_path: Path,
    signature_path: Path,
    pubkey_path: Path,
    expected_fingerprint: str = OPAM_DEV_PUBKEY_FINGERPRINT,
) -> None:
    """Verify a detached GPG signature against ``expected_fingerprint`` in an ephemeral keyring.

    @param binary_path Path to the downloaded executable payload.
    @param signature_path Path to the detached ``.sig`` signature file.
    @param pubkey_path Path to the ASCII/binary PGP public key bundle.
    @param expected_fingerprint Expected 40-hex-character primary signing key fingerprint.
    @return ``None``.
    """
    gpg_home = Path(tempfile.mkdtemp(prefix="opam-gpg-"))
    try:
        run_checked(
            [
                "gpg",
                "--batch",
                "--homedir",
                str(gpg_home),
                "--import",
                str(pubkey_path),
            ]
        )
        status_out = run_checked(
            [
                "gpg",
                "--batch",
                "--homedir",
                str(gpg_home),
                "--status-fd",
                "1",
                "--verify",
                str(signature_path),
                str(binary_path),
            ]
        )
        primary_fp: str | None = None
        for line in status_out.splitlines():
            if line.startswith("[GNUPG:] VALIDSIG "):
                tokens = line.split()
                primary_fp = tokens[-1]
                break
        if primary_fp != expected_fingerprint:
            raise CiSetupError(
                CiSetupErrorKind.GPG_VERIFICATION,
                f"GPG signature primary key fingerprint {primary_fp!r} did not match "
                f"expected {expected_fingerprint!r}",
            )
    finally:
        with contextlib.suppress(OSError):
            subprocess.run(
                ["gpgconf", "--homedir", str(gpg_home), "--kill", "all"],
                check=False,
                capture_output=True,
            )
        shutil.rmtree(gpg_home, ignore_errors=True)


def ensure_opam_binary(
    bin_dir: Path,
    opam_version: str,
    arch: str,
) -> Path:
    """Ensure a GPG-verified official ``opam`` binary exists at ``<bin_dir>/opam``.

    @param bin_dir Destination binary directory (e.g. ``~/.local/bin``).
    @param opam_version Official ``opam`` release tag without leading ``v`` (e.g. ``2.6.1``).
    @param arch Host CPU architecture string (``arm64`` or ``x86_64``).
    @return Path to the executable ``opam`` binary inside ``bin_dir``.
    """
    bin_dir.mkdir(parents=True, exist_ok=True)
    opam_dest = bin_dir / "opam"
    if opam_dest.is_file() and os.access(opam_dest, os.X_OK):
        return opam_dest

    arch_suffix = normalize_macos_arch(arch)
    asset_name = f"opam-{opam_version}-{arch_suffix}"
    base_url = f"https://github.com/ocaml/opam/releases/download/{opam_version}"
    bin_bytes = download_bytes(f"{base_url}/{asset_name}")
    sig_bytes = download_bytes(f"{base_url}/{asset_name}.sig")
    key_bytes = download_bytes(OPAM_DEV_PUBKEY_URL)

    with tempfile.TemporaryDirectory(prefix="opam-dl-") as tmp_str:
        tmp_dir = Path(tmp_str)
        dl_bin = tmp_dir / asset_name
        dl_sig = tmp_dir / f"{asset_name}.sig"
        dl_key = tmp_dir / "opam-dev-pubkey.pgp"
        dl_bin.write_bytes(bin_bytes)
        dl_sig.write_bytes(sig_bytes)
        dl_key.write_bytes(key_bytes)
        verify_gpg_signature(dl_bin, dl_sig, dl_key)
        dl_bin.chmod(
            stat.S_IRWXU | stat.S_IRGRP | stat.S_IXGRP | stat.S_IROTH | stat.S_IXOTH
        )
        shutil.move(str(dl_bin), str(opam_dest))
    return opam_dest


def resolve_ocaml_compiler_version(version_spec: str, available_versions: str) -> str:
    """Resolve a compiler version selector (``5.5.x``, ``5.5``, or ``5.5.2``) against ``opam`` versions.

    @param version_spec Requested OCaml version range or exact version string.
    @param available_versions Whitespace-separated ``opam show --field=all-versions`` output.
    @return Highest matching stable ``major.minor.patch`` version string.
    """
    spec = ANSI_CSI_RE.sub("", version_spec).strip()
    cleaned_available = ANSI_CSI_RE.sub("", available_versions)
    tokens = [tok.strip() for tok in cleaned_available.split() if tok.strip()]
    exact_match = STABLE_SEMVER_RE.match(spec)
    if exact_match is not None:
        if spec in tokens:
            return spec
        raise CiSetupError(
            CiSetupErrorKind.COMPILER_RESOLUTION,
            f"Exact ocaml-base-compiler version {spec!r} is not available in opam-repository",
        )

    range_match = RANGE_WILDCARD_RE.match(spec)
    if range_match is None:
        raise CiSetupError(
            CiSetupErrorKind.INVALID_ARGUMENT,
            f"Unsupported OCaml version selector {version_spec!r} (expected 'X.Y.x', 'X.Y', or 'X.Y.Z')",
        )

    want_major = int(range_match.group(1))
    want_minor = int(range_match.group(2))
    candidates: list[tuple[int, str]] = []
    for tok in tokens:
        ver_match = STABLE_SEMVER_RE.match(tok)
        if ver_match is not None:
            maj = int(ver_match.group(1))
            min_v = int(ver_match.group(2))
            pat = int(ver_match.group(3))
            if maj == want_major and min_v == want_minor:
                candidates.append((pat, tok))
    if not candidates:
        raise CiSetupError(
            CiSetupErrorKind.COMPILER_RESOLUTION,
            f"No stable ocaml-base-compiler release matched {version_spec!r}",
        )
    candidates.sort(key=lambda item: item[0])
    return candidates[-1][1]


def install_brew_dependencies(
    packages: Sequence[str],
    bin_dir: Path,
    github_env_path: Path | None,
    github_path_file: Path | None,
) -> list[str]:
    """Install only missing Homebrew formulae without upgrading pre-installed runner packages.

    @param packages Sequence of Homebrew formula names required by the CI job.
    @param bin_dir Local binary directory used for fallback ``pkg-config`` shims if needed.
    @param github_env_path Optional path to ``$GITHUB_ENV`` for exporting ``PKG_CONFIG_PATH``.
    @param github_path_file Optional path to ``$GITHUB_PATH`` for exporting ``bin_dir``.
    @return Ordered list of formulae that were newly installed via ``brew install``.
    """
    if not packages:
        raise CiSetupError(
            CiSetupErrorKind.INVALID_ARGUMENT,
            "At least one Homebrew package name must be provided to brew-deps",
        )
    child_env = {**os.environ, **BREW_NON_UPGRADE_ENV}
    installed_out = run_checked(["brew", "list", "--formula"], env=child_env)
    installed_set = {
        line.strip() for line in installed_out.splitlines() if line.strip()
    }
    missing = [pkg for pkg in packages if pkg not in installed_set]
    if missing:
        run_checked(["brew", "install", *missing], env=child_env, capture=False)

    exported_env: dict[str, str] = dict(BREW_NON_UPGRADE_ENV)
    if "libffi" in packages:
        libffi_prefix = run_checked(["brew", "--prefix", "libffi"], env=child_env)
        libffi_pc = str(Path(libffi_prefix) / "lib" / "pkgconfig")
        existing_pc = os.environ.get("PKG_CONFIG_PATH", "").strip()
        exported_env["PKG_CONFIG_PATH"] = (
            f"{libffi_pc}:{existing_pc}" if existing_pc else libffi_pc
        )

    if "pkgconf" in packages and shutil.which("pkg-config") is None:
        pkgconf_exe = shutil.which("pkgconf")
        if pkgconf_exe is not None:
            bin_dir.mkdir(parents=True, exist_ok=True)
            shim = bin_dir / "pkg-config"
            if not shim.exists():
                shim.symlink_to(pkgconf_exe)
            append_github_path(github_path_file, [bin_dir])

    append_github_env(github_env_path, exported_env)
    return missing


def setup_macos_ocaml(
    ocaml_version: str,
    opam_version: str,
    opam_root: Path,
    switch: str,
    bin_dir: Path,
    arch: str,
    pin_repo: Path | None,
    github_env_path: Path | None,
    github_path_file: Path | None,
) -> Path:
    """Provision official ``opam`` and an OCaml 5.5+ switch on macOS without ``darcs``/``mercurial``.

    @param ocaml_version Requested OCaml compiler selector (e.g. ``5.5.x``).
    @param opam_version Official ``opam`` release version (e.g. ``2.6.1``).
    @param opam_root Root directory for OPAM state (e.g. ``~/.opam``).
    @param switch OPAM switch name (e.g. ``default``).
    @param bin_dir Directory where the verified ``opam`` binary is installed.
    @param arch Host CPU architecture identifier.
    @param pin_repo Optional repository root whose ``*.opam`` files should be pinned ``--no-action``.
    @param github_env_path Optional ``$GITHUB_ENV`` file path.
    @param github_path_file Optional ``$GITHUB_PATH`` file path.
    @return Path to the active switch's ``bin`` directory (``<opam_root>/<switch>/bin``).
    """
    opam_bin = ensure_opam_binary(bin_dir=bin_dir, opam_version=opam_version, arch=arch)
    root_opam_vars: dict[str, str] = {
        **BREW_NON_UPGRADE_ENV,
        "OPAMROOT": str(opam_root),
        "OPAMYES": "1",
        "OPAMCONFIRMLEVEL": "unsafe-yes",
        "OPAMNODEPEXTS": "1",
        "OPAMCOLOR": "always",
        "OPAMERRLOGLEN": "0",
        "OPAMEXTERNALSOLVER": "builtin-0install",
        "OPAMPRECISETRACKING": "1",
        "OPAMRETRIES": "10",
        "OPAMSOLVERTIMEOUT": "600",
    }
    existing_path = os.environ.get("PATH", "")
    inherited_env = {k: v for k, v in os.environ.items() if k != "OPAMSWITCH"}
    root_env: dict[str, str] = {
        **inherited_env,
        **root_opam_vars,
        "PATH": (
            f"{bin_dir}{os.pathsep}{existing_path}" if existing_path else str(bin_dir)
        ),
    }

    if not (opam_root / "config").is_file():
        opam_root.parent.mkdir(parents=True, exist_ok=True)
        run_checked(
            [
                str(opam_bin),
                "init",
                f"--root={opam_root}",
                "--bare",
                "--no-setup",
                "--disable-sandboxing",
                "--yes",
                "default",
                OPAM_DEFAULT_REPO_URL,
            ],
            env=root_env,
            capture=False,
        )
    else:
        run_checked(
            [
                str(opam_bin),
                "update",
                f"--root={opam_root}",
                "--repositories",
                "--yes",
            ],
            env=root_env,
            capture=False,
        )

    switch_cfg = opam_root / switch / ".opam-switch" / "switch-config"
    if not switch_cfg.is_file():
        avail_out = run_checked(
            [
                str(opam_bin),
                "show",
                f"--root={opam_root}",
                "--color=never",
                "--field=all-versions",
                "ocaml-base-compiler",
            ],
            env=root_env,
        )
        resolved = resolve_ocaml_compiler_version(ocaml_version, avail_out)
        run_checked(
            [
                str(opam_bin),
                "switch",
                "create",
                switch,
                f"--root={opam_root}",
                f"--packages=ocaml-base-compiler.{resolved}",
                "--yes",
            ],
            env=root_env,
            capture=False,
        )

    opam_vars: dict[str, str] = {
        **root_opam_vars,
        "OPAMSWITCH": switch,
    }
    switch_env: dict[str, str] = {
        **root_env,
        "OPAMSWITCH": switch,
    }

    if pin_repo is not None:
        opam_files = sorted(pin_repo.glob("*.opam"))
        if not opam_files:
            raise CiSetupError(
                CiSetupErrorKind.INVALID_ARGUMENT,
                f"No *.opam files found in --pin-repo directory {pin_repo}",
            )
        for opam_file in opam_files:
            pkg_name = opam_file.stem
            run_checked(
                [
                    str(opam_bin),
                    "pin",
                    "add",
                    f"--root={opam_root}",
                    f"--switch={switch}",
                    "--no-action",
                    "--yes",
                    f"{pkg_name}.dev",
                    str(pin_repo.resolve()),
                ],
                env=switch_env,
                capture=False,
            )

    switch_bin = opam_root / switch / "bin"
    append_github_env(github_env_path, opam_vars)
    append_github_path(github_path_file, [switch_bin, bin_dir])
    return switch_bin


def build_parser() -> argparse.ArgumentParser:
    """Construct the CLI argument parser for ``ci_macos_setup.py``.

    @return Configured :class:`argparse.ArgumentParser` instance.
    """
    parser = argparse.ArgumentParser(
        description="Deterministic macOS CI Homebrew & GPG-verified OPAM/OCaml 5.5+ setup."
    )
    sub = parser.add_subparsers(dest="subcommand", required=True)

    brew_p = sub.add_parser(
        "brew-deps",
        help="Install only missing Homebrew formulae without upgrading pre-installed packages.",
    )
    brew_p.add_argument(
        "--packages",
        nargs="+",
        required=True,
        help="Homebrew formula names to ensure are installed.",
    )
    brew_p.add_argument(
        "--bin-dir",
        default=str(Path.home() / ".local" / "bin"),
        help="Directory for fallback shim symlinks (default: ~/.local/bin).",
    )
    brew_p.add_argument(
        "--github-env",
        default=os.environ.get("GITHUB_ENV", ""),
        help="Optional path to GitHub Actions GITHUB_ENV file.",
    )
    brew_p.add_argument(
        "--github-path",
        default=os.environ.get("GITHUB_PATH", ""),
        help="Optional path to GitHub Actions GITHUB_PATH file.",
    )

    ocaml_p = sub.add_parser(
        "setup-ocaml",
        help="Install GPG-verified opam and initialize/reuse an OCaml 5.5+ switch on macOS.",
    )
    ocaml_p.add_argument(
        "--ocaml-version",
        required=True,
        help="OCaml compiler version selector (e.g. '5.5.x', '5.5', or '5.5.2').",
    )
    ocaml_p.add_argument(
        "--opam-version",
        default=DEFAULT_OPAM_VERSION,
        help=f"Official opam release version (default: {DEFAULT_OPAM_VERSION}).",
    )
    ocaml_p.add_argument(
        "--opam-root",
        default=str(Path.home() / ".opam"),
        help="OPAM root directory (default: ~/.opam).",
    )
    ocaml_p.add_argument(
        "--switch",
        default="default",
        help="OPAM switch name (default: default).",
    )
    ocaml_p.add_argument(
        "--bin-dir",
        default=str(Path.home() / ".local" / "bin"),
        help="Destination directory for verified opam binary (default: ~/.local/bin).",
    )
    ocaml_p.add_argument(
        "--arch",
        default=platform.machine(),
        help="Host CPU architecture override (default: platform.machine()).",
    )
    ocaml_p.add_argument(
        "--pin-repo",
        default="",
        help="Optional repository directory containing *.opam files to pin --no-action.",
    )
    ocaml_p.add_argument(
        "--github-env",
        default=os.environ.get("GITHUB_ENV", ""),
        help="Optional path to GitHub Actions GITHUB_ENV file.",
    )
    ocaml_p.add_argument(
        "--github-path",
        default=os.environ.get("GITHUB_PATH", ""),
        help="Optional path to GitHub Actions GITHUB_PATH file.",
    )
    return parser


def run(argv: Sequence[str] | None = None) -> int:
    """Execute the macOS CI setup CLI and return a POSIX process exit status.

    @param argv Optional CLI argument vector excluding program name.
    @return ``0`` on success, ``1`` on :class:`CiSetupError`.
    """
    parser = build_parser()
    ns = parser.parse_args(list(argv) if argv is not None else None)
    gh_env = Path(ns.github_env) if ns.github_env else None
    gh_path = Path(ns.github_path) if ns.github_path else None
    bin_dir = Path(ns.bin_dir).expanduser().resolve()

    try:
        if ns.subcommand == "brew-deps":
            installed = install_brew_dependencies(
                packages=ns.packages,
                bin_dir=bin_dir,
                github_env_path=gh_env,
                github_path_file=gh_path,
            )
            if installed:
                sys.stdout.write(
                    f"[CI-MACOS] Installed missing Homebrew packages: {', '.join(installed)}\n"
                )
            else:
                sys.stdout.write(
                    "[CI-MACOS] All requested Homebrew packages already installed; skipped upgrades.\n"
                )
        else:
            pin_dir = Path(ns.pin_repo).expanduser().resolve() if ns.pin_repo else None
            switch_bin = setup_macos_ocaml(
                ocaml_version=ns.ocaml_version,
                opam_version=ns.opam_version,
                opam_root=Path(ns.opam_root).expanduser().resolve(),
                switch=ns.switch,
                bin_dir=bin_dir,
                arch=ns.arch,
                pin_repo=pin_dir,
                github_env_path=gh_env,
                github_path_file=gh_path,
            )
            sys.stdout.write(f"[CI-MACOS] Ready OPAM switch bin: {switch_bin}\n")
    except CiSetupError as exc:
        sys.stderr.write(f"[CI-MACOS ERROR] {exc}\n")
        return 1
    return 0


def main() -> None:
    """CLI entrypoint raising :class:`SystemExit` with :func:`run` exit code.

    @return ``None``.
    """
    raise SystemExit(run())


if __name__ == "__main__":
    main()
