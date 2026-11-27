(** Exhaustive unit and integration tests for {!Ocaml_orm.Db}, {!Ocaml_orm.Pool},
    and {!Ocaml_orm.Tx}. *)

open Ocaml_orm
open Ocaml_orm.Result_syntax
open Ocaml_orm_test_support

(** Exercises {!Db} lifecycle, caching, identity map, timezone, telemetry, and error enrichment.
    @param ctx Test assertion context.
    @return [()]. *)
let test_db_lifecycle_and_features ctx =
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "Db.version" (Db.version ())
    (fun v -> Test_runner.assert_true ctx "version non-empty" (String.length v > 0));

  let res =
    let* db = Db.connect "sqlite://:memory:" in
    Test_runner.assert_string_eq ctx "Db.url" "sqlite://:memory:" (Db.url db);
    Test_runner.assert_true ctx "Db.dialect"
      (Dialect.equal Dialect.Sqlite (Db.dialect db));
    let* open1 = Db.is_open db in
    Test_runner.assert_true ctx "is_open before close" open1;
    let* escaped = Db.escape_string db "O'Reilly" in
    Test_runner.assert_true ctx "escaped quote" (String.length escaped >= 8);

    (* Statement cache guard and lifecycle *)
    Test_runner.assert_err ctx "cache 0 invalid"
      (Db.enable_statement_cache ~max_entries:0 db) (fun e ->
        Test_runner.assert_true ctx "validation"
          (Error.equal_code Error.Validation e.code));
    let* () = Db.enable_statement_cache ~max_entries:8 db in
    let* () = Db.disable_statement_cache db in

    (* Identity map & session sync *)
    let* () = Db.enable_identity_map db in
    let* () = Db.sync_session db in

    (* Timezone & slow query threshold *)
    let* () = Db.set_timezone ~tz_name:"Pacific/Auckland" ~offset_minutes:780 db in
    let* off, tz = Db.timezone db in
    Test_runner.assert_int_eq ctx "tz offset" 780 off;
    Test_runner.assert_string_eq ctx "tz name" "Pacific/Auckland" tz;
    let* () = Db.set_timezone ~offset_minutes:0 db in
    let* () = Db.set_slow_query_ms ~threshold_ms:10 db in
    let* () = Db.set_slow_query_ms ~threshold_ms:0 db in

    (* Raw SQL execution, rowid, and enriched SQL error diagnostics *)
    let* () =
      Db.exec db "CREATE TABLE items (id INTEGER PRIMARY KEY, label TEXT);"
    in
    let* () = Db.exec db "INSERT INTO items (label) VALUES ('alpha');" in
    let* rowid = Db.last_insert_rowid db in
    Test_runner.assert_int64_eq ctx "last_insert_rowid" 1L rowid;

    (* Trigger driver SQL error so last_error & last_trace are populated *)
    Test_runner.assert_err ctx "syntax error enriched"
      (Db.exec db "SELECT * FROM nonexistent_table_xyz;")
      (fun err ->
        Test_runner.assert_true ctx "sql error"
          (Error.equal_code Error.Sql err.code));
    let* _le = Db.last_error db in
    let* _lt = Db.last_trace db in

    (* Close idempotently and check closed guards *)
    let* () = Db.close db in
    let* () = Db.close db in
    let* open2 = Db.is_open db in
    Test_runner.assert_false ctx "is_open after close" open2;
    Test_runner.assert_err ctx "exec on closed db" (Db.exec db "SELECT 1;")
      (fun e ->
        Test_runner.assert_true ctx "closed/invalid handle"
          (Error.equal_code Error.Closed_handle e.code
          || Error.equal_code Error.Invalid_handle e.code));
    Ok ()
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "db flow" res ignore;

  (* Db.with_connection bracket *)
  let wc =
    Db.with_connection "memory://" (fun db ->
        Test_runner.assert_true ctx "memory dialect"
          (Dialect.equal Dialect.Memory (Db.dialect db));
        Ok 123)
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "with_connection" wc
    (fun n -> Test_runner.assert_int_eq ctx "123" 123 n)

(** Exercises {!Pool} creation, validation guards, checkout/release, telemetry, and timeout.
    @param ctx Test assertion context.
    @return [()]. *)
let test_pool_lifecycle ctx =
  Test_runner.assert_err ctx "min_conns < 0"
    (Pool.create ~min_conns:(-1) "sqlite://:memory:") ignore;
  Test_runner.assert_err ctx "max_conns < 1"
    (Pool.create ~min_conns:0 ~max_conns:0 "sqlite://:memory:") ignore;
  Test_runner.assert_err ctx "min > max"
    (Pool.create ~min_conns:4 ~max_conns:2 "sqlite://:memory:") ignore;
  Test_runner.assert_err ctx "timeout < 0"
    (Pool.create ~timeout_ms:(-5) "sqlite://:memory:") ignore;

  let res =
    let* pool =
      Pool.create ~min_conns:1 ~max_conns:1 ~timeout_ms:15 "sqlite://:memory:"
    in
    Test_runner.assert_true ctx "pool open" (Pool.is_open pool);
    let* st0 = Pool.telemetry pool in
    Test_runner.assert_int_eq ctx "max_conns=1" 1 st0.max_conns;

    let* v =
      Pool.with_connection pool (fun db ->
          let* st_busy = Pool.telemetry pool in
          Test_runner.assert_int_eq ctx "active=1" 1 st_busy.active_conns;
          (* Second acquire while max_conns=1 is exhausted must time out *)
          Test_runner.assert_err ctx "pool exhausted timeout"
            (Pool.acquire pool) (fun e ->
              Test_runner.assert_true ctx "timeout code" (Error.is_timeout e));
          let* () = Db.exec db "CREATE TABLE t (x INT);" in
          Ok 77)
    in
    Test_runner.assert_int_eq ctx "pool body result" 77 v;

    let* () = Pool.close pool in
    Test_runner.assert_false ctx "pool closed" (Pool.is_open pool);
    let* () = Pool.close pool in
    Test_runner.assert_err ctx "acquire on closed pool" (Pool.acquire pool)
      (fun e ->
        Test_runner.assert_true ctx "closed/invalid handle"
          (Error.equal_code Error.Closed_handle e.code
          || Error.equal_code Error.Invalid_handle e.code));
    Test_runner.assert_err ctx "telemetry on closed pool" (Pool.telemetry pool)
      ignore;
    let* dummy_db = Db.connect "sqlite://:memory:" in
    Test_runner.assert_err ctx "release on closed pool"
      (Pool.release pool dummy_db) ignore;
    let* () = Db.close dummy_db in
    Ok ()
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "pool flow" res ignore

(** Exercises {!Tx} phantom-typed transactions, rollback-on-error, and nested savepoints.
    @param ctx Test assertion context.
    @return [()]. *)
let test_transactions_and_savepoints ctx =
  let res =
    Db.with_connection "sqlite://:memory:" (fun db ->
        let* () =
          Db.exec db "CREATE TABLE ledger (id INTEGER PRIMARY KEY, amt INT);"
        in
        (* Commit path via with_transaction + nested savepoints *)
        let* () =
          Tx.with_transaction db (fun tx ->
              let* () = Db.exec tx "INSERT INTO ledger (id, amt) VALUES (1, 100);" in
              (* Savepoint committed *)
              let* () =
                Tx.with_savepoint ~name:"sp_ok" tx (fun sp_tx ->
                    Db.exec sp_tx "INSERT INTO ledger (id, amt) VALUES (2, 200);")
              in
              (* Savepoint rolled back on Error *)
              let sp_err =
                Tx.with_savepoint ~name:"sp_fail" tx (fun sp_tx ->
                    let* () =
                      Db.exec sp_tx "INSERT INTO ledger (id, amt) VALUES (3, 300);"
                    in
                    fail Error.Validation "abort inner savepoint")
              in
              Test_runner.assert_err ctx "sp_fail rolled back" sp_err ignore;
              Ok ())
        in
        (* Outer rollback on Error *)
        let outer_err =
          Tx.with_transaction db (fun tx ->
              let* () =
                Db.exec tx "INSERT INTO ledger (id, amt) VALUES (4, 400);"
              in
              fail Error.Constraint "abort outer tx")
        in
        Test_runner.assert_err ctx "outer_err rolled back" outer_err ignore;

        (* Explicit begin_ / savepoint / rollback_to_savepoint / release / rollback *)
        let* tx2 = Tx.begin_ db in
        let* () = Tx.savepoint ~name:"manual_sp" tx2 in
        let* () =
          Db.exec tx2 "INSERT INTO ledger (id, amt) VALUES (5, 500);"
        in
        let* () = Tx.rollback_to_savepoint ~name:"manual_sp" tx2 in
        let* () = Tx.release_savepoint ~name:"manual_sp" tx2 in
        let* () = Tx.rollback tx2 in

        (* Verify only rows 1 and 2 survived *)
        let+ rows =
          Stmt.query_all db "SELECT id FROM ledger ORDER BY id ASC"
            Stmt.Param_spec.empty () (Stmt.Decoder.col_int 0)
        in
        Test_runner.assert_int_eq ctx "two committed rows" 2 (List.length rows))
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "tx flow" res ignore

(** Suite entrypoint for `test_db_pool_tx`. *)
let () =
  Stdlib.exit
    (Test_runner.run_suite "db_pool_tx"
       [
         { name = "db_lifecycle_and_features"; fn = test_db_lifecycle_and_features };
         { name = "pool_lifecycle"; fn = test_pool_lifecycle };
         { name = "transactions_and_savepoints"; fn = test_transactions_and_savepoints };
       ])
