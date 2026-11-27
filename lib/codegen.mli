(** Strongly-typed OCaml 5.5 `.ml` and `.mli` source code generator from SQL
    `CREATE TABLE` DDL and mainframe COBOL `.cpy` Copybooks. *)

(** Output representation style for generated OCaml domain models. *)
type flavor = [ `Record | `Class ]

(** Emits paired `(ml_source, mli_source)` strings from a normalized DDL JSON
    payload produced by `c-orm`'s SQL parser.
    @param flavor Output model style (`` `Record `` default, or `` `Class ``).
    @param ddl_json Normalized DDL metadata JSON string.
    @return `(ml_source, mli_source)` pair or {!Error.Sql_parse}. *)
val ddl_json_to_ocaml :
  ?flavor:flavor -> string -> (string * string, Error.t) result

(** Parses one or more SQL `CREATE TABLE` DDL statements via `c-orm`'s SQL
    parser and emits paired `(ml_source, mli_source)` strings with 100% `odoc`
    coverage in either record (`Schema` + `Repo.Make`) or OOP class
    (`Orm_class.repository`) flavor.
    @param flavor Output model style (`` `Record `` default, or `` `Class ``).
    @param sql Source SQL `CREATE TABLE` DDL text.
    @return `(ml_source, mli_source)` pair or {!Error.Parse} / {!Error.Sql_parse}. *)
val sql_to_ocaml :
  ?flavor:flavor -> string -> (string * string, Error.t) result

(** Parses a mainframe COBOL `.cpy` / `DCLGEN` Copybook and emits paired
    `(ml_source, mli_source)` strings with 100% `odoc` coverage, exact 38-digit
    {!Decimal.t} fields, sealed {!Schema.t} builders, and {!Copybook} wire
    helpers.
    @param flavor Output model style (`` `Record `` default, or `` `Class ``).
    @param copybook_src Source COBOL Copybook (`.cpy`) text.
    @return `(ml_source, mli_source)` pair or {!Error.Copybook_syntax}. *)
val copybook_to_ocaml :
  ?flavor:flavor -> string -> (string * string, Error.t) result
