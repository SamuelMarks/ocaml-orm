# Strong Typing, Static Verification & Memory Safety (`docs/STRONG_TYPING_AND_SAFETY.md`)

`ocaml-orm` enforces compile-time type safety and automated static verification across both its OCaml 5.5+ SDK/CLI and its strict ISO C89 FFI facade.

---

## 1. Compile-Time Type Invariants in OCaml 5.5+

### 1.1 Phantom Connection Transaction States (`Db.outside_tx` vs `Db.in_tx`)
`Db.t` carries a covariant phantom type parameter `+'tx_state`:
- `Db.connect` and `Pool.with_connection` yield `Db.outside_tx Db.t`.
- `Tx.begin_` and `Tx.with_transaction` require `Db.outside_tx Db.t` and pass `Db.in_tx Db.t` to the transactional scope, statically preventing accidental top-level `BEGIN` nesting.
- `Tx.savepoint` and `Tx.with_savepoint` require `Db.in_tx Db.t`, making it a compile-time type error to issue `SAVEPOINT` outside a transaction.
- Read/write query operations (`Db.exec`, `Stmt.*`, `Repo.*`, `Ast.exec`, `Copybook.*`) accept `_ Db.t` and therefore work seamlessly inside or outside transactions.

### 1.2 Phantom SQL Dialects (`'dialect Ast.t`)
`Ast.t` is parameterized by `+'dialect`:
- Portable builders (`Ast.select`, `Ast.where_raw`, `Ast.join`, `Ast.with_cte`, etc.) are polymorphic in `'d Ast.t`.
- Dialect-specific extensions such as `Ast.with_db2_isolation` require `Dialect.db2 Ast.t` (obtained explicitly via `Ast.for_dialect`), catching dialect mismatches at compile time.

### 1.3 GADT Prepared Statements & Applicative Row Decoders (`Stmt`)
- `'params Stmt.Param_spec.t` is a GADT (`Empty`, `One`, `Pair` via `(&)`) binding arbitrary-length heterogeneous tuples (`int32 * (string * (Decimal.t * string option))`) without `Printf` format-string injection risks or runtime variant boxing.
- `'row Stmt.Decoder.t` is an applicative functor (`let+`, `and+`, `col_opt`, `bind_result`) decoding positional columns into domain records with explicit nullability (`'a option` only when wrapped in `col_opt`).

### 1.4 Zero-PPX Typed `Schema` & Dual `Repo.Make` / `Orm_class`
`('record, 'pk) Schema.t` pairs a GADT `'field Schema.col_type` with total record projections (`'record -> 'field`) and pure functional updaters (`'record -> 'field -> 'record`), tracking the primary key type `'pk` (`int32`, `string`, `Decimal.t`, or composite `'k1 * 'k2`) statically across both `Repo.Make` and `Orm_class.repository`.

---

## 2. Automated OCaml Compiler & Static Safety Gates

1. **Fatal Compiler & `odoc` Flags (`dune`)**:
   Every library, executable, and test compiles with:
   ```text
   -w +A-4-40-42-44 -warn-error +A-4-40-42-44 -strict-sequence -strict-formats -short-paths
   (odoc (warnings fatal))
   ```
   Notably, Warning `50` (`unexpected-docstring`) and Warning `70` (`missing-mli`) are fatal errors.
2. **Banned Escape Hatches (`tools/check_no_unsafe.ml`)**:
   Lexically scans every `.ml` and `.mli` file (ignoring comments and string literals) and rejects:
   - `Obj.magic`, `Obj.repr`, `Obj.field`, `Obj.set_field`, and all `Obj.*` operations
   - `Option.get`, `Result.get_ok`, `Result.get_error`, `List.hd`, `List.tl`
   - `failwith`, `Stdlib.failwith`, `invalid_arg`, `Stdlib.invalid_arg`, `assert false`
   - Raw `raise` / `raise_notrace` across `lib/`, `lib_ctypes/`, `bin/`, and `tools/`
   - Compiler or coverage suppressions (`[@warning "-..."]`, `[@coverage off]`, `BISECT-IGNORE`)
3. **100% Documentation & Test Coverage Verifiers**:
   - `tools/check_doc_coverage.ml` verifies 100% file, module, functor, class, method, instance `val`, type, record field, variant constructor, function, `@param`, and `@return` docstrings.
   - `tools/check_coverage.ml` verifies 100.00% `bisect_ppx_ng` line, branch/condition, and function/module coverage.

---

## 3. Strict ISO C89, `libclang` AST Verification & OOM Fault Injection

1. **Strict ISO C89 Compilation (`CMakeLists.txt`)**:
   All facade sources (`src/c/*.c`) and standalone stub checks compile cleanly under:
   ```text
   -std=c90 -pedantic -Wall -Wextra -Werror -Wdeclaration-after-statement
   -Wmissing-prototypes -Wstrict-prototypes -Wold-style-definition
   -Wwrite-strings -Wcast-qual -Wshadow -Wconversion
   ```
2. **Distinct Opaque Handles & `OCAML_ORM_NO_DISCARD`**:
   `include/ocaml_orm_types.h` defines 11 distinct incomplete struct types (`struct ocaml_orm_db`, `struct ocaml_orm_stmt`, etc.) rather than `void *`, preventing accidental handle swapping. `scripts/check_enum_returns_clang.py` uses `libclang` to verify that every C function returns `ocaml_orm_error_t` with `OCAML_ORM_NO_DISCARD`.
3. **Deterministic OOM Sweeps & Sanitizers**:
   `tests/c/test_c_oom_sweep.c` injects deterministic allocation failures at every allocation site `k = 1..N` via `ocaml_orm_test_set_fail_alloc_at(k)` and `c_orm_set_allocators`, verifying clean `OCAML_ORM_ERROR_MEMORY` recovery and zero leaks under AddressSanitizer + UndefinedBehaviorSanitizer (`-DOCAML_ORM_ENABLE_ASAN=ON`).
