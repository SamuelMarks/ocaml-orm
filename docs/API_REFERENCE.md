# API Reference (`docs/API_REFERENCE.md`)

This document indexes every public module exported by `ocaml-orm` (`Ocaml_orm`), `ocaml-orm.ctypes` (`Ocaml_orm_ctypes`), and the internal CLI library (`Ocaml_orm_cli`). Build full interactive HTML API documentation with `make doc` (`_build/default/_doc/_html/index.html` and `build/doxygen/html/index.html`).

---

## `Ocaml_orm` Top-Level Modules

| Module | Responsibility | Key Types & Entrypoints |
| :--- | :--- | :--- |
| `Error` | Unified algebraic error model | `type code` (40 variants), `type t`, `of_c_code`, `to_string`, `pp`, `is_retryable`, `is_not_found`, `is_constraint`, `is_timeout` |
| `Result_syntax` | Fallible control flow & resource brackets | `( let* )`, `( let+ )`, `( and+ )`, `return`, `fail`, `guard`, `protect`, `map_list`, `iter_list` |
| `Decimal` | 38-digit fixed-point decimal & COBOL numeric codecs | `type t`, `type rounding_mode`, `of_string`, `to_string`, `of_int64`, `to_int64`, `add`, `sub`, `mul`, `div`, `rescale`, `compare`, `equal`, `to_comp3`, `of_comp3`, `to_zoned`, `of_zoned`, `int64_to_comp`, `int64_of_comp` |
| `Value` | Dynamic SQL scalar sum type & `Bigarray` BLOBs | `type bigbytes`, `type t` (`Null`, `Bool`, `Int32`, `Int64`, `Float`, `Text`, `Blob`, `Bigblob`, `Decimal`), `bigbytes_of_bytes`, `bytes_of_bigbytes`, `bigbytes_of_string`, `string_of_bigbytes`, `equal`, `pp` |
| `Dialect` | Runtime & phantom SQL dialects | `type t` (`Sqlite`, `Memory`, `Postgres`, `Mysql`, `Odbc`, `Db2`), phantom `sqlite`, `postgres`, `mysql`, `odbc`, `db2`, `any_dialect`, `of_url`, `of_string`, `to_string` |
| `Db` | Phantom-state database connections & session settings | `type +'tx_state t`, `outside_tx`, `in_tx`, `connect`, `close`, `with_connection`, `is_open`, `exec`, `last_insert_rowid`, `escape_string`, `enable_statement_cache`, `disable_statement_cache`, `enable_identity_map`, `sync_session`, `set_timezone`, `timezone`, `set_slow_query_ms`, `last_error`, `last_trace` |
| `Pool` | Multicore `Domain`-safe connection pool | `type t`, `type stats`, `create`, `close`, `is_open`, `acquire`, `release`, `with_connection`, `telemetry` |
| `Tx` | Phantom-typed transactions & nested savepoints | `begin_`, `commit`, `rollback`, `with_transaction`, `savepoint`, `release_savepoint`, `rollback_to_savepoint`, `with_savepoint` |
| `Stmt` | GADT prepared statements & applicative decoders | `Param_spec` (`empty`, `bool`, `i32`, `i64`, `int`, `f64`, `text`, `blob`, `bigblob`, `decimal`, `opt`, `(&)`), `Decoder` (`col_bool`, `col_i32`, `col_i64`, `col_int`, `col_f64`, `col_text`, `col_blob`, `col_bigblob`, `col_decimal`, `col_opt`, `let+`, `and+`, `bind_result`), `prepare`, `prepare_cached`, `execute`, `execute_cached`, `fold`, `query_all`, `query_opt`, `query_one` |
| `Cursor` | Streaming row-by-row & chunked batch cursors | `type 'row t`, `make`, `open_stmt`, `next`, `fold`, `collect_all`, `to_seq`, `close`, `is_closed`, `with_cursor` |
| `Schema` | Zero-PPX table, column, PK & relation descriptors | `type 'a col_type`, `type ('record, 'pk) t`, `module type MODEL`, `table`, `col`, `version_col`, `primary_key_i32`, `auto_primary_key`, `primary_key_text`, `primary_key_decimal`, `composite_key2`, `column`, `has_many`, `has_one`, `belongs_to`, `many_to_many`, `has_many_through`, `seal` |
| `Repo` | Polymorphic & functorial (`Repo.Make`) CRUD repositories | `module type S`, `module Make`, `create_table_sql`, `create_table`, `validate`, `insert`, `insert_batch`, `save`, `upsert`, `upsert_batch`, `find`, `find_opt`, `find_by_composite`, `find_for_update`, `exists`, `find_all`, `open_batch_cursor`, `with_batch_cursor`, `update`, `update_partial`, `update_optimistic`, `update_batch`, `delete`, `delete_by_id`, `delete_by_composite`, `delete_batch`, `delete_all`, `find_with_relation`, `lazy_load_paginated`, `to_json`, `of_json` |
| `Orm_class` | Idiomatic OCaml 5.5 OOP ORM classes | `class ['tx] session`, `class ['record] batch_cursor`, `class ['record, 'pk] repository`, corresponding `*_ops` class types |
| `Abstract_row` | Dynamic schema-less result sets & JSON hydration | `type t`, `type row`, `query`, `row_count`, `columns`, `is_null`, `get_bool`, `get_i32`, `get_i64`, `get_float`, `get_text`, `get_blob`, `get_decimal`, `get_opt`, `to_list`, `to_json`, `of_json`, `close` |
| `Ast` | Phantom-dialect SQL AST builder & executor | `type +'dialect t`, `type db2_isolation`, `select`, `insert`, `update`, `delete`, `upsert`, `for_dialect`, `distinct`, `columns`, `func_col`, `cast_col`, `window_over`, `where_raw`, `or_where_raw`, `eq_text`, `neq_text`, `like_text`, `eq_i64`, `neq_i64`, `lt_i64`, `lte_i64`, `gt_i64`, `gte_i64`, `cmp_decimal`, `between_i64`, `is_null`, `in_i64`, `exists_subquery`, `join`, `left_join`, `right_join`, `group_by`, `having`, `order_by`, `limit`, `with_cte`, `union`, `set_text`, `set_i64`, `set_bool`, `set_decimal`, `set_null`, `for_update`, `with_db2_isolation`, `returning`, `to_sql`, `exec`, `close` |
| `Ebcdic` | Mainframe EBCDIC & UTF-16 `GRAPHIC` codecs | `type codepage` (`Ibm037`, `Ibm1047`, `Ibm500`, `Ibm1140`), `to_utf8`, `of_utf8`, `format_alpha`, `extract_alpha`, `utf8_to_utf16be`, `utf16be_to_utf8`, `utf8_to_utf16le`, `utf16le_to_utf8` |
| `Copybook` | COBOL `.cpy` / `DCLGEN` parser, wire codecs & CRUD | `type t`, `type format`, `type wire_encoding`, `type usage`, `parse_file`, `parse_string`, `info`, `fields`, `emit_ddl`, `sql_to_copybook`, `validate_level88`, `pack_wire`, `unpack_wire`, `create_table`, `insert_wire`, `upsert_wire`, `find_wire_i32`, `find_wire_str`, `update_wire`, `delete_i32`, `close` |
| `Migrations` | Versioned SQL migrations, SHA-256 verify & schema diff | `type status`, `type schema_diff`, `up`, `down`, `verify`, `current_version`, `inspect_table`, `diff_schemas_to_sql`, `emit_create_index`, `emit_drop_index` |
| `Sharding` | Deterministic hash routing & scatter-gather queries | `type t`, `create`, `close`, `add_node`, `route_int64`, `route_string`, `scatter_gather_query` |
| `Enterprise` | UUID v4, ANSI ODBC SQLSTATE & IBM Db2 WLM | `Uuid.v4`, `Odbc.sqlstate`, `Odbc.set_isolation`, `Db2.set_isolation`, `Db2.set_client_info`, `Db2.set_schema` |
| `Effects` | OCaml 5.5 `Effect.Deep` handlers | `Acquire_connection`, `Log_query`, `Backoff_sleep_ms`, `current_db`, `exec_ambient`, `with_ambient_tx`, `traced`, `with_ambient_db`, `with_pool_provider`, `with_query_tracer`, `with_busy_retry` |
| `Codegen` | `.ml`/`.mli` generator from SQL DDL & `.cpy` Copybooks | `type flavor` (`` `Record ``, `` `Class ``), `sql_to_ocaml`, `ddl_json_to_ocaml`, `copybook_to_ocaml` |
| `Raw_ffi` | Generated zero-dependency OCaml 5.5 `external` FFI | Custom-block handle types, POD records, C enum modules, `external` bindings |
| `Test_hooks` | Deterministic C OOM fault-injection controls | `set_fail_alloc_at`, `reset_alloc` |

---

## Optional Dynamic FFI (`Ocaml_orm_ctypes`)

When `ctypes` and `ctypes-foreign` are installed, `ocaml-orm.ctypes` (`Ocaml_orm_ctypes`) exposes dynamic `Foreign.foreign` bindings generated from the exact same `include/*.h` headers by `cdd-c`, plus `Ocaml_orm_ctypes.to_orm_error` and `Ocaml_orm_ctypes.lift_result` to interoperate seamlessly with `Ocaml_orm.Error.t`.
