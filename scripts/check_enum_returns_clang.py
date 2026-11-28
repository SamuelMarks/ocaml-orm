#!/usr/bin/env python3
"""Enforces enum return types in C files using libclang."""

from __future__ import annotations

import argparse
import fnmatch
import os
import subprocess
import sys
from collections.abc import Sequence
from pathlib import Path
from typing import Any

import clang.cindex
from clang.cindex import (
    CompilationDatabase,
    CompilationDatabaseError,
    CursorKind,
    TypeKind,
)

_REPO_ROOT = str(Path(__file__).resolve().parent.parent)
if _REPO_ROOT not in sys.path:
    sys.path.insert(0, _REPO_ROOT)

from scripts.libclang_loader import configure_libclang

DEFAULT_SYMBOL_EXCEPTIONS: tuple[str, ...] = ("EM_JS",)
NUMERIC_TYPE_KINDS: frozenset[Any] = frozenset(
    {
        TypeKind.INT,
        TypeKind.UINT,
        TypeKind.LONG,
        TypeKind.ULONG,
        TypeKind.LONGLONG,
        TypeKind.ULONGLONG,
        TypeKind.FLOAT,
        TypeKind.DOUBLE,
        TypeKind.LONGDOUBLE,
        TypeKind.SHORT,
        TypeKind.USHORT,
        TypeKind.CHAR_S,
        TypeKind.SCHAR,
        TypeKind.UCHAR,
    }
)
FOREIGN_ABI_PREFIXES: tuple[str, ...] = (
    "dyn_",
    "PQ",
    "mysql_",
    "sqlite3_",
    "SQL",
    "LoadLibrary",
    "GetProcAddress",
    "GetModuleHandle",
    "SetErrorMode",
    "FreeLibrary",
    "LocalFree",
    "FARPROC_t",
    "QueryPerformanceCounter",
    "QueryPerformanceFrequency",
    "CryptProtectData",
    "CryptUnprotectData",
    "RtlGenRandom",
    "SystemFunction036",
    "BCryptGenRandom",
    "InitializeCriticalSection",
    "EnterCriticalSection",
    "LeaveCriticalSection",
    "DeleteCriticalSection",
    "Sleep",
)
FALLBACK_DEP_INCLUDE_DIRS: tuple[str, ...] = (
    "build/_deps/c_orm_upstream-src/include",
    "build/_deps/cdd_c-src/include",
    "build/_deps/cdd_c-src/src",
    "build/_deps/c_str_span-src/c_str_span",
    "build/_deps/c89stringutils-src/c89stringutils",
    "build/_deps/cfs-src/include",
    "build/_deps/parson-src",
    "../c-orm/include",
)


def is_test_function(name: str) -> bool:
    """Check whether a C identifier denotes a test entrypoint exempt by default.

    @param name Function or symbol name to inspect.
    @return ``True`` when ``name`` is a test function, else ``False``.
    """
    if not name:
        return False
    return name == "main" or name.lower().startswith("test_") or name.startswith("TEST")


def is_math_function(name: str) -> bool:
    """Check whether a C identifier denotes a comparison or arithmetic helper.

    @param name Function or symbol name to inspect.
    @return ``True`` when ``name`` represents a math or comparator function.
    """
    if not name:
        return False
    name_lower = name.lower()
    if name_lower.startswith(("compare_", "sort_")) or "cmp" in name_lower:
        return True
    math_keywords = (
        "add",
        "sub",
        "mul",
        "div",
        "calc",
        "math",
        "compute",
        "sum",
        "pow",
        "sqrt",
        "abs",
    )
    return any(kw in name_lower for kw in math_keywords)


def is_foreign_abi_callback(name: str) -> bool:
    """Check whether a symbol name belongs to an external OS or DB driver ABI.

    @param name Identifier name of the typedef, field, function, or variable.
    @return ``True`` when ``name`` matches a foreign dlsym/GetProcAddress ABI prefix.
    """
    if not name:
        return False
    return name.startswith(FOREIGN_ABI_PREFIXES)


def unwrap_function_pointer_proto(clang_type: Any) -> Any:
    """Unwrap a libclang ``Type`` if it points to a C function prototype.

    @param clang_type ``clang.cindex.Type`` instance to inspect.
    @return Canonical pointee function ``Type`` or ``None`` if not a function pointer.
    """
    canon = clang_type.get_canonical()
    if canon.kind == TypeKind.POINTER:
        pointee = canon.get_pointee().get_canonical()
        if pointee.kind in (TypeKind.FUNCTIONPROTO, TypeKind.FUNCTIONNOPROTO):
            return pointee
    return None


def should_exclude(
    filepath: str,
    exclude_patterns: Sequence[str],
    use_default_exceptions: bool,
) -> bool:
    """Determine whether ``filepath`` should be excluded from enum-return checks.

    @param filepath Candidate C source or header path.
    @param exclude_patterns User-supplied glob exclusion patterns.
    @param use_default_exceptions Whether default ``test_*`` / ``tests/`` exclusions apply.
    @return ``True`` if ``filepath`` should be skipped, else ``False``.
    """
    path = Path(filepath)
    if any(part.startswith("build") or part == ".git" for part in path.parts):
        return True
    for pattern in exclude_patterns:
        if fnmatch.fnmatch(filepath, pattern) or fnmatch.fnmatch(path.name, pattern):
            return True
    if use_default_exceptions:
        if fnmatch.fnmatch(path.name, "test_*.c") or fnmatch.fnmatch(
            path.name, "test_*.h"
        ):
            return True
        if "test" in path.parts or "tests" in path.parts or "_deps" in path.parts:
            return True
    return False


def gather_files(
    paths: Sequence[str],
    exclude_patterns: Sequence[str] | None = None,
    use_default_exceptions: bool = True,
) -> list[str]:
    """Gather sorted unique ``.c`` and ``.h`` files from ``paths``.

    @param paths Files or directories to search.
    @param exclude_patterns Optional glob patterns to exclude.
    @param use_default_exceptions Whether test directories and ``test_*`` files are skipped.
    @return Sorted list of unique C/header file paths.
    """
    patterns: Sequence[str] = exclude_patterns if exclude_patterns is not None else ()
    c_files: list[str] = []
    for path_str in paths:
        path = Path(path_str)
        if path.is_file():
            c_files.append(str(path))
        elif path.is_dir():
            c_files.extend(str(p) for p in path.rglob("*.c"))
            c_files.extend(str(p) for p in path.rglob("*.h"))

    return sorted(
        {f for f in c_files if not should_exclude(f, patterns, use_default_exceptions)}
    )


def extract_compdb_args(filename: str, comp_db: Any) -> list[str] | None:
    """Extract sanitized compiler flags for ``filename`` from ``compile_commands.json``.

    @param filename Target ``.c`` or ``.h`` file path.
    @param comp_db ``CompilationDatabase`` instance.
    @return Sanitized compiler argument list, or ``None`` if no matching entry exists.
    """
    cmds = list(comp_db.getCompileCommands(os.path.abspath(filename)) or ())
    if not cmds and filename.endswith(".h"):
        probe = os.path.abspath("src/c/ocaml_orm_alloc.c")
        if os.path.isfile(probe):
            cmds = list(comp_db.getCompileCommands(probe) or ())
    if not cmds:
        return None

    cmd = cmds[0]
    raw_args = list(cmd.arguments)[1:]
    cmd_file = cmd.filename
    filtered_args: list[str] = []
    skip_next = False
    for arg in raw_args:
        if skip_next:
            skip_next = False
            continue
        if arg == "-o":
            skip_next = True
            continue
        if arg in {
            "-c",
            filename,
            os.path.abspath(filename),
            cmd_file,
            os.path.abspath(cmd_file),
        }:
            continue
        filtered_args.append(arg)
    if filename.endswith(".h"):
        hdr_args: list[str] = ["-x", "c"]
        idx = 0
        while idx < len(filtered_args):
            tok = filtered_args[idx]
            if tok in {"-I", "-D", "-isystem", "-isysroot"} and (
                idx + 1 < len(filtered_args)
            ):
                hdr_args.extend([tok, filtered_args[idx + 1]])
                idx += 2
                continue
            if tok.startswith(("-I", "-D", "-std=")):
                hdr_args.append(tok)
            idx += 1
        return hdr_args
    return filtered_args


def enrich_compile_args(
    base_args: Sequence[str],
    platform_name: str | None = None,
    dep_dirs: Sequence[str] = FALLBACK_DEP_INCLUDE_DIRS,
) -> list[str]:
    """Augment libclang parse flags with macOS SDK sysroot and include directories.

    @param base_args Initial compiler flags.
    @param platform_name Optional platform override (defaults to ``sys.platform``).
    @param dep_dirs Candidate dependency include directories appended when present.
    @return Augmented list of compiler flags.
    """
    plat = platform_name if platform_name is not None else sys.platform
    result = list(base_args)
    if plat == "darwin" and "-isysroot" not in result:
        try:
            sdk_path = subprocess.check_output(
                ["xcrun", "--show-sdk-path"], text=True
            ).strip()
            if sdk_path and os.path.exists(sdk_path):
                result.extend(["-isysroot", sdk_path])
        except (OSError, subprocess.SubprocessError):
            pass

    if not any("-I" in a and "include" in a for a in result) and os.path.isdir(
        "include"
    ):
        result.append("-Iinclude")

    for dep_dir in dep_dirs:
        if os.path.isdir(dep_dir) and not any(dep_dir in a for a in result):
            result.append(f"-I{dep_dir}")
    return result


def is_valid_return_type(
    spelling: str,
    canon_kind: Any,
    use_default_exceptions: bool,
) -> bool:
    """Check whether ``canon_kind`` satisfies the enum-return invariant for ``spelling``.

    @param spelling Function or function-pointer identifier.
    @param canon_kind Canonical ``clang.cindex.TypeKind`` of the return type.
    @param use_default_exceptions Whether ``test_*`` / ``main`` exemptions are enabled.
    @return ``True`` when the return type is compliant, else ``False``.
    """
    if canon_kind == TypeKind.ENUM:
        return True
    if is_math_function(spelling) and canon_kind in NUMERIC_TYPE_KINDS:
        return True
    return bool(use_default_exceptions and is_test_function(spelling))


def check_file(
    filename: str,
    compile_args: Sequence[str],
    print_errors: bool = True,
    comp_db: Any = None,
    use_default_exceptions: bool = True,
    use_default_symbol_exceptions: bool = True,
) -> int:
    """Parse ``filename`` via libclang and count functions violating enum-return rules.

    @param filename Path to the ``.c`` or ``.h`` file to inspect.
    @param compile_args Fallback compiler arguments for libclang.
    @param print_errors Whether diagnostic violations are printed to stdout/stderr.
    @param comp_db Optional ``CompilationDatabase`` instance.
    @param use_default_exceptions Whether test functions are exempted.
    @param use_default_symbol_exceptions Whether ``EM_JS``-annotated bodies are exempted.
    @return Number of return-type violations found in ``filename`` (``0`` means clean).
    """
    index = clang.cindex.Index.create()
    resolved = extract_compdb_args(filename, comp_db) if comp_db is not None else None
    args_to_use = enrich_compile_args(
        resolved if resolved is not None else compile_args
    )

    try:
        tu = index.parse(filename, args=args_to_use)
    except clang.cindex.TranslationUnitLoadError as exc:
        if print_errors:
            print(f"Error parsing {filename}: {exc}", file=sys.stderr)
        return 1

    file_lines: list[str] = []
    if use_default_symbol_exceptions and os.path.isfile(filename):
        with open(filename, encoding="utf-8", errors="ignore") as fh:
            file_lines = fh.readlines()

    abs_target = os.path.abspath(filename)
    errors = 0
    for cursor in tu.cursor.walk_preorder():
        if not cursor.location.file:
            continue
        if os.path.abspath(cursor.location.file.name) != abs_target:
            continue

        if cursor.kind == CursorKind.FUNCTION_DECL:
            if use_default_symbol_exceptions and file_lines:
                start_idx = max(0, cursor.extent.start.line - 1)
                end_idx = max(start_idx, cursor.extent.end.line)
                func_text = "".join(file_lines[start_idx:end_idx])
                if any(sym in func_text for sym in DEFAULT_SYMBOL_EXCEPTIONS):
                    continue

            if is_foreign_abi_callback(cursor.spelling) and not cursor.is_definition():
                continue

            ret_type = cursor.result_type
            if is_valid_return_type(
                cursor.spelling,
                ret_type.get_canonical().kind,
                use_default_exceptions,
            ):
                continue

            if print_errors:
                print(
                    f"{filename}:{cursor.location.line}:{cursor.location.column}: "
                    f"error: Function '{cursor.spelling}' must return an enum or typedef to enum. "
                    f"Returned '{ret_type.spelling}' instead."
                )
            errors += 1

        elif cursor.kind in (
            CursorKind.TYPEDEF_DECL,
            CursorKind.FIELD_DECL,
            CursorKind.VAR_DECL,
        ):
            decl_type = (
                cursor.underlying_typedef_type
                if cursor.kind == CursorKind.TYPEDEF_DECL
                else cursor.type
            )
            fn_proto = unwrap_function_pointer_proto(decl_type)
            if fn_proto is None or is_foreign_abi_callback(cursor.spelling):
                continue
            ret_type = fn_proto.get_result()
            if is_valid_return_type(
                cursor.spelling,
                ret_type.get_canonical().kind,
                use_default_exceptions,
            ):
                continue
            if print_errors:
                print(
                    f"{filename}:{cursor.location.line}:{cursor.location.column}: "
                    f"error: Function pointer '{cursor.spelling}' must return an enum or typedef to enum. "
                    f"Returned '{ret_type.spelling}' instead."
                )
            errors += 1

    return errors


def run(argv: Sequence[str] | None = None) -> int:
    """Parse CLI arguments and run the C enum-return static checker.

    @param argv Optional argument list excluding executable name.
    @return Exit code ``0`` when compliant, ``1`` on violations or compilation DB errors.
    """
    parser = argparse.ArgumentParser(
        description="Enforce enum return types for C functions using libclang."
    )
    parser.add_argument(
        "paths",
        metavar="files_or_dirs",
        nargs="+",
        help="C files or directories to check",
    )
    parser.add_argument(
        "-p",
        "--build-dir",
        help="Path to build directory containing compile_commands.json",
    )
    parser.add_argument(
        "--libclang-path",
        help="Path to libclang shared object or directory containing it",
    )
    parser.add_argument(
        "--markdown-checklist",
        action="store_true",
        help="Output a markdown checklist of non-compliant files",
    )
    parser.add_argument(
        "--exclude-files",
        action="append",
        help="Glob pattern to exclude files (can be specified multiple times)",
    )
    parser.add_argument(
        "--no-default-exceptions",
        action="store_true",
        help="Disable default exceptions for test files and functions",
    )
    parser.add_argument(
        "--no-default-symbol-exceptions",
        action="store_true",
        help="Disable default symbol exceptions (e.g. EM_JS)",
    )
    raw_argv = list(argv) if argv is not None else sys.argv[1:]
    extra_compile_args: list[str] = []
    if "--" in raw_argv:
        sep_idx = raw_argv.index("--")
        extra_compile_args = raw_argv[sep_idx + 1 :]
        raw_argv = raw_argv[:sep_idx]

    args = parser.parse_args(raw_argv)

    configure_libclang(args.libclang_path)

    compile_args: list[str] = ["-x", "c", *extra_compile_args]

    comp_db = None
    if args.build_dir:
        try:
            comp_db = CompilationDatabase.fromDirectory(args.build_dir)
        except CompilationDatabaseError as exc:
            print(
                f"Error: Could not load compilation database from '{args.build_dir}': {exc}",
                file=sys.stderr,
            )
            return 1

    files_to_check = gather_files(
        args.paths,
        args.exclude_files,
        not args.no_default_exceptions,
    )

    total_errors = 0
    for filename in files_to_check:
        file_errors = check_file(
            filename,
            compile_args,
            print_errors=not args.markdown_checklist,
            comp_db=comp_db,
            use_default_exceptions=not args.no_default_exceptions,
            use_default_symbol_exceptions=not args.no_default_symbol_exceptions,
        )
        if file_errors > 0:
            if args.markdown_checklist:
                print(f"- [ ] {filename}")
            total_errors += file_errors

    return 1 if total_errors > 0 else 0


def main() -> None:
    """CLI entrypoint exiting with :func:`run` status code.

    @return ``None``.
    """
    raise SystemExit(run())


if __name__ == "__main__":
    main()
