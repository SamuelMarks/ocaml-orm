(** Thin executable entrypoint for the `ocaml-orm` command-line tool. *)

(** Runs the CLI against `Sys.argv` and returns the POSIX exit code.
    @param argv Full `Sys.argv` array including executable path at index `0`.
    @return POSIX exit code (`0`, `1`, or `2`). *)
let main_argv (argv : string array) : int =
  let n = Array.length argv in
  let tail =
    if n <= 1 then [] else Array.sub argv 1 (n - 1) |> Array.to_list
  in
  Ocaml_orm_cli.Cli_runner.run tail

(** CLI process entry point invoking {!main_argv} on [Sys.argv]. *)
let () =
  let rc = main_argv Sys.argv in
  if rc <> 0 then Stdlib.at_exit (fun () -> Stdlib.exit rc)
