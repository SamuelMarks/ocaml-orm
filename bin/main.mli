(** Thin executable entrypoint for the `ocaml-orm` command-line tool. *)

(** Runs the CLI against `Sys.argv` and returns the POSIX exit code.
    @param argv Full `Sys.argv` array including executable path at index `0`.
    @return POSIX exit code (`0`, `1`, or `2`). *)
val main_argv : string array -> int
