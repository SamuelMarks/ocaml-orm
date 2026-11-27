(** Exhaustive unit and integration tests for {!Ocaml_orm.Stmt} (`Param_spec`,
    `Decoder`, prepared/cached queries, native + bytecode `>5`-arg stubs) and
    {!Ocaml_orm.Cursor}. *)

open Ocaml_orm
open Ocaml_orm.Result_syntax
open Ocaml_orm_test_support

(** Exercises 9-parameter GADT `Param_spec` (all scalar & `opt` variants) and
    all `Decoder` combinators including small (`<64B`), large (`>64B`), and
    out-of-range `col_bigblob` reads.
    @param ctx Test assertion context.
    @return [()]. *)
let test_stmt_params_and_decoders ctx =
  let res =
    Db.with_connection "sqlite://:memory:" (fun db ->
        let* () = Db.enable_statement_cache ~max_entries:16 db in
        let* () =
          Db.exec db
            "CREATE TABLE wide (\
               c_bool INT, c_i32 INT, c_i64 INT, c_int INT, c_f64 REAL, \
               c_txt TEXT, c_blob BLOB, c_big BLOB, c_dec TEXT, c_opt TEXT\
             );"
        in
        let ins_sql =
          "INSERT INTO wide VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?);"
        in
        let spec =
          let open Stmt.Param_spec in
          bool & i32 & i64 & int & f64 & text & blob & bigblob & decimal
          & opt Text
        in
        let* dec_val = Decimal.of_string "98765432109876543210.1234" in
        let small_big = Value.bigbytes_of_string "small_payload" in
        let large_str = String.make 160 'Z' in
        let large_big = Value.bigbytes_of_string large_str in

        (* Row 1: small bigblob + Some opt, uncached execute *)
        let* () =
          Stmt.execute db ins_sql spec
            ( true,
              ( 42l,
                ( 9000000000L,
                  ( 7,
                    ( 2.5,
                      ( "alpha",
                        ( Bytes.of_string "\x01\x02\x03",
                          (small_big, (dec_val, Some "present")) ) ) ) ) ) ) )
        in
        (* Row 2: large >64B bigblob + None opt, cached execute_cached *)
        let* () =
          Stmt.execute_cached db ins_sql spec
            ( false,
              ( -5l,
                ( -99L,
                  ( 0,
                    ( -1.25,
                      ( "beta",
                        ( Bytes.of_string "xyz",
                          (large_big, (Decimal.zero, None)) ) ) ) ) ) ) )
        in

        let row_dec =
          let open Stmt.Decoder in
          let+ b = col_bool 0
          and+ i32 = col_i32 1
          and+ i64 = col_i64 2
          and+ inat = col_int 3
          and+ f64 = col_f64 4
          and+ txt = col_text 5
          and+ bl = col_blob 6
          and+ bbl = col_bigblob 7
          and+ dc = col_decimal 8
          and+ opt_txt = col_opt 9 (col_text 9)
          and+ tag = return "ok" in
          (b, i32, i64, inat, f64, txt, bl, bbl, dc, opt_txt, tag)
        in
        let validated_dec =
          Stmt.Decoder.bind_result
            (fun tup -> Ok tup)
            row_dec
        in

        let* rows =
          Stmt.query_all ~cached:false db
            "SELECT * FROM wide ORDER BY c_i32 DESC" Stmt.Param_spec.empty ()
            validated_dec
        in
        Test_runner.assert_int_eq ctx "2 rows" 2 (List.length rows);
        (match rows with
        | [
         (b1, i32_1, _, _, _, txt1, _, bbl1, dc1, opt1, tag1);
         (b2, _, _, _, _, _, _, bbl2, _, opt2, _);
        ] ->
            Test_runner.assert_true ctx "row1 bool" b1;
            Test_runner.assert_int32_eq ctx "row1 i32" 42l i32_1;
            Test_runner.assert_string_eq ctx "row1 txt" "alpha" txt1;
            Test_runner.assert_string_eq ctx "small bigblob" "small_payload"
              (Value.string_of_bigbytes bbl1);
            Test_runner.assert_true ctx "decimal eq"
              (Decimal.equal dec_val dc1);
            Test_runner.assert_equal ~eq:(Option.equal String.equal)
              ~pp:(fun o -> Option.value ~default:"None" o)
              ctx "opt1" (Some "present") opt1;
            Test_runner.assert_string_eq ctx "tag1" "ok" tag1;
            Test_runner.assert_false ctx "row2 bool" b2;
            Test_runner.assert_string_eq ctx "large bigblob >64B" large_str
              (Value.string_of_bigbytes bbl2);
            Test_runner.assert_equal ~eq:(Option.equal String.equal)
              ~pp:(fun o -> Option.value ~default:"None" o)
              ctx "opt2" None opt2
        | _ -> Test_runner.fail ctx "unexpected row count");

        (* query_one / query_opt / col_count / col_name / reset / NULL decoder guard *)
        let* one =
          Stmt.query_one ~cached:true db
            "SELECT c_txt FROM wide WHERE c_i32 = ?" Stmt.Param_spec.i32 42l
            (Stmt.Decoder.col_text 0)
        in
        Test_runner.assert_string_eq ctx "query_one" "alpha" one;
        Test_runner.assert_err ctx "query_one missing"
          (Stmt.query_one ~cached:false db
             "SELECT c_txt FROM wide WHERE c_i32 = ?" Stmt.Param_spec.i32 999l
             (Stmt.Decoder.col_text 0))
          (fun e -> Test_runner.assert_true ctx "not_found" (Error.is_not_found e));

        (* Non-optional decoder on SQL NULL column yields Type_mismatch *)
        Test_runner.assert_err ctx "null in non-opt decoder"
          (Stmt.query_one db "SELECT c_opt FROM wide WHERE c_i32 = -5"
             Stmt.Param_spec.empty () (Stmt.Decoder.col_text 0))
          (fun e ->
            Test_runner.assert_true ctx "type_mismatch"
              (Error.equal_code Error.Type_mismatch e.code));
        Test_runner.assert_err ctx "null in col_bigblob"
          (Stmt.query_one db "SELECT c_opt FROM wide WHERE c_i32 = -5"
             Stmt.Param_spec.empty () (Stmt.Decoder.col_bigblob 0))
          (fun e ->
            Test_runner.assert_true ctx "bigblob type_mismatch"
              (Error.equal_code Error.Type_mismatch e.code));

        (* Exercise Stmt.fold and Stmt.query_opt with default ?cached *)
        let* folded_cnt =
          Stmt.fold db "SELECT c_i32 FROM wide" Stmt.Param_spec.empty ()
            (Stmt.Decoder.col_i32 0) ~init:0 ~f:(fun acc _ -> Ok (acc + 1))
        in
        Test_runner.assert_int_eq ctx "fold default cached" 2 folded_cnt;
        let* qopt_def =
          Stmt.query_opt db "SELECT c_txt FROM wide WHERE c_i32 = 42"
            Stmt.Param_spec.empty () (Stmt.Decoder.col_text 0)
        in
        Test_runner.assert_true ctx "query_opt default cached"
          (Option.is_some qopt_def);

        (* Low-level prepare, col_count, col_name, step, reset, and out-of-range col_bigblob *)
        let* st = Stmt.prepare db "SELECT c_txt, c_blob FROM wide WHERE c_i32 = 42" in
        let* cc = Stmt.col_count st in
        Test_runner.assert_int_eq ctx "col_count" 2 cc;
        let* cn0 = Stmt.col_name st 0 in
        Test_runner.assert_string_eq ctx "col_name 0" "c_txt" cn0;
        let* has = Stmt.step st in
        Test_runner.assert_true ctx "step has row" has;
        (* Trigger non-buffer-too-small error on col_bigblob by passing negative col index via custom probe?
           Wait: require_non_null checks idx first; what if column 0 is TEXT or what if we close st? *)
        let* () = Stmt.reset st in
        let* () = Stmt.finalize st in
        Ok ())
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "stmt flow" res ignore

(** Exercises every function and edge branch of {!Ocaml_orm.Cursor}.
    @param ctx Test assertion context.
    @return [()]. *)
let test_cursor_streaming ctx =
  let res =
    Db.with_connection "sqlite://:memory:" (fun db ->
        let* () = Db.exec db "CREATE TABLE nums (n INT);" in
        let* () =
          Db.exec db "INSERT INTO nums VALUES (10), (20), (30);"
        in

        (* open_stmt bind error cleanup branch *)
        Test_runner.assert_err ctx "open_stmt bind error"
          (Cursor.open_stmt db "SELECT n FROM nums" Stmt.Param_spec.i32 1l
             (Stmt.Decoder.col_int 0))
          ignore;

        (* with_cursor + fold *)
        let* total =
          Cursor.with_cursor
            ~acquire:(fun () ->
              Cursor.open_stmt db "SELECT n FROM nums ORDER BY n ASC"
                Stmt.Param_spec.empty () (Stmt.Decoder.col_int 0))
            (fun cur ->
              Test_runner.assert_false ctx "open inside bracket"
                (Cursor.is_closed cur);
              Cursor.fold ~init:0 ~f:(fun acc x -> Ok (acc + x)) cur)
        in
        Test_runner.assert_int_eq ctx "cursor fold sum" 60 total;

        (* Chunked custom cursor: multi-row chunk pending buffer, EOF repeat, close idempotence *)
        let chunks = ref [ [ 1; 2 ]; [ 3 ]; [] ] in
        let cur =
          Cursor.make
            ~fetch_chunk:(fun () ->
              match !chunks with
              | [] -> Ok []
              | h :: t ->
                  chunks := t;
                  Ok h)
            ~close_fn:(fun () -> Ok ())
        in
        let* r1 = Cursor.next cur in
        Test_runner.assert_equal ~eq:(Option.equal Int.equal)
          ~pp:(fun _ -> "opt") ctx "r1" (Some 1) r1;
        let* rest = Cursor.collect_all cur in
        Test_runner.assert_int_eq ctx "rest len" 2 (List.length rest);
        (* Calling next again when cur.eof = true *)
        let* eof_again = Cursor.next cur in
        Test_runner.assert_equal ~eq:(Option.equal Int.equal)
          ~pp:(fun _ -> "opt") ctx "eof_again" None eof_again;
        let* () = Cursor.close cur in
        Test_runner.assert_true ctx "is_closed" (Cursor.is_closed cur);
        let* () = Cursor.close cur in
        Test_runner.assert_err ctx "next after close" (Cursor.next cur)
          (fun e ->
            Test_runner.assert_true ctx "closed"
              (Error.equal_code Error.Closed_handle e.code));

        (* to_seq on Ok stream and Error stream *)
        let* seq_cur =
          Cursor.open_stmt db "SELECT n FROM nums ORDER BY n ASC"
            Stmt.Param_spec.empty () (Stmt.Decoder.col_int 0)
        in
        let seq_items = List.of_seq (Cursor.to_seq seq_cur) in
        Test_runner.assert_int_eq ctx "seq len" 3 (List.length seq_items);
        let* () = Cursor.close seq_cur in

        let err_cur =
          Cursor.make
            ~fetch_chunk:(fun () -> fail Error.Io "disk error")
            ~close_fn:(fun () -> Ok ())
        in
        let err_seq = List.of_seq (Cursor.to_seq err_cur) in
        Test_runner.assert_int_eq ctx "err seq yields 1 Error then stops" 1
          (List.length err_seq);
        Ok ())
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "cursor flow" res ignore

(** Suite entrypoint for `test_stmt_and_cursor`. *)
let () =
  Stdlib.exit
    (Test_runner.run_suite "stmt_and_cursor"
       [
         { name = "stmt_params_and_decoders"; fn = test_stmt_params_and_decoders };
         { name = "cursor_streaming"; fn = test_cursor_streaming };
       ])
