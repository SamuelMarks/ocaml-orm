"""Exhaustive 100%-coverage unit tests for all modules in ``scripts/``."""

from __future__ import annotations

import json
import os
import runpy
import shutil
import stat
import subprocess
import sys
import tarfile
import urllib.error
import urllib.request
import zipfile
from pathlib import Path
from typing import Any

import clang.cindex
import pytest

from scripts import (
    check_enum_returns_clang,
    check_python_docs,
    ci_macos_setup,
    generate_undercovered,
    libclang_loader,
    package_release,
)


def test_scripts_package_exports() -> None:
    """Verify ``scripts.__init__`` exports all six tool modules.

    @return ``None``.
    """
    import scripts

    assert "package_release" in scripts.__all__
    assert "ci_macos_setup" in scripts.__all__
    assert len(scripts.__all__) == 6


def test_libclang_loader_all_branches(tmp_path: Path) -> None:
    """Exercise every branch of ``libclang_loader`` candidate discovery and fallback configuration.

    @param tmp_path Pytest temporary directory fixture.
    @return ``None``.
    """
    fake_pkg = tmp_path / "clang_pkg"
    native_dir = fake_pkg / "native"
    native_dir.mkdir(parents=True)
    wheel_so = native_dir / "libclang.so"
    wheel_so.write_bytes(b"so")
    cpp_so = tmp_path / "libclang-cpp.so"
    cpp_so.write_bytes(b"cpp")
    alt_so = tmp_path / "libclang-19.so"
    alt_so.write_bytes(b"alt")

    cands = libclang_loader.candidate_libclang_files(
        search_patterns=[
            str(native_dir / "libclang*.*"),
            str(tmp_path / "libclang*.so"),
        ],
        clang_module_file=str(fake_pkg / "__init__.py"),
    )
    assert str(wheel_so) in cands
    assert str(alt_so) in cands
    assert cands.count(str(wheel_so)) == 1

    cands_no_mod = libclang_loader.candidate_libclang_files(
        search_patterns=[str(alt_so)],
        clang_module_file="",
    )
    assert cands_no_mod == [str(alt_so)]

    recorded_paths: list[str] = []
    recorded_files: list[str] = []
    recorded_compat: list[bool] = []

    assert libclang_loader.configure_libclang(
        libclang_path=str(native_dir),
        set_path_fn=recorded_paths.append,
    )
    assert recorded_paths == [str(native_dir)]

    assert libclang_loader.configure_libclang(
        libclang_path=str(wheel_so),
        set_file_fn=recorded_files.append,
    )
    assert recorded_files == [str(wheel_so)]

    assert libclang_loader.configure_libclang(probe_fn=lambda: "ok")

    # Fail default probe, succeed on first candidate without compat override
    calls = {"n": 0}

    def probe_second_ok() -> str:
        """Fail initial probe then succeed once candidate file is set.

        @return Dummy library token.
        """
        calls["n"] += 1
        if calls["n"] == 1:
            raise OSError("not loaded")
        return "loaded"

    assert libclang_loader.configure_libclang(
        search_patterns=[str(cpp_so), str(alt_so)],
        probe_fn=probe_second_ok,
        set_file_fn=recorded_files.append,
        set_compat_fn=recorded_compat.append,
    )

    # Fail strict pass, succeed only when set_compatibility_check(False) runs
    compat_state = {"relaxed": False}

    def probe_needs_compat() -> str:
        """Succeed only after compatibility check has been disabled.

        @return Dummy library token.
        """
        if not compat_state["relaxed"]:
            raise OSError("compat mismatch")
        return "loaded"

    def mark_compat(flag: bool) -> None:
        """Record compatibility flag transition.

        @param flag Compatibility flag value.
        @return ``None``.
        """
        compat_state["relaxed"] = not flag

    assert libclang_loader.configure_libclang(
        search_patterns=[str(alt_so)],
        probe_fn=probe_needs_compat,
        set_file_fn=recorded_files.append,
        set_compat_fn=mark_compat,
    )

    # Fail every candidate across both passes -> returns False
    def always_fail() -> str:
        """Unconditionally raise ``OSError`` to simulate missing libclang.

        @return Never returns.
        """
        raise OSError("missing")

    orig_file = getattr(clang, "__file__", None)
    try:
        clang.__file__ = str(tmp_path / "no_wheel" / "__init__.py")
        assert not libclang_loader.configure_libclang(
            search_patterns=[str(tmp_path / "nonexistent*.so")],
            probe_fn=always_fail,
            set_file_fn=recorded_files.append,
            set_compat_fn=recorded_compat.append,
        )
    finally:
        clang.__file__ = orig_file


def test_check_python_docs_all_branches(tmp_path: Path) -> None:
    """Exercise every AST, docstring, annotation, suppression, and CLI path in ``check_python_docs``.

    @param tmp_path Pytest temporary directory fixture.
    @return ``None``.
    """
    compliant_src = (
        '"""Compliant module."""\n\n'
        "class Box:\n"
        '    """Container class."""\n\n'
        "    def __init__(self, x: int, /, y: str, *rest: int, z: bool = True, **kw: str) -> None:\n"
        '        """Initialize Box.\n\n'
        "        Args:\n"
        "            x (int): Positional only.\n"
        "            y: Standard arg.\n"
        "            *rest: Varargs.\n"
        "            z: Keyword only.\n"
        "            **kw: Keyword dict.\n"
        '        """\n'
        "        self.x = x\n\n"
        "    async def fetch(self, key: str) -> str:\n"
        '        """Fetch value.\n\n'
        "        @param key Lookup key.\n"
        "        @return Stored value.\n"
        '        """\n'
        "        def inner(v: str) -> str:\n"
        '            """Inner helper.\n'
        "            @param v Value.\n"
        "            @return Echoed value.\n"
        '            """\n'
        "            return v\n"
        "        return inner(key)\n"
    )
    ok_py = tmp_path / "ok.py"
    ok_py.write_text(compliant_src, encoding="utf-8")
    sub_dir = tmp_path / "pkg"
    sub_dir.mkdir()
    (sub_dir / "mod.py").write_text('"""Submodule."""\n', encoding="utf-8")
    (sub_dir / "note.txt").write_text("ignored", encoding="utf-8")
    hidden = tmp_path / ".hidden"
    hidden.mkdir()
    (hidden / "bad.py").write_text("x = 1\n", encoding="utf-8")

    files = check_python_docs.collect_python_files(
        [str(ok_py), str(tmp_path), str(tmp_path / "missing.txt")]
    )
    assert str(ok_py) in files
    assert check_python_docs.run([str(tmp_path)]) == 0
    assert check_python_docs.run([str(tmp_path / "does_not_exist")]) == 2

    # Violations: suppressions, missing module/class/fn docs, missing param/return tags, missing annotations
    p_nocov = "pragma: " + "no cover"
    p_ign = "type: " + "ignore"
    p_noqa = "no" + "qa"
    bad_src = (
        f"# {p_nocov}\n"
        f"x = 1  # {p_ign} {p_noqa}\n"
        "class Undoc:\n"
        "    def m(self, a):\n"
        "        return a\n"
        "def partial_doc(b: int) -> int:\n"
        '    """Doc without param or return tags.\n\n'
        "    ReturnsNothing:\n"
        "    Args:\n"
        '    """\n'
        "    return b\n"
    )
    bad_py = tmp_path / "bad.py"
    bad_py.write_text(bad_src, encoding="utf-8")
    assert check_python_docs.run([str(bad_py)]) == 1

    # Audit our own real repository Python files!
    repo_root = Path(__file__).resolve().parent.parent.parent
    assert (
        check_python_docs.run(
            [str(repo_root / "scripts"), str(repo_root / "tests" / "python")]
        )
        == 0
    )


def test_check_enum_returns_clang_all_branches(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise every helper, libclang AST branch, CompilationDatabase path, and CLI flag in ``check_enum_returns_clang``.

    @param tmp_path Pytest temporary directory fixture.
    @param monkeypatch Pytest monkeypatch fixture.
    @return ``None``.
    """
    assert not check_enum_returns_clang.is_test_function("")
    assert check_enum_returns_clang.is_test_function("main")
    assert check_enum_returns_clang.is_test_function("test_alpha")
    assert check_enum_returns_clang.is_test_function("TEST_CASE")
    assert not check_enum_returns_clang.is_test_function("connect_db")

    assert not check_enum_returns_clang.is_math_function("")
    assert check_enum_returns_clang.is_math_function("compare_keys")
    assert check_enum_returns_clang.is_math_function("dec_add_u32")
    assert not check_enum_returns_clang.is_math_function("open_handle")

    assert not check_enum_returns_clang.is_foreign_abi_callback("")
    assert check_enum_returns_clang.is_foreign_abi_callback("sqlite3_open")
    assert not check_enum_returns_clang.is_foreign_abi_callback("ocaml_orm_open")

    assert check_enum_returns_clang.should_exclude("build/foo.c", [], True)
    assert check_enum_returns_clang.should_exclude("src/gen.c", ["*gen.c"], False)
    assert check_enum_returns_clang.should_exclude("src/test_x.c", [], True)
    assert check_enum_returns_clang.should_exclude("tests/x.c", [], True)
    assert not check_enum_returns_clang.should_exclude("src/ok.c", [], True)

    inc_dir = tmp_path / "inc_dep"
    inc_dir.mkdir()
    enriched_linux = check_enum_returns_clang.enrich_compile_args(
        ["-x", "c"], platform_name="linux", dep_dirs=[str(inc_dir)]
    )
    assert f"-I{inc_dir}" in enriched_linux
    fake_sdk = tmp_path / "MacOSX.sdk"
    fake_sdk.mkdir()
    monkeypatch.setattr(subprocess, "check_output", lambda *_a, **_kw: f"{fake_sdk}\n")
    enriched_darwin = check_enum_returns_clang.enrich_compile_args(
        ["-x", "c"], platform_name="darwin", dep_dirs=[]
    )
    assert "-x" in enriched_darwin
    assert "-isysroot" in enriched_darwin
    assert str(fake_sdk) in enriched_darwin

    def fail_xcrun(*_a: Any, **_kw: Any) -> str:
        """Simulate missing ``xcrun`` binary on macOS.

        @param _a Ignored positional args.
        @param _kw Ignored keyword args.
        @return Never returns.
        """
        raise OSError("no xcrun")

    monkeypatch.setattr(subprocess, "check_output", fail_xcrun)
    assert "-x" in check_enum_returns_clang.enrich_compile_args(
        ["-x", "c"], platform_name="darwin", dep_dirs=[]
    )
    monkeypatch.setattr(subprocess, "check_output", lambda *_a, **_kw: "")
    assert "-isysroot" not in check_enum_returns_clang.enrich_compile_args(
        ["-x", "c"], platform_name="darwin", dep_dirs=[]
    )
    monkeypatch.undo()
    assert check_enum_returns_clang.gather_files([str(tmp_path / "missing_dir")]) == []

    # Fake CompilationDatabase testing both .c and .h (including fallback probe & empty cmds)
    probe_dir = tmp_path / "work"
    (probe_dir / "src" / "c").mkdir(parents=True)
    probe_c = probe_dir / "src" / "c" / "ocaml_orm_alloc.c"
    probe_c.write_text("typedef enum e { E_OK = 0 } e_t;\n", encoding="utf-8")
    sample_h = probe_dir / "sample.h"
    sample_h.write_text("typedef enum e { E_OK = 0 } e_t;\n", encoding="utf-8")

    class FakeCmd:
        """Minimal stand-in for a libclang ``CompileCommand`` entry."""

        def __init__(self, filename: str, arguments: list[str]) -> None:
            """Store fake command metadata.

            @param filename Source file path.
            @param arguments Full argv list.
            @return ``None``.
            """
            self.filename = filename
            self.arguments = arguments

    class FakeCompDb:
        """Minimal stand-in for ``clang.cindex.CompilationDatabase``."""

        def __init__(self, mapping: dict[str, list[FakeCmd]]) -> None:
            """Initialize command lookup table.

            @param mapping Dict keyed by absolute file path.
            @return ``None``.
            """
            self.mapping = mapping

        def getCompileCommands(self, path: str) -> list[FakeCmd]:
            """Look up compile commands for ``path``.

            @param path Absolute path queried.
            @return Matching ``FakeCmd`` list.
            """
            return self.mapping.get(path, [])

    monkeypatch.chdir(probe_dir)
    fake_db = FakeCompDb(
        {
            str(probe_c.resolve()): [
                FakeCmd(
                    str(probe_c),
                    [
                        "cc",
                        "-I",
                        "include",
                        "-DTEST=1",
                        "-std=c90",
                        "-Wall",
                        "-c",
                        str(probe_c),
                        "-o",
                        "alloc.o",
                    ],
                )
            ]
        }
    )
    c_args = check_enum_returns_clang.extract_compdb_args(str(probe_c), fake_db)
    assert c_args is not None
    assert "-Wall" in c_args
    assert "-o" not in c_args
    h_args = check_enum_returns_clang.extract_compdb_args(str(sample_h), fake_db)
    assert h_args is not None
    assert "-I" in h_args
    assert "-Wall" not in h_args
    empty_db = FakeCompDb({})
    assert check_enum_returns_clang.extract_compdb_args("other.c", empty_db) is None
    assert check_enum_returns_clang.extract_compdb_args(str(sample_h), empty_db) is None
    probe_c.unlink()
    assert check_enum_returns_clang.extract_compdb_args(str(sample_h), fake_db) is None
    probe_c.write_text("typedef enum e { E_OK = 0 } e_t;\n", encoding="utf-8")

    # Real libclang AST parsing covering compliant & non-compliant C constructs
    libclang_loader.configure_libclang()
    hdr = probe_dir / "shared.h"
    hdr.write_text("int header_ignored_in_c(void);\n", encoding="utf-8")
    good_c = probe_dir / "good.c"
    good_c.write_text(
        '#include "shared.h"\n'
        "typedef enum status { ST_OK = 0 } status_t;\n"
        "int sqlite3_external(void);\n"
        "typedef int (*sqlite3_cb_t)(void);\n"
        "typedef status_t (*ok_cb_t)(int);\n"
        "typedef int (*cmp_cb_t)(int, int);\n"
        "typedef int (*test_cb_t)(void);\n"
        "typedef int *int_ptr_t;\n"
        "typedef int plain_int_t;\n"
        "int em_fn(void) { /* EM_JS */ return 0; }\n"
        "int add_nums(int a, int b) { return a + b; }\n"
        "int test_helper(void) { return 0; }\n"
        "status_t do_work(void) { return ST_OK; }\n",
        encoding="utf-8",
    )
    bad_c = probe_dir / "bad.c"
    bad_c.write_text(
        "int bad_fn(void) { return 1; }\n"
        "typedef void (*bad_fp_t)(void);\n"
        "struct s { int (*bad_field_fp)(void); };\n",
        encoding="utf-8",
    )

    assert check_enum_returns_clang.run([str(good_c), "--", "-I."]) == 0
    assert (
        check_enum_returns_clang.run(
            [
                str(probe_dir),
                "--exclude-files",
                "bad.c",
                "--exclude-files",
                "shared.h",
                "--",
                "-I.",
            ]
        )
        == 0
    )
    assert check_enum_returns_clang.run([str(bad_c)]) == 1
    assert (
        check_enum_returns_clang.run(
            [
                str(bad_c),
                "--markdown-checklist",
                "--no-default-exceptions",
                "--no-default-symbol-exceptions",
            ]
        )
        == 1
    )
    assert (
        check_enum_returns_clang.run(
            [str(good_c), "-p", str(probe_dir / "no_compdb_dir")]
        )
        == 1
    )

    # TranslationUnitLoadError handling in check_file
    missing_c = str(probe_dir / "missing_tu.c")
    assert (
        check_enum_returns_clang.check_file(missing_c, ["-x", "c"], print_errors=True)
        == 1
    )
    assert (
        check_enum_returns_clang.check_file(missing_c, ["-x", "c"], print_errors=False)
        == 1
    )

    # Built-in cursor without location.file branch via minimal synthetic TU walk
    class DummyLoc:
        """Cursor location with ``file = None``."""

        file = None

    class DummyCursor:
        """Synthetic root cursor yielding one file-less child."""

        location = DummyLoc()

        def walk_preorder(self) -> list[Any]:
            """Yield ``self`` once.

            @return Single-element list.
            """
            return [self]

    class DummyTU:
        """Synthetic translation unit wrapper."""

        cursor = DummyCursor()

    class DummyIndex:
        """Synthetic libclang Index returning ``DummyTU``."""

        def parse(self, *_a: Any, **_kw: Any) -> DummyTU:
            """Return synthetic translation unit.

            @param _a Ignored positional args.
            @param _kw Ignored keyword args.
            @return ``DummyTU`` instance.
            """
            return DummyTU()

    monkeypatch.setattr(clang.cindex.Index, "create", staticmethod(DummyIndex))
    assert (
        check_enum_returns_clang.check_file(str(good_c), ["-x", "c"], comp_db=fake_db)
        == 0
    )


def test_generate_undercovered_all_branches(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise every doc-audit, gcovr-coverage, report-writer, and CLI branch in ``generate_undercovered``.

    @param tmp_path Pytest temporary directory fixture.
    @param monkeypatch Pytest monkeypatch fixture.
    @return ``None``.
    """
    c_dir = tmp_path / "csrc"
    c_dir.mkdir()
    extra_inc = tmp_path / "extra_inc"
    extra_inc.mkdir()
    (extra_inc / "ext.h").write_text(
        "/** @file ext.h\n * @module ext\n */\nint ext_ignore(void);\n",
        encoding="utf-8",
    )

    (c_dir / "readme.txt").write_text("ignore\n", encoding="utf-8")
    clean_h = c_dir / "clean.h"
    clean_h.write_text(
        "/**\n * @file clean.h\n * @module clean_mod\n * @brief Clean header.\n */\n"
        '#include "ext.h"\n'
        "/** @brief Item record. */\n"
        "struct item {\n"
        "  /** @brief Nested tag. */\n"
        "  struct nested_tag { /** @brief Inner. */ int k; } sub; /**< @brief Sub field. */\n"
        "  /** @brief Value field. */\n"
        "  int val;\n"
        "};\n"
        "/**\n * @brief Reset item.\n * @param[out] p Target pointer.\n */\n"
        "void item_reset(struct item *p);\n"
        "/**\n * @brief Read item.\n * @param[in] p Source pointer.\n * @return Stored value.\n */\n"
        "int item_get(const struct item *p);\n",
        encoding="utf-8",
    )
    clean_c = c_dir / "clean.c"
    clean_c.write_text(
        "/**\n * @file clean.c\n * @module clean_mod\n * @brief Clean impl.\n */\n"
        '#include "clean.h"\n'
        "int forward_decl_only(int x);\n"
        "/**\n * @brief Read item.\n * @param[in] p Source pointer.\n * @return Stored value.\n */\n"
        "int item_get(const struct item *p) { enum { _guard = 0 }; return p->val + _guard; }\n",
        encoding="utf-8",
    )

    files = generate_undercovered.collect_c_files(
        [str(clean_h), str(c_dir), str(tmp_path / "nope")]
    )
    assert len(files) >= 2

    args_linux = generate_undercovered.build_clang_doc_args(
        ocaml_inc="/tmp", extra_inc_dirs=[str(extra_inc)], platform_name="linux"
    )
    assert f"-I{extra_inc}" in args_linux

    fake_doc_sdk = tmp_path / "MacOSX_doc.sdk"
    fake_doc_sdk.mkdir()
    monkeypatch.setattr(
        subprocess, "check_output", lambda *_a, **_kw: f"{fake_doc_sdk}\n"
    )
    args_darwin_ok = generate_undercovered.build_clang_doc_args(
        ocaml_inc="/tmp", extra_inc_dirs=[], platform_name="darwin"
    )
    assert "-isysroot" in args_darwin_ok
    assert str(fake_doc_sdk) in args_darwin_ok
    assert generate_undercovered.detect_ocaml_inc("/fallback/ocaml") == str(
        fake_doc_sdk
    )

    monkeypatch.setattr(subprocess, "check_output", lambda *_a, **_kw: "")
    args_darwin_empty = generate_undercovered.build_clang_doc_args(
        ocaml_inc="/tmp", extra_inc_dirs=[], platform_name="darwin"
    )
    assert "-isysroot" not in args_darwin_empty
    assert (
        generate_undercovered.detect_ocaml_inc("/fallback/ocaml") == "/fallback/ocaml"
    )

    def fail_cmd(*_a: Any, **_kw: Any) -> str:
        """Simulate missing external tool (`xcrun` / `ocamlc`).

        @param _a Ignored positional args.
        @param _kw Ignored keyword args.
        @return Never returns.
        """
        raise OSError("missing tool")

    monkeypatch.setattr(subprocess, "check_output", fail_cmd)
    assert (
        generate_undercovered.detect_ocaml_inc("/fallback/ocaml") == "/fallback/ocaml"
    )
    assert "-x" in generate_undercovered.build_clang_doc_args(
        ocaml_inc="/tmp", extra_inc_dirs=[], platform_name="darwin"
    )
    monkeypatch.undo()
    assert len(generate_undercovered.detect_ocaml_inc()) > 0

    _, clean_missing = generate_undercovered.check_c_docs(
        [str(c_dir)], ocaml_inc="/tmp", extra_inc_dirs=[str(extra_inc)]
    )
    assert clean_missing == []

    # Dirty C file missing @file, @module, struct doc, field doc, fn doc, @return, and @param
    dirty_c = tmp_path / "dirty.c"
    dirty_c.write_text(
        "struct bad_s { int f; };\n"
        "int undoc_fn(int a) { return a; }\n"
        "/** @brief Missing param and return. */\n"
        "int half_doc_fn(int a, int) { return a; }\n",
        encoding="utf-8",
    )
    _, dirty_missing = generate_undercovered.check_c_docs(
        [str(dirty_c)], ocaml_inc="/tmp", extra_inc_dirs=[]
    )
    assert len(dirty_missing) >= 7

    # Coverage checks (missing dir, 100% pass with None branch, <100% gap)
    _, missing_dir_gaps = generate_undercovered.check_c_coverage(
        str(tmp_path / "no_cov_dir")
    )
    assert len(missing_dir_gaps) == 1

    cov_dir = tmp_path / "cov_build"
    cov_dir.mkdir()
    monkeypatch.setattr(
        subprocess,
        "check_output",
        lambda *_a, **_kw: json.dumps(
            {
                "line_total": 50,
                "line_percent": 100.0,
                "branch_percent": None,
                "function_percent": 100.0,
            }
        ),
    )
    total_ln, ok_gaps = generate_undercovered.check_c_coverage(str(cov_dir))
    assert total_ln == 50
    assert ok_gaps == []

    report_ok = tmp_path / "OK_REPORT.md"
    assert (
        generate_undercovered.run(
            [
                "--doc",
                "--coverage",
                "--build-dir",
                str(cov_dir),
                "--report",
                str(report_ok),
                "--roots",
                str(c_dir),
            ]
        )
        == 0
    )
    assert "100.0% C89 Documentation Coverage" in report_ok.read_text(encoding="utf-8")

    # Coverage only (not ns.doc and ns.coverage) with <100% percentage
    monkeypatch.setattr(
        subprocess,
        "check_output",
        lambda *_a, **_kw: json.dumps(
            {
                "line_total": 50,
                "line_percent": 90.0,
                "branch_percent": 80.0,
                "function_percent": 100.0,
            }
        ),
    )
    report_bad = tmp_path / "BAD_REPORT.md"
    assert (
        generate_undercovered.run(
            [
                "--coverage",
                "--build-dir",
                str(cov_dir),
                "--report",
                str(report_bad),
                "--roots",
                str(dirty_c),
            ]
        )
        == 1
    )
    generate_undercovered.write_report(str(report_bad), dirty_missing, ["gap"])
    assert "- [ ]" in report_bad.read_text(encoding="utf-8")


def test_package_release_all_branches(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise binary tar.gz/zip bundling, source tar.gz bundling, SHA-256 sidecars, and failure paths.

    @param tmp_path Pytest temporary directory fixture.
    @param monkeypatch Pytest monkeypatch fixture for cross-OS subprocess stubs.
    @return ``None``.
    """
    repo = tmp_path / "repo"
    (repo / "include").mkdir(parents=True)
    (repo / "include" / "ocaml_orm_ffi.h").write_text("/* hdr */\n", encoding="utf-8")
    (repo / "README.md").write_text("# ocaml-orm\n", encoding="utf-8")
    (repo / "LICENSE-MIT").write_text("MIT\n", encoding="utf-8")
    (repo / "coverage.xml").write_text("<skip/>", encoding="utf-8")
    (repo / "build_tmp").mkdir()
    (repo / "build_tmp" / "junk.o").write_bytes(b"0")

    def fake_smoke_check_output(cmd: list[str], **_kw: Any) -> str:
        """Cross-platform stand-in for executing staged CLI binaries during unit tests.

        @param cmd Command and argument vector passed to ``subprocess.check_output``.
        @param _kw Additional keyword options (such as ``text=True``).
        @return Simulated stdout payload for ``--version`` and ``--help``.
        """
        exe_name = Path(cmd[0]).name
        flag = cmd[1] if len(cmd) > 1 else ""
        if exe_name == "bad_ver":
            return "wrong\n"
        if exe_name == "bad_help":
            return "ocaml-orm 0.1.0\n" if flag == "--version" else "bad\n"
        if flag == "--version":
            return "ocaml-orm 0.1.0\n"
        return "Usage: ocaml-orm <cmd>\n"

    def fake_build_check_call(cmd: list[str], **_kw: Any) -> int:
        """Cross-platform stand-in for ``python -m build`` wheel/sdist invocation.

        @param cmd Command and argument vector passed to ``subprocess.check_call``.
        @param _kw Additional keyword options.
        @return Exit code ``0``.
        """
        if Path(cmd[0]).name.startswith("noop_py"):
            return 0
        out_idx = cmd.index("--outdir") + 1
        target_out = Path(cmd[out_idx])
        (target_out / "ocaml_orm_tools-0.1.0-py3-none-any.whl").write_text(
            "whl\n", encoding="utf-8"
        )
        (target_out / "ocaml_orm_tools-0.1.0.tar.gz").write_text(
            "tgz\n", encoding="utf-8"
        )
        (target_out / "notes.txt").write_text("skip\n", encoding="utf-8")
        return 0

    monkeypatch.setattr(subprocess, "check_output", fake_smoke_check_output)
    monkeypatch.setattr(subprocess, "check_call", fake_build_check_call)

    # Missing CLI binary raises FileNotFoundError -> run returns 1
    out_dir = tmp_path / "dist"
    assert (
        package_release.run(
            [
                "--mode",
                "binary",
                "--version",
                "v0.1.0",
                "--repo-root",
                str(repo),
                "--out-dir",
                str(out_dir),
            ]
        )
        == 1
    )

    # Create fake CLI binary + CMake libs + installed OCaml SDK
    bin_install = repo / "_build" / "install" / "default" / "bin"
    sdk_install = repo / "_build" / "install" / "default" / "lib" / "ocaml-orm"
    bin_install.mkdir(parents=True)
    sdk_install.mkdir(parents=True)
    (sdk_install / "META").write_text('version = "0.1.0"\n', encoding="utf-8")

    cli_bin = bin_install / "ocaml-orm"
    cli_bin.write_bytes(b"ELF_STUB")
    cli_bin.chmod(cli_bin.stat().st_mode | stat.S_IXUSR)

    build_dir = repo / "build"
    (build_dir / "lib").mkdir(parents=True)
    (build_dir / "bin").mkdir(parents=True)
    (build_dir / "lib" / "libocaml_orm_c.a").write_bytes(b"arch")
    (build_dir / "lib" / "notes.txt").write_text("skip", encoding="utf-8")
    (build_dir / "bin" / "ocaml_orm_c.dll").write_bytes(b"dll")

    assert (
        package_release.run(
            [
                "--mode",
                "binary",
                "--version",
                "v0.1.0",
                "--os",
                "linux",
                "--arch",
                "x86_64",
                "--repo-root",
                str(repo),
                "--build-dir",
                str(build_dir),
                "--out-dir",
                str(out_dir),
            ]
        )
        == 0
    )
    tar_path = out_dir / "ocaml-orm-v0.1.0-linux-x86_64.tar.gz"
    assert tar_path.is_file()
    assert Path(f"{tar_path}.sha256").is_file()
    with tarfile.open(tar_path, "r:gz") as tf:
        names = tf.getnames()
        assert any(n.endswith("bin/ocaml-orm") for n in names)
        assert any(n.endswith("lib/ocaml/ocaml-orm/META") for n in names)

    # Windows zip bundle (--skip-smoke + --runtime-dll-dir)
    win_exe = bin_install / "ocaml-orm.exe"
    win_exe.write_bytes(b"MZ")
    dll_src_dir = tmp_path / "mingw_bin"
    dll_src_dir.mkdir()
    (dll_src_dir / "subdir").mkdir()
    (dll_src_dir / "libsqlite3-0.dll").write_bytes(b"sqlite_dll")
    (dll_src_dir / "unrelated.dll").write_bytes(b"ignore_dll")
    assert (
        package_release.run(
            [
                "--mode",
                "binary",
                "--version",
                "v0.1.0",
                "--os",
                "windows",
                "--arch",
                "x86_64",
                "--repo-root",
                str(repo),
                "--build-dir",
                str(build_dir),
                "--out-dir",
                str(out_dir),
                "--runtime-dll-dir",
                str(dll_src_dir),
                "--runtime-dll-dir",
                str(tmp_path / "missing_dll_dir"),
                "--skip-smoke",
            ]
        )
        == 0
    )
    zip_path = out_dir / "ocaml-orm-v0.1.0-windows-x86_64.zip"
    assert zip_path.is_file()
    with zipfile.ZipFile(zip_path, "r") as zf:
        zip_names = zf.namelist()
        assert any(n.endswith("bin/ocaml_orm_c.dll") for n in zip_names)
        assert any(n.endswith("bin/libsqlite3-0.dll") for n in zip_names)
        assert not any(n.endswith("unrelated.dll") for n in zip_names)

    # Python wheel+sdist packaging branches (missing pyproject, empty output failure, and success)
    assert (
        package_release.run(
            [
                "--mode",
                "python",
                "--version",
                "v0.1.0",
                "--repo-root",
                str(repo),
                "--out-dir",
                str(out_dir),
            ]
        )
        == 1
    )
    (repo / "pyproject.toml").write_text(
        '[project]\nname = "demo"\nversion = "0.1.0"\n', encoding="utf-8"
    )
    noop_py = tmp_path / "noop_py"
    with pytest.raises(RuntimeError):
        package_release.package_python_distributions(
            repo, out_dir, python_exe=str(noop_py)
        )

    (repo / "scripts").mkdir()
    (repo / "scripts" / "__init__.py").write_text('"""Pkg."""\n', encoding="utf-8")
    fake_build_py = tmp_path / "fake_build_py"
    monkeypatch.setattr(sys, "executable", str(fake_build_py))
    assert (
        package_release.run(
            [
                "--mode",
                "python",
                "--version",
                "v0.1.0",
                "--repo-root",
                str(repo),
                "--out-dir",
                str(out_dir),
            ]
        )
        == 0
    )
    monkeypatch.setattr(
        sys, "executable", sys.__dict__.get("_base_executable", sys.executable)
    )
    assert (out_dir / "ocaml_orm_tools-0.1.0-py3-none-any.whl").is_file()
    assert (out_dir / "ocaml_orm_tools-0.1.0-py3-none-any.whl.sha256").is_file()

    # Source bundle mode (also test missing optional include/ocaml-orm SDK dirs)
    bare_repo = tmp_path / "bare_repo"
    bare_repo.mkdir()
    (bare_repo / "README.md").write_text("# bare\n", encoding="utf-8")
    (bare_repo / "_build" / "default" / "bin").mkdir(parents=True)
    bare_bin = bare_repo / "_build" / "default" / "bin" / "main.exe"
    bare_bin.write_bytes(b"bin")
    assert (
        package_release.run(
            [
                "--mode",
                "binary",
                "--version",
                "v0.1.0",
                "--os",
                "macos",
                "--arch",
                "aarch64",
                "--repo-root",
                str(bare_repo),
                "--build-dir",
                str(bare_repo / "no_build"),
                "--out-dir",
                str(out_dir),
                "--skip-smoke",
            ]
        )
        == 0
    )
    assert (
        package_release.run(
            [
                "--mode",
                "source",
                "--version",
                "v0.1.0",
                "--repo-root",
                str(repo),
                "--out-dir",
                str(out_dir),
            ]
        )
        == 0
    )
    assert (out_dir / "ocaml-orm-v0.1.0-src.tar.gz").is_file()

    # Smoke test error branches (--version bad prefix and --help bad banner)
    bad_ver_bin = tmp_path / "bad_ver"
    with pytest.raises(RuntimeError):
        package_release.smoke_test_binary(bad_ver_bin)

    bad_help_bin = tmp_path / "bad_help"
    with pytest.raises(RuntimeError):
        package_release.smoke_test_binary(bad_help_bin)


def test_ci_macos_setup_all_branches(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise every function, error kind, and branch in ``ci_macos_setup``.

    @param tmp_path Pytest temporary directory fixture.
    @param monkeypatch Pytest monkeypatch fixture.
    @return ``None``.
    """
    assert ci_macos_setup.normalize_macos_arch("arm64") == "arm64-macos"
    assert ci_macos_setup.normalize_macos_arch("AARCH64") == "arm64-macos"
    assert ci_macos_setup.normalize_macos_arch("x86_64") == "x86_64-macos"
    assert ci_macos_setup.normalize_macos_arch("amd64") == "x86_64-macos"
    with pytest.raises(ci_macos_setup.CiSetupError) as arch_err:
        ci_macos_setup.normalize_macos_arch("riscv64")
    assert arch_err.value.kind == ci_macos_setup.CiSetupErrorKind.UNSUPPORTED_ARCH

    # run_checked: success (capture True/False), OSError, non-zero (capture True/False & empty output)
    out = ci_macos_setup.run_checked([sys.executable, "-c", "print('ok')"])
    assert out == "ok"
    out_nc = ci_macos_setup.run_checked(
        [sys.executable, "-c", "pass"], env=dict(os.environ), capture=False
    )
    assert out_nc == ""
    with pytest.raises(ci_macos_setup.CiSetupError) as os_err:
        ci_macos_setup.run_checked(["/__nonexistent_ocaml_orm_exec__"])
    assert os_err.value.kind == ci_macos_setup.CiSetupErrorKind.COMMAND_FAILED
    with pytest.raises(ci_macos_setup.CiSetupError) as fail_cap:
        ci_macos_setup.run_checked(
            [sys.executable, "-c", "import sys; sys.stderr.write('boom'); sys.exit(2)"]
        )
    assert "boom" in fail_cap.value.message
    with pytest.raises(ci_macos_setup.CiSetupError) as fail_nocap:
        ci_macos_setup.run_checked(
            [sys.executable, "-c", "import sys; sys.exit(3)"], capture=False
        )
    assert "status 3" in fail_nocap.value.message

    # append_github_env & append_github_path (None and file paths)
    ci_macos_setup.append_github_env(None, {"A": "1"})
    ci_macos_setup.append_github_path(None, [tmp_path])
    gh_env_file = tmp_path / "gh" / "env"
    gh_path_file = tmp_path / "gh" / "path"
    ci_macos_setup.append_github_env(gh_env_file, {"K1": "V1"})
    ci_macos_setup.append_github_path(gh_path_file, [tmp_path / "b1"])
    assert "K1=V1\n" in gh_env_file.read_text(encoding="utf-8")
    assert str(tmp_path / "b1") in gh_path_file.read_text(encoding="utf-8")

    # download_bytes: non-https rejection, success, and URLError failure
    with pytest.raises(ci_macos_setup.CiSetupError) as scheme_err:
        ci_macos_setup.download_bytes("http://example.com/opam")
    assert scheme_err.value.kind == ci_macos_setup.CiSetupErrorKind.INVALID_ARGUMENT

    class _FakeHttpResp:
        """Minimal context-manager HTTP response double."""

        def __init__(self, payload: bytes) -> None:
            """Store static response bytes.

            @param payload Response body bytes.
            """
            self._payload = payload

        def __enter__(self) -> _FakeHttpResp:
            """Enter response context.

            @return Self instance.
            """
            return self

        def __exit__(self, exc_type: object, exc: object, tb: object) -> None:
            """Exit response context.

            @param exc_type Exception class if raised.
            @param exc Exception instance if raised.
            @param tb Traceback if raised.
            @return ``None``.
            """
            del exc_type, exc, tb

        def read(self) -> bytes:
            """Return response payload bytes.

            @return Stored bytes.
            """
            return self._payload

    monkeypatch.setattr(
        urllib.request,
        "urlopen",
        lambda req, timeout=60.0: _FakeHttpResp(b"BINARY_DATA"),
    )
    assert ci_macos_setup.download_bytes("https://example.com/file") == b"BINARY_DATA"

    def _fail_urlopen(req: object, timeout: float = 60.0) -> _FakeHttpResp:
        """Raise ``URLError`` unconditionally.

        @param req Request object.
        @param timeout Socket timeout.
        @return Never returns.
        """
        raise urllib.error.URLError("network down")

    monkeypatch.setattr(urllib.request, "urlopen", _fail_urlopen)
    with pytest.raises(ci_macos_setup.CiSetupError) as dl_err:
        ci_macos_setup.download_bytes("https://example.com/file")
    assert dl_err.value.kind == ci_macos_setup.CiSetupErrorKind.DOWNLOAD_FAILED

    # verify_gpg_signature: valid fingerprint, wrong fingerprint, missing VALIDSIG, and missing gpgconf
    fake_state: dict[str, Any] = {
        "gpg_mode": "no_validsig",
        "brew_installed": ["cmake", "ninja", "pkgconf"],
        "opam_calls": [],
    }

    def fake_ci_subprocess_run(
        cmd: list[str],
        env: dict[str, str] | None = None,
        check: bool = False,
        text: bool = True,
        capture_output: bool = True,
    ) -> subprocess.CompletedProcess[str]:
        """Cross-platform stand-in for ``gpg``, ``gpgconf``, ``brew``, and ``opam`` subprocesses.

        @param cmd Command and argument vector passed to ``subprocess.run``.
        @param env Optional environment dictionary passed to the child process.
        @param check Ignored check flag (always ``False`` in ``ci_macos_setup``).
        @param text Ignored text-mode flag.
        @param capture_output Whether ``stdout``/``stderr`` are captured.
        @return Simulated ``subprocess.CompletedProcess[str]`` result.
        """
        del check, text, capture_output
        exe = Path(cmd[0]).stem.lower()
        if exe == "gpg":
            if "--verify" in cmd:
                mode = str(fake_state["gpg_mode"])
                if mode == "ok":
                    out_txt = (
                        "[GNUPG:] NEWSIG\n"
                        f"[GNUPG:] VALIDSIG DEADBEEF 2026-01-01 0 0 0 0 0 0 "
                        f"{ci_macos_setup.OPAM_DEV_PUBKEY_FINGERPRINT}\n"
                    )
                elif mode == "bad_fp":
                    out_txt = (
                        "[GNUPG:] VALIDSIG DEADBEEF 2026-01-01 "
                        "0000000000000000000000000000000000000000\n"
                    )
                else:
                    out_txt = "[GNUPG:] NEWSIG\n"
                return subprocess.CompletedProcess(list(cmd), 0, out_txt, "")
            return subprocess.CompletedProcess(list(cmd), 0, "", "")

        if exe == "gpgconf":
            if fake_state["gpg_mode"] == "no_validsig":
                raise FileNotFoundError("gpgconf absent on host")
            return subprocess.CompletedProcess(list(cmd), 0, "", "")

        if exe == "brew":
            sub = cmd[1] if len(cmd) > 1 else ""
            if sub == "list":
                joined = "\n".join(fake_state["brew_installed"]) + "\n"
                return subprocess.CompletedProcess(list(cmd), 0, joined, "")
            if sub == "--prefix":
                return subprocess.CompletedProcess(
                    list(cmd), 0, f"{tmp_path / 'opt_libffi'}\n", ""
                )
            return subprocess.CompletedProcess(list(cmd), 0, "", "")

        # Simulated opam 2.6.1 enforcing strict OPAMSWITCH bare-root validation
        sub = cmd[1] if len(cmd) > 1 else ""
        fake_state["opam_calls"].append((sub, list(cmd), dict(env or {})))
        if sub in {"init", "update", "show"} or (sub == "switch" and "create" in cmd):
            assert env is not None
            assert "OPAMSWITCH" not in env
            assert env.get("OPAMNODEPEXTS") == "1"
        if sub == "pin":
            assert env is not None
            assert env.get("OPAMSWITCH") == "default"
        if sub == "show":
            assert "--color=never" in cmd
            colored = (
                "\x1b[90m5.4.1\x1b[0m  \x1b[90m5.5.0~rc1\x1b[0m  "
                "\x1b[m5.5.0\x1b[0m  \x1b[01;35m5.5.2\x1b[0m\n"
            )
            return subprocess.CompletedProcess(list(cmd), 0, colored, "")
        return subprocess.CompletedProcess(list(cmd), 0, "", "")

    monkeypatch.setattr(subprocess, "run", fake_ci_subprocess_run)
    dummy_file = tmp_path / "dummy"
    dummy_file.write_bytes(b"x")

    fake_state["gpg_mode"] = "no_validsig"
    with pytest.raises(ci_macos_setup.CiSetupError) as gpg_err1:
        ci_macos_setup.verify_gpg_signature(dummy_file, dummy_file, dummy_file)
    assert gpg_err1.value.kind == ci_macos_setup.CiSetupErrorKind.GPG_VERIFICATION

    fake_state["gpg_mode"] = "bad_fp"
    with pytest.raises(ci_macos_setup.CiSetupError) as gpg_err2:
        ci_macos_setup.verify_gpg_signature(dummy_file, dummy_file, dummy_file)
    assert gpg_err2.value.kind == ci_macos_setup.CiSetupErrorKind.GPG_VERIFICATION

    fake_state["gpg_mode"] = "ok"
    ci_macos_setup.verify_gpg_signature(dummy_file, dummy_file, dummy_file)

    # ensure_opam_binary: cold download + warm executable fast-path
    opam_stub_bytes = b"OPAM_BINARY_STUB"
    monkeypatch.setattr(
        urllib.request,
        "urlopen",
        lambda req, timeout=60.0: _FakeHttpResp(opam_stub_bytes),
    )
    local_bin = tmp_path / "local_bin"
    opam_exe = ci_macos_setup.ensure_opam_binary(local_bin, "2.6.1", "x86_64")
    assert opam_exe.is_file()
    assert os.access(opam_exe, os.X_OK)
    # Second call hits already-installed fast path
    assert ci_macos_setup.ensure_opam_binary(local_bin, "2.6.1", "x86_64") == opam_exe

    # resolve_ocaml_compiler_version: exact, ANSI-colored tokens, missing exact, bad selector, range, missing range
    avail = "5.4.1  5.5.0~alpha1  5.5.0  5.5.2  5.6.0~alpha1"
    avail_ansi = "\x1b[90m5.5.0~rc1\x1b[0m  \x1b[m5.5.0\x1b[0m  \x1b[01;35m5.5.2\x1b[0m"
    assert ci_macos_setup.resolve_ocaml_compiler_version("5.5.0", avail) == "5.5.0"
    assert ci_macos_setup.resolve_ocaml_compiler_version("5.5.x", avail) == "5.5.2"
    assert ci_macos_setup.resolve_ocaml_compiler_version("5.5.x", avail_ansi) == "5.5.2"
    assert ci_macos_setup.resolve_ocaml_compiler_version("5.5", avail) == "5.5.2"
    with pytest.raises(ci_macos_setup.CiSetupError):
        ci_macos_setup.resolve_ocaml_compiler_version("5.5.9", avail)
    with pytest.raises(ci_macos_setup.CiSetupError):
        ci_macos_setup.resolve_ocaml_compiler_version("bad-selector", avail)
    with pytest.raises(ci_macos_setup.CiSetupError):
        ci_macos_setup.resolve_ocaml_compiler_version("9.9.x", avail)

    # install_brew_dependencies: empty packages error, missing + pre-installed, libffi PKG_CONFIG_PATH, pkgconf shim
    with pytest.raises(ci_macos_setup.CiSetupError):
        ci_macos_setup.install_brew_dependencies([], local_bin, None, None)

    # Case A: PKG_CONFIG_PATH empty, pkg-config absent while pkgconf present -> creates shim
    fake_bin_dir = tmp_path / "fake_tools"
    fake_bin_dir.mkdir()
    fake_pkgconf = fake_bin_dir / "pkgconf"
    fake_pkgconf.write_text("stub\n", encoding="utf-8")
    monkeypatch.delenv("PKG_CONFIG_PATH", raising=False)
    monkeypatch.setattr(
        shutil,
        "which",
        lambda name: str(fake_pkgconf) if name == "pkgconf" else None,
    )
    shim_bin = tmp_path / "shim_bin"
    assert (
        ci_macos_setup.run(
            [
                "brew-deps",
                "--packages",
                "cmake",
                "libffi",
                "pkgconf",
                "--bin-dir",
                str(shim_bin),
                "--github-env",
                str(gh_env_file),
                "--github-path",
                str(gh_path_file),
            ]
        )
        == 0
    )
    assert (shim_bin / "pkg-config").is_symlink()

    # Case B: PKG_CONFIG_PATH already set, shim already exists, all packages already installed
    fake_state["brew_installed"] = ["cmake", "libffi", "ninja", "pkgconf"]
    monkeypatch.setenv("PKG_CONFIG_PATH", "/existing/pc")
    assert (
        ci_macos_setup.run(
            [
                "brew-deps",
                "--packages",
                "cmake",
                "libffi",
                "pkgconf",
                "--bin-dir",
                str(shim_bin),
                "--github-env",
                str(gh_env_file),
                "--github-path",
                str(gh_path_file),
            ]
        )
        == 0
    )
    assert "/existing/pc" in gh_env_file.read_text(encoding="utf-8")

    # Case C: no libffi in packages, pkg-config missing AND pkgconf missing
    monkeypatch.setattr(shutil, "which", lambda name: None)
    assert (
        ci_macos_setup.install_brew_dependencies(
            ["cmake", "pkgconf"], shim_bin, None, None
        )
        == []
    )

    # setup_macos_ocaml: cold init + cold switch (even when stale OPAMSWITCH exists in parent env!) + empty pin-repo error
    monkeypatch.setenv("OPAMSWITCH", "stale_parent_switch")
    opam_root = tmp_path / "opam_root"
    empty_repo = tmp_path / "empty_repo"
    empty_repo.mkdir()
    assert (
        ci_macos_setup.run(
            [
                "setup-ocaml",
                "--ocaml-version",
                "5.5.x",
                "--opam-root",
                str(opam_root),
                "--bin-dir",
                str(local_bin),
                "--arch",
                "x86_64",
                "--pin-repo",
                str(empty_repo),
            ]
        )
        == 1
    )
    recorded_subs = [entry[0] for entry in fake_state["opam_calls"]]
    assert recorded_subs == ["init", "show", "switch"]

    # Warm opam_root/config + warm switch-config + empty PATH branch + valid pin-repo + no pin-repo
    (opam_root / "default" / ".opam-switch").mkdir(parents=True)
    (opam_root / "config").write_text('opam-version: "2.0"\n', encoding="utf-8")
    (opam_root / "default" / ".opam-switch" / "switch-config").write_text(
        'opam-version: "2.0"\n', encoding="utf-8"
    )
    valid_repo = tmp_path / "valid_repo"
    valid_repo.mkdir()
    (valid_repo / "ocaml-orm.opam").write_text(
        'opam-version: "2.0"\n', encoding="utf-8"
    )
    monkeypatch.setenv("PATH", "")
    assert (
        ci_macos_setup.run(
            [
                "setup-ocaml",
                "--ocaml-version",
                "5.5.x",
                "--opam-root",
                str(opam_root),
                "--bin-dir",
                str(local_bin),
                "--arch",
                "arm64",
                "--pin-repo",
                str(valid_repo),
                "--github-env",
                str(gh_env_file),
                "--github-path",
                str(gh_path_file),
            ]
        )
        == 0
    )
    assert "OPAMSWITCH=default\n" in gh_env_file.read_text(encoding="utf-8")
    assert "OPAMNODEPEXTS=1\n" in gh_env_file.read_text(encoding="utf-8")
    assert (
        ci_macos_setup.run(
            [
                "setup-ocaml",
                "--ocaml-version",
                "5.5.x",
                "--opam-root",
                str(opam_root),
                "--bin-dir",
                str(local_bin),
                "--arch",
                "arm64",
            ]
        )
        == 0
    )


def test_cli_entrypoints_dunder_main(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Execute ``main()`` and ``__name__ == '__main__'`` across all five CLI scripts.

    @param tmp_path Pytest temporary directory fixture.
    @param monkeypatch Pytest monkeypatch fixture.
    @return ``None``.
    """
    ok_py = tmp_path / "mini.py"
    ok_py.write_text('"""Module doc."""\n', encoding="utf-8")
    ok_c = tmp_path / "mini.h"
    ok_c.write_text(
        "/**\n * @file mini.h\n * @module mini\n */\n"
        "/** @brief Enum. */\n"
        "typedef enum e { /** @brief Zero. */ E0 = 0 } e_t;\n",
        encoding="utf-8",
    )
    rep_md = tmp_path / "REP.md"
    dist_dir = tmp_path / "dist_main"
    src_repo = tmp_path / "src_repo"
    src_repo.mkdir()
    (src_repo / "README.md").write_text("# hi\n", encoding="utf-8")

    real_subprocess_run = subprocess.run

    def run_with_fake_brew(
        cmd: list[str], **kw: Any
    ) -> subprocess.CompletedProcess[Any]:
        """Intercept ``brew`` invocations across POSIX and Windows while forwarding other tools.

        @param cmd Command vector passed to ``subprocess.run``.
        @param kw Forwarded ``subprocess.run`` keyword arguments.
        @return Simulated ``brew`` result or real ``subprocess.run`` result.
        """
        if cmd and Path(cmd[0]).stem.lower() == "brew":
            return subprocess.CompletedProcess(list(cmd), 0, "cmake\n", "")
        return real_subprocess_run(cmd, **kw)

    monkeypatch.setattr(subprocess, "run", run_with_fake_brew)

    # Pre-populate sys.path and verify branch when _REPO_ROOT is absent from sys.path
    repo_root = Path(__file__).resolve().parent.parent.parent
    script_targets: list[tuple[Path, list[str]]] = [
        (repo_root / "scripts" / "check_python_docs.py", [str(ok_py)]),
        (repo_root / "scripts" / "check_enum_returns_clang.py", [str(ok_c)]),
        (
            repo_root / "scripts" / "ci_macos_setup.py",
            ["brew-deps", "--packages", "cmake"],
        ),
        (
            repo_root / "scripts" / "generate_undercovered.py",
            ["--doc", "--roots", str(ok_c), "--report", str(rep_md)],
        ),
        (
            repo_root / "scripts" / "package_release.py",
            [
                "--mode",
                "source",
                "--version",
                "v0.1.0",
                "--repo-root",
                str(src_repo),
                "--out-dir",
                str(dist_dir),
            ],
        ),
    ]

    for script_path, cli_args in script_targets:
        cleaned_path = [p for p in sys.path if p != str(repo_root)]
        monkeypatch.setattr(sys, "path", cleaned_path)
        monkeypatch.setattr(sys, "argv", [str(script_path), *cli_args])
        with pytest.raises(SystemExit) as exc_info:
            runpy.run_path(str(script_path), run_name="__main__")
        assert exc_info.value.code == 0

        # Also exercise when str(repo_root) IS already in sys.path
        monkeypatch.setattr(sys, "path", [str(repo_root), *cleaned_path])
        monkeypatch.setattr(sys, "argv", [str(script_path), *cli_args])
        with pytest.raises(SystemExit) as exc_info2:
            runpy.run_path(str(script_path), run_name="__main__")
        assert exc_info2.value.code == 0

    # Also exercise imported module without __main__ so the False branch of if __name__ == "__main__" is covered
    for script_path, _ in script_targets:
        mod_dict = runpy.run_path(str(script_path), run_name="not_main")
        assert isinstance(mod_dict, dict)
