(** Exhaustive unit and integration tests for 38-digit {!Ocaml_orm.Decimal},
    {!Ocaml_orm.Ebcdic} (`IBM037`/`1047`/`500`/`1140` & UTF-16), and mainframe
    COBOL {!Ocaml_orm.Copybook} (DDL, level-`88`, wire codecs, and wire CRUD). *)

open Ocaml_orm
open Ocaml_orm.Result_syntax
open Ocaml_orm_test_support

(** Creates an isolated temporary directory for `.cpy` file tests.
    @param prefix Basename prefix.
    @return Path to the newly created directory. *)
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

(** Recursively deletes a temporary directory tree.
    @param path File or directory path.
    @return [()]. *)
let rec rm_rf (path : string) : unit =
  if Sys.file_exists path then
    if Sys.is_directory path then (
      Array.iter (fun e -> rm_rf (Filename.concat path e)) (Sys.readdir path);
      Unix.rmdir path)
    else Sys.remove path

(** Exercises 38-digit fixed-point arithmetic, all 4 rounding modes, `COMP-3`,
    Zoned Decimal, and `COMP`/`COMP-5` binary codecs.
    @param ctx Test assertion context.
    @return [()]. *)
let test_decimal_38_and_cobol_codecs ctx =
  let res =
    let max38 = "99999999999999999999999999999999999999" in
    let* d_max = Decimal.of_string max38 in
    let* s_max = Decimal.to_string d_max in
    Test_runner.assert_string_eq ctx "38-digit roundtrip" max38 s_max;

    (* Overflow and div-by-zero *)
    Test_runner.assert_err ctx "38-digit + 1 overflow"
      (Decimal.add d_max Decimal.one) (fun e ->
        Test_runner.assert_true ctx "decimal_overflow"
          (Error.equal_code Error.Decimal_overflow e.code));
    Test_runner.assert_err ctx "div by zero"
      (Decimal.div Decimal.one Decimal.zero) (fun e ->
        Test_runner.assert_true ctx "decimal_overflow"
          (Error.equal_code Error.Decimal_overflow e.code));
    Test_runner.assert_err ctx "invalid decimal syntax"
      (Decimal.of_string "not_a_number") (fun e ->
        Test_runner.assert_true ctx "decimal_syntax"
          (Error.equal_code Error.Decimal_syntax e.code));

    (* Arithmetic + all 4 rounding modes *)
    let* a = Decimal.of_string "10.25" in
    let* b = Decimal.of_string "2.50" in
    let* sum = Decimal.add a b in
    let* diff = Decimal.sub a b in
    let* prod = Decimal.mul ~max_scale:2 ~mode:Decimal.Half_up a b in
    let* _prod_def = Decimal.mul a b in
    let* quot = Decimal.div ~scale:2 ~mode:Decimal.Truncate a b in
    let* s_sum = Decimal.to_string sum in
    let* s_diff = Decimal.to_string diff in
    let* s_prod = Decimal.to_string prod in
    let* s_quot = Decimal.to_string quot in
    Test_runner.assert_string_eq ctx "add" "12.75" s_sum;
    Test_runner.assert_string_eq ctx "sub" "7.75" s_diff;
    Test_runner.assert_string_eq ctx "mul half_up" "25.63" s_prod;
    Test_runner.assert_string_eq ctx "div" "4.10" s_quot;

    let* half_ev =
      let* x = Decimal.of_string "2.5" in
      Decimal.rescale ~mode:Decimal.Half_even ~precision:5 ~scale:0 x
    in
    let* _resc_def = Decimal.rescale ~precision:5 ~scale:1 a in
    let* i_ev = Decimal.to_int64 ~mode:Decimal.Truncate half_ev in
    let* i_ev_def = Decimal.to_int64 half_ev in
    Test_runner.assert_int64_eq ctx "banker 2.5 -> 2" 2L i_ev;
    Test_runner.assert_int64_eq ctx "to_int64 default" 2L i_ev_def;

    Test_runner.assert_err ctx "Error_if_inexact rejects lossy rescale"
      (Decimal.rescale ~mode:Decimal.Error_if_inexact ~precision:5 ~scale:1 a)
      (fun e ->
        Test_runner.assert_true ctx "decimal_inexact"
          (Error.equal_code Error.Decimal_inexact e.code));
    let* exact_ok =
      Decimal.rescale ~mode:Decimal.Error_if_inexact ~precision:6 ~scale:2 b
    in
    Test_runner.assert_true ctx "exact rescale ok" (Decimal.equal b exact_ok);

    let* cmp_lt = Decimal.compare b a in
    Test_runner.assert_true ctx "b < a" (cmp_lt < 0);

    (* COMP-3 signed (default & explicit) & unsigned *)
    let* neg = Decimal.of_string "-12345.67" in
    let* c3_s = Decimal.to_comp3 ~int_digits:5 ~frac_digits:2 neg in
    let* neg_rt = Decimal.of_comp3 ~frac_digits:2 c3_s in
    Test_runner.assert_true ctx "comp3 signed" (Decimal.equal neg neg_rt);

    let* pos = Decimal.of_string "123.45" in
    let* c3_u = Decimal.to_comp3 ~signed:false ~int_digits:3 ~frac_digits:2 pos in
    let* pos_rt = Decimal.of_comp3 ~frac_digits:2 c3_u in
    Test_runner.assert_true ctx "comp3 unsigned" (Decimal.equal pos pos_rt);

    (* Zoned Decimal: EBCDIC trailing overpunch (defaults) & ASCII leading separate *)
    let* z_ebcdic = Decimal.to_zoned ~int_digits:5 ~frac_digits:2 neg in
    let* z_ebcdic_rt = Decimal.of_zoned ~frac_digits:2 z_ebcdic in
    Test_runner.assert_true ctx "zoned ebcdic" (Decimal.equal neg z_ebcdic_rt);

    let* z_ascii_sep =
      Decimal.to_zoned ~signed:true ~sign_leading:true ~sign_separate:true
        ~ebcdic:false ~int_digits:3 ~frac_digits:2 pos
    in
    let* z_sep_rt =
      Decimal.of_zoned ~signed:true ~sign_leading:true ~sign_separate:true
        ~ebcdic:false ~frac_digits:2 z_ascii_sep
    in
    Test_runner.assert_true ctx "zoned ascii separate"
      (Decimal.equal pos z_sep_rt);

    let* z_unsigned =
      Decimal.to_zoned ~signed:false ~sign_leading:false ~sign_separate:false
        ~ebcdic:false ~int_digits:3 ~frac_digits:2 pos
    in
    let* z_uns_rt =
      Decimal.of_zoned ~signed:false ~sign_leading:false ~sign_separate:false
        ~ebcdic:false ~frac_digits:2 z_unsigned
    in
    Test_runner.assert_true ctx "zoned ascii unsigned"
      (Decimal.equal pos z_uns_rt);

    (* COMP (big-endian) & COMP-5 (little-endian), signed & unsigned *)
    Test_runner.assert_err ctx "comp bad width 3"
      (Decimal.int64_to_comp ~byte_width:3 1L) ignore;
    let* comp_be = Decimal.int64_to_comp ~big_endian:true ~byte_width:4 (-42000L) in
    let* v_be = Decimal.int64_of_comp comp_be in
    Test_runner.assert_int64_eq ctx "comp4 be" (-42000L) v_be;

    let* comp_le = Decimal.int64_to_comp ~big_endian:false ~byte_width:2 500L in
    let* v_le = Decimal.int64_of_comp ~signed:false ~big_endian:false comp_le in
    Test_runner.assert_int64_eq ctx "comp5 le unsigned" 500L v_le;
    Ok ()
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "decimal+codecs" res ignore

(** Exercises all 4 EBCDIC codepages, `PIC X` padding/truncation, and UTF-16BE/LE.
    @param ctx Test assertion context.
    @return [()]. *)
let test_ebcdic_and_utf16 ctx =
  let res =
    let codepages =
      [ Ebcdic.Ibm037; Ebcdic.Ibm1047; Ebcdic.Ibm500; Ebcdic.Ibm1140 ]
    in
    let* () =
      iter_list
        (fun cp ->
          let* enc = Ebcdic.of_utf8 cp "CICS-TX-99 [OK]" in
          let+ dec = Ebcdic.to_utf8 cp enc in
          Test_runner.assert_string_eq ctx "ebcdic roundtrip" "CICS-TX-99 [OK]"
            dec)
        codepages
    in
    (* IBM1140 Euro currency sign (€ -> 0x9F) *)
    let* euro_e = Ebcdic.of_utf8 Ebcdic.Ibm1140 "€250" in
    let* euro_u = Ebcdic.to_utf8 Ebcdic.Ibm1140 euro_e in
    Test_runner.assert_string_eq ctx "IBM1140 Euro" "€250" euro_u;

    (* format_alpha & extract_alpha guards and flags *)
    Test_runner.assert_err ctx "format_alpha width 0"
      (Ebcdic.format_alpha ~width:0 Ebcdic.Ibm037 "A") ignore;
    Test_runner.assert_err ctx "format_alpha truncation disallowed"
      (Ebcdic.format_alpha ~allow_truncate:false ~width:3 Ebcdic.Ibm037 "ABCDEF")
      ignore;
    let* trunc_ok =
      Ebcdic.format_alpha ~allow_truncate:true ~justify_right:true ~width:4
        Ebcdic.Ibm037 "ABCDEF"
    in
    Test_runner.assert_int_eq ctx "trunc len 4" 4 (Bytes.length trunc_ok);

    let* padded =
      Ebcdic.format_alpha ~justify_right:false ~width:8 Ebcdic.Ibm037 "COB"
    in
    let* ext_trim =
      Ebcdic.extract_alpha ~trim_spaces:true ~width:8 Ebcdic.Ibm037 padded
    in
    let* ext_raw =
      Ebcdic.extract_alpha ~trim_spaces:false ~width:8 Ebcdic.Ibm037 padded
    in
    Test_runner.assert_string_eq ctx "trimmed PIC X" "COB" ext_trim;
    Test_runner.assert_string_eq ctx "untrimmed PIC X" "COB     " ext_raw;
    Test_runner.assert_err ctx "extract_alpha width > len"
      (Ebcdic.extract_alpha ~width:99 Ebcdic.Ibm037 padded) ignore;

    (* UTF-16BE & UTF-16LE *)
    let* u16be = Ebcdic.utf8_to_utf16be "Db2-z/OS" in
    let* s_be = Ebcdic.utf16be_to_utf8 u16be in
    Test_runner.assert_string_eq ctx "utf16be" "Db2-z/OS" s_be;

    let* u16le = Ebcdic.utf8_to_utf16le "Db2-LUW" in
    let* s_le = Ebcdic.utf16le_to_utf8 u16le in
    Test_runner.assert_string_eq ctx "utf16le" "Db2-LUW" s_le;
    Test_runner.assert_err ctx "odd utf16 length"
      (Ebcdic.utf16be_to_utf8 (Bytes.of_string "\x00\x41\x00")) ignore;
    Ok ()
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "ebcdic+utf16" res ignore

(** Exercises COBOL Copybook parsing, all 7 `usage` variants, DDL generation,
    `sql_to_copybook`, level-`88` validation, wire pack/unpack, and wire CRUD.
    @param ctx Test assertion context.
    @return [()]. *)
let test_copybook_full_lifecycle ctx =
  let tmp = make_temp_dir "orm_cpy_test" in
  let cpy_path = Filename.concat tmp "acct.cpy" in
  let acct_cpy_src =
    "       01 ACCT-REC.\n"
    ^ "          05 ACCT-ID PIC 9(9) COMP.\n"
    ^ "          05 ACCT-STATUS PIC X(1).\n"
    ^ "             88 STATUS-OPEN VALUE 'O'.\n"
    ^ "             88 STATUS-CLOSED VALUE 'C'.\n"
    ^ "          05 ACCT-BAL PIC S9(7)V99 COMP-3.\n"
  in
  let all_usages_src =
    ">>SOURCE FORMAT FREE\n"
    ^ "EXEC SQL DECLARE ALL_USAGES TABLE (ID INT NOT NULL) END-EXEC.\n"
    ^ "01 ALL-USAGES.\n"
    ^ "  05 F-DISP PIC X(4).\n"
    ^ "  05 F-COMP PIC S9(4) COMP.\n"
    ^ "  05 F-COMP3 PIC S9(5)V99 COMP-3.\n"
    ^ "  05 F-COMP5 PIC S9(9) COMP-5.\n"
    ^ "  05 F-COMP1 COMP-1.\n"
    ^ "  05 F-COMP2 COMP-2.\n"
    ^ "  05 F-NAT PIC G(2) DISPLAY-1.\n"
  in
  let str_pk_src =
    "       01 CODE-REC.\n"
    ^ "          05 CODE-ID PIC X(4).\n"
    ^ "          05 CODE-NUM PIC 9(4) COMP.\n"
  in
  let oc = open_out_bin cpy_path in
  output_string oc acct_cpy_src;
  close_out oc;

  let res =
    (* parse_file (both default & explicit format) + all usage variants *)
    let* cpy_f0 = Copybook.parse_file cpy_path in
    let* () = Copybook.close cpy_f0 in
    let* cpy_f = Copybook.parse_file ~format:Copybook.Fixed cpy_path in
    let* ri = Copybook.info cpy_f in
    Test_runner.assert_int_eq ctx "3 fields" 3 ri.field_count;
    let* () = Copybook.close cpy_f in
    let* () = Copybook.close cpy_f in
    Test_runner.assert_err ctx "info on closed copybook" (Copybook.info cpy_f)
      ignore;

    let* cpy_u = Copybook.parse_string ~format:Copybook.Free all_usages_src in
    let* u_fields = Copybook.fields cpy_u in
    Test_runner.assert_int_eq ctx "all 7 usages parsed" 7
      (List.length u_fields);
    let* () = Copybook.close cpy_u in

    (* sql_to_copybook in default, Fixed+DCLGEN, and Free *)
    let* _gen_def =
      Copybook.sql_to_copybook "CREATE TABLE emp (id INT PRIMARY KEY);"
    in
    let* gen_fixed =
      Copybook.sql_to_copybook ~format:Copybook.Fixed ~dclgen:true
        "CREATE TABLE emp (id INT PRIMARY KEY, salary DECIMAL(9, 2) NOT NULL);"
    in
    Test_runner.assert_true ctx "EXEC SQL emitted"
      (String.includes ~affix:"EXEC SQL" gen_fixed);
    let* _gen_free =
      Copybook.sql_to_copybook ~format:Copybook.Free ~dclgen:false
        "CREATE TABLE emp (id INT PRIMARY KEY, name VARCHAR(16));"
    in

    (* Level-88 validation, wire pack/unpack across Utf8/Ascii/Ebcdic, and SQL CRUD *)
    let* cpy = Copybook.parse_string ~format:Copybook.Auto acct_cpy_src in
    let* ddl_db2 = Copybook.emit_ddl Dialect.Db2 cpy in
    Test_runner.assert_true ctx "db2 ddl" (String.length ddl_db2 > 20);

    let valid_json =
      "{\"acct_id\": 101, \"acct_status\": \"O\", \"acct_bal\": \"1234.56\"}"
    in
    let invalid_json =
      "{\"acct_id\": 101, \"acct_status\": \"Z\", \"acct_bal\": \"1234.56\"}"
    in
    let* () = Copybook.validate_level88 cpy valid_json in
    Test_runner.assert_err ctx "level-88 rejects 'Z'"
      (Copybook.validate_level88 cpy invalid_json) ignore;

    let* w_utf8 =
      Copybook.pack_wire ~encoding:Copybook.Utf8 ~big_endian:false cpy valid_json
    in
    let* _ =
      Copybook.unpack_wire ~encoding:Copybook.Utf8 ~big_endian:false cpy w_utf8
    in
    let* w_ascii =
      Copybook.pack_wire ~encoding:Copybook.Ascii ~big_endian:true cpy valid_json
    in
    let* _ =
      Copybook.unpack_wire ~encoding:Copybook.Ascii ~big_endian:true cpy w_ascii
    in
    let* wire =
      Copybook.pack_wire
        ~encoding:(Copybook.Ebcdic Ebcdic.Ibm037)
        ~big_endian:true cpy valid_json
    in
    let* _unp_def = Copybook.unpack_wire cpy wire in

    let* cpy_str = Copybook.parse_string str_pk_src in
    let* () =
      Db.with_connection "sqlite://:memory:" (fun db ->
          let* () = Copybook.create_table cpy db in
          let* () = Copybook.insert_wire cpy db wire in
          let* fetched_w = Copybook.find_wire_i32 cpy db 101l in
          Test_runner.assert_bytes_eq ctx "wire CRUD i32" wire fetched_w;

          let upd_json =
            "{\"acct_id\": 101, \"acct_status\": \"C\", \"acct_bal\": \"50.00\"}"
          in
          let* wire2 = Copybook.pack_wire cpy upd_json in
          let* () = Copybook.update_wire cpy db wire2 in
          let* () = Copybook.upsert_wire cpy db wire in
          let* () = Copybook.delete_i32 cpy db 101l in

          (* Little-endian UTF-8 wire CRUD roundtrip *)
          let* () =
            Copybook.insert_wire ~encoding:Copybook.Utf8 ~big_endian:false cpy
              db w_utf8
          in
          let* _ =
            Copybook.find_wire_i32 ~encoding:Copybook.Utf8 ~big_endian:false cpy
              db 101l
          in
          let* () =
            Copybook.update_wire ~encoding:Copybook.Utf8 ~big_endian:false cpy
              db w_utf8
          in
          let* () =
            Copybook.upsert_wire ~encoding:Copybook.Utf8 ~big_endian:false cpy
              db w_utf8
          in
          let* () = Copybook.delete_i32 cpy db 101l in

          (* String-PK Copybook CRUD (both big_endian=true and false) *)
          let* () = Copybook.create_table ~dialect:Dialect.Sqlite cpy_str db in
          let* w_s =
            Copybook.pack_wire cpy_str
              "{\"code_id\": \"ABCD\", \"code_num\": 77}"
          in
          let* () = Copybook.insert_wire cpy_str db w_s in
          let* w_s_out = Copybook.find_wire_str cpy_str db "ABCD" in
          let* _ =
            Copybook.find_wire_str ~encoding:Copybook.Utf8 ~big_endian:false
              cpy_str db "ABCD"
          in
          Test_runner.assert_bytes_eq ctx "wire CRUD str" w_s w_s_out;
          Ok ())
    in
    let* () = Copybook.close cpy in
    let* () = Copybook.close cpy_str in
    Ok ()
  in
  rm_rf tmp;
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "copybook lifecycle" res
    ignore

(** Suite entrypoint for `test_decimal_ebcdic_copybook`. *)
let () =
  Stdlib.exit
    (Test_runner.run_suite "decimal_ebcdic_copybook"
       [
         {
           name = "decimal_38_and_cobol_codecs";
           fn = test_decimal_38_and_cobol_codecs;
         };
         { name = "ebcdic_and_utf16"; fn = test_ebcdic_and_utf16 };
         { name = "copybook_full_lifecycle"; fn = test_copybook_full_lifecycle };
       ])
