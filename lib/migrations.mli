(** Transactional UP/DOWN SQL migrations, SHA-256 checksum verification, live
    table introspection, declarative schema diffing, and index DDL emitters. *)

(** Migration status snapshot reported by {!current_version}. *)
type status = {
  latest_version : string;  (** Latest applied migration version (`""` when none). *)
  applied_count : int;  (** Total number of applied migrations in tracking table. *)
}

(** UP and DOWN SQL migration pair computed by {!diff_schemas_to_sql}. *)
type schema_diff = {
  up_sql : string;  (** Forward `ALTER TABLE` / `CREATE` migration SQL. *)
  down_sql : string;  (** Reverse `ALTER TABLE` / `DROP` rollback SQL. *)
}

(** Applies pending `UP` SQL migrations located in [dir] against [db].
    @param dry_run When [true], validates and plans without mutating [db] (default [false]).
    @param dir Filesystem directory containing versioned SQL migration files.
    @param db Active database connection handle.
    @return Count of newly applied (or planned) migrations, or error. *)
val up : ?dry_run:bool -> dir:string -> _ Db.t -> (int, Error.t) result

(** Rolls back the last [steps] applied migrations using `DOWN` scripts in [dir].
    @param dry_run When [true], validates rollback scripts without mutating [db] (default [false]).
    @param steps Number of applied migrations to roll back (default `1`, `>= 1`).
    @param dir Filesystem directory containing versioned SQL migration files.
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
val down :
  ?dry_run:bool -> ?steps:int -> dir:string -> _ Db.t -> (unit, Error.t) result

(** Verifies SHA-256 checksums of all applied migrations on [db] against the
    on-disk SQL files in [dir].
    @param dir Filesystem directory containing versioned SQL migration files.
    @param db Active database connection handle.
    @return [Ok true] when all checksums match, [Ok false] on mismatch, or error. *)
val verify : dir:string -> _ Db.t -> (bool, Error.t) result

(** Queries the latest applied migration version and total applied count on [db].
    @param dir Filesystem directory containing versioned SQL migration files.
    @param db Active database connection handle.
    @return {!status} snapshot or error. *)
val current_version : dir:string -> _ Db.t -> (status, Error.t) result

(** Introspects live columns of [table] on [db] into a dynamic {!Abstract_row.t}.
    @param db Active database connection handle.
    @param table Target SQL table name to inspect.
    @return Dynamic {!Abstract_row.t} describing column metadata, or error. *)
val inspect_table : _ Db.t -> string -> (Abstract_row.t, Error.t) result

(** Computes forward (`up_sql`) and reverse (`down_sql`) DDL statements migrating
    from sealed [old_schema] to sealed [new_schema] for [dialect].
    @param old_schema Baseline sealed schema.
    @param new_schema Target sealed schema.
    @param dialect Target SQL dialect.
    @return {!schema_diff} pair or error. *)
val diff_schemas_to_sql :
  old_schema:(_, _) Schema.t ->
  new_schema:(_, _) Schema.t ->
  Dialect.t ->
  (schema_diff, Error.t) result

(** Emits a `CREATE [UNIQUE] INDEX` SQL statement.
    @param unique When [true], emits `CREATE UNIQUE INDEX` (default [false]).
    @param table Target SQL table name.
    @param index_name SQL index identifier.
    @param column Indexed SQL column name.
    @param () Unit trigger.
    @return Rendered `CREATE INDEX` SQL string or error. *)
val emit_create_index :
  ?unique:bool ->
  table:string ->
  index_name:string ->
  column:string ->
  unit ->
  (string, Error.t) result

(** Emits a `DROP INDEX` SQL statement for [index_name].
    @param index_name SQL index identifier to drop.
    @return Rendered `DROP INDEX` SQL string or error. *)
val emit_drop_index : string -> (string, Error.t) result
