(** Strongly-typed OCaml 5.5 multi-backend ORM, SQL AST, Algebraic Effects,
    and mainframe COBOL Copybook SDK over `c-orm`. *)

(** Unified algebraic error codes, rich diagnostics, and retry predicates. *)
module Error = Error

(** Monadic, applicative, and resource-bracket (`protect`) combinators over `( _, Error.t ) result`. *)
module Result_syntax = Result_syntax

(** Lossless 38-digit fixed-point decimal arithmetic and COBOL `COMP-3` / Zoned / `COMP` codecs. *)
module Decimal = Decimal

(** Dynamic SQL scalar values and zero-copy out-of-heap `Bigarray` BLOB helpers. *)
module Value = Value

(** Runtime SQL dialect identifiers and compile-time phantom dialect markers. *)
module Dialect = Dialect

(** Phantom-state (`outside_tx` / `in_tx`) database connections, LRU statement caching, and telemetry. *)
module Db = Db

(** Thread- and OCaml 5.5 `Domain`-safe database connection pool. *)
module Pool = Pool

(** Phantom-typed database transactions and nested savepoint scopes. *)
module Tx = Tx

(** GADT-typed prepared & cached SQL statements and applicative row decoders. *)
module Stmt = Stmt

(** Demand-driven row-by-row and chunked batch database cursors. *)
module Cursor = Cursor

(** Zero-PPX strongly-typed table, column, primary-key, and relationship descriptors. *)
module Schema = Schema

(** First-class polymorphic and functorial (`Repo.Make`) ORM repositories. *)
module Repo = Repo

(** Idiomatic OCaml 5.5 object-oriented ORM classes (`session`, `repository`, `batch_cursor`). *)
module Orm_class = Orm_class

(** Dynamic schema-less query result sets, typed cell accessors, and JSON hydration. *)
module Abstract_row = Abstract_row

(** Phantom-dialect safe fluent SQL AST query builder and multi-dialect compiler. *)
module Ast = Ast

(** Mainframe EBCDIC (`IBM037`/`1047`/`500`/`1140`), `PIC X`, and UTF-16 `GRAPHIC` transcoders. *)
module Ebcdic = Ebcdic

(** Mainframe COBOL `.cpy` / `DCLGEN` parser, level-`88` validator, wire packer, and wire CRUD. *)
module Copybook = Copybook

(** UP/DOWN SQL migrations, SHA-256 verification, introspection, and schema diffing. *)
module Migrations = Migrations

(** Deterministic hash-routed horizontal database sharding and scatter-gather queries. *)
module Sharding = Sharding

(** RFC 4122 UUID v4, ANSI ODBC SQLSTATE diagnostics, and IBM Db2 WLM helpers. *)
module Enterprise = Enterprise

(** OCaml 5.5 `Effect.Deep` handlers for ambient connections, query tracing, and busy retries. *)
module Effects = Effects

(** Strongly-typed OCaml 5.5 `.ml`/`.mli` code generator from SQL DDL and `.cpy` Copybooks. *)
module Codegen = Codegen

(** Low-level generated zero-dependency OCaml 5.5 `external` FFI bindings. *)
module Raw_ffi = Raw_ffi

(** Deterministic C-layer OOM fault-injection hooks for test suites. *)
module Test_hooks = struct
  (** Schedules a simulated C allocation failure on the [step]-th future allocation (`<= 0` disables).
      @param step 1-based allocation countdown (`<= 0` disables).
      @return [Ok ()] or error. *)
  let set_fail_alloc_at (step : int) : (unit, Error.t) result =
    Error.lift_raw ~context:"Test_hooks.set_fail_alloc_at"
      (Raw_ffi.ocaml_orm_test_set_fail_alloc_at (Int32.of_int step))

  (** Resets C fault-injection allocators and returns unfreed test allocation count.
      @param () Unit argument.
      @return Unfreed C test allocation count or error. *)
  let reset_alloc () : (int64, Error.t) result =
    Error.lift_raw ~context:"Test_hooks.reset_alloc"
      (Raw_ffi.ocaml_orm_test_reset_alloc ())
end
