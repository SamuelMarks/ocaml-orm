# Architecture (`ocaml-orm`)

`ocaml-orm` is structured as a four-layer stack bridging `c-orm`'s ISO C89 multi-database engine and mainframe codecs to idiomatic, strongly-typed OCaml 5.5+ applications without macro/PPX boilerplate or runtime unsafety.

```mermaid
flowchart TD
    subgraph L4["Layer 4: Idiomatic OCaml 5.5+ SDK, Effects & CLI"]
        SDK["Db / Pool / Tx / Stmt / Cursor / Schema / Repo / Orm_class"]
        AST["Ast (Phantom Dialects) / Abstract_row / Migrations / Sharding"]
        MF["Decimal (38-digit) / Ebcdic / Copybook / Enterprise"]
        EFF["Effects (Effect.Deep) / Codegen / ocaml-orm CLI"]
    end

    subgraph L3["Layer 3: Reproducible cdd-c Generated FFI Bindings"]
        RAW["lib/raw/raw_ffi.{ml,mli} + src/generated/ocaml_orm_c_stubs.c"]
        CTY["lib_ctypes/ocaml_orm_ctypes.{ml,mli} (optional ctypes.foreign)"]
    end

    subgraph L2["Layer 2: Strict ISO C89 FFI Facade (libocaml_orm_c)"]
        FAC["include/ocaml_orm_*.h + src/c/ocaml_orm_*.c"]
        OOM["Deterministic OOM Fault Injector (ocaml_orm_alloc.c)"]
    end

    subgraph L1["Layer 1: Upstream Engines"]
        CORM["../c-orm (SQLite3, PostgreSQL, MySQL, ODBC, IBM Db2, Copybook, Decimal)"]
        CDDC["../cdd-c (Header Parser, IR Extractor, OCaml 5.5 & Ctypes Emitter)"]
    end

    SDK --> RAW
    AST --> RAW
    MF --> RAW
    EFF --> SDK
    CTY --> FAC
    RAW --> FAC
    FAC --> OOM
    FAC --> CORM
    CDDC -. "scripts/generate_bindings.sh" .-> RAW
    CDDC -. "scripts/generate_bindings.sh" .-> CTY
```

---

## Layer-by-Layer Design

### Layer 1: Upstream `c-orm` & `cdd-c`
- **`../c-orm`** supplies the relational driver vtables (`sqlite3`, `libpq`, `mysqlclient`, `odbc`, `db2`), fluent SQL AST arena compiler, migration checksum engine, shard router, 38-digit fixed-point decimal math, EBCDIC lookup tables, and COBOL `.cpy` / `DCLGEN` parser and wire codecs.
- **`../cdd-c`** parses `include/*.h` directly into a normalized JSON IR (`ffi/ocaml_orm_ffi.json`) and emits:
  1. Zero-dependency OCaml 5.5 `external` declarations (`lib/raw/raw_ffi.{ml,mli}`) backed by `custom_operations` C89 stubs (`src/generated/ocaml_orm_c_stubs.c`), including bytecode `_bytecode` trampolines for `>5`-parameter functions.
  2. Optional `ocaml-ctypes` dynamic bindings (`lib_ctypes/ocaml_orm_ctypes.{ml,mli}`).

### Layer 2: Strict ISO C89 FFI Facade (`libocaml_orm_c`)
`c-orm` relies extensively on C struct-offset reflection (`c_orm_table_meta_t`), function-pointer vtables, and C11 `_Generic` macros that cannot be invoked safely from OCaml's moving GC heap. `src/c/ocaml_orm_*.c` provides a pure ISO C89 (`-std=c90 -pedantic -Werror`) handle-and-POD boundary:
- **Opaque Resource Handles**: `ocaml_orm_db_t`, `ocaml_orm_pool_t`, `ocaml_orm_stmt_t`, `ocaml_orm_schema_t`, `ocaml_orm_row_buf_t`, `ocaml_orm_iter_t`, `ocaml_orm_rs_t`, `ocaml_orm_ast_t`, `ocaml_orm_copybook_t`, `ocaml_orm_migration_t`, and `ocaml_orm_shard_t`.
- **Dynamic Columnar Row Buffers (`ocaml_orm_schema_crud.c`)**: Synthesizes synthetic `c_orm_column_meta_t[]` and contiguous aligned row buffers at runtime so OCaml `Schema.t` definitions work with zero C struct codegen.
- **POD Value Descriptors**: Fixed-size `ocaml_orm_decimal_pod_t`, `ocaml_orm_pool_stats_t`, `ocaml_orm_col_info_t`, and `ocaml_orm_cpy_info_t` cross the FFI boundary by value without heap indirection.
- **Strict Return Discipline**: Every exported C function returns `OCAML_ORM_NO_DISCARD ocaml_orm_error_t` (enforced via Clang AST analysis in `scripts/check_enum_returns_clang.py`) and emits output values exclusively through validated `out_*` pointers.

### Layer 3: OCaml 5.5 Custom Blocks, Moving GC & Lock Release
- **No Naked Pointers**: Every opaque C pointer is boxed inside an OCaml `custom_operations` block (`type ocaml_orm_db = external "ocaml_orm_db_t"` in OCaml 5.5).
- **Idempotent Destruction**: Explicit `close` / `finalize` calls invalidate the underlying C handle immediately; if an unclosed handle is collected by the OCaml GC, the custom-block finalizer cleans it up without double-freeing.
- **Moving GC String Safety**: `String_val(v)` pointers into the OCaml 5 minor heap are never retained past an FFI call; `libocaml_orm_c` and `c-orm`'s query arena immediately copy string inputs into C-owned or arena-owned memory before any runtime lock release or subsequent allocation.
- **Zero-Copy `Bigarray` BLOBs**: `Stmt.Param_spec.bigblob` and `Stmt.Decoder.col_bigblob` read and write C-layout `Bigarray.Array1` byte buffers allocated outside the moving OCaml heap, remaining valid while `caml_release_runtime_system ()` is active.

### Layer 4: Strongly-Typed OCaml 5.5 SDK, OOP Facade, Effects & CLI
- **Dual Ergonomics**: Users can choose functional/module-functorial (`Schema` + `Repo.Make`) or object-oriented (`Orm_class.session`, `Orm_class.repository`, `Orm_class.batch_cursor`) APIs over the exact same sealed `Schema.t`, and `Codegen` generates 100%-documented `.ml`/`.mli` pairs for both styles (`--kind record|class`).
- **Composable Effects**: `Effects` uses OCaml 5.5 `Effect.Deep` handlers to decouple business logic from connection checkout, query telemetry, and exponential-backoff `Busy`/`Deadlock` retries without monad-transformer stacks.
- **Testable CLI**: `bin/cli_args.ml` and `bin/cli_runner.ml` isolate pure argument parsing and injectable `Cli_runner.io` streams from the 15-line `bin/main.ml` entry point, allowing 100% branch and I/O failure test coverage.

---

## Deterministic OOM & Sanitizer Architecture

`src/c/ocaml_orm_alloc.c` routes all facade allocations **and** `c-orm`'s pluggable allocator hooks (`c_orm_set_allocators`) through a countdown fault injector (`ocaml_orm_test_set_fail_alloc_at(k)`). `tests/c/test_c_oom_sweep.c` sweeps `k = 1..N` across every allocation-bearing C entrypoint, verifying clean `OCAML_ORM_ERROR_MEMORY` propagation and `0` leaked bytes alongside full AddressSanitizer + UndefinedBehaviorSanitizer (`build_asan`) verification.
