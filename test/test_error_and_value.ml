(** Exhaustive unit tests for {!Ocaml_orm.Error}, {!Ocaml_orm.Result_syntax},
    {!Ocaml_orm.Decimal}, {!Ocaml_orm.Value}, {!Ocaml_orm.Dialect}, and
    {!Ocaml_orm.Test_hooks}. *)

open Ocaml_orm
open Ocaml_orm_test_support

(** All 40 error codes in canonical integer order [1..40]. *)
let all_error_codes : Error.code list =
  [
    Error.Memory;
    Error.Connection;
    Error.Sql;
    Error.Bind;
    Error.Step;
    Error.Type_mismatch;
    Error.Not_found;
    Error.Not_implemented;
    Error.Unknown;
    Error.Expired;
    Error.Validation;
    Error.Recursion;
    Error.Read_only;
    Error.Null_pointer;
    Error.Io;
    Error.Parse;
    Error.Overflow;
    Error.Cycle;
    Error.Busy;
    Error.Crypto;
    Error.Constraint;
    Error.Driver_load;
    Error.Odbc_diag;
    Error.Timeout;
    Error.Deadlock;
    Error.Truncation;
    Error.Decimal_syntax;
    Error.Decimal_overflow;
    Error.Decimal_inexact;
    Error.Codepage;
    Error.Copybook_syntax;
    Error.Closed_handle;
    Error.Invalid_handle;
    Error.Buffer_too_small;
    Error.Schema_mismatch;
    Error.Out_of_range;
    Error.Sql_parse;
    Error.Cli_usage;
    Error.Unhandled_effect;
    Error.Io_failure;
  ]

(** Tests every branch of {!Ocaml_orm.Error} and {!Ocaml_orm.Test_hooks}.
    @param ctx Test assertion context.
    @return [()]. *)
let test_error_module ctx =
  List.iteri
    (fun idx c ->
      let expected_rc = idx + 1 in
      let rc = Error.code_to_c c in
      Test_runner.assert_int_eq ctx "code_to_c" expected_rc rc;
      let round = Error.code_of_c rc in
      Test_runner.assert_true ctx "code roundtrip" (Error.equal_code c round);
      let s = Error.code_to_string c in
      Test_runner.assert_true ctx "non-empty code string" (String.length s > 0))
    all_error_codes;
  Test_runner.assert_true ctx "wildcard unknown"
    (Error.equal_code Error.Unknown (Error.code_of_c 9999));

  let e1 = Error.of_c_code 7 in
  Test_runner.assert_true ctx "is_not_found" (Error.is_not_found e1);
  Test_runner.assert_false ctx "not constraint" (Error.is_constraint e1);
  Test_runner.assert_false ctx "not timeout" (Error.is_timeout e1);
  Test_runner.assert_false ctx "not retryable" (Error.is_retryable e1);

  let e_ctx =
    Error.of_c_code ~context:"ctx_op" ~sqlstate:"23505" ~trace:"step1" 21
  in
  Test_runner.assert_true ctx "is_constraint" (Error.is_constraint e_ctx);
  let s_ctx = Format.asprintf "%a" Error.pp e_ctx in
  Test_runner.assert_true ctx "formatted sqlstate"
    (String.includes ~affix:"SQLSTATE 23505" s_ctx);
  Test_runner.assert_true ctx "formatted trace"
    (String.includes ~affix:"trace: step1" s_ctx);

  let e_empty_trace = Error.make ~trace:"" Error.Timeout "timed out" in
  Test_runner.assert_true ctx "is_timeout" (Error.is_timeout e_empty_trace);
  Test_runner.assert_true ctx "timeout retryable"
    (Error.is_retryable e_empty_trace);
  Test_runner.assert_true ctx "busy retryable"
    (Error.is_retryable (Error.make Error.Busy "busy"));
  Test_runner.assert_true ctx "deadlock retryable"
    (Error.is_retryable (Error.make Error.Deadlock "deadlock"));
  Test_runner.assert_false ctx "empty trace omitted"
    (String.includes ~affix:"trace:" (Error.to_string e_empty_trace));

  (* Exercise all 4 short-circuit arms of Error.equal *)
  let base = Error.make ~sqlstate:"42000" ~trace:"t1" Error.Sql "bad sql" in
  Test_runner.assert_true ctx "equal self" (Error.equal base base);
  Test_runner.assert_false ctx "diff code"
    (Error.equal base { base with code = Error.Bind });
  Test_runner.assert_false ctx "diff msg"
    (Error.equal base { base with message = "other" });
  Test_runner.assert_false ctx "diff sqlstate"
    (Error.equal base { base with sqlstate = None });
  Test_runner.assert_false ctx "diff trace"
    (Error.equal base { base with trace = Some "t2" });

  (* lift_raw Ok and Error *)
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "lift_raw ok"
    (Error.lift_raw (Ok 99)) (fun v ->
      Test_runner.assert_int_eq ctx "v" 99 v);
  Test_runner.assert_err ctx "lift_raw err"
    (Error.lift_raw ~context:"op" (Error 11)) (fun e ->
      Test_runner.assert_true ctx "validation"
        (Error.equal_code Error.Validation e.code));

  (* Test_hooks *)
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "set_fail_alloc_at 0"
    (Test_hooks.set_fail_alloc_at 0) ignore;
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "reset_alloc"
    (Test_hooks.reset_alloc ()) (fun leaked ->
      Test_runner.assert_int64_eq ctx "zero leaked" 0L leaked)

(** Tests every combinator and branch in {!Ocaml_orm.Result_syntax}.
    @param ctx Test assertion context.
    @return [()]. *)
let test_result_syntax ctx =
  let open Result_syntax in
  let ok_pair =
    let+ a = return 10 and+ b = return 32 in
    a + b
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "and+ ok" ok_pair (fun s ->
      Test_runner.assert_int_eq ctx "sum" 42 s);

  let err_left =
    let+ a = (fail Error.Validation "left" : (int, Error.t) result)
    and+ b = return 1 in
    a + b
  in
  Test_runner.assert_err ctx "and+ err left" err_left ignore;

  let err_right =
    let+ a = return 1
    and+ b = (fail Error.Validation "right" : (int, Error.t) result) in
    a + b
  in
  Test_runner.assert_err ctx "and+ err right" err_right ignore;

  Test_runner.assert_ok ~pp_err:Error.to_string ctx "guard true"
    (guard true Error.Validation "ok") ignore;
  Test_runner.assert_err ctx "guard false"
    (guard false Error.Validation "bad") ignore;

  (* map_list, iter_list, fold_left_m *)
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "map_list empty"
    (map_list (fun x -> return (x + 1)) [])
    (fun xs -> Test_runner.assert_int_eq ctx "len" 0 (List.length xs));
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "map_list ok"
    (map_list (fun x -> return (x * 2)) [ 1; 2; 3 ])
    (fun xs -> Test_runner.assert_int_eq ctx "len" 3 (List.length xs));
  Test_runner.assert_err ctx "map_list err"
    (map_list
       (fun x -> if x = 2 then fail Error.Overflow "two" else return x)
       [ 1; 2; 3 ])
    ignore;

  let sum_ref = ref 0 in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "iter_list ok"
    (iter_list
       (fun x ->
         sum_ref := !sum_ref + x;
         return ())
       [ 1; 2; 3 ])
    ignore;
  Test_runner.assert_int_eq ctx "iter sum" 6 !sum_ref;
  Test_runner.assert_err ctx "iter_list err"
    (iter_list
       (fun x -> if x = 2 then fail Error.Io "stop" else return ())
       [ 1; 2; 3 ])
    ignore;

  Test_runner.assert_ok ~pp_err:Error.to_string ctx "fold_left_m ok"
    (fold_left_m (fun acc x -> return (acc + x)) 0 [ 4; 5; 6 ])
    (fun s -> Test_runner.assert_int_eq ctx "fold sum" 15 s);
  Test_runner.assert_err ctx "fold_left_m err"
    (fold_left_m
       (fun acc x -> if x < 0 then fail Error.Validation "neg" else return (acc + x))
       0 [ 1; -1; 2 ])
    ignore;

  (* protect: acquire Error, body Ok + release Ok, body Ok + release Error, body Error + release Ok *)
  Test_runner.assert_err ctx "protect acquire err"
    (protect
       ~acquire:(fun () -> fail Error.Connection "no conn")
       ~release:(fun _ -> return ())
       (fun () -> return 1))
    ignore;
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "protect ok+ok"
    (protect ~acquire:(fun () -> return 7) ~release:(fun _ -> return ())
       (fun r -> return (r * 3)))
    (fun v -> Test_runner.assert_int_eq ctx "21" 21 v);
  Test_runner.assert_err ctx "protect ok+rel_err"
    (protect
       ~acquire:(fun () -> return 7)
       ~release:(fun _ -> fail Error.Io "close failed")
       (fun r -> return r))
    (fun e -> Test_runner.assert_true ctx "io code" (Error.equal_code Error.Io e.code));
  Test_runner.assert_err ctx "protect body_err+rel_err"
    (protect
       ~acquire:(fun () -> return 7)
       ~release:(fun _ -> fail Error.Io "close failed")
       (fun _ -> fail Error.Sql "query failed"))
    (fun e ->
      Test_runner.assert_true ctx "preserves body error"
        (Error.equal_code Error.Sql e.code))

(** Tests {!Ocaml_orm.Decimal} POD conversions, formatting, equality, and NaN guards.
    @param ctx Test assertion context.
    @return [()]. *)
let test_decimal_core ctx =
  let bad_pod : Raw_ffi.ocaml_orm_decimal_pod =
    { limbs = [| 1L; 2L |]; scale = 0l; sign = 0l; is_nan = 0l }
  in
  Test_runner.assert_err ctx "malformed pod limbs" (Decimal.of_pod bad_pod)
    (fun e ->
      Test_runner.assert_true ctx "overflow"
        (Error.equal_code Error.Overflow e.code));

  let nan_dec : Decimal.t = { Decimal.zero with is_nan = true } in
  let nan_pod = Decimal.to_pod nan_dec in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "nan pod roundtrip"
    (Decimal.of_pod nan_pod) (fun d ->
      Test_runner.assert_true ctx "is_nan" d.is_nan;
      Test_runner.assert_false ctx "nan equal false" (Decimal.equal d Decimal.zero);
      Test_runner.assert_string_eq ctx "nan pp" "<NaN>"
        (Format.asprintf "%a" Decimal.pp d));

  Test_runner.assert_ok ~pp_err:Error.to_string ctx "of_int"
    (Decimal.of_int (-42)) (fun d42 ->
      Test_runner.assert_string_eq ctx "pp -42" "-42"
        (Format.asprintf "%a" Decimal.pp d42);
      Test_runner.assert_false ctx "neq one" (Decimal.equal d42 Decimal.one));

  Test_runner.assert_ok ~pp_err:Error.to_string ctx "12.3"
    (Decimal.of_string "12.3") (fun a ->
      Test_runner.assert_ok ~pp_err:Error.to_string ctx "12.30"
        (Decimal.of_string "12.30") (fun b ->
          Test_runner.assert_true ctx "scale-insensitive equal"
            (Decimal.equal a b)))

(** Tests {!Ocaml_orm.Value} conversions, equality, type names, and pretty-printing.
    @param ctx Test assertion context.
    @return [()]. *)
let test_value_module ctx =
  let raw_b = Bytes.of_string "hello\x00world" in
  let bb = Value.bigbytes_of_bytes raw_b in
  Test_runner.assert_bytes_eq ctx "bytes_of_bigbytes" raw_b
    (Value.bytes_of_bigbytes bb);

  let bb_s = Value.bigbytes_of_string "ocaml5" in
  Test_runner.assert_string_eq ctx "string_of_bigbytes" "ocaml5"
    (Value.string_of_bigbytes bb_s);
  let bb_empty = Value.bigbytes_of_string "" in
  Test_runner.assert_string_eq ctx "empty bigbytes" ""
    (Value.string_of_bigbytes bb_empty);

  let samples =
    [
      (Value.Null, "null");
      (Value.Bool true, "bool");
      (Value.Bool false, "bool");
      (Value.Int32 12l, "int32");
      (Value.Int64 99L, "int64");
      (Value.Float 3.5, "float");
      (Value.Text "hi", "text");
      (Value.Blob (Bytes.of_string "ab"), "blob");
      (Value.Bigblob (Value.bigbytes_of_string "ab"), "bigblob");
      (Value.Decimal Decimal.one, "decimal");
    ]
  in
  List.iter
    (fun (v, expected_ty) ->
      Test_runner.assert_string_eq ctx "type_name" expected_ty
        (Value.type_name v);
      Test_runner.assert_true ctx "equal self" (Value.equal v v);
      let printed = Format.asprintf "%a" Value.pp v in
      Test_runner.assert_true ctx "pp non-empty" (String.length printed > 0))
    samples;

  (* Cross-representation Blob <-> Bigblob equality & length/byte mismatch *)
  let b_ab = Value.Blob (Bytes.of_string "ab") in
  let bb_ab = Value.Bigblob (Value.bigbytes_of_string "ab") in
  let bb_ac = Value.Bigblob (Value.bigbytes_of_string "ac") in
  let bb_abc = Value.Bigblob (Value.bigbytes_of_string "abc") in
  Test_runner.assert_true ctx "Blob = Bigblob" (Value.equal b_ab bb_ab);
  Test_runner.assert_true ctx "Bigblob = Blob" (Value.equal bb_ab b_ab);
  Test_runner.assert_false ctx "Bigblob byte diff" (Value.equal bb_ab bb_ac);
  Test_runner.assert_false ctx "Bigblob len diff" (Value.equal bb_ab bb_abc);
  Test_runner.assert_false ctx "Blob Bigblob byte diff" (Value.equal b_ab bb_ac);
  Test_runner.assert_false ctx "Blob Bigblob len diff" (Value.equal b_ab bb_abc);
  Test_runner.assert_false ctx "cross-variant false"
    (Value.equal Value.Null (Value.Bool false))

(** Tests every variant, alias, and URL prefix in {!Ocaml_orm.Dialect}.
    @param ctx Test assertion context.
    @return [()]. *)
let test_dialect_module ctx =
  let all =
    [
      (Dialect.Sqlite, "sqlite");
      (Dialect.Postgres, "postgres");
      (Dialect.Mysql, "mysql");
      (Dialect.Db2, "db2");
      (Dialect.Odbc, "odbc");
      (Dialect.Memory, "memory");
    ]
  in
  List.iter
    (fun (d, name) ->
      Test_runner.assert_true ctx "to_c >= 0" (Dialect.to_c d >= 0);
      Test_runner.assert_string_eq ctx "to_string" name (Dialect.to_string d);
      Test_runner.assert_string_eq ctx "pp" name
        (Format.asprintf "%a" Dialect.pp d);
      Test_runner.assert_true ctx "equal self" (Dialect.equal d d))
    all;
  Test_runner.assert_false ctx "equal diff"
    (Dialect.equal Dialect.Sqlite Dialect.Db2);

  let aliases =
    [
      ("sqlite", Dialect.Sqlite);
      ("SQLITE3", Dialect.Sqlite);
      ("postgres", Dialect.Postgres);
      (" postgresql ", Dialect.Postgres);
      ("pg", Dialect.Postgres);
      ("mysql", Dialect.Mysql);
      ("MariaDB", Dialect.Mysql);
      ("db2", Dialect.Db2);
      ("ibm_db2", Dialect.Db2);
      ("odbc", Dialect.Odbc);
      ("memory", Dialect.Memory);
    ]
  in
  List.iter
    (fun (inp, expected) ->
      Test_runner.assert_ok ~pp_err:Error.to_string ctx ("of_string " ^ inp)
        (Dialect.of_string inp) (fun actual ->
          Test_runner.assert_true ctx "match" (Dialect.equal expected actual)))
    aliases;
  Test_runner.assert_err ctx "of_string unknown"
    (Dialect.of_string "oracle") ignore;

  let urls =
    [
      ("postgres://localhost/db", Dialect.Postgres);
      ("postgresql://localhost/db", Dialect.Postgres);
      ("mysql://localhost/db", Dialect.Mysql);
      ("mariadb://localhost/db", Dialect.Mysql);
      ("db2://host:50000/sample", Dialect.Db2);
      ("odbc://DSN=Prod", Dialect.Odbc);
      ("Driver={IBM DB2 ODBC DRIVER};", Dialect.Odbc);
      ("DSN=MySource;", Dialect.Odbc);
      ("memory://", Dialect.Memory);
      ("x", Dialect.Sqlite);
      ("sqlite://:memory:", Dialect.Sqlite);
    ]
  in
  List.iter
    (fun (u, expected) ->
      Test_runner.assert_true ctx ("of_url " ^ u)
        (Dialect.equal expected (Dialect.of_url u)))
    urls

(** Suite entrypoint for `test_error_and_value`. *)
let () =
  Stdlib.exit
    (Test_runner.run_suite "error_and_value"
       [
         { name = "error_and_test_hooks"; fn = test_error_module };
         { name = "result_syntax"; fn = test_result_syntax };
         { name = "decimal_core"; fn = test_decimal_core };
         { name = "value_module"; fn = test_value_module };
         { name = "dialect_module"; fn = test_dialect_module };
       ])
