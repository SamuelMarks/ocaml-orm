(** Exhaustive unit, lexer, parser, and CLI tests for [Test_runner] and
    [Ocaml_orm_tools] (`Check_no_unsafe`, `Check_coverage`, `Check_doc_coverage`,
    `Update_shields`, and all `*_cli.exe` wrappers). *)

open Ocaml_orm_test_support
open Ocaml_orm_tools

(** Creates a unique temporary directory under the system temp path.
    @param prefix Directory basename prefix.
    @return Path to the newly created directory. *)
let make_temp_dir prefix =
  let base = Filename.get_temp_dir_name () in
  let rec attempt n =
    let candidate =
      Filename.concat base
        (Printf.sprintf "%s_%d_%d" prefix (Unix.getpid ()) n)
    in
    if Sys.file_exists candidate then attempt (n + 1)
    else (
      Unix.mkdir candidate 0o755;
      candidate)
  in
  attempt 0

(** Writes UTF-8 string [content] to [path].
    @param path Target file path.
    @param content File text to write.
    @return [()]. *)
let write_text path content =
  let oc = open_out_bin path in
  output_string oc content;
  close_out oc

(** Recursively deletes a temporary file, symlink, or directory tree.
    @param path File or directory path to remove.
    @return [()]. *)
let rec rm_rf path =
  match Unix.lstat path with
  | exception Unix.Unix_error _ -> ()
  | st ->
      if st.Unix.st_kind = Unix.S_DIR then (
        let entries = Sys.readdir path in
        Array.iter (fun e -> rm_rf (Filename.concat path e)) entries;
        Unix.rmdir path)
      else Unix.unlink path

(** Spawns an external CLI binary directly without a shell and returns its exit code.
    @param exe Path to executable.
    @param args Argument list.
    @return Subprocess exit status. *)
let run_exe exe args =
  let null_dev = if Sys.win32 then "NUL" else "/dev/null" in
  let null_fd = Unix.openfile null_dev [ Unix.O_WRONLY ] 0o666 in
  let argv = Array.of_list (exe :: args) in
  let pid = Unix.create_process exe argv Unix.stdin null_fd null_fd in
  Unix.close null_fd;
  match snd (Unix.waitpid [] pid) with
  | Unix.WEXITED code -> code
  | Unix.WSIGNALED _ | Unix.WSTOPPED _ -> 128

(** Exercises every assertion helper and PRNG path in [Test_runner].
    @param ctx Outer test assertion context.
    @return [()]. *)
let test_harness_self ctx =
  let inner_ok = Test_runner.create_ctx () in
  Test_runner.assert_true inner_ok "t" true;
  Test_runner.assert_false inner_ok "f" false;
  Test_runner.assert_int_eq inner_ok "i" 7 7;
  Test_runner.assert_int32_eq inner_ok "i32" 7l 7l;
  Test_runner.assert_int64_eq inner_ok "i64" 7L 7L;
  Test_runner.assert_string_eq inner_ok "s" "abc" "abc";
  Test_runner.assert_bytes_eq inner_ok "b" (Bytes.of_string "xy")
    (Bytes.of_string "xy");
  Test_runner.assert_ok ~pp_err:Fun.id inner_ok "ok" (Ok 42) (fun v ->
      Test_runner.assert_int_eq inner_ok "v" 42 v);
  Test_runner.assert_err inner_ok "err" (Error "boom") (fun e ->
      Test_runner.assert_string_eq inner_ok "e" "boom" e);
  Test_runner.assert_int_eq ctx "no inner failures" 0
    (List.length (Test_runner.failures inner_ok));

  let inner_bad = Test_runner.create_ctx () in
  Test_runner.assert_true inner_bad "bad_t" false;
  Test_runner.assert_false inner_bad "bad_f" true;
  Test_runner.assert_int_eq inner_bad "bad_i" 1 2;
  Test_runner.assert_int32_eq inner_bad "bad_i32" 1l 2l;
  Test_runner.assert_int64_eq inner_bad "bad_i64" 1L 2L;
  Test_runner.assert_string_eq inner_bad "bad_s" "a" "b";
  Test_runner.assert_bytes_eq inner_bad "bad_b" (Bytes.of_string "a")
    (Bytes.of_string "b");
  Test_runner.assert_ok ~pp_err:Fun.id inner_bad "bad_ok" (Error "no") ignore;
  Test_runner.assert_err inner_bad "bad_err" (Ok 1) ignore;
  Test_runner.assert_int_eq ctx "nine inner failures" 9
    (List.length (Test_runner.failures inner_bad));

  let rng = Test_runner.make_rng 12345L in
  let r0 = Test_runner.next_int rng 0 in
  let r1 = Test_runner.next_int rng 10 in
  Test_runner.assert_int_eq ctx "clamped bound" 0 r0;
  Test_runner.assert_true ctx "bounded int" (r1 >= 0 && r1 < 10);

  let rc_pass =
    Test_runner.run_suite "mini-pass"
      [ { name = "ok"; fn = (fun c -> Test_runner.assert_true c "1" true) } ]
  in
  let rc_fail =
    Test_runner.run_suite "mini-fail"
      [ { name = "no"; fn = (fun c -> Test_runner.fail c "expected fail") } ]
  in
  Test_runner.assert_int_eq ctx "pass suite rc" 0 rc_pass;
  Test_runner.assert_int_eq ctx "fail suite rc" 1 rc_fail

(** Exercises 100% of [Check_no_unsafe] lexer, scanner, filesystem, and CLI paths.
    @param ctx Test assertion context.
    @return [()]. *)
let test_check_no_unsafe ctx =
  let clean_src =
    "(** Clean file. *)\x09\x0d\x0c\x0a"
    ^ "(* Nested (* \"comment\" {|quoted|} {not_q} \x0a *) comment *)\x0a"
    ^ "let s' = \"esc\\\"line1\x0aline2\\\x0acont\" ^ {q_one|multi\x0aline|q_one}\x0a"
    ^ "let r = { a = 1 } and c1 = 'a' and c2 = '\\x41' and f (x : 'a) : 'a = x\x0a"
    ^ "[@foo [nested] \"s\" (* attr comment *)\x0a]\x0a"
  in
  let vs_clean = Check_no_unsafe.check_source ~file:"clean.ml" clean_src in
  Test_runner.assert_int_eq ctx "clean source" 0 (List.length vs_clean);

  (* Unterminated / boundary token inputs *)
  List.iter
    (fun s ->
      ignore (Check_no_unsafe.check_source ~file:"edge.ml" s))
    [
      "(";
      "{";
      "{1";
      "{q|unterminated";
      "\"unterminated";
      "\"trailing_slash\\";
      "(* unterminated comment";
      "[@unterminated_attr";
      "'\\unterminated_char";
      "'";
    ];

  let dirty_src =
    "(* BISECT-IGNORE *)\x0a"
    ^ "[@@@coverage off]\x0a"
    ^ "[@@@ocaml.warning \"-32\"]\x0a"
    ^ "let a = Obj.magic 1\x0a"
    ^ "let b = Option.get None\x0a"
    ^ "let c = Result.get_ok (Ok 1)\x0a"
    ^ "let d = Result.get_error (Error 1)\x0a"
    ^ "let e = List.hd []\x0a"
    ^ "let f = List.tl []\x0a"
    ^ "let g1 () = Stdlib.failwith \"x\"\x0a"
    ^ "let g2 () = Stdlib.invalid_arg \"x\"\x0a"
    ^ "let h1 () = failwith \"y\"\x0a"
    ^ "let h2 () = invalid_arg \"y\"\x0a"
    ^ "let i () = assert false\x0a"
    ^ "let j1 () = raise Exit\x0a"
    ^ "let j2 () = raise_notrace Exit\x0a"
  in
  let vs_dirty = Check_no_unsafe.check_source ~file:"dirty.ml" dirty_src in
  Test_runner.assert_int_eq ctx "all 16 dirty constructs caught" 16
    (List.length vs_dirty);
  let vs_allow_raise =
    Check_no_unsafe.check_source ~allow_raise:true ~file:"dirty.ml" dirty_src
  in
  Test_runner.assert_int_eq ctx "allow_raise omits raise/raise_notrace" 14
    (List.length vs_allow_raise);

  let tmp = make_temp_dir "orm_unsafe_test" in
  let sub = Filename.concat tmp "sub" in
  let ign_b = Filename.concat tmp "_build" in
  let ign_o = Filename.concat tmp "_opam" in
  let ign_h = Filename.concat tmp ".hidden" in
  List.iter (fun d -> Unix.mkdir d 0o755) [ sub; ign_b; ign_o; ign_h ];
  let ok_ml = Filename.concat sub "ok.ml" in
  let ok_mli = Filename.concat sub "ok.mli" in
  write_text ok_ml clean_src;
  write_text ok_mli "(** Interface. *)\x0a";
  write_text (Filename.concat sub "note.txt") "ignored";
  write_text (Filename.concat sub "skip.pp.ml") dirty_src;
  write_text (Filename.concat sub "skip.pp.mli") dirty_src;
  write_text (Filename.concat ign_b "bad.ml") dirty_src;
  write_text (Filename.concat ign_o "bad.ml") dirty_src;
  write_text (Filename.concat ign_h "bad.ml") dirty_src;
  if not Sys.win32 then
    Unix.symlink "does_not_exist.ml" (Filename.concat sub "dangling.ml");

  Test_runner.assert_ok ~pp_err:Fun.id ctx "check_paths default allow_raise"
    (Check_no_unsafe.check_paths [ ok_ml; ok_mli ])
    (fun vs -> Test_runner.assert_int_eq ctx "0 violations" 0 (List.length vs));
  Test_runner.assert_int_eq ctx "run clean dir" 0
    (Check_no_unsafe.run [ tmp ]);
  Test_runner.assert_int_eq ctx "run default roots" 0 (Check_no_unsafe.run []);
  Test_runner.assert_int_eq ctx "run bad flag" 2
    (Check_no_unsafe.run [ "--bad-flag" ]);
  Test_runner.assert_int_eq ctx "run missing path" 2
    (Check_no_unsafe.run [ Filename.concat tmp "nope" ]);

  let bad_ml = Filename.concat sub "bad.ml" in
  write_text bad_ml dirty_src;
  Test_runner.assert_int_eq ctx "run dirty dir" 1
    (Check_no_unsafe.run [ "--allow-raise"; tmp ]);

  if not Sys.win32 then (
    Unix.chmod bad_ml 0o000;
    if Unix.geteuid () <> 0 then
      Test_runner.assert_int_eq ctx "unreadable file rc" 2
        (Check_no_unsafe.run [ bad_ml ]);
    Unix.chmod bad_ml 0o644);
  rm_rf tmp

(** Exercises 100% of [Check_coverage] XML, summary, source-instrumentation, and CLI paths.
    @param ctx Test assertion context.
    @return [()]. *)
let test_check_coverage ctx =
  let xml_gaps =
    Check_coverage.check_cobertura_xml ~target_prefixes:[ "lib/" ]
      ( "<?xml version=\"1.0\"?>\x0a  <coverage>\x0a  "
      ^ "<class filename=\"other/x.ml\" line-rate=\"0.0\"><lines><line number=\"1\" hits=\"0\"/></lines></class>"
      ^ "<class filename=\"lib/a.ml\" line-rate=\"0.5\">"
      ^ "<lines>"
      ^ "<line number=\"1\" hits=\"0\"/>"
      ^ "<line hits=\"1\" branch=\"true\" condition-coverage=\"50% (1/2)\"/>"
      ^ "<line number=\"3\" hits=\"2\" branch=\"false\"/>"
      ^ "</lines></class>"
      ^ "<class filename=\"lib\\b_win.ml\" line-rate=\"1.0\"/>"
      ^ "<class filename=\"lib/b.ml\" line-rate=\"not_float\"/>"
      ^ "<class filename=\"lib/c.ml\"/>"
      ^ "<class filename=\"unterminated_quote"
      ^ "<unterminated_tag" )
  in
  Test_runner.assert_int_eq ctx "3 xml gaps" 3 (List.length xml_gaps);

  let xml_empty =
    Check_coverage.check_cobertura_xml ~target_prefixes:[ "lib/" ]
      "<coverage></coverage>"
  in
  Test_runner.assert_int_eq ctx "missing target class gap" 1
    (List.length xml_empty);

  let sum_gaps =
    Check_coverage.check_bisect_summary ~target_prefixes:[ "lib/" ]
      ( "100.00%\x0910/10\x0dlib/ok1.ml\x0a"
      ^ "100% 2/2 lib/ok_pct.ml\x0a"
      ^ "100.00 % 2/2 lib/ok_sp.ml\x0a"
      ^ "lib/ok2.ml 100 %\x0a"
      ^ "none 0/0 lib/ok3.ml\x0a"
      ^ "75.00% 3/4 lib/bad.ml\x0a"
      ^ "100.00% 2/2 lib\\ok_win.ml\x0a"
      ^ "100.00% 5/5 other/ignored.ml\x0a" )
  in
  Test_runner.assert_int_eq ctx "1 summary gap" 1 (List.length sum_gaps);

  let tmp = make_temp_dir "orm_cov_test" in
  let libd = Filename.concat tmp "lib" in
  let rawd = Filename.concat libd "raw" in
  Unix.mkdir libd 0o755;
  Unix.mkdir rawd 0o755;
  if not Sys.win32 then
    Unix.symlink "missing_target.ml" (Filename.concat libd "dangling.ml");
  write_text (Filename.concat libd "note.txt") "not ml";
  write_text (Filename.concat libd "skip.pp.ml") "let x = 1\x0a";

  let m_types = Filename.concat libd "types_only.ml" in
  let m_cov = Filename.concat libd "covered.ml" in
  let m_flat = Filename.concat rawd "flat.ml" in
  let m_sum = Filename.concat libd "in_sum.ml" in
  let m_miss = Filename.concat libd "untested.ml" in
  let m_off1 = Filename.concat libd "off1.ml" in
  let m_off2 = Filename.concat libd "off2.ml" in
  let m_off3 = Filename.concat libd "off3.ml" in

  write_text m_types
    "(** Types. (* nested *) *)\x0alet_in_str = 0\x0atype t = int (* \"let x = 1\" *)\x0a";
  write_text m_cov
    "(** Covered. *)\x0alet f () = ignore (Obj.magic 0); \"esc\\\"str\" ^ (* c *) \"ok\"\x0a";
  write_text m_flat "(** Flat. *)\x0alet\x09(g)\x0d() = 1\x0a";
  write_text m_sum "(** In summary. *)\x0alet h () = 2\x0a";
  write_text m_miss "(** Missing. *)\x0alet u () = 3\x0a";
  write_text m_off1 "(** Off1. *)\x0a[@coverage off]\x0alet a = 1\x0a";
  write_text m_off2 "(** Off2. *)\x0a[@@@coverage off]\x0alet a = 1\x0a";
  write_text m_off3 "(** Off3. *)\x0a(* BISECT-IGNORE *)\x0alet a = 1\x0a";

  (* Default ?summary_content omitted + non-existent directory *)
  let gaps_no_sum =
    Check_coverage.check_all_modules_instrumented
      ~target_dirs:[ libd; Filename.concat tmp "no_such_dir" ]
      (Printf.sprintf "<class filename=\x22%s\x22/>" m_cov)
  in
  Test_runner.assert_int_eq ctx "off1+off2+off3+flat+sum+miss" 6
    (List.length gaps_no_sum);

  (* With summary_content covering m_sum directly and m_flat via flattened lib/flat.ml *)
  let summary_str =
    Printf.sprintf "100.00%% 1/1 %s\x0a100.00%% 1/1 %s\x0a" m_sum
      (Filename.concat libd "flat.ml")
  in
  let gaps_with_sum =
    Check_coverage.check_all_modules_instrumented ~summary_content:summary_str
      ~target_dirs:[ libd; m_cov ]
      (Printf.sprintf "<class filename=\x22%s\x22/>" m_cov)
  in
  Test_runner.assert_int_eq ctx "off1+off2+off3+miss" 4
    (List.length gaps_with_sum);

  if not Sys.win32 then (
    Unix.chmod m_miss 0o000;
    if Unix.geteuid () <> 0 then (
      let gaps_unreadable =
        Check_coverage.check_all_modules_instrumented ~target_dirs:[ m_miss ] ""
      in
      Test_runner.assert_int_eq ctx "unreadable module gap" 1
        (List.length gaps_unreadable));
    Unix.chmod m_miss 0o644);

  (* CLI run branches *)
  let xml_bad = Filename.concat tmp "bad.xml" in
  write_text xml_bad "<coverage></coverage>";
  Test_runner.assert_int_eq ctx "cov run no args" 2 (Check_coverage.run []);
  Test_runner.assert_int_eq ctx "cov run bad flag" 2
    (Check_coverage.run [ "--nope" ]);
  Test_runner.assert_int_eq ctx "cov run extra pos" 2
    (Check_coverage.run [ xml_bad; "extra.xml" ]);
  Test_runner.assert_int_eq ctx "cov run missing xml" 2
    (Check_coverage.run [ Filename.concat tmp "missing.xml" ]);
  Test_runner.assert_int_eq ctx "cov run missing summary" 2
    (Check_coverage.run
       [
         xml_bad;
         "--summary";
         Filename.concat tmp "missing.sum";
         "--dirs";
         libd ^ "/";
       ]);
  Test_runner.assert_int_eq ctx "cov run gaps fail" 1
    (Check_coverage.run [ xml_bad; "--dirs"; libd ^ "/" ]);
  let sum_valid = Filename.concat tmp "valid.sum" in
  write_text sum_valid summary_str;
  Test_runner.assert_int_eq ctx "cov run with existing summary" 1
    (Check_coverage.run
       [ xml_bad; "--summary"; sum_valid; "--dirs"; libd ^ "/" ]);

  rm_rf tmp

(** Exercises 100% of [Update_shields] badge rendering, parsing, insertion, and CLI paths.
    @param ctx Test assertion context.
    @return [()]. *)
let test_update_shields ctx =
  Test_runner.assert_string_eq ctx "c100" "brightgreen"
    (Update_shields.shield_color 100.0);
  Test_runner.assert_string_eq ctx "c95" "green"
    (Update_shields.shield_color 95.0);
  Test_runner.assert_string_eq ctx "c85" "yellowgreen"
    (Update_shields.shield_color 85.0);
  Test_runner.assert_string_eq ctx "c75" "yellow"
    (Update_shields.shield_color 75.0);
  Test_runner.assert_string_eq ctx "c65" "orange"
    (Update_shields.shield_color 65.0);
  Test_runner.assert_string_eq ctx "c40" "red"
    (Update_shields.shield_color 40.0);

  Test_runner.assert_string_eq ctx "clamp low" "0"
    (Update_shields.format_percentage (-3.0));
  Test_runner.assert_string_eq ctx "clamp high" "100"
    (Update_shields.format_percentage 120.0);
  Test_runner.assert_string_eq ctx "strip 1 zero" "97.5"
    (Update_shields.format_percentage 97.5);
  Test_runner.assert_string_eq ctx "keep 2 digits" "97.25"
    (Update_shields.format_percentage 97.25);

  (* Legacy badge replacement + CRLF / CR / no trailing LF *)
  let r_legacy =
    "# Title\x0d\x0a[![odoc](https://img.shields.io/badge/odoc-80%25-yellow.svg)](#)\x0d[![cov](https://img.shields.io/badge/coverage-80%25-yellow.svg)](#)"
  in
  let r_legacy2 =
    "[![d](https://x/badge/doc_coverage-1.svg)](#)\x0a[![t](https://x/badge/test_coverage-1.svg)](#)\x0a"
  in
  let r_legacy3 =
    "[![d](https://x/badge/doc%20coverage-1.svg)](#)\x0a[![t](https://x/badge/test%20coverage-1.svg)](#)\x0a"
  in
  let u1 =
    Update_shields.upsert_shield Doc_coverage 100.0
      (Update_shields.upsert_shield Test_coverage 100.0 r_legacy)
  in
  let u2 =
    Update_shields.upsert_shield Doc_coverage 90.0
      (Update_shields.upsert_shield Test_coverage 90.0 r_legacy2)
  in
  let u3 =
    Update_shields.upsert_shield Doc_coverage 80.0
      (Update_shields.upsert_shield Test_coverage 80.0 r_legacy3)
  in
  Test_runner.assert_true ctx "legacy updated"
    (String.includes ~affix:"doc%20coverage-100%25" u1
    && String.includes ~affix:"doc%20coverage-90%25" u2
    && String.includes ~affix:"doc%20coverage-80%25" u3);

  let ci_badge =
    "[![CI & \
     Release](https://github.com/SamuelMarks/ocaml-orm/actions/workflows/ci.yml/badge.svg)](https://github.com/SamuelMarks/ocaml-orm/actions/workflows/ci.yml)"
  in
  let u_ci =
    Update_shields.upsert_shield Doc_coverage 100.0
      (Update_shields.upsert_shield Test_coverage 100.0
         ("# H\x0a\x0a" ^ ci_badge ^ "\x0aBody\x0a"))
  in
  Test_runner.assert_true ctx "CI badge preserved"
    (String.includes ~affix:ci_badge u_ci
    && String.includes ~affix:"Doc Coverage: 100%" u_ci
    && String.includes ~affix:"Test Coverage: 100%" u_ci);
  (* Insertion into: non-license badge, empty, # Title + > quote, # Title + body, plain body *)
  List.iter
    (fun src ->
      let out = Update_shields.upsert_shield Doc_coverage 100.0 src in
      Test_runner.assert_true ctx "shield inserted"
        (String.includes ~affix:"Doc Coverage: 100%" out))
    [
      "# H\x0a\x0a[![CI](https://example.com/ci.svg)](#)\x0aBody\x0a";
      "";
      "# Title\x0a\x0a> Lead quote\x0a\x0aSection\x0a";
      "# Title\x0aImmediate body\x0a";
      "# OnlyTitle\x0a";
      "Plain text without heading\x0a";
    ];

  (* parse_bisect_percentage edge cases *)
  Test_runner.assert_ok ~pp_err:Fun.id ctx "zero total ratio"
    (Update_shields.parse_bisect_percentage "100.00%\x090/0\x0dlib/raw.ml\x0a")
    (fun p -> Test_runner.assert_string_eq ctx "0/0 -> 100" "100"
        (Update_shields.format_percentage p));
  Test_runner.assert_ok ~pp_err:Fun.id ctx "99.999 capped at 99.99"
    (Update_shields.parse_bisect_percentage
       "bad/tok 5/3 99999/100000 lib/big.ml\x0a")
    (fun p -> Test_runner.assert_string_eq ctx "99.99" "99.99"
        (Update_shields.format_percentage p));
  Test_runner.assert_ok ~pp_err:Fun.id ctx "partial bisect ratio"
    (Update_shields.parse_bisect_percentage "75.00% 3/4 lib/part.ml\x0a")
    (fun p -> Test_runner.assert_string_eq ctx "75" "75"
        (Update_shields.format_percentage p));
  Test_runner.assert_err ctx "no ratios"
    (Update_shields.parse_bisect_percentage "nothing here\x0a") ignore;

  (* parse_cobertura_percentage edge cases *)
  Test_runner.assert_err ctx "missing coverage root"
    (Update_shields.parse_cobertura_percentage "<other/>") ignore;
  Test_runner.assert_err ctx "missing line-rate"
    (Update_shields.parse_cobertura_percentage "<coverage branch-rate=\"1.0\"")
    ignore;
  Test_runner.assert_err ctx "unclosed attr quote"
    (Update_shields.parse_cobertura_percentage "<coverage line-rate=\"1.0>")
    ignore;
  Test_runner.assert_err ctx "bad line-rate float"
    (Update_shields.parse_cobertura_percentage
       "<coverage line-rate=\"abc\" branch-rate=\"1.0\">")
    ignore;
  Test_runner.assert_ok ~pp_err:Fun.id ctx "bad branch-rate fallback"
    (Update_shields.parse_cobertura_percentage
       "<coverage line-rate=\"0.85\" branch-rate=\"bad\"><class filename=\"lib/a.ml\" line-rate=\"1.0\"/></coverage>")
    (fun p -> Test_runner.assert_string_eq ctx "85" "85"
        (Update_shields.format_percentage p));
  Test_runner.assert_ok ~pp_err:Fun.id ctx "no branch-rate with xml header"
    (Update_shields.parse_cobertura_percentage
       "<?xml version=\"1.0\"?>\x0a<coverage line-rate=\"1.0\"><class filename=\"lib/a.ml\" line-rate=\"1.0\"/></coverage>")
    (fun p -> Test_runner.assert_string_eq ctx "100" "100"
        (Update_shields.format_percentage p));

  (* CLI run error & drift paths *)
  let tmp = make_temp_dir "orm_shields_test" in
  let libd = Filename.concat tmp "lib" in
  Unix.mkdir libd 0o755;
  let sample_ml = Filename.concat libd "sample.ml" in
  write_text sample_ml "(** Sample. *)\x0a";
  let readme = Filename.concat tmp "README.md" in
  write_text readme "# Demo\x0a\x0a[![License](https://example.com/l.svg)](#)\x0a";
  let sum_ok = Filename.concat tmp "ok.sum" in
  write_text sum_ok "Project coverage: 10/10\x0a";
  let sum_bad = Filename.concat tmp "bad.sum" in
  write_text sum_bad "no ratios\x0a";
  let xml_ok = Filename.concat tmp "ok.xml" in
  write_text xml_ok
    "<coverage line-rate=\"1.0\" branch-rate=\"1.0\"><class filename=\"lib/s.ml\" line-rate=\"1.0\"/></coverage>";
  let xml_gap = Filename.concat tmp "gap.xml" in
  write_text xml_gap "<coverage line-rate=\"1.0\" branch-rate=\"1.0\"></coverage>";
  let xml_bad = Filename.concat tmp "bad.xml" in
  write_text xml_bad "<bad/>";

  Test_runner.assert_int_eq ctx "shields no args" 2 (Update_shields.run []);
  Test_runner.assert_int_eq ctx "shields bad flag" 2
    (Update_shields.run [ "--nope" ]);
  Test_runner.assert_int_eq ctx "shields missing readme" 2
    (Update_shields.run
       [ "--readme"; Filename.concat tmp "nope.md"; "--doc-dirs"; libd ]);
  Test_runner.assert_int_eq ctx "shields missing doc dir" 2
    (Update_shields.run
       [ "--readme"; readme; "--doc-dirs"; Filename.concat tmp "nope" ]);
  Test_runner.assert_int_eq ctx "shields missing summary" 2
    (Update_shields.run
       [ "--readme"; readme; "--coverage-summary"; Filename.concat tmp "n.sum" ]);
  Test_runner.assert_int_eq ctx "shields bad summary" 2
    (Update_shields.run [ "--readme"; readme; "--coverage-summary"; sum_bad ]);
  Test_runner.assert_int_eq ctx "shields missing xml with summary" 2
    (Update_shields.run
       [
         "--readme";
         readme;
         "--coverage-summary";
         sum_ok;
         "--coverage-xml";
         Filename.concat tmp "n.xml";
       ]);
  Test_runner.assert_int_eq ctx "shields missing xml alone" 2
    (Update_shields.run
       [ "--readme"; readme; "--coverage-xml"; Filename.concat tmp "n.xml" ]);
  Test_runner.assert_int_eq ctx "shields bad xml alone" 2
    (Update_shields.run [ "--readme"; readme; "--coverage-xml"; xml_bad ]);

  (* Check drift before updating *)
  Test_runner.assert_int_eq ctx "shields check drift rc=1" 1
    (Update_shields.run
       [ "--readme"; readme; "--doc-dirs"; libd; "--check" ]);
  (* Summary only + summary with gap xml + xml only *)
  Test_runner.assert_int_eq ctx "shields summary only" 0
    (Update_shields.run [ "--readme"; readme; "--coverage-summary"; sum_ok ]);
  Test_runner.assert_int_eq ctx "shields summary + gap xml" 0
    (Update_shields.run
       [
         "--readme";
         readme;
         "--coverage-summary";
         sum_ok;
         "--coverage-xml";
         xml_gap;
       ]);
  Test_runner.assert_int_eq ctx "shields summary + ok xml" 0
    (Update_shields.run
       [
         "--readme";
         readme;
         "--coverage-summary";
         sum_ok;
         "--coverage-xml";
         xml_ok;
       ]);
  Test_runner.assert_int_eq ctx "shields xml ok + doc" 0
    (Update_shields.run
       [ "--readme"; readme; "--doc-dirs"; libd; "--coverage-xml"; xml_ok ]);
  Test_runner.assert_int_eq ctx "shields up to date" 0
    (Update_shields.run
       [
         "--readme";
         readme;
         "--doc-dirs";
         libd;
         "--coverage-xml";
         xml_ok;
         "--check";
       ]);

  if not Sys.win32 then (
    Unix.chmod readme 0o444;
    if Unix.geteuid () <> 0 then
      Test_runner.assert_int_eq ctx "shields readonly write fail" 2
        (Update_shields.run
           [ "--readme"; readme; "--coverage-xml"; xml_gap ]);
    Unix.chmod readme 0o644);

  rm_rf tmp

(** Exercises [Check_doc_coverage] across real workspace directories, lexer edge
    cases, compliant constructs, and every violation category, plus all CLI binaries.
    @param ctx Test assertion context.
    @return [()]. *)
let test_check_doc_coverage_and_clis ctx =
  (* 1. Audit the real codebase directories to exercise real-world constructs *)
  Test_runner.assert_int_eq ctx "workspace doc coverage pass" 0
    (Check_doc_coverage.run
       [ "../lib"; "../lib_ctypes"; "../bin"; "../tools" ]);

  (* 2. Compliant rich syntax showcase covering lexer & parser branches *)
  let rich_ok =
    "#!/usr/bin/env ocaml\x0a"
    ^ "(** Module\x09doc.\x0d\x0a *)\x09\x0d\x0c\x0a"
    ^ "(**)\x0a"
    ^ "(***)\x0a"
    ^ "(*** Banner comment *)\x0a"
    ^ "(* Nested (* \"s\" {|q|} {nonq} \x0a *) comment *)\x0a"
    ^ "[@attr [nested] \"str\" (* c *)\x0a]\x0a"
    ^ "(** Extra floating doc before item. *)\x0a"
    ^ "(* Comment between doc and item *)\x0a"
    ^ "[@item_attr]\x0a"
    ^ "(** Exception doc. *)\x0a"
    ^ "exception Custom_exn of int\x0a;;\x0a"
    ^ ";;\x0a"
    ^ "(** First doc after semi. *)\x0a"
    ^ "(** Second doc after semi. *)\x0a"
    ^ "open Stdlib\x0a"
    ^ ";;\x0a"
    ^ "(** Module type doc. *)\x0a"
    ^ "module type S = sig\x0a"
    ^ "  (** Poly\x09val.\x0d\x0a      @param x\x09Input.\x0d\x0a      @return Output. *)\x0a"
    ^ "  val id : 'a . ~x:('a -> 'a) -> 'a\x0a"
    ^ "  (** Op val.\x0a      @param a Left.\x0a      @param b Right.\x0a      @return Sum. *)\x0a"
    ^ "  val ( |+| ) : int -> int -> int\x0a"
    ^ "  (** Constant val. *)\x0a"
    ^ "  val zero : int\x0a"
    ^ "end\x0a"
    ^ "(** Submodule doc. *)\x0a"
    ^ "module M : sig\x0a"
    ^ "  (** Abstract. *)\x0a"
    ^ "  type t\x0a"
    ^ "end = struct\x0a"
    ^ "  open Stdlib\x0a"
    ^ "  (** Private variant. *)\x0a"
    ^ "  type t = private\x0a"
    ^ "    (** First ctor. *)\x0a"
    ^ "    | A of {\x0a"
    ^ "        mutable f1 : int; (** Trailing field doc on same line. *)\x0a"
    ^ "        (** Leading field doc. *)\x0a"
    ^ "        f2 : string;\x0a"
    ^ "      }\x0a"
    ^ "    (** Second ctor. *)\x0a"
    ^ "    | B\x0a"
    ^ "  (** Mutual alias. *)\x0a"
    ^ "  and u = Int.t\x0a"
    ^ "  and (** Doc after and. *) v = {\x0a"
    ^ "    x' : float; (** Field doc. *)\x0a"
    ^ "  }\x0a"
    ^ "end\x0a"
    ^ "include M\x0a"
    ^ "(** Doc before pipe variant. *)\x0a"
    ^ "type pipe_v = (** First pipe ctor. *) | P1\x0a"
    ^ "  (** Second pipe ctor before bar. *)\x0a"
    ^ "  | P2\x0a"
    ^ "(** Class type doc. *)\x0a"
    ^ "class type virtual ct = object\x0a"
    ^ "  (** Instance val. *)\x0a"
    ^ "  val mutable v : int\x0a"
    ^ "  (** Virtual method.\x0a      @return Value. *)\x0a"
    ^ "  method virtual get : int\x0a"
    ^ "  (** Second virtual method.\x0a      @return Next. *)\x0a"
    ^ "  method virtual next : int\x0a"
    ^ "end\x0a"
    ^ "(** Concrete class.\x0a    @param init Initial value.\x0a    @param unit Unit trigger. *)\x0a"
    ^ "class c (init : int) () = object\x0a"
    ^ "  (** Stored. *)\x0a"
    ^ "  val v = begin init end\x0a"
    ^ "  (** Private getter.\x0a      @param () Unit.\x0a      @return Current. *)\x0a"
    ^ "  method private get () = [| v |]\x0a"
    ^ "end\x0a"
    ^ "(** Complex params.\x0a"
    ^ "    @param a Labeled.\x0a"
    ^ "    @param b Opt.\x0a"
    ^ "    @param c Punned.\x0a"
    ^ "    @param d Tilde paren.\x0a"
    ^ "    @param e Quest paren.\x0a"
    ^ "    @param Mod First-class module.\x0a"
    ^ "    @param unit Unit.\x0a"
    ^ "    @param _arg Destructured tuple.\x0a"
    ^ "    @param xUnused Underscore param.\x0a"
    ^ "    @param z Trailing fun param.\x0a"
    ^ "    @return Result integer. *)\x0a"
    ^ "let rec complex ~a:(a0 : (int)) ?b:(b0 = 1) ~c ~(d : (int)) ?(e : int option) (module Mod : S) () ((p, q) : int * int) _xUnused : int -> int = fun (z : int) ->\x0a"
    ^ "  (* comment after arrow *) let open Int in\x0a"
    ^ "  let s = \"line1\\\x0aline2\x0aline3\\\"\" ^ {q_one|multi\x0aline|q_one} in\x0a"
    ^ "  let ch1 = 'a' and ch2 = '\\n' and num = 3.14 in\x0a"
    ^ "  let ( let* ) x f = f x in\x0a"
    ^ "  let* y = 0 + (** inline expr doc *) (let local_p = a0 in local_p) + b0 + c + d + p + q + z + String.length s + Char.code ch1 + Char.code ch2 + Float.to_int num + (match e with Some v -> v | None -> Mod.zero) in\x0a"
    ^ "  y\x0a"
    ^ "(** Mutual operator.\x0a    @param l Left.\x0a    @param r Right.\x0a    @return Sum. *)\x0a"
    ^ "and ( +! ) l r = l + r\x0a"
    ^ "(** Function keyword.\x0a    @param v Input.\x0a    @return Mapped. *)\x0a"
    ^ "and by_fn = function 0 -> 1 | n -> n\x0a"
    ^ "(** Unit entry. *)\x0a"
    ^ "let () = let open Stdlib in ignore (complex ~a:1 ~c:2 ~d:3 (module struct let id ~x = x 0 let ( |+| ) = ( + ) let zero = 0 end) () (4, 5) 6 7 +! by_fn 0)\x0a"
    ^ ";;\x0a"
    ^ "(** Trailing doc at EOF. *)\x0a"
  in
  let vs_rich =
    Check_doc_coverage.check_source ~is_mli:false ~file:"rich.ml" rich_ok
  in
  Test_runner.assert_int_eq ctx "rich compliant 0 violations" 0
    (List.length vs_rich);

  (* 3. Comprehensive violations showcase hitting every diagnostic & malformed fallback *)
  let all_violations_src =
    "(* Missing top-of-file docstring + BISECT-IGNORE *)\x0a"
    ^ "[@coverage off]\x0a"
    ^ "[@warning \"-32\"]\x0a"
    ^ "let _ = Obj.magic 1, Stdlib.magic 1, Option.get None, List.hd [], List.tl []\x0a"
    ^ "exception Undoc_exn\x0a"
    ^ "exception\x0a;;\x0a"
    ^ "module Undoc_mod = struct\x0a"
    ^ "  type r = { bad_field : int }\x0a"
    ^ "  and s = C1 | C2 of { bad_inline : string }\x0a"
    ^ "  and = int\x0a"
    ^ "end\x0a"
    ^ "module : sig val v1 : int -> int end = struct let v1 x = x end\x0a"
    ^ "(**   *)\x0a"
    ^ "val empty_doc_val : int -> int\x0a"
    ^ "(** Missing param and return. *)\x0a"
    ^ "val bad_sig_val : ~lbl:int -> ?opt:string -> int\x0a"
    ^ "val\x0a;;\x0a"
    ^ "class undoc_cls x = object\x0a"
    ^ "  val bad_v = x\x0a"
    ^ "  val = 1\x0a"
    ^ "  method bad_m y = y\x0a"
    ^ "  (**   *)\x0a"
    ^ "  method empty_m = 1\x0a"
    ^ "  (** Missing return and param. *)\x0a"
    ^ "  method missing_tags z = z\x0a"
    ^ "  method = 0\x0a"
    ^ "end\x0a"
    ^ "(**   *)\x0a"
    ^ "class empty_doc_cls = object end\x0a"
    ^ "(** Missing class param. *)\x0a"
    ^ "class param_cls a () = object end\x0a"
    ^ "class\x0a;;\x0a"
    ^ "let undoc_fn x = x\x0a"
    ^ "(**   *)\x0a"
    ^ "let empty_fn x = x\x0a"
    ^ "(** Missing function keyword tags. *)\x0a"
    ^ "let bad_function = function 0 -> 0 | n -> n\x0a"
    ^ "(** Missing callable param and return. *)\x0a"
    ^ "let bad_callable a () = a\x0a"
    ^ "let (a, b) = (1, 2)\x0a"
    ^ ";;\x0a"
    ^ "42\x0a"
  in
  let vs_bad =
    Check_doc_coverage.check_source ~is_mli:false ~file:"bad.ml"
      all_violations_src
  in
  Test_runner.assert_true ctx "many violations caught"
    (List.length vs_bad >= 25);

  (* Empty file + unclosed tokens / syntax boundaries *)
  let vs_empty =
    Check_doc_coverage.check_source ~is_mli:true ~file:"empty.mli" ""
  in
  Test_runner.assert_int_eq ctx "empty file violation" 1 (List.length vs_empty);

  List.iter
    (fun snippet ->
      ignore
        (Check_doc_coverage.check_source ~is_mli:false ~file:"edge.ml" snippet))
    [
      "#!/bin/sh";
      "\"unclosed_str";
      "\"slash_eof\\";
      "{";
      "{1";
      "{q|unclosed_quoted";
      "(* unclosed_comment";
      "[@unclosed_attr";
      "'\\unclosed_char";
      "'";
      "(** Top. *)\x0amodule U = struct type t";
      "(** Top. *)\x0aclass c = object method m (x = 1";
      "(** Top. *)\x0amodule U = struct let x = 1";
      "(** Top. *)\x0aclass c = object val x = 1";
      "(** Top. *)\x0atype t = { a : { b : int }";
      "(** Top. *)\x0atype t = A of { a : { b : int }";
      "(** Top. *)\x0aval f : (int -> int";
      "(** Top. *)\x0alet f ~a:(x = 1";
      "(** Top. *)\x0alet f ~(b = 1";
      "(** Top. *)\x0alet f (module M = 1";
      "(** Top. *)\x0alet f ( (* empty paren *) ) 'tv = fun (y";
      "(** Top. *)\x0alet open Stdlib in ()";
      "(** Top. *)\x0alet f x = x and+ open Stdlib";
      "(** Top. *)\x0atype t = int and";
      "(** Top. *)\x0alet x = 1 and";
      "(** Top. *)\x0alet f = 1 (** same-line doc *) (** next doc *)\x0a(** doc2 *)\x0alet g = 2";
      "(** Top. *)\x0atype t = | (** arm doc *)\x0a| A (** next arm doc *)\x0a| B";
    ];

  (* Filesystem & compute_stats edge cases: empty dir, default roots, unreadable file, violations cap *)
  let tmp = make_temp_dir "orm_doc_stats_test" in
  let empty_sub = Filename.concat tmp "empty_sub" in
  let ign_b = Filename.concat tmp "_build" in
  let ign_o = Filename.concat tmp "_opam" in
  let ign_dot = Filename.concat tmp ".dot" in
  List.iter (fun d -> Unix.mkdir d 0o755) [ empty_sub; ign_b; ign_o; ign_dot ];
  write_text (Filename.concat empty_sub "readme.txt") "not ocaml";
  write_text (Filename.concat empty_sub "skip.pp.ml") "bad";
  write_text (Filename.concat empty_sub "skip.pp.mli") "bad";
  if not Sys.win32 then
    Unix.symlink "missing.ml" (Filename.concat empty_sub "dangling.ml");

  Test_runner.assert_ok ~pp_err:Fun.id ctx "empty dir 100%"
    (Check_doc_coverage.compute_stats [ tmp ])
    (fun st ->
      Test_runner.assert_int_eq ctx "0 files" 0 st.files_checked;
      Test_runner.assert_int_eq ctx "0 items" 0 st.total_items);

  Test_runner.assert_ok ~pp_err:Fun.id ctx "default empty paths list"
    (Check_doc_coverage.compute_stats [])
    ignore;

  (* Violations run -> rc = 1 + high item count to test 99.99% cap *)
  let many_ok_buf = Buffer.create 4096 in
  Buffer.add_string many_ok_buf "(** Top. *)\x0a";
  for idx = 1 to 10005 do
    Buffer.add_string many_ok_buf
      (Printf.sprintf "(** Doc %d. *)\x0alet v_%d = %d\x0a" idx idx idx)
  done;
  Buffer.add_string many_ok_buf "let missing_one = 0\x0a";
  let cap_ml = Filename.concat tmp "cap.ml" in
  write_text cap_ml (Buffer.contents many_ok_buf);
  Test_runner.assert_int_eq ctx "doc run fail rc=1" 1
    (Check_doc_coverage.run [ cap_ml ]);

  if not Sys.win32 then (
    Unix.chmod cap_ml 0o000;
    if Unix.geteuid () <> 0 then
      Test_runner.assert_int_eq ctx "doc run unreadable rc=2" 2
        (Check_doc_coverage.run [ cap_ml ]);
    Unix.chmod cap_ml 0o644);

  (* Exercise all 4 CLI executables with BOTH 0 arguments and >= 1 arguments *)
  let clean_dir = Filename.concat tmp "clean_cli" in
  Unix.mkdir clean_dir 0o755;
  let c_ml = Filename.concat clean_dir "m.ml" in
  write_text c_ml "(** Mod. *)\x0a";
  let c_xml = Filename.concat clean_dir "cov.xml" in
  write_text c_xml
    (Printf.sprintf
       "<coverage line-rate=\"1.0\" branch-rate=\"1.0\"><class filename=\x22%s\x22 line-rate=\"1.0\"/></coverage>"
       c_ml);
  let c_readme = Filename.concat clean_dir "README.md" in
  write_text c_readme "# R\x0a";

  let tools_dir = Filename.concat Filename.parent_dir_name "tools" in
  let doc_cli = Filename.concat tools_dir "check_doc_coverage_cli.exe" in
  let cov_cli = Filename.concat tools_dir "check_coverage_cli.exe" in
  let unsafe_cli = Filename.concat tools_dir "check_no_unsafe_cli.exe" in
  let shields_cli = Filename.concat tools_dir "update_shields_cli.exe" in

  Test_runner.assert_int_eq ctx "doc cli 0 args" 0
    (run_exe doc_cli []);
  Test_runner.assert_int_eq ctx "doc cli 1 arg" 0
    (run_exe doc_cli [ clean_dir ]);
  Test_runner.assert_int_eq ctx "doc cli missing path -> 2" 2
    (run_exe doc_cli [ Filename.concat tmp "no_such_dir" ]);

  Test_runner.assert_int_eq ctx "cov cli 0 args" 2
    (run_exe cov_cli []);
  Test_runner.assert_int_eq ctx "cov cli args" 0
    (run_exe cov_cli [ c_xml; "--dirs"; clean_dir ]);

  Test_runner.assert_int_eq ctx "unsafe cli 0 args" 0
    (run_exe unsafe_cli []);
  Test_runner.assert_int_eq ctx "unsafe cli 1 arg" 0
    (run_exe unsafe_cli [ clean_dir ]);
  Test_runner.assert_int_eq ctx "unsafe cli bad flag -> 2" 2
    (run_exe unsafe_cli [ "--unknown-flag" ]);

  Test_runner.assert_int_eq ctx "shields cli 0 args" 2
    (run_exe shields_cli []);
  Test_runner.assert_int_eq ctx "shields cli args" 0
    (run_exe shields_cli [ "--readme"; c_readme; "--doc-dirs"; clean_dir ]);

  rm_rf tmp

(** Test suite entrypoint running all quality gate tool tests. *)
let () =
  let code =
    Test_runner.run_suite "quality_tools"
      [
        { name = "test_harness_self"; fn = test_harness_self };
        { name = "test_check_no_unsafe"; fn = test_check_no_unsafe };
        { name = "test_check_coverage"; fn = test_check_coverage };
        { name = "test_update_shields"; fn = test_update_shields };
        {
          name = "test_check_doc_coverage_and_clis";
          fn = test_check_doc_coverage_and_clis;
        };
      ]
  in
  Stdlib.exit code
