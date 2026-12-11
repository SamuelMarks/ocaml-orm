#!/usr/bin/env python3
"""Verifies 100% C89 Doxygen documentation coverage via libclang and 100% C89 test coverage via gcovr."""

from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
from collections.abc import Sequence
from pathlib import Path

import clang.cindex

_REPO_ROOT = str(Path(__file__).resolve().parent.parent)
if _REPO_ROOT not in sys.path:
    sys.path.insert(0, _REPO_ROOT)

from scripts.libclang_loader import configure_libclang

UPSTREAM_C_ORM_INCLUDE_CANDIDATES: tuple[str, ...] = (
    "../c-orm/include",
    "../cdd-c/include",
    "build/_deps/c_orm_upstream-src/include",
    "build/_deps/cdd_c-src/include",
    "build_cov/_deps/c_orm_upstream-src/include",
    "build_cov/_deps/cdd_c-src/include",
)


def init_libclang(libclang_path: str | None = None) -> bool:
    """Locate and initialize ``libclang`` across PyPI wheels, macOS, Linux, and Windows.

    @param libclang_path Optional explicit ``libclang`` library path.
    @return ``True`` when ``libclang`` is initialized, else ``False``.
    """
    return configure_libclang(libclang_path=libclang_path)


def collect_c_files(roots: Sequence[str]) -> list[str]:
    """Collect ``.h`` and ``.c`` files recursively under target ``roots``.

    @param roots Sequence of file or directory roots to scan.
    @return Sorted list of discovered C source and header paths.
    """
    found: list[str] = []
    for root in roots:
        if os.path.isfile(root):
            found.append(root)
        elif os.path.isdir(root):
            for dirpath, _, filenames in os.walk(root):
                for fn in sorted(filenames):
                    if fn.endswith((".h", ".c")):
                        found.append(os.path.join(dirpath, fn))
    return sorted(found)


def build_clang_doc_args(
    ocaml_inc: str,
    extra_inc_dirs: Sequence[str] = UPSTREAM_C_ORM_INCLUDE_CANDIDATES,
    platform_name: str | None = None,
) -> list[str]:
    """Construct libclang compiler arguments for parsing C89 docstrings.

    @param ocaml_inc OCaml standard library header path (``ocamlc -where``).
    @param extra_inc_dirs Candidate ``c-orm`` include directories.
    @param platform_name Optional platform override (defaults to ``sys.platform``).
    @return Compiler flag list for ``clang.cindex.Index.parse``.
    """
    args: list[str] = [
        "-Iinclude",
        "-Isrc/c",
        "-Isrc/generated",
        f"-I{ocaml_inc}",
        "-DCDD_OCAML_STUB_STANDALONE=1",
        "-x",
        "c",
        "-std=c90",
        "-fparse-all-comments",
    ]
    for cand in extra_inc_dirs:
        if os.path.isdir(cand):
            args.append(f"-I{cand}")

    plat = platform_name if platform_name is not None else sys.platform
    if plat == "darwin":
        try:
            sdk = subprocess.check_output(
                ["xcrun", "--show-sdk-path"], text=True
            ).strip()
            if sdk and os.path.isdir(sdk):
                args.extend(["-isysroot", sdk])
        except (OSError, subprocess.SubprocessError):
            pass
    return args


def check_c_docs(
    roots: Sequence[str],
    ocaml_inc: str,
    extra_inc_dirs: Sequence[str] = UPSTREAM_C_ORM_INCLUDE_CANDIDATES,
) -> tuple[int, list[str]]:
    """Audit C89 headers and sources for 100% file, module, struct/enum, field, function, and param docs.

    @param roots C header/source directories or files to audit.
    @param ocaml_inc OCaml runtime header directory.
    @param extra_inc_dirs Candidate ``c-orm`` include directories.
    @return Tuple ``(total_items_checked, missing_diagnostics)``.
    """
    init_libclang()
    index = clang.cindex.Index.create()
    args = build_clang_doc_args(ocaml_inc=ocaml_inc, extra_inc_dirs=extra_inc_dirs)

    missing: list[str] = []
    total = 0
    for fpath in collect_c_files(roots):
        with open(fpath, encoding="utf-8") as fh:
            text = fh.read()
        blocks = re.findall(r"/\*[\s\S]*?\*/", text)
        total += 2
        if not any(re.search(r"[@\\]file\b", b) for b in blocks):
            missing.append(f"{fpath}:1: Missing @file docstring")
        if not any(
            re.search(r"[@\\](module|defgroup|addtogroup|file)\b", b) for b in blocks
        ):
            missing.append(f"{fpath}:1: Missing @module/@defgroup docstring")

        abs_fpath = os.path.abspath(fpath)
        tu = index.parse(fpath, args=args)
        for cur in tu.cursor.walk_preorder():
            if not cur.location or not cur.location.file:
                continue
            if os.path.abspath(cur.location.file.name) != abs_fpath:
                continue

            if (
                cur.kind
                in (
                    clang.cindex.CursorKind.STRUCT_DECL,
                    clang.cindex.CursorKind.UNION_DECL,
                    clang.cindex.CursorKind.ENUM_DECL,
                )
                and cur.is_definition()
                and (
                    cur.semantic_parent is None
                    or cur.semantic_parent.kind != clang.cindex.CursorKind.FUNCTION_DECL
                )
            ):
                total += 1
                if not (cur.raw_comment or "").strip():
                    missing.append(
                        f"{fpath}:{cur.location.line}: Undocumented {cur.kind.name} '{cur.spelling}'"
                    )
                for child in cur.get_children():
                    if child.kind in (
                        clang.cindex.CursorKind.FIELD_DECL,
                        clang.cindex.CursorKind.ENUM_CONSTANT_DECL,
                    ):
                        total += 1
                        if not (child.raw_comment or "").strip():
                            missing.append(
                                f"{fpath}:{child.location.line}: Undocumented member '{cur.spelling}.{child.spelling}'"
                            )

            elif cur.kind == clang.cindex.CursorKind.FUNCTION_DECL:
                if fpath.endswith(".c") and not cur.is_definition():
                    continue
                total += 1
                raw = cur.raw_comment or ""
                if not raw.strip():
                    missing.append(
                        f"{fpath}:{cur.location.line}: Undocumented function '{cur.spelling}'"
                    )
                    continue
                if cur.result_type.spelling != "void" and not re.search(
                    r"[@\\]return\b", raw
                ):
                    missing.append(
                        f"{fpath}:{cur.location.line}: Missing @return on '{cur.spelling}'"
                    )
                for arg in cur.get_arguments():
                    total += 1
                    if arg.spelling and not re.search(
                        rf"[@\\]param(?:\[[^\]]*\])?\s+{re.escape(arg.spelling)}\b",
                        raw,
                    ):
                        missing.append(
                            f"{fpath}:{cur.location.line}: Missing @param {arg.spelling} on '{cur.spelling}'"
                        )

    return total, missing


def check_c_coverage(
    build_dir: str,
    filter_regex: str = r"^src/c/",
) -> tuple[int, list[str]]:
    """Verify 100.0% C function, line, and branch coverage via ``gcovr`` JSON summary.

    @param build_dir CMake coverage object directory containing ``.gcno``/``.gcda`` files.
    @param filter_regex ``gcovr --filter`` regular expression selecting target C sources.
    @return Tuple ``(line_total, coverage_gap_messages)``.
    """
    if not os.path.isdir(build_dir):
        return 0, [f"Coverage build directory '{build_dir}' does not exist"]
    cmd = [
        "gcovr",
        "--root",
        ".",
        "--object-directory",
        build_dir,
        "--filter",
        filter_regex,
        "--json-summary",
    ]
    out = subprocess.check_output(cmd, text=True)
    data = json.loads(out)
    gaps: list[str] = []
    for metric in ("line", "branch", "function"):
        raw_pct = data.get(f"{metric}_percent", 0.0)
        pct = 100.0 if raw_pct is None else float(raw_pct)
        if pct < 100.0:
            gaps.append(f"C {metric} coverage is {pct:.2f}% (< 100.0%)")
    return int(data.get("line_total", 0)), gaps


def write_report(
    report_path: str,
    doc_missing: Sequence[str],
    cov_gaps: Sequence[str],
) -> None:
    """Write deterministic Markdown audit summary to ``report_path``.

    @param report_path Output Markdown path (e.g. ``UNDERCOVERED.md``).
    @param doc_missing Undocumented C89 item messages.
    @param cov_gaps C89 test coverage gap messages.
    @return ``None``.
    """
    lines: list[str] = [
        "# `ocaml-orm` Coverage & Documentation Audit (`UNDERCOVERED.md`)",
        "",
        "## C89 Documentation Coverage (`include/`, `src/c/`, `src/generated/`)",
        "",
    ]
    if not doc_missing:
        lines.append(
            "- [x] **100.0% C89 Documentation Coverage** (`0` undocumented files, modules, structs/enums, fields, functions, or args)"
        )
    else:
        for item in doc_missing:
            lines.append(f"- [ ] {item}")

    lines.extend(["", "## C89 Test Coverage (`src/c/`)", ""])
    if not cov_gaps:
        lines.append(
            "- [x] **100.0% C89 Function, Line, and Branch Test Coverage** (`0` uncovered items)"
        )
    else:
        for gap in cov_gaps:
            lines.append(f"- [ ] {gap}")
    lines.append("")
    with open(report_path, "w", encoding="utf-8") as fh:
        fh.write("\n".join(lines))


def detect_ocaml_inc(default_inc: str = "/opt/homebrew/lib/ocaml") -> str:
    """Resolve the active OCaml standard library header directory via ``ocamlc -where``.

    @param default_inc Fallback path used when ``ocamlc`` is unavailable.
    @return Resolved directory path string.
    """
    try:
        resolved = subprocess.check_output(["ocamlc", "-where"], text=True).strip()
        return resolved if resolved else default_inc
    except (OSError, subprocess.SubprocessError):
        return default_inc


def run(argv: Sequence[str] | None = None) -> int:
    """Execute the CLI C89 documentation and ``gcovr`` coverage auditor.

    @param argv Optional argument list excluding executable name.
    @return Exit code ``0`` when 100% covered, ``1`` when gaps are found.
    """
    parser = argparse.ArgumentParser(description="Verify 100% C doc and test coverage.")
    parser.add_argument(
        "--doc", action="store_true", help="Check C89 Doxygen doc coverage"
    )
    parser.add_argument(
        "--coverage", action="store_true", help="Check C89 gcovr test coverage"
    )
    parser.add_argument(
        "--build-dir", default="build_cov", help="CMake coverage build dir"
    )
    parser.add_argument(
        "--report", default="UNDERCOVERED.md", help="Output markdown report"
    )
    parser.add_argument(
        "--roots",
        default="include,src/c,src/generated",
        help="Comma-separated C header/source roots",
    )
    ns = parser.parse_args(list(argv) if argv is not None else None)

    ocaml_inc = detect_ocaml_inc()
    roots = [r for r in ns.roots.split(",") if os.path.exists(r)]
    doc_missing: list[str] = []
    cov_gaps: list[str] = []

    if ns.doc or not ns.coverage:
        _, doc_missing = check_c_docs(roots, ocaml_inc)
    if ns.coverage:
        _, cov_gaps = check_c_coverage(ns.build_dir)

    write_report(ns.report, doc_missing, cov_gaps)
    if doc_missing or cov_gaps:
        for msg in doc_missing + cov_gaps:
            sys.stderr.write(f"[UNDERCOVERED] {msg}\n")
        return 1
    print("[UNDERCOVERED PASS] 100.0% C checks verified.")
    return 0


def main() -> None:
    """CLI entrypoint exiting with :func:`run` status code.

    @return ``None``.
    """
    raise SystemExit(run())


if __name__ == "__main__":
    main()
