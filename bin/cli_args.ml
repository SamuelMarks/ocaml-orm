(** Pure, exception-free command-line argument parser for the `ocaml-orm` CLI. *)

open Ocaml_orm
open Result_syntax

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
      flavor : Codegen.flavor;  (** `` `Record `` or `` `Class `` (`--kind`). *)
    }  (** `ocaml-orm sql-to-ocaml`. *)
  | Cpy_to_ocaml of {
      input : string;  (** Input `.cpy` path or `"-"` (`-i` / `--input`). *)
      output : string;  (** Output `.ml` path or `"-"` (`-o` / `--output`). *)
      mli_output : string option;  (** Optional output `.mli` path (`--mli`). *)
      flavor : Codegen.flavor;  (** `` `Record `` or `` `Class `` (`--kind`). *)
    }  (** `ocaml-orm cpy-to-ocaml`. *)
  | Cpy_to_sql of {
      input : string;  (** Input `.cpy` path or `"-"` (`-i` / `--input`). *)
      output : string;  (** Output `.sql` path or `"-"` (`-o` / `--output`). *)
      dialect : Dialect.t;  (** Target SQL dialect (`--dialect`). *)
    }  (** `ocaml-orm cpy-to-sql`. *)

(** Human-readable CLI help banner documenting all subcommands and flags. *)
let usage_text : string =
  String.concat "\n"
    [
      "Usage: ocaml-orm <command> [options]";
      "";
      "Commands:";
      "  migrate up      --url <url> --dir <dir> [--dry-run]";
      "  migrate down    --url <url> --dir <dir> [--steps <n>] [--dry-run]";
      "  migrate status  --url <url> --dir <dir>";
      "  migrate verify  --url <url> --dir <dir>";
      "  inspect         --url <url> --table <name>";
      "  sql-to-ocaml    -i <in.sql|-> -o <out.ml|-> [--mli <out.mli>] [--kind record|class]";
      "  cpy-to-ocaml    -i <in.cpy|-> -o <out.ml|-> [--mli <out.mli>] [--kind record|class]";
      "  cpy-to-sql      -i <in.cpy|-> -o <out.sql|-> [--dialect sqlite|postgres|mysql|db2|odbc]";
      "  --help, -h      Display this help message";
      "  --version, -V   Display semantic version";
      "";
    ]

(** Parses `--kind record|class` into {!Codegen.flavor}.
    @param s Raw `--kind` flag argument.
    @return Parsed flavor or `Error Cli_usage`. *)
let parse_flavor (s : string) : (Codegen.flavor, Error.t) result =
  match String.lowercase_ascii (String.trim s) with
  | "record" -> Ok `Record
  | "class" -> Ok `Class
  | other ->
      fail Error.Cli_usage
        ("Unknown --kind '" ^ other ^ "' (expected 'record' or 'class')")

(** Requires a non-empty option value [opt], failing with `Error Cli_usage` when missing.
    @param flag Flag name for diagnostic message.
    @param opt Candidate string option.
    @return Unwrapped non-empty string or error. *)
let require_flag ~(flag : string) (opt : string option) :
    (string, Error.t) result =
  match opt with
  | Some v when String.length v > 0 -> Ok v
  | _ -> fail Error.Cli_usage ("Missing required flag " ^ flag)

(** Parses flags for `migrate` subcommands (`--url`, `--dir`, `--steps`, `--dry-run`).
    @param allow_steps Whether `--steps` is accepted for this subcommand.
    @param allow_dry Whether `--dry-run` is accepted for this subcommand.
    @param args Remaining argument tokens.
    @return `(url, dir, steps, dry_run)` or `Error Cli_usage`. *)
let parse_migrate_flags ~(allow_steps : bool) ~(allow_dry : bool)
    (args : string list) : (string * string * int * bool, Error.t) result =
  let rec loop url dir steps dry = function
    | [] ->
        let* u = require_flag ~flag:"--url" url in
        let+ d = require_flag ~flag:"--dir" dir in
        (u, d, steps, dry)
    | "--url" :: v :: rest -> loop (Some v) dir steps dry rest
    | "--dir" :: v :: rest -> loop url (Some v) steps dry rest
    | "--dry-run" :: rest when allow_dry -> loop url dir steps true rest
    | "--steps" :: v :: rest when allow_steps -> (
        match int_of_string_opt v with
        | Some n when n > 0 -> loop url dir n dry rest
        | _ -> fail Error.Cli_usage ("Invalid positive integer for --steps: " ^ v))
    | tok :: _ -> fail Error.Cli_usage ("Unexpected migrate option: " ^ tok)
  in
  loop None None 1 false args

(** Parses flags for `sql-to-ocaml` and `cpy-to-ocaml` (`-i`, `-o`, `--mli`, `--kind`).
    @param args Remaining argument tokens.
    @return `(input, output, mli_opt, flavor)` or `Error Cli_usage`. *)
let parse_codegen_flags (args : string list) :
    (string * string * string option * Codegen.flavor, Error.t) result =
  let rec loop inp outp mli flv = function
    | [] ->
        let* i = require_flag ~flag:"-i/--input" inp in
        let+ o = require_flag ~flag:"-o/--output" outp in
        (i, o, mli, flv)
    | ("-i" | "--input") :: v :: rest -> loop (Some v) outp mli flv rest
    | ("-o" | "--output") :: v :: rest -> loop inp (Some v) mli flv rest
    | "--mli" :: v :: rest -> loop inp outp (Some v) flv rest
    | "--kind" :: v :: rest ->
        let* f = parse_flavor v in
        loop inp outp mli f rest
    | tok :: _ -> fail Error.Cli_usage ("Unexpected codegen option: " ^ tok)
  in
  loop None None None `Record args

(** Parses flags for `inspect` (`--url`, `--table`).
    @param args Remaining argument tokens.
    @return `(url, table)` or `Error Cli_usage`. *)
let parse_inspect_flags (args : string list) : (string * string, Error.t) result
    =
  let rec loop url tbl = function
    | [] ->
        let* u = require_flag ~flag:"--url" url in
        let+ t = require_flag ~flag:"--table" tbl in
        (u, t)
    | "--url" :: v :: rest -> loop (Some v) tbl rest
    | "--table" :: v :: rest -> loop url (Some v) rest
    | tok :: _ -> fail Error.Cli_usage ("Unexpected inspect option: " ^ tok)
  in
  loop None None args

(** Parses flags for `cpy-to-sql` (`-i`, `-o`, `--dialect`).
    @param args Remaining argument tokens.
    @return `(input, output, dialect)` or `Error Cli_usage`. *)
let parse_cpy_to_sql_flags (args : string list) :
    (string * string * Dialect.t, Error.t) result =
  let rec loop inp outp dial = function
    | [] ->
        let* i = require_flag ~flag:"-i/--input" inp in
        let+ o = require_flag ~flag:"-o/--output" outp in
        (i, o, dial)
    | ("-i" | "--input") :: v :: rest -> loop (Some v) outp dial rest
    | ("-o" | "--output") :: v :: rest -> loop inp (Some v) dial rest
    | "--dialect" :: v :: rest -> (
        match Dialect.of_string v with
        | Ok d -> loop inp outp d rest
        | Error _ -> fail Error.Cli_usage ("Unknown SQL dialect: " ^ v))
    | tok :: _ -> fail Error.Cli_usage ("Unexpected cpy-to-sql option: " ^ tok)
  in
  loop None None Dialect.Sqlite args

(** Parses raw CLI arguments (excluding `argv.(0)`) into a strongly-typed {!command}.
    @param args List of command-line arguments after executable name.
    @return Parsed {!command} or `Error Cli_usage`. *)
let parse (args : string list) : (command, Error.t) result =
  if List.exists (fun a -> String.equal a "--help" || String.equal a "-h") args
  then Ok Help
  else
    match args with
    | [] -> fail Error.Cli_usage "No command provided (run with --help)"
    | [ ("--version" | "-V" | "version") ] -> Ok Version
    | "migrate" :: "up" :: rest ->
        let+ url, dir, _, dry_run =
          parse_migrate_flags ~allow_steps:false ~allow_dry:true rest
        in
        Migrate_up { url; dir; dry_run }
    | "migrate" :: "down" :: rest ->
        let+ url, dir, steps, dry_run =
          parse_migrate_flags ~allow_steps:true ~allow_dry:true rest
        in
        Migrate_down { url; dir; steps; dry_run }
    | "migrate" :: "status" :: rest ->
        let+ url, dir, _, _ =
          parse_migrate_flags ~allow_steps:false ~allow_dry:false rest
        in
        Migrate_status { url; dir }
    | "migrate" :: "verify" :: rest ->
        let+ url, dir, _, _ =
          parse_migrate_flags ~allow_steps:false ~allow_dry:false rest
        in
        Migrate_verify { url; dir }
    | "inspect" :: rest ->
        let+ url, table = parse_inspect_flags rest in
        Inspect { url; table }
    | "sql-to-ocaml" :: rest ->
        let+ input, output, mli_output, flavor = parse_codegen_flags rest in
        Sql_to_ocaml { input; output; mli_output; flavor }
    | "cpy-to-ocaml" :: rest ->
        let+ input, output, mli_output, flavor = parse_codegen_flags rest in
        Cpy_to_ocaml { input; output; mli_output; flavor }
    | "cpy-to-sql" :: rest ->
        let+ input, output, dialect = parse_cpy_to_sql_flags rest in
        Cpy_to_sql { input; output; dialect }
    | cmd :: _ -> fail Error.Cli_usage ("Unknown command: " ^ cmd)
