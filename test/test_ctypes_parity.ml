(** Parity and 100% coverage tests for the optional {!Ocaml_orm_ctypes}
    dynamic FFI package against `libocaml_orm_c`. *)

open Ocaml_orm
open Ocaml_orm_test_support

(** Exercises `_open_lib` dynamic loader fallbacks and all enum codec modules
    in {!Ocaml_orm_ctypes}.
    @param ctx Test assertion context.
    @return [()]. *)
let test_ctypes_loader_and_enums ctx =
  let module C = Ocaml_orm_ctypes in
  (* Exercise `_open_lib` with empty env, non-existent candidate, and valid dylib path. *)
  let raw_dylib_path =
    match Sys.getenv_opt "OCAML_ORM_DYLIB_TEST_PATH" with
    | Some p when String.length p > 0 -> p
    | _ ->
        let candidates =
          [
            "../../../build/lib/libocaml_orm_c.dylib";
            "../../../build/lib/libocaml_orm_c.so";
            "../../../build/bin/libocaml_orm_c.dll";
            "../../../build/bin/ocaml_orm_c.dll";
          ]
        in
        Option.value ~default:"../../../build/lib/libocaml_orm_c.dylib"
          (List.find_opt Sys.file_exists candidates)
  in
  let dylib_path =
    if Sys.win32 then
      String.map (fun c -> if c = '/' then '\\' else c) raw_dylib_path
    else raw_dylib_path
  in
  Unix.putenv "OCAML_ORM_C_LIB_PATH" "";
  Unix.putenv "OCAML_ORM_LIB_PATH" "";
  ignore (C._open_lib ());
  Unix.putenv "OCAML_ORM_C_LIB_PATH" "/nonexistent_ocaml_orm_c_test.dylib";
  ignore (C._open_lib ());
  Unix.putenv "OCAML_ORM_C_LIB_PATH" "";
  Unix.putenv "OCAML_ORM_LIB_PATH" dylib_path;
  ignore (C._open_lib ());

  for code = -1 to 38 do
    let e = C.Ocaml_orm_error.of_int code in
    Test_runner.assert_int_eq ctx "err enum roundtrip" code
      (C.Ocaml_orm_error.to_int e);
    ignore (C.Ocaml_orm_error.to_result e ());

    let ct = C.Ocaml_orm_col_type.of_int code in
    Test_runner.assert_int_eq ctx "col_type roundtrip" code
      (C.Ocaml_orm_col_type.to_int ct);
    ignore (C.Ocaml_orm_col_type.to_result ct ());

    let rk = C.Ocaml_orm_rel_kind.of_int code in
    Test_runner.assert_int_eq ctx "rel_kind roundtrip" code
      (C.Ocaml_orm_rel_kind.to_int rk);
    ignore (C.Ocaml_orm_rel_kind.to_result rk ());

    let dl = C.Ocaml_orm_dialect.of_int code in
    Test_runner.assert_int_eq ctx "dialect roundtrip" code
      (C.Ocaml_orm_dialect.to_int dl);
    ignore (C.Ocaml_orm_dialect.to_result dl ());

    let iso = C.Ocaml_orm_isolation.of_int code in
    Test_runner.assert_int_eq ctx "isolation roundtrip" code
      (C.Ocaml_orm_isolation.to_int iso);
    ignore (C.Ocaml_orm_isolation.to_result iso ());

    let rm = C.Ocaml_orm_round_mode.of_int code in
    Test_runner.assert_int_eq ctx "round_mode roundtrip" code
      (C.Ocaml_orm_round_mode.to_int rm);
    ignore (C.Ocaml_orm_round_mode.to_result rm ());

    let cp = C.Ocaml_orm_codepage.of_int code in
    Test_runner.assert_int_eq ctx "codepage roundtrip" code
      (C.Ocaml_orm_codepage.to_int cp);
    ignore (C.Ocaml_orm_codepage.to_result cp ());

    let cf = C.Ocaml_orm_cpy_format.of_int code in
    Test_runner.assert_int_eq ctx "cpy_format roundtrip" code
      (C.Ocaml_orm_cpy_format.to_int cf);
    ignore (C.Ocaml_orm_cpy_format.to_result cf ())
  done

(** Exercises all foreign wrapper entrypoints in {!Ocaml_orm_ctypes}, connection
    lifecycle parity, and error translation bridges (`to_orm_error`, `lift_result`).
    @param ctx Test assertion context.
    @return [()]. *)
let test_ctypes_foreign_parity ctx =
  let module C = Ocaml_orm_ctypes in
  let ver_res = C.lift_result (C.ocaml_orm_version ()) in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "ctypes version" ver_res
    (fun ctypes_ver_ptr ->
      let ctypes_ver =
        Ctypes.coerce (Ctypes.ptr Ctypes.char) Ctypes.string ctypes_ver_ptr
      in
      Test_runner.assert_ok ~pp_err:Error.to_string ctx "raw version"
        (Db.version ()) (fun raw_ver ->
          Test_runner.assert_string_eq ctx "version parity" raw_ver ctypes_ver));

  (* Live connection, SQL execution, error lifting, and disconnect via Ctypes *)
  let db_res = C.lift_result (C.ocaml_orm_connect "sqlite://:memory:") in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "ctypes connect" db_res
    (fun raw_db ->
      Test_runner.assert_ok ~pp_err:Error.to_string ctx "ctypes exec"
        (C.lift_result
           (C.ocaml_orm_exec_raw raw_db
              "CREATE TABLE ct (id INT); INSERT INTO ct VALUES (7);"))
        ignore;
      Test_runner.assert_err ctx "ctypes sql error lifted"
        (C.lift_result (C.ocaml_orm_exec_raw raw_db "INVALID SQL SYNTAX;"))
        (fun e ->
          Test_runner.assert_true ctx "sql code"
            (Error.equal_code Error.Sql e.code));
      Test_runner.assert_ok ~pp_err:Error.to_string ctx "ctypes disconnect"
        (C.lift_result (C.ocaml_orm_disconnect raw_db))
        ignore);

  let direct_err = C.to_orm_error `OCAML_ORM_ERROR_NOT_FOUND in
  Test_runner.assert_true ctx "to_orm_error not_found"
    (Error.is_not_found direct_err);

  (* Exercise every generated Ctypes entrypoint against NULL-safe C guards *)
  let z = Unsigned.Size_t.zero in
  let db0 = Ctypes.from_voidp C.ocaml_orm_db_t Ctypes.null in
  let pool0 = Ctypes.from_voidp C.ocaml_orm_pool_t Ctypes.null in
  let stmt0 = Ctypes.from_voidp C.ocaml_orm_stmt_t Ctypes.null in
  let iter0 = Ctypes.from_voidp C.ocaml_orm_iter_t Ctypes.null in
  let ast0 = Ctypes.from_voidp C.ocaml_orm_ast_t Ctypes.null in
  let rs0 = Ctypes.from_voidp C.ocaml_orm_rs_t Ctypes.null in
  let sch0 = Ctypes.from_voidp C.ocaml_orm_schema_t Ctypes.null in
  let rbuf0 = Ctypes.from_voidp C.ocaml_orm_row_buf_t Ctypes.null in
  let cpy0 = Ctypes.from_voidp C.ocaml_orm_copybook_t Ctypes.null in
  let mig0 = Ctypes.from_voidp C.ocaml_orm_migration_t Ctypes.null in
  let shd0 = Ctypes.from_voidp C.ocaml_orm_shard_t Ctypes.null in
  let bbytes0 = Ctypes.from_voidp C.ocaml_orm_bigbytes_t Ctypes.null in
  let dec0 = Ctypes.from_voidp C.ocaml_orm_decimal_pod_t Ctypes.null in
  let col_t = C.Ocaml_orm_col_type.of_int 0 in
  let rel_k = C.Ocaml_orm_rel_kind.of_int 0 in
  let dial = C.Ocaml_orm_dialect.of_int 0 in
  let iso = C.Ocaml_orm_isolation.of_int 0 in
  let rnd = C.Ocaml_orm_round_mode.of_int 0 in
  let cp = C.Ocaml_orm_codepage.of_int 0 in
  let cfmt = C.Ocaml_orm_cpy_format.of_int 0 in

  ignore (C.ocaml_orm_error_to_string `OCAML_ORM_OK);
  ignore (C.ocaml_orm_error_from_c_orm 0l);
  ignore (C.ocaml_orm_test_set_fail_alloc_at 0l);
  ignore (C.ocaml_orm_test_reset_alloc ());
  ignore (C.ocaml_orm_db_is_open db0);
  ignore (C.ocaml_orm_last_insert_rowid db0);
  ignore (C.ocaml_orm_escape_string db0 "");
  ignore (C.ocaml_orm_last_error db0);
  ignore (C.ocaml_orm_last_trace db0);
  ignore (C.ocaml_orm_enable_stmt_cache db0 z);
  ignore (C.ocaml_orm_disable_stmt_cache db0);
  ignore (C.ocaml_orm_session_enable_identity_map db0);
  ignore (C.ocaml_orm_session_sync db0);
  ignore (C.ocaml_orm_set_timezone db0 0l "");
  ignore (C.ocaml_orm_get_timezone db0);
  ignore (C.ocaml_orm_set_slow_query_ms db0 0l);

  ignore (C.ocaml_orm_pool_create "" 0l 0l 0l);
  ignore (C.ocaml_orm_pool_acquire pool0);
  ignore (C.ocaml_orm_pool_release pool0 db0);
  ignore (C.ocaml_orm_pool_telemetry pool0);
  ignore (C.ocaml_orm_pool_destroy pool0);

  ignore (C.ocaml_orm_tx_begin db0);
  ignore (C.ocaml_orm_tx_commit db0);
  ignore (C.ocaml_orm_tx_rollback db0);
  ignore (C.ocaml_orm_tx_savepoint db0 "");
  ignore (C.ocaml_orm_tx_release_savepoint db0 "");
  ignore (C.ocaml_orm_tx_rollback_to_savepoint db0 "");

  ignore (C.ocaml_orm_stmt_prepare db0 "");
  ignore (C.ocaml_orm_stmt_prepare_cached db0 "");
  ignore (C.ocaml_orm_stmt_step stmt0);
  ignore (C.ocaml_orm_stmt_reset stmt0);
  ignore (C.ocaml_orm_stmt_finalize stmt0);
  ignore (C.ocaml_orm_stmt_bind_null stmt0 1l);
  ignore (C.ocaml_orm_stmt_bind_bool stmt0 1l 0l);
  ignore (C.ocaml_orm_stmt_bind_i32 stmt0 1l 0l);
  ignore (C.ocaml_orm_stmt_bind_i64 stmt0 1l 0L);
  ignore (C.ocaml_orm_stmt_bind_f64 stmt0 1l 0.0);
  ignore (C.ocaml_orm_stmt_bind_text stmt0 1l "" z);
  ignore (C.ocaml_orm_stmt_bind_blob stmt0 1l "" z);
  ignore (C.ocaml_orm_stmt_bind_bigblob stmt0 1l bbytes0 z);
  ignore (C.ocaml_orm_stmt_bind_decimal stmt0 1l dec0);
  ignore (C.ocaml_orm_stmt_col_count stmt0);
  ignore (C.ocaml_orm_stmt_col_name stmt0 0l);
  ignore (C.ocaml_orm_stmt_col_is_null stmt0 0l);
  ignore (C.ocaml_orm_stmt_col_bool stmt0 0l);
  ignore (C.ocaml_orm_stmt_col_i32 stmt0 0l);
  ignore (C.ocaml_orm_stmt_col_i64 stmt0 0l);
  ignore (C.ocaml_orm_stmt_col_f64 stmt0 0l);
  ignore (C.ocaml_orm_stmt_col_text stmt0 0l);
  ignore (C.ocaml_orm_stmt_col_blob stmt0 0l);
  ignore (C.ocaml_orm_stmt_col_bigblob_into stmt0 0l bbytes0 z);
  ignore (C.ocaml_orm_stmt_col_decimal stmt0 0l);

  ignore (C.ocaml_orm_schema_new "");
  ignore (C.ocaml_orm_schema_add_col sch0 "" col_t 0l 0l 0l 0l 0l);
  ignore (C.ocaml_orm_schema_set_version_col sch0 0l);
  ignore (C.ocaml_orm_schema_add_relation sch0 "" rel_k sch0 "" "" "" "" "");
  ignore (C.ocaml_orm_schema_seal sch0);
  ignore (C.ocaml_orm_schema_free sch0);
  ignore (C.ocaml_orm_row_buf_new sch0 z);
  ignore (C.ocaml_orm_row_buf_count rbuf0);
  ignore (C.ocaml_orm_row_buf_free rbuf0);
  ignore (C.ocaml_orm_row_buf_set_null rbuf0 z 0l);
  ignore (C.ocaml_orm_row_buf_set_bool rbuf0 z 0l 0l);
  ignore (C.ocaml_orm_row_buf_set_i32 rbuf0 z 0l 0l);
  ignore (C.ocaml_orm_row_buf_set_i64 rbuf0 z 0l 0L);
  ignore (C.ocaml_orm_row_buf_set_f64 rbuf0 z 0l 0.0);
  ignore (C.ocaml_orm_row_buf_set_text rbuf0 z 0l "");
  ignore (C.ocaml_orm_row_buf_set_blob rbuf0 z 0l "" z);
  ignore (C.ocaml_orm_row_buf_set_decimal rbuf0 z 0l dec0);
  ignore (C.ocaml_orm_row_buf_is_null rbuf0 z 0l);
  ignore (C.ocaml_orm_row_buf_get_bool rbuf0 z 0l);
  ignore (C.ocaml_orm_row_buf_get_i32 rbuf0 z 0l);
  ignore (C.ocaml_orm_row_buf_get_i64 rbuf0 z 0l);
  ignore (C.ocaml_orm_row_buf_get_f64 rbuf0 z 0l);
  ignore (C.ocaml_orm_row_buf_get_text rbuf0 z 0l);
  ignore (C.ocaml_orm_row_buf_get_blob rbuf0 z 0l);
  ignore (C.ocaml_orm_row_buf_get_decimal rbuf0 z 0l);

  ignore (C.ocaml_orm_schema_emit_create_table_sql sch0 dial);
  ignore (C.ocaml_orm_schema_create_table db0 sch0 dial);
  ignore (C.ocaml_orm_schema_validate sch0 rbuf0);
  ignore (C.ocaml_orm_schema_insert db0 sch0 rbuf0);
  ignore (C.ocaml_orm_schema_insert_batch db0 sch0 rbuf0 z);
  ignore (C.ocaml_orm_schema_save db0 sch0 rbuf0);
  ignore (C.ocaml_orm_schema_upsert db0 sch0 rbuf0);
  ignore (C.ocaml_orm_schema_upsert_batch db0 sch0 rbuf0 z);
  ignore (C.ocaml_orm_schema_find_by_i32 db0 sch0 0l);
  ignore (C.ocaml_orm_schema_find_by_str db0 sch0 "");
  ignore (C.ocaml_orm_schema_find_by_decimal db0 sch0 dec0);
  ignore (C.ocaml_orm_schema_find_by_composite db0 sch0 rbuf0);
  ignore (C.ocaml_orm_schema_find_for_update_i32 db0 sch0 0l);
  ignore (C.ocaml_orm_schema_find_for_update_str db0 sch0 "");
  ignore (C.ocaml_orm_schema_exists_i32 db0 sch0 0l);
  ignore (C.ocaml_orm_schema_exists_str db0 sch0 "");
  ignore (C.ocaml_orm_schema_find_all db0 sch0);
  ignore (C.ocaml_orm_schema_iter_open db0 sch0 "" z);
  ignore (C.ocaml_orm_schema_iter_next iter0);
  ignore (C.ocaml_orm_schema_iter_close iter0);
  ignore (C.ocaml_orm_schema_update db0 sch0 rbuf0);
  ignore (C.ocaml_orm_schema_update_partial db0 sch0 rbuf0 "");
  ignore (C.ocaml_orm_schema_update_optimistic db0 sch0 rbuf0);
  ignore (C.ocaml_orm_schema_update_batch db0 sch0 rbuf0 z);
  ignore (C.ocaml_orm_schema_update_by_composite db0 sch0 rbuf0);
  ignore (C.ocaml_orm_schema_delete_by_i32 db0 sch0 0l);
  ignore (C.ocaml_orm_schema_delete_by_str db0 sch0 "");
  ignore (C.ocaml_orm_schema_delete_by_composite db0 sch0 rbuf0);
  ignore (C.ocaml_orm_schema_delete_batch db0 sch0 rbuf0 z);
  ignore (C.ocaml_orm_schema_delete_all db0 sch0);
  ignore (C.ocaml_orm_schema_find_with_relation_i32 db0 sch0 0l "");
  ignore (C.ocaml_orm_schema_lazy_load_paginated db0 sch0 rbuf0 "" z z);
  ignore (C.ocaml_orm_schema_to_json sch0 rbuf0 z);
  ignore (C.ocaml_orm_schema_from_json sch0 "");

  ignore (C.ocaml_orm_query_abstract db0 "");
  ignore (C.ocaml_orm_rs_row_count rs0);
  ignore (C.ocaml_orm_rs_col_count rs0 z);
  ignore (C.ocaml_orm_rs_col_name rs0 z z);
  ignore (C.ocaml_orm_rs_col_type rs0 z z);
  ignore (C.ocaml_orm_rs_is_null rs0 z z);
  ignore (C.ocaml_orm_rs_get_bool rs0 z z);
  ignore (C.ocaml_orm_rs_get_i32 rs0 z z);
  ignore (C.ocaml_orm_rs_get_i64 rs0 z z);
  ignore (C.ocaml_orm_rs_get_f64 rs0 z z);
  ignore (C.ocaml_orm_rs_get_text rs0 z z);
  ignore (C.ocaml_orm_rs_get_blob rs0 z z);
  ignore (C.ocaml_orm_rs_get_decimal rs0 z z);
  ignore (C.ocaml_orm_rs_to_json rs0);
  ignore (C.ocaml_orm_rs_from_json "");
  ignore (C.ocaml_orm_rs_free rs0);

  ignore (C.ocaml_orm_ast_new_select "" "");
  ignore (C.ocaml_orm_ast_new_insert "");
  ignore (C.ocaml_orm_ast_new_update "");
  ignore (C.ocaml_orm_ast_new_delete "");
  ignore (C.ocaml_orm_ast_new_upsert sch0);
  ignore (C.ocaml_orm_ast_set_distinct ast0);
  ignore (C.ocaml_orm_ast_add_column ast0 "");
  ignore (C.ocaml_orm_ast_add_func_col ast0 "" "" "");
  ignore (C.ocaml_orm_ast_add_cast_col ast0 "" "" "");
  ignore (C.ocaml_orm_ast_add_window_col ast0 "" "" "" "");
  ignore (C.ocaml_orm_ast_where_cmp ast0 0l "" "" "" 0l);
  ignore (C.ocaml_orm_ast_where_cmp_decimal ast0 0l "" "" dec0);
  ignore (C.ocaml_orm_ast_where_between_i64 ast0 0l "" 0L 0L);
  ignore (C.ocaml_orm_ast_where_is_null ast0 0l "" 0l);
  ignore (C.ocaml_orm_ast_where_in_csv ast0 0l "" "");
  ignore (C.ocaml_orm_ast_where_exists ast0 0l ast0 0l);
  ignore (C.ocaml_orm_ast_where_raw ast0 0l "");
  ignore (C.ocaml_orm_ast_add_join ast0 "" "" "" "");
  ignore (C.ocaml_orm_ast_add_group_by ast0 "");
  ignore (C.ocaml_orm_ast_set_having ast0 "");
  ignore (C.ocaml_orm_ast_add_order_by ast0 "" 0l);
  ignore (C.ocaml_orm_ast_set_limit_offset ast0 0L 0L);
  ignore (C.ocaml_orm_ast_add_cte ast0 "" ast0);
  ignore (C.ocaml_orm_ast_add_union ast0 ast0 0l);
  ignore (C.ocaml_orm_ast_assign ast0 "" "" 0l);
  ignore (C.ocaml_orm_ast_assign_decimal ast0 "" dec0);
  ignore (C.ocaml_orm_ast_set_for_update ast0 0l);
  ignore (C.ocaml_orm_ast_set_db2_isolation ast0 iso);
  ignore (C.ocaml_orm_ast_add_returning ast0 "");
  ignore (C.ocaml_orm_ast_to_sql ast0 dial);
  ignore (C.ocaml_orm_ast_exec db0 ast0);
  ignore (C.ocaml_orm_ast_free ast0);

  ignore (C.ocaml_orm_dec_from_str "");
  ignore (C.ocaml_orm_dec_to_str dec0);
  ignore (C.ocaml_orm_dec_from_i64 0L);
  ignore (C.ocaml_orm_dec_to_i64 dec0 rnd);
  ignore (C.ocaml_orm_dec_add dec0 dec0);
  ignore (C.ocaml_orm_dec_sub dec0 dec0);
  ignore (C.ocaml_orm_dec_mul dec0 dec0 0l rnd);
  ignore (C.ocaml_orm_dec_div dec0 dec0 0l rnd);
  ignore (C.ocaml_orm_dec_cmp dec0 dec0);
  ignore (C.ocaml_orm_dec_rescale dec0 0l 0l rnd);
  ignore (C.ocaml_orm_dec_to_comp3 dec0 0l 0l 0l);
  ignore (C.ocaml_orm_dec_from_comp3 "" z 0l);
  ignore (C.ocaml_orm_dec_to_zoned dec0 0l 0l 0l 0l 0l 0l);
  ignore (C.ocaml_orm_dec_from_zoned "" z 0l 0l 0l 0l 0l);
  ignore (C.ocaml_orm_i64_to_comp 0L z 0l);
  ignore (C.ocaml_orm_i64_from_comp "" z 0l 0l);
  ignore (C.ocaml_orm_ebcdic_to_utf8 cp "" z);
  ignore (C.ocaml_orm_utf8_to_ebcdic cp "" z);
  ignore (C.ocaml_orm_format_alpha "" z cp 0l 0l);
  ignore (C.ocaml_orm_extract_alpha "" z cp 0l);
  ignore (C.ocaml_orm_utf8_to_utf16 "" z 0l);
  ignore (C.ocaml_orm_utf16_to_utf8 "" z 0l);

  ignore (C.ocaml_orm_cpy_parse_file "" cfmt);
  ignore (C.ocaml_orm_cpy_parse_str "" cfmt);
  ignore (C.ocaml_orm_cpy_get_info cpy0);
  ignore (C.ocaml_orm_cpy_get_field_info cpy0 z);
  ignore (C.ocaml_orm_cpy_emit_ddl cpy0 dial);
  ignore (C.ocaml_orm_sql_to_cpy "" cfmt 0l);
  ignore (C.ocaml_orm_cpy_validate_88 cpy0 "");
  ignore (C.ocaml_orm_cpy_pack_wire cpy0 "" cp 0l);
  ignore (C.ocaml_orm_cpy_unpack_wire cpy0 "" z cp 0l);
  ignore (C.ocaml_orm_cpy_crud_create_table db0 cpy0 dial);
  ignore (C.ocaml_orm_cpy_crud_insert db0 cpy0 "" z cp 0l);
  ignore (C.ocaml_orm_cpy_crud_upsert db0 cpy0 "" z cp 0l);
  ignore (C.ocaml_orm_cpy_crud_find_i32 db0 cpy0 0l cp 0l);
  ignore (C.ocaml_orm_cpy_crud_find_str db0 cpy0 "" cp 0l);
  ignore (C.ocaml_orm_cpy_crud_update db0 cpy0 "" z cp 0l);
  ignore (C.ocaml_orm_cpy_crud_delete_i32 db0 cpy0 0l);
  ignore (C.ocaml_orm_cpy_free cpy0);

  ignore (C.ocaml_orm_mig_init db0 "");
  ignore (C.ocaml_orm_mig_up mig0 0l);
  ignore (C.ocaml_orm_mig_down mig0 z 0l);
  ignore (C.ocaml_orm_mig_verify mig0);
  ignore (C.ocaml_orm_mig_version mig0);
  ignore (C.ocaml_orm_mig_free mig0);
  ignore (C.ocaml_orm_inspect_table db0 "");
  ignore (C.ocaml_orm_sql_parse_ddl_json "");
  ignore (C.ocaml_orm_schema_diff_sql sch0 sch0 dial);
  ignore (C.ocaml_orm_emit_create_index_sql "" "" "" 0l);
  ignore (C.ocaml_orm_emit_drop_index_sql "");
  ignore (C.ocaml_orm_shard_create z);
  ignore (C.ocaml_orm_shard_add_node shd0 z db0);
  ignore (C.ocaml_orm_shard_route_i64 shd0 0L);
  ignore (C.ocaml_orm_shard_route_str shd0 "");
  ignore (C.ocaml_orm_shard_scatter_gather_sql shd0 "");
  ignore (C.ocaml_orm_shard_free shd0);
  (match C.ocaml_orm_uuid_v4 () with
  | Ok p ->
      let u = Ctypes.coerce (Ctypes.ptr Ctypes.char) Ctypes.string p in
      Test_runner.assert_int_eq ctx "uuid v4 len" 36 (String.length u)
  | Error _ -> Test_runner.fail ctx "uuid_v4 failed");
  ignore (C.ocaml_orm_odbc_get_sqlstate db0);
  ignore (C.ocaml_orm_odbc_set_isolation db0 iso);
  ignore (C.ocaml_orm_db2_set_client_info db0 "" "" "" "");
  ignore (C.ocaml_orm_db2_set_schema db0 "");
  ignore (C.ocaml_orm_db2_set_isolation db0 iso)

(** Suite entrypoint for `test_ctypes_parity`. *)
let () =
  Stdlib.exit
    (Test_runner.run_suite "ctypes_parity"
       [
         { name = "ctypes_loader_and_enums"; fn = test_ctypes_loader_and_enums };
         { name = "ctypes_foreign_parity"; fn = test_ctypes_foreign_parity };
       ])
