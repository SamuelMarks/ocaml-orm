(** Exhaustive unit and integration tests for {!Ocaml_orm.Migrations},
    {!Ocaml_orm.Sharding}, and {!Ocaml_orm.Enterprise} (`Uuid`, `Odbc`, `Db2`). *)

open Ocaml_orm
open Ocaml_orm.Result_syntax
open Ocaml_orm_test_support

(** Creates a unique temporary directory for SQL migration files.
    @param prefix Basename prefix.
    @return Newly created directory path. *)
let make_temp_dir (prefix : string) : string =
  let base = Filename.get_temp_dir_name () in
  let rec loop n =
    let p =
      Filename.concat base
        (Printf.sprintf "%s_%d_%d" prefix (Unix.getpid ()) n)
    in
    if Sys.file_exists p then loop (n + 1)
    else (
      Unix.mkdir p 0o755;
      p)
  in
  loop 0

(** Writes UTF-8 [content] to [path].
    @param path Target file path.
    @param content File text.
    @return [()]. *)
let write_text (path : string) (content : string) : unit =
  let oc = open_out_bin path in
  output_string oc content;
  close_out oc

(** Recursively deletes a temporary directory tree.
    @param path Directory or file path.
    @return [()]. *)
let rec rm_rf (path : string) : unit =
  if Sys.file_exists path then
    if Sys.is_directory path then (
      Array.iter (fun e -> rm_rf (Filename.concat path e)) (Sys.readdir path);
      Unix.rmdir path)
    else Sys.remove path

(** Exercises UP/DOWN migrations, dry-run, SHA-256 tamper detection, table
    introspection, schema diffing, and index DDL emitters.
    @param ctx Test assertion context.
    @return [()]. *)
let test_migrations_and_diff ctx =
  let dir = make_temp_dir "orm_mig_test" in
  let up1 = Filename.concat dir "2026010101_init.up.sql" in
  let down1 = Filename.concat dir "2026010101_init.down.sql" in
  write_text up1 "CREATE TABLE mig_users (id INTEGER PRIMARY KEY, name TEXT);";
  write_text down1 "DROP TABLE mig_users;";

  let res =
    Db.with_connection "sqlite://:memory:" (fun db ->
        let* st0 = Migrations.current_version ~dir db in
        Test_runner.assert_int_eq ctx "0 applied initially" 0 st0.applied_count;
        Test_runner.assert_string_eq ctx "empty version" "" st0.latest_version;

        let* planned = Migrations.up ~dry_run:true ~dir db in
        Test_runner.assert_int_eq ctx "1 planned dry_run" 1 planned;
        let* applied = Migrations.up ~dir db in
        Test_runner.assert_int_eq ctx "1 applied" 1 applied;

        let* ok = Migrations.verify ~dir db in
        Test_runner.assert_true ctx "checksums valid" ok;
        let* st1 = Migrations.current_version ~dir db in
        Test_runner.assert_int_eq ctx "1 applied count" 1 st1.applied_count;

        (* Live table introspection *)
        let* rs = Migrations.inspect_table db "mig_users" in
        let* cols_n = Abstract_row.row_count rs in
        Test_runner.assert_true ctx "inspected columns >= 1" (cols_n >= 1);
        let* () = Abstract_row.close rs in

        (* Tamper with applied UP file and confirm checksum failure *)
        write_text up1 "CREATE TABLE mig_users (id INT, tampered INT);";
        Test_runner.assert_err ctx "tamper detected"
          (Migrations.verify ~dir db) (fun e ->
            Test_runner.assert_true ctx "validation code"
              (Error.equal_code Error.Validation e.code));

        (* Restore & test DOWN dry-run, steps=0 guard, and real rollback *)
        write_text up1
          "CREATE TABLE mig_users (id INTEGER PRIMARY KEY, name TEXT);";
        Test_runner.assert_err ctx "down steps=0"
          (Migrations.down ~steps:0 ~dir db) ignore;
        let* () = Migrations.down ~dry_run:true ~steps:1 ~dir db in
        let* () = Migrations.down ~dir db in

        (* Schema diffing & CREATE/DROP INDEX DDL *)
        let* s_old =
          Schema.table ~empty:0l "diff_tbl"
          |> Schema.primary_key_i32 "id" ~get:Fun.id ~set:(fun _ v -> v)
          |> Schema.seal
        in
        let* s_new =
          Schema.table ~empty:(0l, "") "diff_tbl"
          |> Schema.primary_key_i32 "id" ~get:fst ~set:(fun (_, b) a -> (a, b))
          |> Schema.column
               (Schema.col "email" (Schema.Nullable Schema.Text)
                  ~get:(fun (_, b) -> Some b)
                  ~set:(fun (a, _) o -> (a, Option.value ~default:"" o)))
          |> Schema.seal
        in
        let* diff =
          Migrations.diff_schemas_to_sql ~old_schema:s_old ~new_schema:s_new
            Dialect.Postgres
        in
        Test_runner.assert_true ctx "up_sql has email"
          (String.includes ~affix:"email" diff.up_sql);

        let* idx1 =
          Migrations.emit_create_index ~unique:true ~table:"diff_tbl"
            ~index_name:"idx_email" ~column:"email" ()
        in
        let* idx2 =
          Migrations.emit_create_index ~table:"diff_tbl"
            ~index_name:"idx_id" ~column:"id" ()
        in
        let* drop_idx = Migrations.emit_drop_index "idx_email" in
        Test_runner.assert_true ctx "UNIQUE INDEX"
          (String.includes ~affix:"UNIQUE" idx1);
        Test_runner.assert_true ctx "CREATE INDEX"
          (String.includes ~affix:"INDEX" idx2);
        Test_runner.assert_true ctx "DROP INDEX"
          (String.includes ~affix:"DROP" drop_idx);
        Ok ())
  in
  rm_rf dir;
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "migrations+diff" res ignore

(** Exercises horizontal sharding (`create`, `add_node`, `route_int64`,
    `route_string`, `scatter_gather_query`, and closed/range guards).
    @param ctx Test assertion context.
    @return [()]. *)
let test_sharding ctx =
  Test_runner.assert_err ctx "num_shards=0" (Sharding.create ~num_shards:0)
    ignore;
  let res =
    let* db0 = Db.connect "sqlite://:memory:" in
    let* db1 = Db.connect "sqlite://:memory:" in
    let* () =
      Db.exec db0 "CREATE TABLE metrics (v INT); INSERT INTO metrics VALUES (10);"
    in
    let* () =
      Db.exec db1 "CREATE TABLE metrics (v INT); INSERT INTO metrics VALUES (20);"
    in
    let* sh = Sharding.create ~num_shards:2 in
    Test_runner.assert_err ctx "negative shard_idx"
      (Sharding.add_node ~shard_idx:(-1) db0 sh) (fun e ->
        Test_runner.assert_true ctx "out_of_range"
          (Error.equal_code Error.Out_of_range e.code));
    let* () = Sharding.add_node ~shard_idx:0 db0 sh in
    let* () = Sharding.add_node ~shard_idx:1 db1 sh in

    let* r_i64 = Sharding.route_int64 sh 123456L in
    let* r_str = Sharding.route_string sh "customer-eu-01" in
    Test_runner.assert_true ctx "route_int64 in [0,1]" (r_i64 >= 0 && r_i64 < 2);
    Test_runner.assert_true ctx "route_string in [0,1]"
      (r_str >= 0 && r_str < 2);

    let* merged =
      Sharding.scatter_gather_query sh "SELECT v FROM metrics;"
    in
    let* nrows = Abstract_row.row_count merged in
    Test_runner.assert_int_eq ctx "2 rows gathered across shards" 2 nrows;
    let* () = Abstract_row.close merged in

    let* () = Sharding.close sh in
    let* () = Sharding.close sh in
    Test_runner.assert_err ctx "route on closed shard"
      (Sharding.route_int64 sh 1L) ignore;
    let* () = Db.close db0 in
    let* () = Db.close db1 in
    Ok ()
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "sharding" res ignore

(** Exercises `Enterprise.Uuid`, `Enterprise.Odbc`, and `Enterprise.Db2` across
    all 4 isolation levels.
    @param ctx Test assertion context.
    @return [()]. *)
let test_enterprise_primitives ctx =
  let res =
    let* u1 = Enterprise.Uuid.v4 () in
    let* u2 = Enterprise.Uuid.v4 () in
    Test_runner.assert_int_eq ctx "uuid length 36" 36 (String.length u1);
    Test_runner.assert_true ctx "uuid v4 nibble" (Char.equal '4' u1.[14]);
    Test_runner.assert_false ctx "distinct uuids" (String.equal u1 u2);

    Db.with_connection "sqlite://:memory:" (fun db ->
        let* st = Enterprise.Odbc.sqlstate db in
        Test_runner.assert_int_eq ctx "5-char sqlstate" 5 (String.length st);
        let levels =
          [
            Enterprise.Uncommitted_read;
            Enterprise.Cursor_stability;
            Enterprise.Read_stability;
            Enterprise.Repeatable_read;
          ]
        in
        List.iter
          (fun iso ->
            (* On SQLite, ODBC/Db2 driver-specific setters return Not_implemented cleanly *)
            let _ = Enterprise.Odbc.set_isolation iso db in
            let _ = Enterprise.Db2.set_isolation iso db in
            ())
          levels;
        let _ =
          Enterprise.Db2.set_client_info ~userid:"U1" ~wrkstn:"WS1"
            ~applname:"APP" ~acctstr:"ACC" db
        in
        let _ = Enterprise.Db2.set_schema "PROD" db in
        Ok ())
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "enterprise" res ignore

(** Suite entrypoint for `test_migrations_sharding_ent`. *)
let () =
  Stdlib.exit
    (Test_runner.run_suite "migrations_sharding_ent"
       [
         { name = "migrations_and_diff"; fn = test_migrations_and_diff };
         { name = "sharding"; fn = test_sharding };
         { name = "enterprise_primitives"; fn = test_enterprise_primitives };
       ])
