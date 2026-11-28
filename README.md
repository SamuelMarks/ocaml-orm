# `ocaml-orm`

> Strongly-typed OCaml 5.5+ multi-backend ORM, phantom-dialect SQL AST builder, Algebraic Effects handlers, and mainframe COBOL Copybook SDK & CLI powered by `c-orm` and `cdd-c`.

[![CI & Release](https://github.com/SamuelMarks/ocaml-orm/actions/workflows/ci.yml/badge.svg)](https://github.com/SamuelMarks/ocaml-orm/actions/workflows/ci.yml)
[![Doc Coverage: 100%](https://img.shields.io/badge/doc%20coverage-100%25-brightgreen.svg)](#quality-gates--verification)
[![Test Coverage: 100%](https://img.shields.io/badge/test%20coverage-100%25-brightgreen.svg)](#quality-gates--verification)
[![License: Apache-2.0 OR MIT](https://img.shields.io/badge/license-Apache--2.0%20OR%20MIT-blue.svg)](LICENSE-APACHE)

---

## Highlights

- **Multi-Backend Relational Engine (`c-orm`)**: Unified URL connections (`sqlite://`, `memory://`, `postgres://`, `mysql://`, `odbc://`, `db2://`) with session LRU prepared-statement caching, identity maps, timezones, and slow-query telemetry.
- **OCaml 5.5+ Multicore & Algebraic Effects**:
  - `type t = external "..."` boxed custom blocks (`naked_pointers: false` compliant) with deterministic `protect` / `with_*` resource brackets and idempotent GC finalizers.
  - Blocking C I/O releases `caml_release_runtime_system ()` so concurrent `Domain`s scale across `Pool.t` without contending on the OCaml domain lock.
  - Built-in `Effect.Deep` handlers (`Effects.with_ambient_db`, `with_pool_provider`, `with_query_tracer`, `with_busy_retry`).
- **Compile-Time Strong Typing (Zero PPX Required)**:
  - Phantom connection transaction states (`Db.outside_tx Db.t` vs `Db.in_tx Db.t`) prevent invalid `BEGIN` nesting or `SAVEPOINT` calls outside an active transaction.
  - GADT prepared statements (`Stmt.Param_spec`) and applicative row decoders (`Stmt.Decoder`) with out-of-heap `Bigarray` BLOB zero-copy reads.
  - Declarative `Schema` descriptors supporting both functorial repositories (`Repo.Make`) and object-oriented classes (`Orm_class.session`, `Orm_class.repository`, `Orm_class.batch_cursor`).
  - Phantom-dialect fluent `Ast` query builder (`Sqlite`, `Postgres`, `Mysql`, `Db2`, `Odbc`), statically restricting IBM Db2 `WITH UR/CS/RS/RR` isolation clauses to `Dialect.db2 Ast.t`.
- **Mainframe & Enterprise Interoperability**:
  - Lossless 38-digit fixed-point `Decimal.t` arithmetic (`Half_even`, `Half_up`, `Truncate`, `Error_if_inexact`), COBOL `COMP-3` (`PACKED-DECIMAL`), Zoned Decimal, and `COMP` / `COMP-5` binary integers.
  - Pure lookup-table `Ebcdic` transcoding (`IBM037`, `IBM1047`, `IBM500`, `IBM1140`), `PIC X(n)` justification/padding, and UTF-16BE/LE `GRAPHIC` codecs.
  - `.cpy` & Db2 `DCLGEN` Copybook parser, level-`88` condition validator, binary wire pack/unpack, and direct wire-to-SQL CRUD.
- **Total Error Handling**: Zero `Obj.magic`, zero `Option.get` / `Result.get_ok`, and zero unchecked runtime exceptions — every fallible operation returns `('a, Ocaml_orm.Error.t) result` over a 40-variant algebraic error sum type.

---

## Quickstart

### Build & Test

```sh
make deps   # Bootstraps local _opam/opam-root for OCaml 5.5+
make all    # Builds C89 facade + OCaml SDK/CLI, runs all tests, doc checks, and lints
```

### Minimal Example (`Schema` + `Repo.Make` + `Tx`)

```ocaml
open Ocaml_orm
open Ocaml_orm.Result_syntax

type account = {
  id : int32;
  owner : string;
  balance : Decimal.t;
  ver : int32;
}

let empty_account =
  { id = 0l; owner = ""; balance = Decimal.zero; ver = 1l }

let run () : (Decimal.t, Error.t) result =
  let* schema =
    Schema.table ~empty:empty_account "accounts"
    |> Schema.primary_key_i32 "id"
         ~get:(fun r -> r.id)
         ~set:(fun r v -> { r with id = v })
    |> Schema.column
         (Schema.col "owner" Schema.Text
            ~get:(fun r -> r.owner)
            ~set:(fun r v -> { r with owner = v }))
    |> Schema.column
         (Schema.col "balance"
            (Schema.Decimal { precision = 18; scale = 2 })
            ~get:(fun r -> r.balance)
            ~set:(fun r v -> { r with balance = v }))
    |> Schema.column
         (Schema.version_col "ver"
            ~get:(fun r -> r.ver)
            ~set:(fun r v -> { r with ver = v }))
    |> Schema.seal
  in
  let module Accounts = Repo.Make (struct
    type t = account
    type pk = int32
    let schema = schema
  end) in
  Db.with_connection "sqlite://:memory:" (fun db ->
      let* () = Accounts.create_table db in
      let* opening = Decimal.of_string "12500.75" in
      let* () =
        Tx.with_transaction db (fun tx ->
            Accounts.insert tx
              { id = 1l; owner = "Ada Lovelace"; balance = opening; ver = 1l })
      in
      let+ fetched = Accounts.find db 1l in
      fetched.balance)
```

---

## Command-Line Interface (`ocaml-orm`)

```text
Usage: ocaml-orm <command> [options]

Commands:
  migrate up      --url <url> --dir <dir> [--dry-run]
  migrate down    --url <url> --dir <dir> [--steps <n>] [--dry-run]
  migrate status  --url <url> --dir <dir>
  migrate verify  --url <url> --dir <dir>
  inspect         --url <url> --table <name>
  sql-to-ocaml    -i <in.sql|-> -o <out.ml|-> [--mli <out.mli>] [--kind record|class]
  cpy-to-ocaml    -i <in.cpy|-> -o <out.ml|-> [--mli <out.mli>] [--kind record|class]
  cpy-to-sql      -i <in.cpy|-> -o <out.sql|-> [--dialect sqlite|postgres|mysql|db2|odbc]
  --help, -h      Display this help message
  --version, -V   Display semantic version
```

---

## Documentation

- [ARCHITECTURE.md](ARCHITECTURE.md) — 4-layer architecture, custom blocks, GC/arena lifetimes, and FFI pipeline.
- [USAGE.md](USAGE.md) — Comprehensive cookbook covering `Db`, `Pool`, `Tx`, `Stmt`, `Repo`, `Orm_class`, `Ast`, `Copybook`, `Migrations`, `Sharding`, `Effects`, and `Codegen`.
- [UNDERCOVERED.md](UNDERCOVERED.md) — Deterministic C89 documentation & `gcovr` coverage audit report.
- [docs/API_REFERENCE.md](docs/API_REFERENCE.md) — Module-by-module reference for `ocaml-orm`, `ocaml-orm.ctypes`, and `ocaml-orm` CLI.
- [docs/ERRORS.md](docs/ERRORS.md) — Unified 40-variant `Error.t` algebra, SQLSTATE diagnostics, and `Result_syntax`.
- [docs/MULTICORE_AND_EFFECTS.md](docs/MULTICORE_AND_EFFECTS.md) — OCaml 5.5 `Domain` pooling, runtime lock release, `Bigarray`, and `Effect.Deep` handlers.
- [docs/MAINFRAME_COPYBOOKS.md](docs/MAINFRAME_COPYBOOKS.md) — 38-digit `Decimal`, `COMP-3`, Zoned Decimal, `Ebcdic`, `.cpy`/`DCLGEN`, level-`88`, and wire CRUD.
- [docs/STRONG_TYPING_AND_SAFETY.md](docs/STRONG_TYPING_AND_SAFETY.md) — Phantom types, GADTs, static safety linters, deterministic OOM testing, and ASan+UBSan.

---

## Quality Gates & Verification

Every build and pre-commit check enforces **100.0% documentation coverage** and **100.0% function, line, and branch test coverage** across both ISO C89 and OCaml 5.5+:

| Gate | Command | Standard Enforced |
| :--- | :--- | :--- |
| **FFI Zero-Drift** | `make regen-check` | Byte-identical `cdd-c` C89 stubs, `Raw_ffi`, and `Ocaml_orm_ctypes` |
| **C89 & OCaml Tests** | `make test` | 6 C89 suites (incl. OOM sweep) + 12 OCaml 5.5 suites (bytecode & native) |
| **100% Doc Coverage** | `make doc-check` | Fatal `odoc`, Doxygen `WARN_AS_ERROR=YES`, `check_doc_coverage`, `generate_undercovered.py --doc` |
| **100% Test Coverage** | `make coverage` | `gcovr` `100.0%` C89 fn/line/branch + `bisect_ppx_ng` `100.00%` OCaml fn/line/branch |
| **Safety & Lints** | `make lint` | `check_no_unsafe`, `check_enum_returns_clang.py`, `check_python_docs.py`, `cppcheck`, `opam lint` |
| **Python Tooling** | `make test-py` | PyPI `ruff`, `mypy --strict`, `100.0%` Python doc & `pytest` line/branch coverage, PEP 517 wheel/sdist (`pyproject.toml`) |
| **Shields Sync** | `make shields` | Recomputes and verifies `README.md` doc & test coverage badges |
| **CI & Releases** | `.github/workflows/ci.yml` | Runs all PyPI pre-commit hooks (format, lint, build, test, 100% coverage) + C89/Python/OS+arch matrices; on `v*` tags publishes `linux-{x86_64,aarch64}`, `macos-{aarch64,x86_64}`, `windows-x86_64`, Python wheel/sdist, and source bundles + `SHA256SUMS.txt` |

## License

Dual-licensed under either [Apache License, Version 2.0](LICENSE-APACHE) or [MIT License](LICENSE-MIT) at your option.
