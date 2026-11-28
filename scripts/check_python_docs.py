#!/usr/bin/env python3
"""AST-based verifier enforcing 100% Python documentation coverage and zero suppressions."""

from __future__ import annotations

import argparse
import ast
import io
import os
import re
import sys
import tokenize
from collections.abc import Sequence
from pathlib import Path

PARAM_TAG_RE = re.compile(
    r"(?:[@\\]param\s+([A-Za-z_][A-Za-z0-9_]*)\b|^\s*\*?\*?([A-Za-z_][A-Za-z0-9_]*)\s*(?:\([^)]*\))?\s*:)",
    re.MULTILINE,
)
RETURN_TAG_RE = re.compile(r"(?:[@\\]returns?\b|^\s*Returns\s*:)", re.MULTILINE)
FORBIDDEN_COMMENT_PATTERNS: tuple[tuple[str, str], ...] = (
    ("pragma: no cover", "Forbidden coverage suppression comment"),
    ("type: ignore", "Forbidden mypy type suppression comment"),
    ("noqa", "Forbidden linter suppression comment"),
)


def collect_python_files(roots: Sequence[str]) -> list[str]:
    """Recursively collect ``.py`` files under the given file or directory paths.

    @param roots Sequence of file or directory paths to scan.
    @return Sorted list of discovered ``.py`` file paths.
    """
    discovered: list[str] = []
    for raw in roots:
        target = Path(raw)
        if target.is_file() and target.suffix == ".py":
            discovered.append(str(target))
        elif target.is_dir():
            for dirpath, dirnames, filenames in os.walk(target):
                dirnames[:] = sorted(
                    d
                    for d in dirnames
                    if d not in {"__pycache__", ".git", "_build", "_opam"}
                    and not d.startswith(".")
                )
                for fn in sorted(filenames):
                    if fn.endswith(".py"):
                        discovered.append(os.path.join(dirpath, fn))
    return sorted(set(discovered))


def extract_documented_params(docstring: str) -> set[str]:
    """Extract parameter names documented via ``@param`` or Google ``Args:`` blocks.

    @param docstring Raw docstring text attached to a function or method.
    @return Set of documented parameter identifier names.
    """
    found: set[str] = set()
    for match in PARAM_TAG_RE.finditer(docstring):
        name = match.group(1) or match.group(2)
        if name and name not in {
            "Args",
            "Returns",
            "Raises",
            "Note",
            "Notes",
            "Example",
            "Examples",
        }:
            found.add(name)
    return found


def is_none_return_annotation(node: ast.expr | None) -> bool:
    """Check whether a return type annotation represents ``None``.

    @param node Return annotation AST node or ``None``.
    @return ``True`` when the annotation is explicitly ``None``, else ``False``.
    """
    return isinstance(node, ast.Constant) and node.value is None


def expected_param_names(
    fn_node: ast.FunctionDef | ast.AsyncFunctionDef, is_method: bool
) -> list[str]:
    """Collect parameter names requiring documentation on ``fn_node``.

    @param fn_node Function or method AST node.
    @param is_method Whether ``fn_node`` is defined directly inside a class body.
    @return Ordered list of parameter names excluding ``self`` / ``cls`` receiver args.
    """
    raw_args: list[ast.arg] = (
        list(fn_node.args.posonlyargs)
        + list(fn_node.args.args)
        + list(fn_node.args.kwonlyargs)
    )
    names = [a.arg for a in raw_args]
    if is_method and names and names[0] in {"self", "cls"}:
        names = names[1:]
    if fn_node.args.vararg is not None:
        names.append(fn_node.args.vararg.arg)
    if fn_node.args.kwarg is not None:
        names.append(fn_node.args.kwarg.arg)
    return names


def audit_source(filepath: str, source: str) -> list[str]:
    """Audit a single Python source string for 100% docstrings, typed signatures, and zero suppressions.

    @param filepath Logical path used in violation diagnostics.
    @param source UTF-8 Python source code text.
    @return Ordered list of human-readable violation strings (empty when 100% compliant).
    """
    violations: list[str] = []
    for tok in tokenize.generate_tokens(io.StringIO(source).readline):
        if tok.type == tokenize.COMMENT:
            lineno = tok.start[0]
            for token, reason in FORBIDDEN_COMMENT_PATTERNS:
                if token in tok.string:
                    violations.append(f"{filepath}:{lineno}: {reason} ({token})")

    tree = ast.parse(source, filename=filepath)
    mod_doc = ast.get_docstring(tree)
    if not mod_doc or not mod_doc.strip():
        violations.append(f"{filepath}:1: Missing module docstring")

    def visit_body(stmts: Sequence[ast.stmt], in_class: bool, prefix: str) -> None:
        """Recursively inspect statements inside module or class bodies.

        @param stmts Statements inside the current scope.
        @param in_class Whether the current scope is a ``class`` body.
        @param prefix Dotted scope name prefix for diagnostics.
        @return ``None``.
        """
        for stmt in stmts:
            if isinstance(stmt, ast.ClassDef):
                qual = f"{prefix}.{stmt.name}" if prefix else stmt.name
                cls_doc = ast.get_docstring(stmt)
                if not cls_doc or not cls_doc.strip():
                    violations.append(
                        f"{filepath}:{stmt.lineno}: Missing class docstring on '{qual}'"
                    )
                visit_body(stmt.body, True, qual)
            elif isinstance(stmt, (ast.FunctionDef, ast.AsyncFunctionDef)):
                qual = f"{prefix}.{stmt.name}" if prefix else stmt.name
                fn_doc = ast.get_docstring(stmt)
                if not fn_doc or not fn_doc.strip():
                    violations.append(
                        f"{filepath}:{stmt.lineno}: Missing function docstring on '{qual}'"
                    )
                else:
                    doc_params = extract_documented_params(fn_doc)
                    for param_name in expected_param_names(stmt, in_class):
                        if param_name not in doc_params:
                            violations.append(
                                f"{filepath}:{stmt.lineno}: Missing @param documentation for '{param_name}' on '{qual}'"
                            )
                    if (
                        stmt.name != "__init__"
                        and not is_none_return_annotation(stmt.returns)
                        and not RETURN_TAG_RE.search(fn_doc)
                    ):
                        violations.append(
                            f"{filepath}:{stmt.lineno}: Missing @return documentation on '{qual}'"
                        )
                if stmt.returns is None:
                    violations.append(
                        f"{filepath}:{stmt.lineno}: Missing return type annotation on '{qual}'"
                    )
                all_args = (
                    list(stmt.args.posonlyargs)
                    + list(stmt.args.args)
                    + list(stmt.args.kwonlyargs)
                )
                for idx, arg in enumerate(all_args):
                    if in_class and idx == 0 and arg.arg in {"self", "cls"}:
                        continue
                    if arg.annotation is None:
                        violations.append(
                            f"{filepath}:{stmt.lineno}: Missing type annotation for parameter '{arg.arg}' on '{qual}'"
                        )
                visit_body(stmt.body, False, qual)

    visit_body(tree.body, False, "")
    return violations


def run(argv: Sequence[str] | None = None) -> int:
    """Execute the CLI Python documentation & typing auditor.

    @param argv Optional argument list excluding program name.
    @return Exit code ``0`` when all files pass, ``1`` on violations, ``2`` on missing paths.
    """
    parser = argparse.ArgumentParser(
        description="Verify 100% Python docstrings, annotations, and zero suppressions."
    )
    parser.add_argument(
        "paths",
        nargs="+",
        help="Python files or directories to audit.",
    )
    ns = parser.parse_args(list(argv) if argv is not None else None)

    missing_roots = [p for p in ns.paths if not os.path.exists(p)]
    if missing_roots:
        for missing in missing_roots:
            sys.stderr.write(f"[PY-DOC ERROR] Path does not exist: {missing}\n")
        return 2

    files = collect_python_files(ns.paths)
    all_violations: list[str] = []
    for path in files:
        with open(path, encoding="utf-8") as fh:
            content = fh.read()
        all_violations.extend(audit_source(path, content))

    if all_violations:
        for item in all_violations:
            sys.stderr.write(f"[PY-DOC VIOLATION] {item}\n")
        sys.stderr.write(
            f"[PY-DOC FAILED] {len(all_violations)} violation(s) across {len(files)} Python file(s).\n"
        )
        return 1

    sys.stdout.write(
        f"[PY-DOC PASS] 100.0% Python doc & annotation coverage verified across {len(files)} file(s).\n"
    )
    return 0


def main() -> None:
    """CLI entrypoint exiting with :func:`run` status code.

    @return ``None``.
    """
    raise SystemExit(run())


if __name__ == "__main__":
    main()
