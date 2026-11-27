# Error Model & Fallible Control Flow (`docs/ERRORS.md`)

`ocaml-orm` uses a **single unified algebraic error model** (`Ocaml_orm.Error.t`) across every layer of the system — primary `<caml/*.h>` FFI stubs, optional `ocaml-orm.ctypes` bindings, core SDK modules (`Db`, `Pool`, `Tx`, `Stmt`, `Schema`, `Repo`, `Orm_class`, `Ast`, `Decimal`, `Ebcdic`, `Copybook`, `Migrations`, `Sharding`, `Enterprise`, `Effects`, `Codegen`), and the `ocaml-orm` CLI.

No SDK or CLI function throws unchecked runtime exceptions (`Failure`, `Invalid_argument`, `Not_found`, `Effect.Unhandled`, or `Sys_error`), enforced statically by `tools/check_no_unsafe.ml`.

---

## 1. Error Record (`Error.t`)

```ocaml
type t = {
  code : code;
  message : string;
  sqlstate : string option;
  trace : string option;
}
```

- **`code`**: Exhaustive 40-variant `Error.code` sum type enabling total compile-time pattern matching.
- **`message`**: Human-readable diagnostic description populated from the active database driver (`Db.last_error`), C facade status table (`ocaml_orm_error_to_string`), or SDK validator.
- **`sqlstate`**: Optional 5-character ANSI/ISO SQLSTATE code (e.g., `"23505"` unique violation, `"40001"` serialization failure) when reported by ODBC, IBM Db2 CLI, PostgreSQL, or MySQL.
- **`trace`**: Optional contextual call stack recorded on the underlying `c-orm` connection (`Db.last_trace`).

---

## 2. Complete `Error.code` Variant Reference

| Variant | C Status Code (`ocaml_orm_error_t`) | Meaning | `is_retryable` |
| :--- | :--- | :--- | :---: |
| `Memory` | `OCAML_ORM_ERROR_MEMORY` (`1`) | Out-of-memory allocation failure | No |
| `Connection` | `OCAML_ORM_ERROR_CONNECTION` (`2`) | Driver connection or handshake failure | No |
| `Sql` | `OCAML_ORM_ERROR_SQL` (`3`) | SQL syntax or execution failure | No |
| `Bind` | `OCAML_ORM_ERROR_BIND` (`4`) | Positional parameter bind error | No |
| `Step` | `OCAML_ORM_ERROR_STEP` (`5`) | Statement/cursor step execution error | No |
| `Type_mismatch` | `OCAML_ORM_ERROR_TYPE_MISMATCH` (`6`) | Column or parameter type mismatch | No |
| `Not_found` | `OCAML_ORM_ERROR_NOT_FOUND` (`7`) | Target row, relation, or resource missing | No |
| `Not_implemented` | `OCAML_ORM_ERROR_NOT_IMPLEMENTED` (`8`) | Feature unsupported by active backend | No |
| `Unknown` | `OCAML_ORM_ERROR_UNKNOWN` (`9`) | Unclassified internal driver error | No |
| `Expired` | `OCAML_ORM_ERROR_EXPIRED` (`10`) | Cached entry or record TTL expired | No |
| `Validation` | `OCAML_ORM_ERROR_VALIDATION` (`11`) | Domain, argument, or level-`88` validation failure | No |
| `Recursion` | `OCAML_ORM_ERROR_RECURSION` (`12`) | Maximum AST/relation recursion depth exceeded | No |
| `Read_only` | `OCAML_ORM_ERROR_READ_ONLY` (`13`) | Write attempted on a read-only handle/view | No |
| `Null_pointer` | `OCAML_ORM_ERROR_NULL_POINTER` (`14`) | Unexpected `NULL` C argument or SQL `NULL` in non-null decoder | No |
| `Io` | `OCAML_ORM_ERROR_IO` (`15`) | Low-level file or socket I/O error | No |
| `Parse` | `OCAML_ORM_ERROR_PARSE` (`16`) | SQL, JSON, or wire format parse error | No |
| `Overflow` | `OCAML_ORM_ERROR_OVERFLOW` (`17`) | Integer narrowing or buffer capacity overflow | No |
| `Cycle` | `OCAML_ORM_ERROR_CYCLE` (`18`) | Cyclic schema dependency or relation graph | No |
| `Busy` | `OCAML_ORM_ERROR_BUSY` (`19`) | Database lock contention (`SQLITE_BUSY`, lock wait) | **Yes** |
| `Crypto` | `OCAML_ORM_ERROR_CRYPTO` (`20`) | Field encryption or CSPRNG failure | No |
| `Constraint` | `OCAML_ORM_ERROR_CONSTRAINT` (`21`) | `UNIQUE`, `FOREIGN KEY`, `CHECK`, or optimistic version conflict | No |
| `Driver_load` | `OCAML_ORM_ERROR_DRIVER_LOAD` (`22`) | Dynamic client shared library failed to load | No |
| `Odbc_diag` | `OCAML_ORM_ERROR_ODBC_DIAG` (`23`) | ODBC 3.52 / IBM Db2 CLI diagnostic error | No |
| `Timeout` | `OCAML_ORM_ERROR_TIMEOUT` (`24`) | Pool checkout or statement timeout | **Yes** |
| `Deadlock` | `OCAML_ORM_ERROR_DEADLOCK` (`25`) | Transaction deadlock / serialization failure | **Yes** |
| `Truncation` | `OCAML_ORM_ERROR_TRUNCATION` (`26`) | Disallowed string or numeric truncation | No |
| `Decimal_syntax` | `OCAML_ORM_ERROR_DECIMAL_SYNTAX` (`27`) | Malformed decimal string or BCD nybble | No |
| `Decimal_overflow` | `OCAML_ORM_ERROR_DECIMAL_OVERFLOW` (`28`) | 38-digit precision exceeded or division by zero | No |
| `Decimal_inexact` | `OCAML_ORM_ERROR_DECIMAL_INEXACT` (`29`) | Non-zero digits lost under `Decimal.Error_if_inexact` | No |
| `Codepage` | `OCAML_ORM_ERROR_CODEPAGE` (`30`) | Unmappable UTF-8 / UTF-16 / EBCDIC sequence | No |
| `Copybook_syntax` | `OCAML_ORM_ERROR_COPYBOOK_SYNTAX` (`31`) | COBOL `.cpy` / `DCLGEN` syntax error | No |
| `Closed_handle` | `OCAML_ORM_ERROR_CLOSED_HANDLE` (`32`) | Operation attempted on an already-closed handle | No |
| `Invalid_handle` | `OCAML_ORM_ERROR_INVALID_HANDLE` (`33`) | Unsealed schema, invalid handle, or missing ambient effect handler | No |
| `Buffer_too_small` | `OCAML_ORM_ERROR_BUFFER_TOO_SMALL` (`34`) | Caller-supplied output buffer too small | No |
| `Schema_mismatch` | `OCAML_ORM_ERROR_SCHEMA_MISMATCH` (`35`) | Row buffer schema or migration checksum mismatch | No |
| `Out_of_range` | `OCAML_ORM_ERROR_OUT_OF_RANGE` (`36`) | Column, row, or shard index out of bounds | No |
| `Sql_parse` | SDK code (`37`) | High-level SQL DDL codegen parser error | No |
| `Cli_usage` | SDK code (`38`) | Invalid CLI flag, argument, or subcommand | No |
| `Unhandled_effect` | SDK code (`39`) | Ambient OCaml 5.5 effect performed without handler | No |
| `Io_failure` | SDK code (`40`) | High-level CLI or SDK file/stream I/O error | No |

---

## 3. Classification Helpers & Ctypes Interop

- `Error.is_not_found err` — `true` when `err.code = Not_found`.
- `Error.is_constraint err` — `true` when `err.code = Constraint` (including `Repo.update_optimistic` version conflicts).
- `Error.is_timeout err` — `true` when `err.code = Timeout`.
- `Error.is_retryable err` — `true` for transient concurrency failures (`Busy`, `Timeout`, `Deadlock`); used directly by `Effects.with_busy_retry`.
- `Ocaml_orm_ctypes.lift_result` / `Ocaml_orm_ctypes.to_orm_error` — translates generated polymorphic-variant errors from `ocaml-orm.ctypes` into `Ocaml_orm.Error.t`.

---

## 4. Monadic & Applicative `Result_syntax`

`Ocaml_orm.Result_syntax` provides ergonomic, allocation-light combinators over `('a, Error.t) result`:

```ocaml
open Ocaml_orm
open Ocaml_orm.Result_syntax

let load_and_audit db account_id =
  protect
    ~acquire:(fun () -> Stmt.prepare_cached db "SELECT balance FROM accounts WHERE id = ?")
    ~release:Stmt.finalize
    (fun stmt ->
      let* () = Stmt.bind stmt Stmt.Param_spec.i32 account_id in
      let* has_row = Stmt.step stmt in
      let* () = guard has_row Error.Not_found "account missing" in
      Stmt.Decoder.run (Stmt.Decoder.col_decimal 0) stmt)
```

`Result_syntax.protect ~acquire ~release body` guarantees that `release` runs on both `Ok` and `Error` outcomes (prioritizing the body error if both `body` and `release` fail, and propagating any `release` error if `body` succeeded).
