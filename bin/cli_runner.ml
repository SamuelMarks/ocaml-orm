(** Testable capability-injected command runner for the `ocaml-orm` CLI. *)

open Ocaml_orm
open Result_syntax

(** Injected I/O capability record allowing pure in-memory unit testing of all CLI paths. *)
type io = {
  read_stdin : unit -> (string, Error.t) result;  (** Reads all bytes from standard input. *)
  read_file : string -> (string, Error.t) result;  (** Reads all bytes from filesystem path. *)
  write_file : path:string -> content:string -> (unit, Error.t) result;  (** Writes [content] atomically to filesystem [path]. *)
  print_stdout : string -> unit;  (** Appends text to standard output. *)
  print_stderr : string -> unit;  (** Appends diagnostic text to standard error. *)
}

(** Reads all remaining bytes from [ic] into a string.
    @param ic Input channel.
    @return Full channel contents. *)
let read_all_channel (ic : in_channel) : string =
  let buf = Buffer.create 4096 in
  let tmp = Bytes.create 4096 in
  let rec loop () =
    let n = input ic tmp 0 4096 in
    if n > 0 then (
      Buffer.add_subbytes buf tmp 0 n;
      loop ())
  in
  loop ();
  Buffer.contents buf

(** Production OS I/O capability implementation backed by `Stdlib` channels. *)
let default_io : io =
  {
    read_stdin =
      (fun () ->
        try Ok (read_all_channel stdin)
        with Sys_error msg -> fail Error.Io_failure msg);
    read_file =
      (fun path ->
        try Ok (In_channel.with_open_bin path read_all_channel)
        with Sys_error msg -> fail Error.Io_failure msg);
    write_file =
      (fun ~path ~content ->
        try
          Out_channel.with_open_bin path (fun oc -> output_string oc content);
          Ok ()
        with Sys_error msg -> fail Error.Io_failure msg);
    print_stdout = (fun s -> output_string stdout s; flush stdout);
    print_stderr = (fun s -> output_string stderr s; flush stderr);
  }

(** Reads input from stdin when [src] is `"-"`, or from file [src] otherwise.
    @param io I/O capability record.
    @param src Input path or `"-"`.
    @return Loaded UTF-8 text or error. *)
let read_source ~(io : io) (src : string) : (string, Error.t) result =
  if String.equal src "-" then io.read_stdin () else io.read_file src

(** Writes [content] to stdout when [dst] is `"-"`, or to file [dst] otherwise.
    @param io I/O capability record.
    @param dst Output path or `"-"`.
    @param content Output text.
    @return [Ok ()] or error. *)
let write_dest ~(io : io) ~(dst : string) ~(content : string) :
    (unit, Error.t) result =
  if String.equal dst "-" then (
    io.print_stdout content;
    Ok ())
  else io.write_file ~path:dst ~content

(** Executes a parsed {!Cli_args.command} using [io].
    @param io Injected I/O capability table.
    @param cmd Parsed CLI command.
    @return [Ok ()] on success, or {!Error.t} on failure. *)
let execute ~(io : io) (cmd : Cli_args.command) : (unit, Error.t) result =
  match cmd with
  | Cli_args.Help ->
      io.print_stdout Cli_args.usage_text;
      Ok ()
  | Cli_args.Version ->
      let+ ver = Db.version () in
      io.print_stdout ("ocaml-orm " ^ ver ^ "\n")
  | Cli_args.Migrate_up { url; dir; dry_run } ->
      Db.with_connection url (fun db ->
          let+ n = Migrations.up ~dry_run ~dir db in
          io.print_stdout (Printf.sprintf "Applied %d migration(s).\n" n))
  | Cli_args.Migrate_down { url; dir; steps; dry_run } ->
      Db.with_connection url (fun db ->
          let+ () = Migrations.down ~dry_run ~steps ~dir db in
          io.print_stdout
            (Printf.sprintf "Rolled back %d migration step(s).\n" steps))
  | Cli_args.Migrate_status { url; dir } ->
      Db.with_connection url (fun db ->
          let+ st = Migrations.current_version ~dir db in
          let v_disp =
            if String.length st.latest_version = 0 then "<none>"
            else st.latest_version
          in
          io.print_stdout
            (Printf.sprintf "Version: %s (applied: %d)\n" v_disp
               st.applied_count))
  | Cli_args.Migrate_verify { url; dir } ->
      Db.with_connection url (fun db ->
          let+ _ok = Migrations.verify ~dir db in
          io.print_stdout "Checksums OK.\n")
  | Cli_args.Inspect { url; table } ->
      Db.with_connection url (fun db ->
          protect
            ~acquire:(fun () -> Migrations.inspect_table db table)
            ~release:Abstract_row.close
            (fun rs ->
              let+ json = Abstract_row.to_json rs in
              io.print_stdout (json ^ "\n")))
  | Cli_args.Sql_to_ocaml { input; output; mli_output; flavor } ->
      let* sql = read_source ~io input in
      let* ml_src, mli_src = Codegen.sql_to_ocaml ~flavor sql in
      let* () = write_dest ~io ~dst:output ~content:ml_src in
      (match mli_output with
      | None -> Ok ()
      | Some mli_dst -> write_dest ~io ~dst:mli_dst ~content:mli_src)
  | Cli_args.Cpy_to_ocaml { input; output; mli_output; flavor } ->
      let* copybook_src = read_source ~io input in
      let* ml_src, mli_src = Codegen.copybook_to_ocaml ~flavor copybook_src in
      let* () = write_dest ~io ~dst:output ~content:ml_src in
      (match mli_output with
      | None -> Ok ()
      | Some mli_dst -> write_dest ~io ~dst:mli_dst ~content:mli_src)
  | Cli_args.Cpy_to_sql { input; output; dialect } ->
      let* cpy_src = read_source ~io input in
      let* sql_out =
        protect
          ~acquire:(fun () -> Copybook.parse_string cpy_src)
          ~release:Copybook.close
          (fun cpy -> Copybook.emit_ddl dialect cpy)
      in
      write_dest ~io ~dst:output ~content:(sql_out ^ "\n")

(** Parses [argv_tail] and executes the resulting command, returning a POSIX exit
    code (`0` on success, `2` on CLI usage error, `1` on runtime error).
    @param io Optional custom I/O capability table (defaults to {!default_io}).
    @param argv_tail Arguments following executable name.
    @return POSIX process exit status code. *)
let run ?(io : io = default_io) (argv_tail : string list) : int =
  match Cli_args.parse argv_tail with
  | Error err ->
      io.print_stderr ("Error: " ^ Error.to_string err ^ "\n");
      2
  | Ok cmd -> (
      match execute ~io cmd with
      | Ok () -> 0
      | Error err ->
          io.print_stderr ("Error: " ^ Error.to_string err ^ "\n");
          1)
