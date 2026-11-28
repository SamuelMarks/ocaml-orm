"""Cross-platform libclang shared-library discovery and initialization helper."""

from __future__ import annotations

import glob
import os
from collections.abc import Callable, Sequence
from typing import Any

import clang.cindex

DEFAULT_LIBCLANG_GLOBS: tuple[str, ...] = (
    "/opt/homebrew/opt/llvm/lib/libclang*.dylib",
    "/opt/homebrew/opt/llvm*/lib/libclang*.dylib",
    "/opt/homebrew/Cellar/llvm*/*/lib/libclang*.dylib",
    "/usr/local/opt/llvm*/lib/libclang*.dylib",
    "/opt/local/libexec/llvm-*/lib/libclang*.dylib",
    "/Library/Developer/CommandLineTools/usr/lib/libclang*.dylib",
    "/Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/lib/libclang*.dylib",
    "/usr/lib/llvm-*/lib/libclang-[0-9]*.so*",
    "/usr/lib/llvm-*/lib/libclang.so*",
    "/usr/lib/x86_64-linux-gnu/libclang-[0-9]*.so*",
    "/usr/lib/aarch64-linux-gnu/libclang-[0-9]*.so*",
    "/usr/lib/x86_64-linux-gnu/libclang.so*",
    "/usr/lib/aarch64-linux-gnu/libclang.so*",
    "/usr/local/lib/libclang.so*",
    "/usr/lib/libclang.so*",
    "C:/Program Files/LLVM/bin/libclang.dll",
    "C:/Program Files (x86)/LLVM/bin/libclang.dll",
)


def candidate_libclang_files(
    search_patterns: Sequence[str] = DEFAULT_LIBCLANG_GLOBS,
    clang_module_file: str | None = None,
) -> list[str]:
    """Collect ordered unique candidate libclang shared library file paths.

    @param search_patterns Glob patterns searched for system libclang binaries.
    @param clang_module_file Optional ``clang.__file__`` path for PyPI wheel discovery.
    @return Ordered list of unique candidate library paths.
    """
    candidates: list[str] = []
    mod_file = (
        clang_module_file
        if clang_module_file is not None
        else getattr(clang, "__file__", None)
    )
    if mod_file:
        wheel_glob = os.path.join(os.path.dirname(mod_file), "native", "libclang*.*")
        candidates.extend(sorted(set(glob.glob(wheel_glob))))

    for pattern in search_patterns:
        for match in sorted(glob.glob(pattern)):
            if match not in candidates:
                candidates.append(match)
    return candidates


def configure_libclang(
    libclang_path: str | None = None,
    search_patterns: Sequence[str] = DEFAULT_LIBCLANG_GLOBS,
    probe_fn: Callable[[], Any] | None = None,
    set_file_fn: Callable[[str], None] | None = None,
    set_path_fn: Callable[[str], None] | None = None,
    set_compat_fn: Callable[[bool], None] | None = None,
) -> bool:
    """Configure ``clang.cindex.Config`` to point at a working ``libclang`` binary.

    @param libclang_path Explicit file or directory path for libclang, or ``None``.
    @param search_patterns Fallback glob patterns searched when default loading fails.
    @param probe_fn Optional callable probing ``clang.cindex.Config().lib``.
    @param set_file_fn Optional override for ``clang.cindex.Config.set_library_file``.
    @param set_path_fn Optional override for ``clang.cindex.Config.set_library_path``.
    @param set_compat_fn Optional override for ``clang.cindex.Config.set_compatibility_check``.
    @return ``True`` when a working libclang shared library is configured, else ``False``.
    """
    probe = probe_fn if probe_fn is not None else (lambda: clang.cindex.Config().lib)
    set_file = (
        set_file_fn if set_file_fn is not None else clang.cindex.Config.set_library_file
    )
    set_path = (
        set_path_fn if set_path_fn is not None else clang.cindex.Config.set_library_path
    )
    set_compat = (
        set_compat_fn
        if set_compat_fn is not None
        else clang.cindex.Config.set_compatibility_check
    )

    if libclang_path:
        if os.path.isdir(libclang_path):
            set_path(libclang_path)
        else:
            set_file(libclang_path)
        return True

    try:
        _ = probe()
        return True
    except (clang.cindex.LibclangError, OSError):
        pass

    valid_files = [
        cand
        for cand in candidate_libclang_files(search_patterns=search_patterns)
        if "libclang-cpp" not in cand and os.path.isfile(cand)
    ]

    for allow_incompat in (False, True):
        for cand in valid_files:
            try:
                set_file(cand)
                if allow_incompat:
                    set_compat(False)
                _ = probe()
                return True
            except (clang.cindex.LibclangError, OSError):
                continue

    return False
