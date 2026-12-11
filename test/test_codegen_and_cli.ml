(** Exhaustive unit, compiler, doc-coverage, I/O, and subprocess tests for
    {!Ocaml_orm.Codegen}, {!Ocaml_orm_cli.Cli_args}, {!Ocaml_orm_cli.Cli_runner},
    and `bin/main.exe`. *)

open Ocaml_orm
open Ocaml_orm.Result_syntax
open Ocaml_orm_cli
open Ocaml_orm_test_support
open Ocaml_orm_tools

(** Creates a unique temporary directory for codegen compilation and CLI tests.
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

(** Spawns an external CLI executable directly without a shell and returns its exit code.
    @param exe Path to executable binary.
    @param args Command-line arguments excluding [argv.(0)].
    @return Subprocess exit status code. *)
let run_exe_quiet (exe : string) (args : string list) : int =
  let null_dev = if Sys.win32 then "NUL" else "/dev/null" in
  let null_fd = Unix.openfile null_dev [ Unix.O_WRONLY ] 0o666 in
  let argv = Array.of_list (exe :: args) in
  let pid = Unix.create_process exe argv Unix.stdin null_fd null_fd in
  Unix.close null_fd;
  match snd (Unix.waitpid [] pid) with
  | Unix.WEXITED code -> code
  | Unix.WSIGNALED _ | Unix.WSTOPPED _ -> 128

(** Compiles a generated `(ml_src, mli_src)` pair with `ocamlc` under strictest
    warnings (`+A-4-40-42-44 -warn-error +A-4-40-42-44`) AND audits 100% doc
    coverage via {!Check_doc_coverage}.
    @param ctx Test assertion context.
    @param tmp Working directory.
    @param stem Module filename stem (lowercase).
    @param ml_src Generated `.ml` text.
    @param mli_src Generated `.mli` text.
    @return [()]. *)
let verify_generated_pair ctx tmp stem (ml_src, mli_src) =
  let mli_path = Filename.concat tmp (stem ^ ".mli") in
  let ml_path = Filename.concat tmp (stem ^ ".ml") in
  write_text mli_path mli_src;
  write_text ml_path ml_src;
  let gaps_mli =
    Check_doc_coverage.check_source ~file:mli_path ~is_mli:true mli_src
  in
  let gaps_ml =
    Check_doc_coverage.check_source ~file:ml_path ~is_mli:false ml_src
  in
  Test_runner.assert_int_eq ctx (stem ^ ".mli 100% doc") 0
    (List.length gaps_mli);
  Test_runner.assert_int_eq ctx (stem ^ ".ml 100% doc") 0 (List.length gaps_ml);

  let objs_dir =
    Filename.concat Filename.parent_dir_name
      (Filename.concat "lib" (Filename.concat ".ocaml_orm.objs" "byte"))
  in
  let cmd =
    Filename.quote_command "ocamlc"
      [
        "-c";
        "-I";
        objs_dir;
        "-I";
        tmp;
        "-w";
        "+A-4-40-42-44";
        "-warn-error";
        "+A-4-40-42-44";
        mli_path;
        ml_path;
      ]
  in
  let rc = Sys.command cmd in
  Test_runner.assert_int_eq ctx ("ocamlc strict compile " ^ stem) 0 rc

(** Exercises `Codegen.sql_to_ocaml`, `Codegen.ddl_json_to_ocaml`, and
    `Codegen.copybook_to_ocaml` across both `` `Record `` and `` `Class ``
    flavors, all column/PK shapes, identifier sanitizers, and JSON parser errors.
    @param ctx Test assertion context.
    @return [()]. *)
let test_codegen_compiles_and_docs ctx =
  let tmp = make_temp_dir "orm_codegen_test" in
  let multi_sql =
    "CREATE TABLE accounts (\
       id INTEGER PRIMARY KEY AUTOINCREMENT, \
       flag BOOLEAN NOT NULL, \
       big_cnt BIGINT NOT NULL, \
       ratio DOUBLE PRECISION, \
       raw_data BLOB, \
       bal DECIMAL(14, 2) NOT NULL, \
       type VARCHAR(32)\
     );\n\
     CREATE TABLE tag_codes (code VARCHAR(16) PRIMARY KEY);\n\
     CREATE TABLE rate_cards (rate DECIMAL(10, 4) PRIMARY KEY, note TEXT);\n\
     CREATE TABLE unkeyed_events (\"1st-col\" INT PRIMARY KEY, \"_ hidden\" TEXT, k2 INT PRIMARY KEY);"
  in
  let single_sql =
    "CREATE TABLE simple_kv (id INT PRIMARY KEY, label VARCHAR(40) NOT NULL);"
  in
  let cpy_src =
    "EXEC SQL DECLARE CUST_WIRE TABLE (CUST_ID INT NOT NULL, CUST_RAW CHAR(4) FOR BIT DATA NOT NULL) END-EXEC.\n"
    ^ "       01 CUST-WIRE.\n"
    ^ "          05 CUST-ID PIC 9(9) COMP.\n"
    ^ "          05 CUST-BIG PIC 9(16) COMP.\n"
    ^ "          05 CUST-FLT COMP-2.\n"
    ^ "          05 CUST-RAW PIC X(4).\n"
    ^ "          05 CUST-NAME PIC X(12).\n"
    ^ "          05 CUST-AMT PIC S9(7)V99 COMP-3.\n"
  in
  let res =
    let* _def_sql = Codegen.sql_to_ocaml single_sql in
    let* _def_cpy = Codegen.copybook_to_ocaml cpy_src in
    let* multi_rec = Codegen.sql_to_ocaml ~flavor:`Record multi_sql in
    verify_generated_pair ctx tmp "gen_multi_rec" multi_rec;
    let* multi_cls = Codegen.sql_to_ocaml ~flavor:`Class multi_sql in
    verify_generated_pair ctx tmp "gen_multi_cls" multi_cls;
    let* single_cls = Codegen.sql_to_ocaml ~flavor:`Class single_sql in
    verify_generated_pair ctx tmp "gen_single_cls" single_cls;

    let* cpy_rec = Codegen.copybook_to_ocaml ~flavor:`Record cpy_src in
    verify_generated_pair ctx tmp "gen_cpy_rec" cpy_rec;
    let* cpy_cls = Codegen.copybook_to_ocaml ~flavor:`Class cpy_src in
    verify_generated_pair ctx tmp "gen_cpy_cls" cpy_cls;

    (* Synthetic DDL JSON exercising whitespace (\t\r\n), empty/star/quote/keyword identifiers,
       identity PK, and jobj_* defaults (`{"columns":[{}]}`) *)
    let custom_json =
      "[\t\r\n"
      ^ " {\"table\": \"\", \"columns\": [\n"
      ^ "   {\"name\": \"\", \"type\": \"INT32\", \"pk\": true, \"identity\": true, \"nullable\": false, \"precision\": 0, \"scale\": 0},\n"
      ^ "   {\"name\": \"type\", \"type\": \"BOOL\", \"pk\": false, \"identity\": false, \"nullable\": false, \"precision\": 0, \"scale\": 0},\n"
      ^ "   {\"name\": \"esc\\\"*col\", \"type\": \"BLOB\", \"pk\": false, \"identity\": false, \"nullable\": true, \"precision\": -1, \"scale\": 0}\n"
      ^ " ]},\n"
      ^ " {\"columns\": [{}]}\n"
      ^ "]"
    in
    let* custom_pair = Codegen.ddl_json_to_ocaml custom_json in
    verify_generated_pair ctx tmp "gen_custom_json" custom_pair;

    (* Exhaustive JSON parser error branches *)
    let bad_jsons =
      [
        "";
        "@";
        "\"unterminated";
        "[1 ";
        "{\"k\"";
        "{\"k\" 1}";
        "{\"k\": 1 ";
        "{123: 1}";
        "123";
        "[]";
        "[{}]";
        "[123]";
        "[{\"table\": \"t\"}]";
        "[{\"table\": \"t\", \"columns\": []}]";
        "[{\"table\": \"t\", \"columns\": [123]}]";
      ]
    in
    List.iter
      (fun bad ->
        Test_runner.assert_err ctx ("bad ddl json: " ^ bad)
          (Codegen.ddl_json_to_ocaml bad) ignore)
      bad_jsons;

    (* Overflow integer fallback in parse_jval (`--` or huge number) *)
    let weird_int_json =
      "[{\"table\":\"t\",\"columns\":[{\"name\":\"x\",\"type\":\"INT32\",\"pk\":true,\"identity\":false,\"nullable\":false,\"precision\":999999999999999999999999999,\"scale\":0}]}]"
    in
    let* _ = Codegen.ddl_json_to_ocaml weird_int_json in
    Ok ()
  in
  rm_rf tmp;
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "codegen suite" res ignore

(** Exercises 100% of `Cli_args.parse`, `Cli_runner.execute`, `Cli_runner.run`,
    `Cli_runner.default_io`, and `bin/main.exe`.
    @param ctx Test assertion context.
    @return [()]. *)
let test_cli_args_runner_and_main ctx =
  (* Cli_args.parse valid & invalid cases *)
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "--help"
    (Cli_args.parse [ "--help" ]) ignore;
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "-h"
    (Cli_args.parse [ "-h" ]) ignore;
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "-V"
    (Cli_args.parse [ "-V" ]) ignore;
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "version word"
    (Cli_args.parse [ "version" ]) ignore;
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "migrate up dry-run"
    (Cli_args.parse [ "migrate"; "up"; "--url"; "u"; "--dir"; "d"; "--dry-run" ])
    ignore;
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "long --input/--output codegen"
    (Cli_args.parse [ "sql-to-ocaml"; "--input"; "a.sql"; "--output"; "a.ml" ])
    ignore;
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "long --input/--output cpy-to-sql"
    (Cli_args.parse [ "cpy-to-sql"; "--input"; "a.cpy"; "--output"; "a.sql" ])
    ignore;
  Test_runner.assert_err ctx "empty args" (Cli_args.parse []) ignore;
  Test_runner.assert_err ctx "unknown cmd" (Cli_args.parse [ "bogus" ]) ignore;
  Test_runner.assert_err ctx "migrate up bad opt"
    (Cli_args.parse [ "migrate"; "up"; "--steps"; "2" ]) ignore;
  Test_runner.assert_err ctx "migrate status dry-run disallowed"
    (Cli_args.parse [ "migrate"; "status"; "--url"; "u"; "--dir"; "d"; "--dry-run" ])
    ignore;
  Test_runner.assert_err ctx "migrate down bad steps"
    (Cli_args.parse [ "migrate"; "down"; "--url"; "u"; "--dir"; "d"; "--steps"; "0" ])
    ignore;
  Test_runner.assert_err ctx "migrate status missing url"
    (Cli_args.parse [ "migrate"; "status"; "--dir"; "d" ]) ignore;
  Test_runner.assert_err ctx "inspect bad opt"
    (Cli_args.parse [ "inspect"; "--nope" ]) ignore;
  Test_runner.assert_err ctx "codegen bad kind"
    (Cli_args.parse [ "sql-to-ocaml"; "-i"; "a"; "-o"; "b"; "--kind"; "enum" ])
    ignore;
  Test_runner.assert_err ctx "codegen bad opt"
    (Cli_args.parse [ "sql-to-ocaml"; "--bad" ]) ignore;
  Test_runner.assert_err ctx "cpy-to-sql bad dialect"
    (Cli_args.parse [ "cpy-to-sql"; "-i"; "a"; "-o"; "b"; "--dialect"; "oracle" ])
    ignore;
  Test_runner.assert_err ctx "cpy-to-sql bad opt"
    (Cli_args.parse [ "cpy-to-sql"; "--bad" ]) ignore;

  (* Cli_runner with in-memory + real temporary files + SQLite DB *)
  let tmp = make_temp_dir "orm_cli_test" in
  let mig_dir = Filename.concat tmp "migrations" in
  Unix.mkdir mig_dir 0o755;
  let up_p = Filename.concat mig_dir "2026010101_init.up.sql" in
  let dn_p = Filename.concat mig_dir "2026010101_init.down.sql" in
  write_text up_p "CREATE TABLE items (id INTEGER PRIMARY KEY, title TEXT);";
  write_text dn_p "DROP TABLE items;";
  let db_path = Filename.concat tmp "cli.sqlite" in
  let db_url = "sqlite://" ^ db_path in

  let sql_in = Filename.concat tmp "in.sql" in
  let cpy_in = Filename.concat tmp "in.cpy" in
  let ml_out = Filename.concat tmp "out.ml" in
  let mli_out = Filename.concat tmp "out.mli" in
  let ddl_out = Filename.concat tmp "out.sql" in
  write_text sql_in "CREATE TABLE items (id INT PRIMARY KEY, title VARCHAR(20));";
  write_text cpy_in
    "       01 ITEM-REC.\n          05 ITEM-ID PIC 9(9) COMP.\n          05 ITEM-NM PIC X(8).\n";

  let out_buf = Buffer.create 512 in
  let err_buf = Buffer.create 256 in
  let mem_io : Cli_runner.io =
    {
      Cli_runner.default_io with
      read_stdin = (fun () -> Ok "CREATE TABLE st (id INT PRIMARY KEY);");
      print_stdout = Buffer.add_string out_buf;
      print_stderr = Buffer.add_string err_buf;
    }
  in

  Test_runner.assert_int_eq ctx "run --help" 0
    (Cli_runner.run ~io:mem_io [ "--help" ]);
  Test_runner.assert_int_eq ctx "run --version" 0
    (Cli_runner.run ~io:mem_io [ "--version" ]);
  Test_runner.assert_int_eq ctx "run bad usage -> 2" 2
    (Cli_runner.run ~io:mem_io []);

  (* Migrate status (<none>), up, status (applied), verify, inspect, tamper verify -> 1, down *)
  Test_runner.assert_int_eq ctx "migrate status initial" 0
    (Cli_runner.run ~io:mem_io
       [ "migrate"; "status"; "--url"; db_url; "--dir"; mig_dir ]);
  Test_runner.assert_int_eq ctx "migrate up" 0
    (Cli_runner.run ~io:mem_io
       [ "migrate"; "up"; "--url"; db_url; "--dir"; mig_dir ]);
  Test_runner.assert_int_eq ctx "migrate status applied" 0
    (Cli_runner.run ~io:mem_io
       [ "migrate"; "status"; "--url"; db_url; "--dir"; mig_dir ]);
  Test_runner.assert_int_eq ctx "migrate verify ok" 0
    (Cli_runner.run ~io:mem_io
       [ "migrate"; "verify"; "--url"; db_url; "--dir"; mig_dir ]);
  Test_runner.assert_int_eq ctx "inspect items" 0
    (Cli_runner.run ~io:mem_io
       [ "inspect"; "--url"; db_url; "--table"; "items" ]);

  write_text up_p "CREATE TABLE items (id INT, tampered INT);";
  Test_runner.assert_int_eq ctx "migrate verify tampered -> 1" 1
    (Cli_runner.run ~io:mem_io
       [ "migrate"; "verify"; "--url"; db_url; "--dir"; mig_dir ]);
  write_text up_p "CREATE TABLE items (id INTEGER PRIMARY KEY, title TEXT);";
  Test_runner.assert_int_eq ctx "migrate down" 0
    (Cli_runner.run ~io:mem_io
       [ "migrate"; "down"; "--url"; db_url; "--dir"; mig_dir; "--steps"; "1" ]);

  (* sql-to-ocaml (stdin/stdout `-` and file + `--mli`), cpy-to-ocaml, cpy-to-sql *)
  Test_runner.assert_int_eq ctx "sql-to-ocaml stdin/stdout" 0
    (Cli_runner.run ~io:mem_io [ "sql-to-ocaml"; "-i"; "-"; "-o"; "-" ]);
  Test_runner.assert_int_eq ctx "sql-to-ocaml file+mli" 0
    (Cli_runner.run ~io:mem_io
       [
         "sql-to-ocaml";
         "-i";
         sql_in;
         "-o";
         ml_out;
         "--mli";
         mli_out;
         "--kind";
         "class";
       ]);
  Test_runner.assert_int_eq ctx "cpy-to-ocaml no mli" 0
    (Cli_runner.run ~io:mem_io
       [ "cpy-to-ocaml"; "-i"; cpy_in; "-o"; ml_out; "--kind"; "record" ]);
  Test_runner.assert_int_eq ctx "cpy-to-ocaml with mli" 0
    (Cli_runner.run ~io:mem_io
       [ "cpy-to-ocaml"; "-i"; cpy_in; "-o"; ml_out; "--mli"; mli_out ]);
  Test_runner.assert_int_eq ctx "cpy-to-sql" 0
    (Cli_runner.run ~io:mem_io
       [ "cpy-to-sql"; "-i"; cpy_in; "-o"; ddl_out; "--dialect"; "postgres" ]);

  (* Exercise Cli_runner.default_io channels directly (including >4096B read & Sys_error paths) *)
  Cli_runner.default_io.print_stdout "";
  Cli_runner.default_io.print_stderr "";
  Test_runner.assert_err ctx "default_io.read_file missing"
    (Cli_runner.default_io.read_file (Filename.concat tmp "nope.txt"))
    ignore;
  Test_runner.assert_err ctx "default_io.write_file missing dir"
    (Cli_runner.default_io.write_file
       ~path:(Filename.concat (Filename.concat tmp "no_dir") "x.txt")
       ~content:"x")
    ignore;

  let big_stdin_path = Filename.concat tmp "big_stdin.txt" in
  let big_text = String.make 5000 'A' in
  write_text big_stdin_path big_text;
  let saved_stdin = Unix.dup Unix.stdin in
  let r_fd = Unix.openfile big_stdin_path [ Unix.O_RDONLY ] 0o644 in
  Unix.dup2 r_fd Unix.stdin;
  Unix.close r_fd;
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "default_io.read_stdin >4KB"
    (Cli_runner.default_io.read_stdin ()) (fun s ->
      Test_runner.assert_int_eq ctx "5000 bytes" 5000 (String.length s));

  (* Point fd 0 to a write-only descriptor so reading stdin triggers Sys_error *)
  let w_only_path = Filename.concat tmp "wonly.txt" in
  let w_fd =
    Unix.openfile w_only_path [ Unix.O_WRONLY; Unix.O_CREAT; Unix.O_TRUNC ] 0o644
  in
  Unix.dup2 w_fd Unix.stdin;
  Unix.close w_fd;
  Test_runner.assert_err ctx "default_io.read_stdin Sys_error"
    (Cli_runner.default_io.read_stdin ()) ignore;
  Unix.dup2 saved_stdin Unix.stdin;
  Unix.close saved_stdin;

  (* Execute real bin/main.exe subprocess (both >=2 argv and 1 argv) so bin/main.ml is 100% covered *)
  let main_exe =
    Filename.concat Filename.parent_dir_name
      (Filename.concat "bin" "main.exe")
  in
  let main_rc_ok = run_exe_quiet main_exe [ "--version" ] in
  let main_rc_empty = run_exe_quiet main_exe [] in
  Test_runner.assert_int_eq ctx "bin/main.exe --version" 0 main_rc_ok;
  Test_runner.assert_int_eq ctx "bin/main.exe no args -> 2" 2 main_rc_empty;

  rm_rf tmp

(** Suite entrypoint for `test_codegen_and_cli`. *)
let () =
  Stdlib.exit
    (Test_runner.run_suite "codegen_and_cli"
       [
         { name = "codegen_compiles_and_docs"; fn = test_codegen_compiles_and_docs };
         { name = "cli_args_runner_and_main"; fn = test_cli_args_runner_and_main };
       ])
