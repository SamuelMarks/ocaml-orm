#!/usr/bin/env python3
"""Deterministic Linux CI APT source sanitizer and resilient package provisioner."""

from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
import time
import urllib.parse
from collections.abc import Mapping, Sequence
from enum import Enum
from pathlib import Path

DEFAULT_APT_SOURCES_LIST: Path = Path("/etc/apt/sources.list")
DEFAULT_APT_SOURCES_LIST_D: Path = Path("/etc/apt/sources.list.d")
DEFAULT_APT_LISTS_DIR: Path = Path("/var/lib/apt/lists")
DEFAULT_APT_RETRIES: int = 3
DEFAULT_APT_RETRY_DELAY_SEC: float = 2.0

APT_NONINTERACTIVE_ENV: dict[str, str] = {
    "DEBIAN_FRONTEND": "noninteractive",
    "NEEDRESTART_MODE": "l",
    "NEEDRESTART_SUSPEND": "1",
}

APT_RESILIENT_OPTIONS: tuple[str, ...] = (
    "-o",
    "Acquire::Retries=5",
    "-o",
    "Acquire::http::Timeout=30",
    "-o",
    "Acquire::https::Timeout=30",
    "-o",
    "DPkg::Lock::Timeout=60",
)

ONE_LINE_APT_RE = re.compile(r"^deb(?:-src)?\s+(?:\[[^\]]*\]\s*)?(\S+)")


class CiLinuxSetupErrorKind(str, Enum):
    """Unified algebraic error discriminator for Linux CI APT setup failures."""

    COMMAND_FAILED = "command_failed"
    FILESYSTEM_ERROR = "filesystem_error"
    INVALID_ARGUMENT = "invalid_argument"


class CiLinuxSetupError(Exception):
    """Typed exception carrying a :class:`CiLinuxSetupErrorKind` category and diagnostic message."""

    def __init__(self, kind: CiLinuxSetupErrorKind, message: str) -> None:
        """Initialize a structured :class:`CiLinuxSetupError`.

        @param kind Algebraic error category discriminator.
        @param message Human-readable diagnostic message.
        """
        super().__init__(f"[{kind.value}] {message}")
        self.kind: CiLinuxSetupErrorKind = kind
        self.message: str = message


def is_official_ubuntu_uri(uri: str) -> bool:
    """Check whether an APT repository URI targets an official Canonical/Ubuntu archive mirror.

    @param uri Raw APT repository URI token from a ``.list`` or ``.sources`` stanza.
    @return ``True`` when ``uri`` points to ``/etc/apt/`` mirrorlists or ``*ubuntu.com``, else ``False``.
    """
    cleaned = uri.strip()
    if not cleaned:
        return False
    if cleaned.startswith(("mirror+file:/etc/apt/", "file:/etc/apt/")):
        return True
    if cleaned.startswith("mirror+http"):
        normalized = cleaned[len("mirror+") :]
    elif cleaned.startswith("mirror://"):
        normalized = "http://" + cleaned[len("mirror://") :]
    else:
        normalized = cleaned
    parsed = urllib.parse.urlsplit(normalized)
    if parsed.scheme not in {"http", "https"}:
        return False
    host = (parsed.hostname or "").lower()
    return host == "ubuntu.com" or host.endswith(".ubuntu.com")


def extract_apt_uris(filename: str, content: str) -> list[str]:
    """Extract all active APT repository URIs from a ``.list`` or DEB822 ``.sources`` file.

    @param filename Basename or path string determining DEB822 (``.sources``) vs one-line syntax.
    @param content UTF-8 text content of the APT source configuration file.
    @return Ordered list of active repository URI tokens discovered in ``content``.
    """
    uris: list[str] = []
    if filename.endswith(".sources"):
        in_uris_field = False
        for raw_line in content.splitlines():
            stripped = raw_line.strip()
            if not stripped:
                in_uris_field = False
            elif stripped.startswith("#"):
                pass
            elif raw_line[0].isspace():
                if in_uris_field:
                    uris.extend(stripped.split())
            elif ":" in raw_line:
                key, rest = raw_line.split(":", 1)
                in_uris_field = key.strip().lower() == "uris"
                if in_uris_field:
                    uris.extend(rest.split())
            else:
                in_uris_field = False
        return uris

    for raw_line in content.splitlines():
        active = raw_line.split("#", 1)[0].strip()
        match = ONE_LINE_APT_RE.match(active)
        if match is not None:
            uris.append(match.group(1))
    return uris


def read_text_checked(path: Path) -> str:
    """Read UTF-8 text from ``path``, raising :class:`CiLinuxSetupError` on I/O errors.

    @param path Filesystem path to read.
    @return Decoded text contents of ``path``.
    """
    try:
        return path.read_text(encoding="utf-8", errors="replace")
    except OSError as exc:
        raise CiLinuxSetupError(
            CiLinuxSetupErrorKind.FILESYSTEM_ERROR,
            f"Failed to read APT configuration file {str(path)!r}: {exc}",
        ) from exc


def unlink_checked(path: Path) -> None:
    """Unlink ``path`` from the filesystem, raising :class:`CiLinuxSetupError` on I/O errors.

    @param path Filesystem file or symlink path to remove.
    @return ``None``.
    """
    try:
        path.unlink()
    except OSError as exc:
        raise CiLinuxSetupError(
            CiLinuxSetupErrorKind.FILESYSTEM_ERROR,
            f"Failed to remove APT file {str(path)!r}: {exc}",
        ) from exc


def prune_third_party_apt_sources(
    sources_list: Path = DEFAULT_APT_SOURCES_LIST,
    sources_list_d: Path = DEFAULT_APT_SOURCES_LIST_D,
) -> list[Path]:
    """Remove non-Ubuntu third-party APT source files from ``sources_list_d`` when safe.

    Preserves official Ubuntu ``.list`` and DEB822 ``.sources`` definitions (such as
    ``/etc/apt/sources.list.d/ubuntu.sources``) and refuses to prune if zero official
    Ubuntu archive URIs would remain active across ``sources_list`` and ``sources_list_d``.

    @param sources_list Path to primary ``/etc/apt/sources.list`` file.
    @param sources_list_d Path to drop-in ``/etc/apt/sources.list.d`` directory.
    @return Ordered list of third-party source file paths that were unlinked.
    """
    kept_official_count = 0
    if sources_list.is_file():
        primary_uris = extract_apt_uris(
            sources_list.name, read_text_checked(sources_list)
        )
        kept_official_count += sum(
            1 for uri in primary_uris if is_official_ubuntu_uri(uri)
        )

    if not sources_list_d.is_dir():
        return []

    candidates: list[Path] = []
    for entry in sorted(sources_list_d.iterdir()):
        if entry.is_dir() or not entry.name.endswith((".list", ".sources")):
            continue
        entry_uris = extract_apt_uris(entry.name, read_text_checked(entry))
        if not entry_uris:
            continue
        if all(is_official_ubuntu_uri(uri) for uri in entry_uris):
            kept_official_count += len(entry_uris)
        else:
            candidates.append(entry)

    if not candidates or kept_official_count == 0:
        return []

    for candidate in candidates:
        unlink_checked(candidate)
    return candidates


def clear_apt_lists_cache(apt_lists_dir: Path = DEFAULT_APT_LISTS_DIR) -> int:
    """Remove cached APT index files under ``apt_lists_dir`` while preserving ``lock`` files.

    @param apt_lists_dir Path to ``/var/lib/apt/lists`` cache directory.
    @return Count of cached index files removed.
    """
    if not apt_lists_dir.is_dir():
        return 0
    removed = 0
    for entry in sorted(apt_lists_dir.iterdir()):
        if entry.name == "lock":
            continue
        if entry.is_dir():
            for child in sorted(entry.iterdir()):
                if not child.is_dir() and child.name != "lock":
                    unlink_checked(child)
                    removed += 1
        else:
            unlink_checked(entry)
            removed += 1
    return removed


def run_checked(
    cmd: Sequence[str],
    env: Mapping[str, str] | None = None,
    capture: bool = True,
) -> str:
    """Execute ``cmd`` and raise :class:`CiLinuxSetupError` on non-zero exit or missing binary.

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
        raise CiLinuxSetupError(
            CiLinuxSetupErrorKind.COMMAND_FAILED,
            f"Failed to execute {cmd[0]!r}: {exc}",
        ) from exc
    if proc.returncode != 0:
        detail = (proc.stderr or proc.stdout or "").strip() if capture else ""
        suffix = f": {detail}" if detail else ""
        raise CiLinuxSetupError(
            CiLinuxSetupErrorKind.COMMAND_FAILED,
            f"Command {list(cmd)!r} exited with status {proc.returncode}{suffix}",
        )
    return proc.stdout.strip() if capture else ""


def install_apt_dependencies(
    packages: Sequence[str],
    sources_list: Path = DEFAULT_APT_SOURCES_LIST,
    sources_list_d: Path = DEFAULT_APT_SOURCES_LIST_D,
    apt_lists_dir: Path = DEFAULT_APT_LISTS_DIR,
    retries: int = DEFAULT_APT_RETRIES,
    retry_delay_sec: float = DEFAULT_APT_RETRY_DELAY_SEC,
    prune_third_party: bool = True,
) -> list[Path]:
    """Prune flaky third-party APT sources and install ``packages`` with retries and lock timeouts.

    @param packages Sequence of Debian/Ubuntu APT package names to install.
    @param sources_list Path to primary ``/etc/apt/sources.list`` file.
    @param sources_list_d Path to drop-in ``/etc/apt/sources.list.d`` directory.
    @param apt_lists_dir Path to ``/var/lib/apt/lists`` directory cleared before retry attempts.
    @param retries Maximum number of ``apt-get update`` + ``apt-get install`` attempts (``>= 1``).
    @param retry_delay_sec Base linear backoff delay in seconds between attempts (``>= 0``).
    @param prune_third_party Whether to remove non-Ubuntu third-party ``.list``/``.sources`` files first.
    @return Ordered list of third-party APT source paths pruned prior to ``apt-get update``.
    """
    cleaned_pkgs = [pkg.strip() for pkg in packages if pkg.strip()]
    if not cleaned_pkgs:
        raise CiLinuxSetupError(
            CiLinuxSetupErrorKind.INVALID_ARGUMENT,
            "At least one APT package name must be provided to apt-deps",
        )
    if retries < 1:
        raise CiLinuxSetupError(
            CiLinuxSetupErrorKind.INVALID_ARGUMENT,
            f"--retries must be >= 1, got {retries}",
        )
    if retry_delay_sec < 0.0:
        raise CiLinuxSetupError(
            CiLinuxSetupErrorKind.INVALID_ARGUMENT,
            f"--retry-delay-sec must be >= 0, got {retry_delay_sec}",
        )

    pruned = (
        prune_third_party_apt_sources(
            sources_list=sources_list,
            sources_list_d=sources_list_d,
        )
        if prune_third_party
        else []
    )
    child_env: dict[str, str] = {**os.environ, **APT_NONINTERACTIVE_ENV}

    attempt = 1
    while True:
        install_flags = ["-y", "--no-install-recommends"]
        if attempt > 1:
            install_flags.append("--fix-missing")
        try:
            run_checked(
                ["apt-get", *APT_RESILIENT_OPTIONS, "update"],
                env=child_env,
                capture=False,
            )
            run_checked(
                [
                    "apt-get",
                    *APT_RESILIENT_OPTIONS,
                    "-o",
                    "Dpkg::Options::=--force-confdef",
                    "-o",
                    "Dpkg::Options::=--force-confold",
                    "install",
                    *install_flags,
                    *cleaned_pkgs,
                ],
                env=child_env,
                capture=False,
            )
            break
        except CiLinuxSetupError:
            if attempt >= retries:
                raise
            clear_apt_lists_cache(apt_lists_dir)
            time.sleep(retry_delay_sec * float(attempt))
            attempt += 1

    return pruned


def build_parser() -> argparse.ArgumentParser:
    """Construct the CLI argument parser for ``ci_linux_setup.py``.

    @return Configured :class:`argparse.ArgumentParser` instance.
    """
    parser = argparse.ArgumentParser(
        description="Deterministic Linux CI APT source sanitizer and resilient package installer."
    )
    sub = parser.add_subparsers(dest="subcommand", required=True)

    apt_p = sub.add_parser(
        "apt-deps",
        help="Prune flaky third-party APT feeds and install Ubuntu system packages with retries.",
    )
    apt_p.add_argument(
        "--packages",
        nargs="+",
        required=True,
        help="Ubuntu/Debian APT package names to install.",
    )
    apt_p.add_argument(
        "--sources-list",
        default=str(DEFAULT_APT_SOURCES_LIST),
        help="Path to primary APT sources.list file (default: /etc/apt/sources.list).",
    )
    apt_p.add_argument(
        "--sources-list-d",
        default=str(DEFAULT_APT_SOURCES_LIST_D),
        help="Path to APT sources.list.d directory (default: /etc/apt/sources.list.d).",
    )
    apt_p.add_argument(
        "--apt-lists-dir",
        default=str(DEFAULT_APT_LISTS_DIR),
        help="Path to APT lists cache directory (default: /var/lib/apt/lists).",
    )
    apt_p.add_argument(
        "--retries",
        type=int,
        default=DEFAULT_APT_RETRIES,
        help=f"Maximum apt-get update/install attempts (default: {DEFAULT_APT_RETRIES}).",
    )
    apt_p.add_argument(
        "--retry-delay-sec",
        type=float,
        default=DEFAULT_APT_RETRY_DELAY_SEC,
        help=f"Base retry backoff delay in seconds (default: {DEFAULT_APT_RETRY_DELAY_SEC}).",
    )
    apt_p.add_argument(
        "--no-prune-third-party",
        action="store_true",
        help="Disable pruning of non-Ubuntu third-party APT repository files.",
    )
    return parser


def run(argv: Sequence[str] | None = None) -> int:
    """Execute the Linux CI setup CLI and return a POSIX process exit status.

    @param argv Optional CLI argument vector excluding program name.
    @return ``0`` on success, ``1`` on :class:`CiLinuxSetupError`.
    """
    parser = build_parser()
    ns = parser.parse_args(list(argv) if argv is not None else None)

    try:
        pruned = install_apt_dependencies(
            packages=ns.packages,
            sources_list=Path(ns.sources_list),
            sources_list_d=Path(ns.sources_list_d),
            apt_lists_dir=Path(ns.apt_lists_dir),
            retries=ns.retries,
            retry_delay_sec=ns.retry_delay_sec,
            prune_third_party=not ns.no_prune_third_party,
        )
        if pruned:
            joined = ", ".join(p.name for p in pruned)
            sys.stdout.write(
                f"[CI-LINUX] Pruned third-party APT source files: {joined}\n"
            )
        else:
            sys.stdout.write(
                "[CI-LINUX] No third-party APT source files required pruning.\n"
            )
        sys.stdout.write(
            f"[CI-LINUX] Installed APT packages: {', '.join(ns.packages)}\n"
        )
    except CiLinuxSetupError as exc:
        sys.stderr.write(f"[CI-LINUX ERROR] {exc}\n")
        return 1
    return 0


def main() -> None:
    """CLI entrypoint raising :class:`SystemExit` with :func:`run` exit code.

    @return ``None``.
    """
    raise SystemExit(run())


if __name__ == "__main__":
    main()
