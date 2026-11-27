(** Exhaustive unit and integration tests for {!Ocaml_orm.Ast} (across all 5 SQL
    dialects) and {!Ocaml_orm.Abstract_row}. *)

open Ocaml_orm
open Ocaml_orm.Result_syntax
open Ocaml_orm_test_support

(** Infix monadic bind alias for fluent `Ast` pipeline chaining in tests.
    @param r Upstream result.
    @param f Continuation applied on [Ok].
    @return Chained result. *)
let ( >>= ) (r : ('a, Error.t) result) (f : 'a -> ('b, Error.t) result) :
    ('b, Error.t) result =
  Result.bind r f

(** Exercises every {!Ast} builder, predicate, join, CTE, union, window, locking,
    Db2 isolation, returning, multi-dialect rendering, and validation/close guards.
    @param ctx Test assertion context.
    @return [()]. *)
let test_ast_all_nodes_and_dialects ctx =
  let res =
    let* dec_lim = Decimal.of_string "1000.50" in
    (* Subquery and CTE builders *)
    let* sub_q =
      let* q = Ast.select "audit_log" in
      Ast.columns [ "id" ] q >>= Ast.where_raw "audit_log.user_id = u.id"
    in
    let* cte_q =
      let* q = Ast.select "regions" in
      Ast.columns [ "id" ] q >>= Ast.eq_text ~col:"active" "Y"
    in
    let* union_branch =
      let* q = Ast.select "archived_users" in
      Ast.columns [ "u_id" ] q
    in

    (* Complex SELECT query exercising every predicate & clause *)
    let* sel =
      let* q = Ast.select ~alias:"u" "users" in
      Ast.distinct q
      >>= Ast.columns [ "u.id"; "u.name" ]
      >>= Ast.func_col ~alias:"cnt" ~func:"COUNT" ~arg:"*"
      >>= (fun q -> Ast.func_col ~func:"MAX" ~arg:"u.age" q)
      >>= Ast.cast_col ~alias:"id_txt" ~col:"u.id" ~target_type:"VARCHAR(32)"
      >>= (fun q -> Ast.cast_col ~col:"u.score" ~target_type:"INT" q)
      >>= Ast.window_over ~partition_by:"u.dept" ~order_by:"u.id DESC"
            ~alias:"rn" ~func_expr:"ROW_NUMBER()"
      >>= (fun q -> Ast.window_over ~func_expr:"COUNT(*)" q)
      >>= Ast.where_raw "1 = 1"
      >>= Ast.or_where_raw "0 = 1"
      >>= (fun q -> Ast.eq_text ~col:"u.role" "admin" q)
      >>= Ast.neq_text ~use_or:true ~col:"u.role" "banned"
      >>= (fun q -> Ast.neq_text ~col:"u.role" "guest" q)
      >>= (fun q -> Ast.like_text ~col:"u.name" "A%" q)
      >>= (fun q -> Ast.eq_i64 ~col:"u.org_id" 10L q)
      >>= (fun q -> Ast.neq_i64 ~col:"u.org_id" 99L q)
      >>= (fun q -> Ast.lt_i64 ~col:"u.age" 100L q)
      >>= (fun q -> Ast.lte_i64 ~col:"u.age" 99L q)
      >>= (fun q -> Ast.gt_i64 ~col:"u.age" 18L q)
      >>= Ast.gte_i64 ~use_or:true ~col:"u.age" 21L
      >>= (fun q -> Ast.gte_i64 ~col:"u.age" 16L q)
      >>= (fun q -> Ast.cmp_decimal ~op:">=" ~col:"u.credit" dec_lim q)
      >>= Ast.cmp_decimal ~use_or:true ~op:"=" ~col:"u.credit" dec_lim
      >>= (fun q -> Ast.between_i64 ~col:"u.tier" ~low:1L ~high:5L q)
      >>= Ast.between_i64 ~use_or:true ~col:"u.tier" ~low:2L ~high:4L
      >>= (fun q -> Ast.is_null ~negate:true "u.email" q)
      >>= (fun q -> Ast.is_null ~use_or:true "u.deleted_at" q)
      >>= (fun q -> Ast.in_i64 ~col:"u.dept_id" [ 1L; 2L; 3L ] q)
      >>= Ast.in_i64 ~use_or:true ~col:"u.dept_id" [ 4L ]
      >>= (fun q -> Ast.exists_subquery sub_q q)
      >>= Ast.exists_subquery ~use_or:true ~negate:true sub_q
      >>= Ast.join ~table:"depts" ~on_left:"u.dept_id" ~on_right:"depts.id"
      >>= Ast.left_join ~table:"profiles" ~on_left:"u.id"
            ~on_right:"profiles.uid"
      >>= Ast.group_by [ "u.id"; "u.name" ]
      >>= Ast.having "COUNT(*) > 0"
      >>= Ast.order_by ~desc:true "u.id"
      >>= (fun q -> Ast.order_by "u.name" q)
      >>= Ast.limit ~offset:5 25
      >>= Ast.with_cte ~alias:"active_regions" cte_q
      >>= (fun q -> Ast.for_update q)
    in

    (* Render across all 5 dialects *)
    let dialects =
      [ Dialect.Sqlite; Dialect.Postgres; Dialect.Mysql; Dialect.Db2; Dialect.Odbc ]
    in
    let* () =
      iter_list
        (fun d ->
          let+ sql = Ast.to_sql d sel in
          Test_runner.assert_true ctx
            ("rendered " ^ Dialect.to_string d)
            (String.length sql > 50))
        dialects
    in

    (* Db2 phantom specialization & all 4 isolation levels + limit without offset + union *)
    let check_iso iso expected =
      let* base_q = Ast.select "archived_users" >>= Ast.columns [ "u_id" ] in
      let db2_q : Dialect.db2 Ast.t = Ast.for_dialect base_q in
      let* _ = Ast.limit 10 db2_q in
      let* _ = Ast.for_update ~read_only:true db2_q in
      let* _ = Ast.with_db2_isolation iso db2_q in
      let* db2_sql = Ast.to_sql Dialect.Db2 db2_q in
      Test_runner.assert_true ctx ("db2 " ^ expected)
        (String.includes ~affix:expected db2_sql);
      Ast.close db2_q
    in
    let* () = check_iso Ast.Uncommitted_read "WITH UR" in
    let* () = check_iso Ast.Cursor_stability "WITH CS" in
    let* () = check_iso Ast.Read_stability "WITH RS" in
    let* () = check_iso Ast.Repeatable_read "WITH RR" in

    let* u1 = Ast.select "t1" >>= Ast.columns [ "id" ] in
    let* u2 = Ast.select "t2" >>= Ast.columns [ "id" ] in
    let* _ = Ast.union ~all:true u2 u1 in
    let* _ = Ast.union u2 u1 in

    (* INSERT, UPDATE, DELETE, UPSERT + RETURNING *)
    let* ins_q =
      let* q = Ast.insert "metrics" in
      Ast.set_i64 ~col:"id" 1L q
      >>= Ast.set_text ~col:"tag" "cpu"
      >>= Ast.set_bool ~col:"ok" true
      >>= Ast.set_bool ~col:"warn" false
      >>= Ast.set_decimal ~col:"val" dec_lim
      >>= Ast.set_null ~col:"extra"
      >>= Ast.returning [ "id"; "tag" ]
    in
    let* pg_ins = Ast.to_sql Dialect.Postgres ins_q in
    Test_runner.assert_true ctx "RETURNING"
      (String.includes ~affix:"RETURNING" pg_ins);

    let* upd_q =
      Ast.update "metrics"
      >>= Ast.set_text ~col:"tag" "mem"
      >>= (fun q -> Ast.eq_i64 ~col:"id" 1L q)
    in
    let* _ = Ast.to_sql Dialect.Sqlite upd_q in

    let* del_q =
      Ast.delete "metrics" >>= (fun q -> Ast.eq_i64 ~col:"id" 1L q)
    in
    let* _ = Ast.to_sql Dialect.Mysql del_q in

    (* RIGHT JOIN rendered for PostgreSQL *)
    let* rj_q =
      Ast.select "users"
      >>= Ast.right_join ~table:"teams" ~on_left:"users.team_id"
            ~on_right:"teams.id"
    in
    let* rj_pg = Ast.to_sql Dialect.Postgres rj_q in
    Test_runner.assert_true ctx "RIGHT JOIN"
      (String.includes ~affix:"RIGHT JOIN" rj_pg);
    let* () = Ast.close rj_q in

    let* kv_schema =
      Schema.table ~empty:(0l, "") "kv"
      |> Schema.primary_key_i32 "k" ~get:fst ~set:(fun (_, v) k -> (k, v))
      |> Schema.column
           (Schema.col "v" Schema.Text ~get:snd ~set:(fun (k, _) v -> (k, v)))
      |> Schema.seal
    in
    let* ups_q = Ast.upsert kv_schema in
    let* _ = Ast.to_sql Dialect.Sqlite ups_q in

    (* Validation guards on empty lists *)
    Test_runner.assert_err ctx "columns []" (Ast.columns [] sel) ignore;
    Test_runner.assert_err ctx "in_i64 []" (Ast.in_i64 ~col:"x" [] sel) ignore;
    Test_runner.assert_err ctx "group_by []" (Ast.group_by [] sel) ignore;
    Test_runner.assert_err ctx "returning []" (Ast.returning [] ins_q) ignore;

    (* Close idempotence and closed-handle guards *)
    let* () = Ast.close sel in
    let* () = Ast.close sel in
    Test_runner.assert_err ctx "to_sql on closed ast"
      (Ast.to_sql Dialect.Sqlite sel) (fun e ->
        Test_runner.assert_true ctx "closed"
          (Error.equal_code Error.Closed_handle e.code));
    let* () = Ast.close sub_q in
    let* () = Ast.close cte_q in
    let* () = Ast.close union_branch in
    let* () = Ast.close u1 in
    let* () = Ast.close u2 in
    let* () = Ast.close ins_q in
    let* () = Ast.close upd_q in
    let* () = Ast.close del_q in
    let* () = Ast.close ups_q in
    Ok ()
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "ast suite" res ignore

(** Exercises live `Ast.exec` and every accessor/branch in {!Abstract_row}.
    @param ctx Test assertion context.
    @return [()]. *)
let test_abstract_row_and_live_ast ctx =
  let res =
    Db.with_connection "sqlite://:memory:" (fun db ->
        let* () =
          Db.exec db
            "CREATE TABLE events (\
               id INT, flag INT, score REAL, title TEXT, raw BLOB, opt_txt TEXT\
             );"
        in
        let* () =
          Stmt.execute db "INSERT INTO events VALUES (1, 1, 9.5, 'launch', ?, NULL);"
            Stmt.Param_spec.blob (Bytes.of_string "\xDE\xAD")
        in
        let* () =
          Stmt.execute db "INSERT INTO events VALUES (2, 0, 4.25, 'sync', ?, 'ok');"
            Stmt.Param_spec.blob (Bytes.of_string "\xBE\xEF")
        in

        (* Live Ast.exec *)
        let* q =
          Ast.select "events"
          >>= Ast.columns [ "id"; "title" ]
          >>= Ast.order_by ~desc:false "id"
        in
        let* ast_rs = Ast.exec db q in
        let* () = Ast.close q in
        let* ast_cnt = Abstract_row.row_count ast_rs in
        Test_runner.assert_int_eq ctx "ast_rs row_count=2" 2 ast_cnt;
        let* () = Abstract_row.close ast_rs in

        (* Full Abstract_row.query preserving BLOB/Float/Int64/Text/Null *)
        let* rs =
          Abstract_row.query db "SELECT * FROM events ORDER BY id ASC;"
        in
        let _raw = Abstract_row.to_raw rs in
        let* cnt = Abstract_row.row_count rs in
        Test_runner.assert_int_eq ctx "row_count=2" 2 cnt;
        let* cols = Abstract_row.columns rs in
        Test_runner.assert_int_eq ctx "6 cols" 6 (List.length cols);

        let* b0 = Abstract_row.get_bool rs ~row_idx:0 ~col_idx:1 in
        let* b1 = Abstract_row.get_bool rs ~row_idx:1 ~col_idx:1 in
        Test_runner.assert_true ctx "b0" b0;
        Test_runner.assert_false ctx "b1" b1;
        let* i32 = Abstract_row.get_i32 rs ~row_idx:0 ~col_idx:0 in
        Test_runner.assert_int32_eq ctx "i32" 1l i32;
        let* i64 = Abstract_row.get_i64 rs ~row_idx:1 ~col_idx:0 in
        Test_runner.assert_int64_eq ctx "i64" 2L i64;
        let* flt = Abstract_row.get_float rs ~row_idx:0 ~col_idx:2 in
        Test_runner.assert_true ctx "flt" (Float.equal 9.5 flt);
        let* txt = Abstract_row.get_text rs ~row_idx:0 ~col_idx:3 in
        Test_runner.assert_string_eq ctx "txt" "launch" txt;
        let* blb = Abstract_row.get_blob rs ~row_idx:0 ~col_idx:4 in
        Test_runner.assert_bytes_eq ctx "blob" (Bytes.of_string "\xDE\xAD") blb;

        let* opt_none =
          Abstract_row.get_opt Abstract_row.get_text rs ~row_idx:0 ~col_idx:5
        in
        let* opt_some =
          Abstract_row.get_opt Abstract_row.get_text rs ~row_idx:1 ~col_idx:5
        in
        Test_runner.assert_true ctx "opt_none" (Option.is_none opt_none);
        Test_runner.assert_equal ~eq:(Option.equal String.equal)
          ~pp:(fun o -> Option.value ~default:"None" o)
          ctx "opt_some" (Some "ok") opt_some;

        (* Materialize dynamic Value.t list (Null, Int64, Float, Text, Blob) *)
        let* dyn_rows = Abstract_row.to_list rs in
        Test_runner.assert_int_eq ctx "dyn_rows=2" 2 (List.length dyn_rows);
        let* json_arr = Abstract_row.to_json rs in
        Test_runner.assert_true ctx "json array" (String.length json_arr > 10);
        let* () = Abstract_row.close rs in
        let* () = Abstract_row.close rs in
        Test_runner.assert_err ctx "row_count on closed rs"
          (Abstract_row.row_count rs) ignore;

        (* Empty 0-row result set columns = [] *)
        let* empty_rs =
          Abstract_row.query db "SELECT * FROM events WHERE id = 999;"
        in
        let* empty_cols = Abstract_row.columns empty_rs in
        Test_runner.assert_int_eq ctx "0-row cols=[]" 0
          (List.length empty_cols);
        let* () = Abstract_row.close empty_rs in

        (* Decimal cell via of_json / decimal-formatted text or Copybook/JSON *)
        let* j_rs =
          Abstract_row.of_json "{\"price\": 12.5, \"name\": \"bolt\", \"nil\": null}"
        in
        let* j_list = Abstract_row.to_list j_rs in
        Test_runner.assert_int_eq ctx "of_json 1 row" 1 (List.length j_list);
        (* Exercise get_decimal on numeric/string cell in abstract row *)
        let* d_rs = Abstract_row.of_json "{\"amt\": \"123.45\"}" in
        let* d_val = Abstract_row.get_decimal d_rs ~row_idx:0 ~col_idx:0 in
        let* d_exp = Decimal.of_string "123.45" in
        Test_runner.assert_true ctx "get_decimal" (Decimal.equal d_exp d_val);
        let* () = Abstract_row.close j_rs in
        let* () = Abstract_row.close d_rs in
        Ok ())
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "abstract_row suite" res ignore

(** Suite entrypoint for `test_ast_and_abstract`. *)
let () =
  Stdlib.exit
    (Test_runner.run_suite "ast_and_abstract"
       [
         { name = "ast_all_nodes_and_dialects"; fn = test_ast_all_nodes_and_dialects };
         { name = "abstract_row_and_live_ast"; fn = test_abstract_row_and_live_ast };
       ])
