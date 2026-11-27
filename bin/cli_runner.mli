(** Testable capability-injected command runner for the `ocaml-orm` CLI. *)

(** Injected I/O capability record allowing pure in-memory unit testing of all CLI paths. *)
type io = {
  read_stdin : unit -> (string, Ocaml_orm.Error.t) result;  (** Reads all bytes from standard input. *)
  read_file : string -> (string, Ocaml_orm.Error.t) result;  (** Reads all bytes from filesystem path. *)
  write_file : path:string -> content:string -> (unit, Ocaml_orm.Error.t) result;  (** Writes [content] atomically to filesystem [path]. *)
  print_stdout : string -> unit;  (** Appends text to standard output. *)
  print_stderr : string -> unit;  (** Appends diagnostic text to standard error. *)
}

(** Production OS I/O capability implementation backed by `Stdlib` channels. *)
val default_io : io

(** Executes a parsed {!Cli_args.command} using [io].
    @param io Injected I/O capability table.
    @param cmd Parsed CLI command.
    @return [Ok ()] on success, or {!Ocaml_orm.Error.t} on failure. *)
val execute : io:io -> Cli_args.command -> (unit, Ocaml_orm.Error.t) result

(** Parses [argv_tail] and executes the resulting command, returning a POSIX exit
    code (`0` on success, `2` on CLI usage error, `1` on runtime error).
    @param io Optional custom I/O capability table (defaults to {!default_io}).
    @param argv_tail Arguments following executable name.
    @return POSIX process exit status code. *)
val run : ?io:io -> string list -> int
