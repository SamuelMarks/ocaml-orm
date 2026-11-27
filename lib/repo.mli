(** First-class polymorphic and functorial ([Repo.Make]) ORM repositories. *)

(** Output signature produced by {!Make} for a sealed {!Schema.MODEL}. *)
module type S = sig
  (** Domain record or object representation for one database row. *)
  type record

  (** Primary key type for {!record}. *)
  type pk

  (** Sealed schema descriptor backing this repository. *)
  val schema : (record, pk) Schema.t

  (** Emits dialect-specific `CREATE TABLE` DDL SQL for {!schema}.
      @param dialect Target SQL dialect.
      @return Rendered `CREATE TABLE` SQL string or error. *)
  val create_table_sql : Dialect.t -> (string, Error.t) result

  (** Creates the table for {!schema} on [db].
      @param dialect Optional dialect override (defaults to `Db.dialect db`).
      @param db Active database connection handle.
      @return [Ok ()] or SQL/schema error. *)
  val create_table : ?dialect:Dialect.t -> _ Db.t -> (unit, Error.t) result

  (** Validates [row] against {!schema} `NOT NULL` and decimal precision constraints.
      @param row Candidate record.
      @return [Ok ()] when valid, or [Error Validation] / [Error Decimal_overflow]. *)
  val validate : record -> (unit, Error.t) result

  (** Inserts [row] into [db].
      @param db Active database connection handle.
      @param row Domain record to insert.
      @return [Ok ()] or error. *)
  val insert : _ Db.t -> record -> (unit, Error.t) result

  (** Inserts a non-empty list of [rows] in bulk chunks.
      @param chunk_size Maximum rows per batch statement (default `100`).
      @param db Active database connection handle.
      @param rows Non-empty list of domain records.
      @return [Ok ()] or error. *)
  val insert_batch :
    ?chunk_size:int -> _ Db.t -> record list -> (unit, Error.t) result

  (** Saves [row] into [db] (`INSERT` or `UPDATE` via `c_orm_save`).
      @param db Active database connection handle.
      @param row Domain record to save.
      @return [Ok ()] or error. *)
  val save : _ Db.t -> record -> (unit, Error.t) result

  (** Upserts [row] into [db] (`ON CONFLICT` / `ON DUPLICATE KEY` / `MERGE`).
      @param db Active database connection handle.
      @param row Domain record to upsert.
      @return [Ok ()] or error. *)
  val upsert : _ Db.t -> record -> (unit, Error.t) result

  (** Upserts a non-empty list of [rows] in bulk chunks.
      @param chunk_size Maximum rows per batch statement (default `100`).
      @param db Active database connection handle.
      @param rows Non-empty list of domain records.
      @return [Ok ()] or error. *)
  val upsert_batch :
    ?chunk_size:int -> _ Db.t -> record list -> (unit, Error.t) result

  (** Fetches the single record matching primary key [id], or [Error Not_found].
      @param db Active database connection handle.
      @param id Primary key value.
      @return Hydrated {!record} or error. *)
  val find : _ Db.t -> pk -> (record, Error.t) result

  (** Fetches the optional record matching primary key [id] ([Ok None] when absent).
      @param db Active database connection handle.
      @param id Primary key value.
      @return [Ok (Some row)], [Ok None], or driver error. *)
  val find_opt : _ Db.t -> pk -> (record option, Error.t) result

  (** Explicitly fetches a record by composite primary key [id].
      @param db Active database connection handle.
      @param id Composite primary key tuple.
      @return Hydrated {!record} or error. *)
  val find_by_composite : _ Db.t -> pk -> (record, Error.t) result

  (** Fetches and row-locks (`FOR UPDATE`) the record matching primary key [id].
      @param db Active database connection handle.
      @param id Primary key value (`int32` or `string` PK).
      @return Hydrated locked {!record} or error. *)
  val find_for_update : _ Db.t -> pk -> (record, Error.t) result

  (** Checks whether a row with primary key [id] exists in [db].
      @param db Active database connection handle.
      @param id Primary key value.
      @return [Ok true] if present, [Ok false] if absent, or error. *)
  val exists : _ Db.t -> pk -> (bool, Error.t) result

  (** Fetches all rows of {!schema} from [db].
      @param db Active database connection handle.
      @return Ordered `record list` or error. *)
  val find_all : _ Db.t -> (record list, Error.t) result

  (** Opens a streaming chunked batch {!Cursor.t} over {!schema}.
      @param custom_sql Optional custom `SELECT` query (`""` uses default table scan).
      @param chunk_size Rows fetched per C batch step (default `64`).
      @param db Active database connection handle.
      @return Open streaming `record Cursor.t` or error. *)
  val open_batch_cursor :
    ?custom_sql:string ->
    ?chunk_size:int ->
    _ Db.t ->
    (record Cursor.t, Error.t) result

  (** Scoped bracket around {!open_batch_cursor} guaranteeing `Cursor.close`.
      @param custom_sql Optional custom `SELECT` query.
      @param chunk_size Rows fetched per C batch step (default `64`).
      @param db Active database connection handle.
      @param f Consumer callback receiving the open `record Cursor.t`.
      @return Result of [f]. *)
  val with_batch_cursor :
    ?custom_sql:string ->
    ?chunk_size:int ->
    _ Db.t ->
    (record Cursor.t -> ('a, Error.t) result) ->
    ('a, Error.t) result

  (** Updates [row] in [db] matching its primary key.
      @param db Active database connection handle.
      @param row Updated domain record.
      @return [Ok ()] or error. *)
  val update : _ Db.t -> record -> (unit, Error.t) result

  (** Updates only the specified [columns] of [row] in [db].
      @param columns Non-empty list of SQL column names to update.
      @param db Active database connection handle.
      @param row Domain record carrying PK and updated fields.
      @return [Ok ()] or error. *)
  val update_partial :
    columns:string list -> _ Db.t -> record -> (unit, Error.t) result

  (** Updates [row] using optimistic concurrency version checking.
      @param db Active database connection handle.
      @param row Domain record carrying expected version column value.
      @return [Ok ()], or [Error Not_found] / [Error Constraint] on version conflict. *)
  val update_optimistic : _ Db.t -> record -> (unit, Error.t) result

  (** Updates a non-empty list of [rows] in bulk chunks.
      @param chunk_size Maximum rows per batch statement (default `100`).
      @param db Active database connection handle.
      @param rows Non-empty list of domain records.
      @return [Ok ()] or error. *)
  val update_batch :
    ?chunk_size:int -> _ Db.t -> record list -> (unit, Error.t) result

  (** Deletes [row] from [db] using its primary key.
      @param db Active database connection handle.
      @param row Domain record whose PK identifies the row to delete.
      @return [Ok ()] or error. *)
  val delete : _ Db.t -> record -> (unit, Error.t) result

  (** Deletes a row directly by primary key [id].
      @param db Active database connection handle.
      @param id Primary key value.
      @return [Ok ()] or error. *)
  val delete_by_id : _ Db.t -> pk -> (unit, Error.t) result

  (** Explicitly deletes a row by composite primary key [id].
      @param db Active database connection handle.
      @param id Composite primary key tuple.
      @return [Ok ()] or error. *)
  val delete_by_composite : _ Db.t -> pk -> (unit, Error.t) result

  (** Deletes a non-empty list of [rows] in bulk chunks.
      @param chunk_size Maximum rows per batch statement (default `100`).
      @param db Active database connection handle.
      @param rows Non-empty list of domain records to delete.
      @return [Ok ()] or error. *)
  val delete_batch :
    ?chunk_size:int -> _ Db.t -> record list -> (unit, Error.t) result

  (** Deletes all rows from {!schema}'s table on [db].
      @param db Active database connection handle.
      @return [Ok ()] or error. *)
  val delete_all : _ Db.t -> (unit, Error.t) result

  (**Serializes [row] to a JSON object string via `c_orm_to_json`.
      @param row Domain record to serialize.
      @return JSON object string or error. *)
  val to_json : record -> (string, Error.t) result

  (** Deserializes a JSON object string into {!record} via `c_orm_from_json`.
      @param json JSON object string.
      @return Hydrated {!record} or error. *)
  val of_json : string -> (record, Error.t) result
end

(** Emits dialect-specific `CREATE TABLE` DDL SQL for [schema].
    @param schema Sealed table schema.
    @param dialect Target SQL dialect.
    @return Rendered `CREATE TABLE` SQL string or error. *)
val create_table_sql :
  ('record, _) Schema.t -> Dialect.t -> (string, Error.t) result

(** Creates the table described by [schema] on [db].
    @param dialect Optional dialect override (defaults to `Db.dialect db`).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
val create_table :
  ?dialect:Dialect.t -> ('record, _) Schema.t -> _ Db.t -> (unit, Error.t) result

(** Validates [row] against [schema] `NOT NULL` and decimal precision constraints.
    @param schema Sealed table schema.
    @param row Candidate domain record.
    @return [Ok ()] when valid, or error. *)
val validate : ('record, _) Schema.t -> 'record -> (unit, Error.t) result

(** Inserts [row] into [db] under [schema].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param row Domain record to insert.
    @return [Ok ()] or error. *)
val insert :
  ('record, _) Schema.t -> _ Db.t -> 'record -> (unit, Error.t) result

(** Inserts a non-empty list of [rows] in bulk chunks under [schema].
    @param chunk_size Maximum rows per batch statement (default `100`).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param rows Non-empty list of domain records.
    @return [Ok ()] or error. *)
val insert_batch :
  ?chunk_size:int ->
  ('record, _) Schema.t ->
  _ Db.t ->
  'record list ->
  (unit, Error.t) result

(** Saves [row] into [db] under [schema].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param row Domain record to save.
    @return [Ok ()] or error. *)
val save : ('record, _) Schema.t -> _ Db.t -> 'record -> (unit, Error.t) result

(** Upserts [row] into [db] under [schema].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param row Domain record to upsert.
    @return [Ok ()] or error. *)
val upsert :
  ('record, _) Schema.t -> _ Db.t -> 'record -> (unit, Error.t) result

(** Upserts a non-empty list of [rows] in bulk chunks under [schema].
    @param chunk_size Maximum rows per batch statement (default `100`).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param rows Non-empty list of domain records.
    @return [Ok ()] or error. *)
val upsert_batch :
  ?chunk_size:int ->
  ('record, _) Schema.t ->
  _ Db.t ->
  'record list ->
  (unit, Error.t) result

(** Fetches the single record matching primary key [id], or [Error Not_found].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param id Primary key value.
    @return Hydrated ['record] or error. *)
val find :
  ('record, 'pk) Schema.t -> _ Db.t -> 'pk -> ('record, Error.t) result

(** Fetches the optional record matching primary key [id] ([Ok None] when absent).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param id Primary key value.
    @return [Ok (Some row)], [Ok None], or driver error. *)
val find_opt :
  ('record, 'pk) Schema.t -> _ Db.t -> 'pk -> ('record option, Error.t) result

(** Explicitly fetches a record by composite primary key [id].
    @param schema Sealed composite-PK table schema.
    @param db Active database connection handle.
    @param id Composite primary key tuple.
    @return Hydrated ['record] or error. *)
val find_by_composite :
  ('record, 'pk) Schema.t -> _ Db.t -> 'pk -> ('record, Error.t) result

(** Fetches and row-locks (`FOR UPDATE`) the record matching primary key [id].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param id Primary key value.
    @return Hydrated locked ['record] or error. *)
val find_for_update :
  ('record, 'pk) Schema.t -> _ Db.t -> 'pk -> ('record, Error.t) result

(** Checks whether a row with primary key [id] exists in [db].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param id Primary key value.
    @return [Ok true] if present, [Ok false] if absent, or error. *)
val exists :
  ('record, 'pk) Schema.t -> _ Db.t -> 'pk -> (bool, Error.t) result

(** Fetches all rows of [schema] from [db].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @return Ordered `'record list` or error. *)
val find_all : ('record, _) Schema.t -> _ Db.t -> ('record list, Error.t) result

(** Opens a streaming chunked batch {!Cursor.t} over [schema].
    @param custom_sql Optional custom `SELECT` query (`""` uses default table scan).
    @param chunk_size Rows fetched per C batch step (default `64`).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @return Open streaming `'record Cursor.t` or error. *)
val open_batch_cursor :
  ?custom_sql:string ->
  ?chunk_size:int ->
  ('record, _) Schema.t ->
  _ Db.t ->
  ('record Cursor.t, Error.t) result

(** Scoped bracket around {!open_batch_cursor} guaranteeing `Cursor.close`.
    @param custom_sql Optional custom `SELECT` query.
    @param chunk_size Rows fetched per C batch step (default `64`).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param f Consumer callback receiving the open `'record Cursor.t`.
    @return Result of [f]. *)
val with_batch_cursor :
  ?custom_sql:string ->
  ?chunk_size:int ->
  ('record, _) Schema.t ->
  _ Db.t ->
  ('record Cursor.t -> ('a, Error.t) result) ->
  ('a, Error.t) result

(** Updates [row] in [db] matching its primary key.
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param row Updated domain record.
    @return [Ok ()] or error. *)
val update :
  ('record, 'pk) Schema.t -> _ Db.t -> 'record -> (unit, Error.t) result

(** Updates only the specified [columns] of [row] in [db].
    @param columns Non-empty list of SQL column names to update.
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param row Domain record carrying PK and updated fields.
    @return [Ok ()] or error. *)
val update_partial :
  columns:string list ->
  ('record, _) Schema.t ->
  _ Db.t ->
  'record ->
  (unit, Error.t) result

(** Updates [row] using optimistic concurrency version checking.
    @param schema Sealed table schema with a {!Schema.version_col}.
    @param db Active database connection handle.
    @param row Domain record carrying expected version column value.
    @return [Ok ()], or [Error Not_found] / [Error Constraint] on version conflict. *)
val update_optimistic :
  ('record, _) Schema.t -> _ Db.t -> 'record -> (unit, Error.t) result

(** Updates a non-empty list of [rows] in bulk chunks.
    @param chunk_size Maximum rows per batch statement (default `100`).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param rows Non-empty list of domain records.
    @return [Ok ()] or error. *)
val update_batch :
  ?chunk_size:int ->
  ('record, _) Schema.t ->
  _ Db.t ->
  'record list ->
  (unit, Error.t) result

(** Deletes [row] from [db] using its primary key.
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param row Domain record whose PK identifies the row to delete.
    @return [Ok ()] or error. *)
val delete :
  ('record, 'pk) Schema.t -> _ Db.t -> 'record -> (unit, Error.t) result

(** Deletes a row directly by primary key [id].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param id Primary key value.
    @return [Ok ()] or error. *)
val delete_by_id :
  ('record, 'pk) Schema.t -> _ Db.t -> 'pk -> (unit, Error.t) result

(** Explicitly deletes a row by composite primary key [id].
    @param schema Sealed composite-PK table schema.
    @param db Active database connection handle.
    @param id Composite primary key tuple.
    @return [Ok ()] or error. *)
val delete_by_composite :
  ('record, 'pk) Schema.t -> _ Db.t -> 'pk -> (unit, Error.t) result

(** Deletes a non-empty list of [rows] in bulk chunks.
    @param chunk_size Maximum rows per batch statement (default `100`).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param rows Non-empty list of domain records to delete.
    @return [Ok ()] or error. *)
val delete_batch :
  ?chunk_size:int ->
  ('record, _) Schema.t ->
  _ Db.t ->
  'record list ->
  (unit, Error.t) result

(** Deletes all rows from [schema]'s table on [db].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
val delete_all : ('record, _) Schema.t -> _ Db.t -> (unit, Error.t) result

(** Fetches parent record [pk] from [parent_schema] and eagerly loads related
    [child_schema] rows registered under [rel_name].
    @param parent_schema Sealed parent schema with `int32` PK.
    @param child_schema Sealed child schema.
    @param rel_name Registered relationship name on [parent_schema].
    @param db Active database connection handle.
    @param pk Parent 32-bit integer primary key.
    @return `(parent_row, child_rows)` pair or error. *)
val find_with_relation :
  parent_schema:('parent, int32) Schema.t ->
  child_schema:('child, _) Schema.t ->
  rel_name:string ->
  _ Db.t ->
  int32 ->
  ('parent * 'child list, Error.t) result

(** Lazily loads a paginated slice of [child_schema] rows related to [parent]
    via [rel_name].
    @param parent_schema Sealed parent schema.
    @param child_schema Sealed child schema.
    @param rel_name Registered relationship name on [parent_schema].
    @param limit Maximum child rows to return.
    @param offset 0-based pagination offset.
    @param db Active database connection handle.
    @param parent Parent record instance.
    @return Paginated `'child list` or error. *)
val lazy_load_paginated :
  parent_schema:('parent, _) Schema.t ->
  child_schema:('child, _) Schema.t ->
  rel_name:string ->
  limit:int ->
  offset:int ->
  _ Db.t ->
  'parent ->
  ('child list, Error.t) result

(** Serializes [row] to a JSON object string via `c_orm_to_json`.
    @param schema Sealed table schema.
    @param row Domain record to serialize.
    @return JSON object string or error. *)
val to_json : ('record, _) Schema.t -> 'record -> (string, Error.t) result

(** Deserializes a JSON object string into ['record] via `c_orm_from_json`.
    @param schema Sealed table schema.
    @param json JSON object string.
    @return Hydrated ['record] or error. *)
val of_json : ('record, _) Schema.t -> string -> ('record, Error.t) result

(** Instantiates a strongly-typed repository module {!S} for model [M].
    @param M Sealed model descriptor implementing {!Schema.MODEL}.
    @return Repository module specialized to `M.t` and `M.pk`. *)
module Make (M : Schema.MODEL) :
  S with type record = M.t and type pk = M.pk
