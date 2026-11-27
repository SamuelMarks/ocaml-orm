(** Pure, exception-free command-line argument parser for the `ocaml-orm` CLI. *)

(** Parsed top-level command requested by the user. *)
type command =
  | Help  (** Print CLI usage synopsis (`--help` / `-h`). *)
  | Version  (** Print semantic version (`--version` / `-V`). *)
  | Migrate_up of {
      url : string;  (** Database connection URL (`--url`). *)
      dir : string;  (** Migrations directory path (`--dir`). *)
      dry_run : bool;  (** Plan without mutating (`--dry-run`). *)
    }  (** `ocaml-orm migrate up`. *)
  | Migrate_down of {
      url : string;  (** Database connection URL (`--url`). *)
      dir : string;  (** Migrations directory path (`--dir`). *)
      steps : int;  (** Number of steps to roll back (`--steps`, default `1`). *)
      dry_run : bool;  (** Plan without mutating (`--dry-run`). *)
    }  (** `ocaml-orm migrate down`. *)
  | Migrate_status of {
      url : string;  (** Database connection URL (`--url`). *)
      dir : string;  (** Migrations directory path (`--dir`). *)
    }  (** `ocaml-orm migrate status`. *)
  | Migrate_verify of {
      url : string;  (** Database connection URL (`--url`). *)
      dir : string;  (** Migrations directory path (`--dir`). *)
    }  (** `ocaml-orm migrate verify`. *)
  | Inspect of {
      url : string;  (** Database connection URL (`--url`). *)
      table : string;  (** SQL table name (`--table`). *)
    }  (** `ocaml-orm inspect`. *)
  | Sql_to_ocaml of {
      input : string;  (** Input `.sql` path or `"-"` (`-i` / `--input`). *)
      output : string;  (** Output `.ml` path or `"-"` (`-o` / `--output`). *)
      mli_output : string option;  (** Optional output `.mli` path (`--mli`). *)
      flavor : Ocaml_orm.Codegen.flavor;  (** `` `Record `` or `` `Class `` (`--kind`). *)
    }  (** `ocaml-orm sql-to-ocaml`. *)
  | Cpy_to_ocaml of {
      input : string;  (** Input `.cpy` path or `"-"` (`-i` / `--input`). *)
      output : string;  (** Output `.ml` path or `"-"` (`-o` / `--output`). *)
      mli_output : string option;  (** Optional output `.mli` path (`--mli`). *)
      flavor : Ocaml_orm.Codegen.flavor;  (** `` `Record `` or `` `Class `` (`--kind`). *)
    }  (** `ocaml-orm cpy-to-ocaml`. *)
  | Cpy_to_sql of {
      input : string;  (** Input `.cpy` path or `"-"` (`-i` / `--input`). *)
      output : string;  (** Output `.sql` path or `"-"` (`-o` / `--output`). *)
      dialect : Ocaml_orm.Dialect.t;  (** Target SQL dialect (`--dialect`). *)
    }  (** `ocaml-orm cpy-to-sql`. *)

(** Human-readable CLI help banner documenting all subcommands and flags. *)
val usage_text : string

(** Parses raw CLI arguments (excluding `argv.(0)`) into a strongly-typed {!command}.
    @param args List of command-line arguments after executable name.
    @return Parsed {!command} or `Error Cli_usage`. *)
val parse : string list -> (command, Ocaml_orm.Error.t) result
