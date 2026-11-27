(** Transactional UP/DOWN SQL migrations, SHA-256 checksum verification, live
    table introspection, declarative schema diffing, and index DDL emitters. *)

open Result_syntax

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

(** Scoped helper initializing and deterministically freeing an `ocaml_orm_migration` runner.
    @param dir Migration scripts directory.
    @param db Active database connection handle.
    @param f Callback receiving the open C migration handle.
    @return Result of [f]. *)
let with_runner ~(dir : string) (db : _ Db.t)
    (f : Raw_ffi.ocaml_orm_migration -> ('a, Error.t) result) :
    ('a, Error.t) result =
  protect
    ~acquire:(fun () ->
      Db.lift_db_result ~context:"Migrations.init" db
        (Raw_ffi.ocaml_orm_mig_init (Db.to_raw db) dir))
    ~release:(fun mig ->
      Error.lift_raw ~context:"Migrations.free"
        (Raw_ffi.ocaml_orm_mig_free mig))
    f

(** Applies pending `UP` SQL migrations located in [dir] against [db].
    @param dry_run When [true], validates and plans without mutating [db] (default [false]).
    @param dir Filesystem directory containing versioned SQL migration files.
    @param db Active database connection handle.
    @return Count of newly applied (or planned) migrations, or error. *)
let up ?(dry_run : bool = false) ~(dir : string) (db : _ Db.t) :
    (int, Error.t) result =
  with_runner ~dir db (fun mig ->
      let+ n =
        Db.lift_db_result ~context:"Migrations.up" db
          (Raw_ffi.ocaml_orm_mig_up mig (if dry_run then 1l else 0l))
      in
      Int32.to_int n)

(** Rolls back the last [steps] applied migrations using `DOWN` scripts in [dir].
    @param dry_run When [true], validates rollback scripts without mutating [db] (default [false]).
    @param steps Number of applied migrations to roll back (default `1`, `>= 1`).
    @param dir Filesystem directory containing versioned SQL migration files.
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
let down ?(dry_run : bool = false) ?(steps : int = 1) ~(dir : string)
    (db : _ Db.t) : (unit, Error.t) result =
  let* () =
    guard (steps > 0) Error.Validation "Migrations.down: steps must be >= 1"
  in
  with_runner ~dir db (fun mig ->
      Db.lift_db_result ~context:"Migrations.down" db
        (Raw_ffi.ocaml_orm_mig_down mig steps (if dry_run then 1l else 0l)))

(** Verifies SHA-256 checksums of all applied migrations on [db] against the
    on-disk SQL files in [dir].
    @param dir Filesystem directory containing versioned SQL migration files.
    @param db Active database connection handle.
    @return [Ok true] when all checksums match, [Ok false] on mismatch, or error. *)
let verify ~(dir : string) (db : _ Db.t) : (bool, Error.t) result =
  with_runner ~dir db (fun mig ->
      let+ v =
        Db.lift_db_result ~context:"Migrations.verify" db
          (Raw_ffi.ocaml_orm_mig_verify mig)
      in
      not (Int32.equal v 0l))

(** Queries the latest applied migration version and total applied count on [db].
    @param dir Filesystem directory containing versioned SQL migration files.
    @param db Active database connection handle.
    @return {!status} snapshot or error. *)
let current_version ~(dir : string) (db : _ Db.t) : (status, Error.t) result =
  with_runner ~dir db (fun mig ->
      let+ ver, cnt =
        Db.lift_db_result ~context:"Migrations.current_version" db
          (Raw_ffi.ocaml_orm_mig_version mig)
      in
      { latest_version = ver; applied_count = Int32.to_int cnt })

(** Introspects live columns of [table] on [db] into a dynamic {!Abstract_row.t}.
    @param db Active database connection handle.
    @param table Target SQL table name to inspect.
    @return Dynamic {!Abstract_row.t} describing column metadata, or error. *)
let inspect_table (db : _ Db.t) (table : string) :
    (Abstract_row.t, Error.t) result =
  let+ rs =
    Db.lift_db_result ~context:"Migrations.inspect_table" db
      (Raw_ffi.ocaml_orm_inspect_table (Db.to_raw db) table)
  in
  Abstract_row.of_raw rs

(** Computes forward (`up_sql`) and reverse (`down_sql`) DDL statements migrating
    from sealed [old_schema] to sealed [new_schema] for [dialect].
    @param old_schema Baseline sealed schema.
    @param new_schema Target sealed schema.
    @param dialect Target SQL dialect.
    @return {!schema_diff} pair or error. *)
let diff_schemas_to_sql ~(old_schema : (_, _) Schema.t)
    ~(new_schema : (_, _) Schema.t) (dialect : Dialect.t) :
    (schema_diff, Error.t) result =
  let* old_raw = Schema.to_raw old_schema in
  let* new_raw = Schema.to_raw new_schema in
  let+ up_sql, down_sql =
    Error.lift_raw ~context:"Migrations.diff_schemas_to_sql"
      (Raw_ffi.ocaml_orm_schema_diff_sql old_raw new_raw (Dialect.to_c dialect))
  in
  { up_sql; down_sql }

(** Emits a `CREATE [UNIQUE] INDEX` SQL statement.
    @param unique When [true], emits `CREATE UNIQUE INDEX` (default [false]).
    @param table Target SQL table name.
    @param index_name SQL index identifier.
    @param column Indexed SQL column name.
    @param () Unit trigger.
    @return Rendered `CREATE INDEX` SQL string or error. *)
let emit_create_index ?(unique : bool = false) ~(table : string)
    ~(index_name : string) ~(column : string) () : (string, Error.t) result =
  Error.lift_raw ~context:"Migrations.emit_create_index"
    (Raw_ffi.ocaml_orm_emit_create_index_sql table index_name column
       (if unique then 1l else 0l))

(** Emits a `DROP INDEX` SQL statement for [index_name].
    @param index_name SQL index identifier to drop.
    @return Rendered `DROP INDEX` SQL string or error. *)
let emit_drop_index (index_name : string) : (string, Error.t) result =
  Error.lift_raw ~context:"Migrations.emit_drop_index"
    (Raw_ffi.ocaml_orm_emit_drop_index_sql index_name)
