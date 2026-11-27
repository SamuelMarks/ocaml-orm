# OCaml 5.5 Multicore Domains, GC Safety & Algebraic Effects (`docs/MULTICORE_AND_EFFECTS.md`)

`ocaml-orm` is designed natively for **OCaml 5.5+** (`naked_pointers: false`, moving minor/major GC, parallel `Domain`s, and `Effect.Deep` algebraic effect handlers).

---

## 1. Custom Blocks & Moving-GC Memory Discipline

1. **OCaml 5.5 `external` Handle Types (`naked_pointers: false`)**:
   Every C handle (`ocaml_orm_db_t`, `ocaml_orm_pool_t`, `ocaml_orm_stmt_t`, `ocaml_orm_schema_t`, `ocaml_orm_row_buf_t`, `ocaml_orm_iter_t`, `ocaml_orm_rs_t`, `ocaml_orm_ast_t`, `ocaml_orm_copybook_t`, `ocaml_orm_migration_t`, `ocaml_orm_shard_t`) is represented in `lib/raw/raw_ffi.ml(i)` via OCaml 5.5's `type <h> = external "..."` declaration and boxed inside a `struct custom_operations` block (`caml_alloc_custom_mem`).
2. **Idempotent Resource Lifecycle**:
   Each custom block stores `{ T *ptr; }`. Explicit `Db.close`, `Pool.close`, `Stmt.finalize`, `Cursor.close`, `Ast.close`, `Copybook.close`, `Abstract_row.close`, or `Sharding.close` calls immediately release the C resource and null the pointer. If an unclosed handle becomes unreachable, the GC finalizer cleans it up safely without double-freeing.
3. **Runtime Lock Release (`caml_release_runtime_system`)**:
   Generated C89 stubs in `src/generated/ocaml_orm_c_stubs.c` copy all OCaml heap inputs (`String_val` + `caml_string_length`, `Int32_val`, `Int64_val`, `Double_val`, POD fields) into C-owned stack or heap buffers *before* calling `caml_release_runtime_system ()`, execute the `c-orm` call without holding the OCaml domain lock, and call `caml_acquire_runtime_system ()` before allocating the `Result.t` return value.
4. **Zero-Copy Out-of-Heap `Bigarray` BLOBs**:
   `Value.bigbytes` (`(int, Bigarray.int8_unsigned_elt, Bigarray.c_layout) Bigarray.Array1.t`), `Stmt.Param_spec.bigblob`, and `Stmt.Decoder.col_bigblob` store binary payloads outside the moving OCaml heap so large BLOBs remain immobile across GC compactions and domain-lock releases.

---

## 2. Parallel `Domain` Scaling with `Pool.t`

- **Connection Sharing**: A `Pool.t` wraps `c-orm`'s mutex/condvar-protected connection pool and can be shared freely across any number of `Domain.spawn` workers.
- **Per-Checkout Isolation**: Each `Domain` checks out its own exclusive `Db.outside_tx Db.t` via `Pool.with_connection` (or `Effects.with_pool_provider`), runs transactions/queries in parallel while C I/O releases the domain lock, and returns the connection on scope exit.

```ocaml
open Ocaml_orm

let parallel_ingest pool batches =
  let domains =
    List.map
      (fun rows ->
        Domain.spawn (fun () ->
            Pool.with_connection pool (fun db ->
                Tx.with_transaction db (fun tx ->
                    List.fold_left
                      (fun acc (id, name) ->
                        Result.bind acc (fun () ->
                            Stmt.execute_cached tx
                              "INSERT INTO items (id, name) VALUES (?, ?)"
                              Stmt.Param_spec.(i32 & text) (id, name)))
                      (Ok ()) rows))))
      batches
  in
  List.map Domain.join domains
```

`test/test_multicore_domains_and_gc.ml` continuously stresses 8 concurrent worker `Domain`s alongside a background `Gc.full_major ()` + `Gc.compact ()` loop.

---

## 3. Composable Algebraic Effects (`Ocaml_orm.Effects`)

`Ocaml_orm.Effects` defines three typed `Effect.t` operations handled via `Effect.Deep`:

```ocaml
type _ Effect.t +=
  | Acquire_connection : Db.outside_tx Db.t Effect.t
  | Log_query : { sql : string; elapsed_ns : int64 } -> unit Effect.t
  | Backoff_sleep_ms : int -> unit Effect.t
```

### Handler Composition Example

Handlers nest cleanly in any order without monad transformers. Performing an ambient effect without an enclosing handler never raises an uncaught `Effect.Unhandled` exception: `Effects.current_db ()` catches `Effect.Unhandled` internally and returns `Error { code = Invalid_handle; ... }`.

```ocaml
open Ocaml_orm
open Ocaml_orm.Result_syntax

let create_audit_entry msg =
  Effects.traced ~sql:"INSERT INTO audit_log" (fun () ->
      Effects.with_ambient_tx (fun tx ->
          Stmt.execute_cached tx "INSERT INTO audit_log (msg) VALUES (?)"
            Stmt.Param_spec.text msg))

let run_service pool =
  Effects.with_query_tracer
    ~on_query:(fun ~sql ~elapsed_ns ->
      Printf.eprintf "[trace %Ld ns] %s\n%!" elapsed_ns sql)
    (fun () ->
      Effects.with_busy_retry ~max_retries:5 ~base_delay_ms:2
        ~sleep:(fun ms -> Unix.sleepf (Float.of_int ms /. 1000.0))
        (fun () ->
          Effects.with_pool_provider pool (fun () ->
              create_audit_entry "service-started")))
```

| Handler / Helper | Purpose |
| :--- | :--- |
| `Effects.with_ambient_db db f` | Supplies `db` to all `Acquire_connection` effects inside `f` |
| `Effects.with_pool_provider pool f` | Acquires a pooled connection for `f` and installs `with_ambient_db` |
| `Effects.with_query_tracer ~on_query f` | Intercepts `Log_query` telemetry events emitted by `Effects.traced` |
| `Effects.with_busy_retry ~max_retries ~base_delay_ms ?sleep f` | Retries `Error.is_retryable` (`Busy`, `Timeout`, `Deadlock`) with exponential backoff via `Backoff_sleep_ms` |
| `Effects.current_db ()` | Obtains ambient `Db.outside_tx Db.t` (or `Error Invalid_handle` if unhandled) |
| `Effects.exec_ambient sql` | Runs `Db.exec` on the ambient connection |
| `Effects.with_ambient_tx body` | Runs `Tx.with_transaction` on the ambient connection |
| `Effects.traced ~sql f` | Measures wall-clock nanoseconds of `f` and emits `Log_query` |
