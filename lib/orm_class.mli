(** Idiomatic OCaml 5.5 object-oriented ORM classes and class types (`session`,
    `repository`, and `batch_cursor`). *)

(** Object-oriented session interface wrapping an active {!Db.t} handle. *)
class type session_ops = object
  (** Executes one or more SQL statements returning no rows.
      @param sql SQL script text.
      @return [Ok ()] or SQL {!Error.t}. *)
  method exec : string -> (unit, Error.t) result

  (** Queries the last auto-generated 64-bit row identifier on this session.
      @return Last insert rowid or error. *)
  method last_insert_rowid : (int64, Error.t) result

  (** Enables session-level LRU prepared-statement caching and identity map.
      @param max_entries Maximum cached statement slots (`>= 1`).
      @return [Ok ()] or error. *)
  method enable_cache : max_entries:int -> (unit, Error.t) result

  (** Synchronizes and clears the attached session identity map.
      @return [Ok ()] or error. *)
  method sync : (unit, Error.t) result

  (** Checks whether the underlying database connection is currently open.
      @return [Ok true] if open, [Ok false] if closed. *)
  method is_open : (bool, Error.t) result

  (** Closes the underlying database connection idempotently.
      @return [Ok ()] or error. *)
  method close : (unit, Error.t) result
end

(** Concrete OOP database session wrapping [db].
    @param db Underlying {!Db.t} connection handle. *)
class session : _ Db.t -> session_ops

(** Object-oriented streaming batch cursor interface over ['row] values. *)
class type ['row] batch_cursor_ops = object
  (** Fetches the next single decoded row, or [Ok None] at end-of-stream.
      @return Next optional row or error. *)
  method next : ('row option, Error.t) result

  (** Collects all remaining rows from this cursor into an ordered list.
      @return Ordered `'row list` or error. *)
  method collect_all : ('row list, Error.t) result

  (** Checks whether this cursor has been closed.
      @return [true] when closed, [false] otherwise. *)
  method is_closed : bool

  (** Closes this cursor idempotently.
      @return [Ok ()] or error. *)
  method close : (unit, Error.t) result
end

(** Concrete OOP batch cursor wrapping a {!Cursor.t}.
    @param cur Underlying streaming {!Cursor.t} handle. *)
class ['row] batch_cursor : 'row Cursor.t -> ['row] batch_cursor_ops

(** Object-oriented typed repository interface over domain ['record] and ['pk]. *)
class type ['record, 'pk] repository_ops = object
  (** Creates the database table for this repository's schema.
      @param dialect Optional SQL dialect override.
      @param () Unit trigger.
      @return [Ok ()] or error. *)
  method create_table : ?dialect:Dialect.t -> unit -> (unit, Error.t) result

  (** Inserts a single domain [row].
      @param row Domain record or entity to insert.
      @return [Ok ()] or error. *)
  method insert : 'record -> (unit, Error.t) result

  (** Inserts a non-empty batch of [rows].
      @param chunk_size Maximum rows per batch statement.
      @param rows Non-empty list of domain records.
      @return [Ok ()] or error. *)
  method insert_batch :
    ?chunk_size:int -> 'record list -> (unit, Error.t) result

  (** Upserts a single domain [row].
      @param row Domain record to upsert.
      @return [Ok ()] or error. *)
  method upsert : 'record -> (unit, Error.t) result

  (** Finds the single record matching primary key [id], or [Error Not_found].
      @param id Primary key value.
      @return Hydrated ['record] or error. *)
  method find : 'pk -> ('record, Error.t) result

  (** Finds the optional record matching primary key [id].
      @param id Primary key value.
      @return [Ok (Some r)], [Ok None], or error. *)
  method find_opt : 'pk -> ('record option, Error.t) result

  (** Finds and locks (`FOR UPDATE`) the record matching primary key [id].
      @param id Primary key value.
      @return Locked ['record] or error. *)
  method find_for_update : 'pk -> ('record, Error.t) result

  (** Fetches all rows of this repository's table.
      @return Ordered `'record list` or error. *)
  method find_all : ('record list, Error.t) result

  (** Opens an OOP {!batch_cursor_ops} streaming over this repository's table.
      @param custom_sql Optional custom `SELECT` query.
      @param chunk_size Rows fetched per batch step.
      @param () Unit trigger.
      @return Open `'record batch_cursor_ops` or error. *)
  method open_cursor :
    ?custom_sql:string ->
    ?chunk_size:int ->
    unit ->
    ('record batch_cursor_ops, Error.t) result

  (** Updates [row] by primary key.
      @param row Updated domain record.
      @return [Ok ()] or error. *)
  method update : 'record -> (unit, Error.t) result

  (** Updates [row] with optimistic version-column checking.
      @param row Domain record carrying expected version.
      @return [Ok ()] or version conflict error. *)
  method update_optimistic : 'record -> (unit, Error.t) result

  (** Deletes [row] by primary key.
      @param row Domain record to delete.
      @return [Ok ()] or error. *)
  method delete : 'record -> (unit, Error.t) result

  (** Deletes a row directly by primary key [id].
      @param id Primary key value.
      @return [Ok ()] or error. *)
  method delete_by_id : 'pk -> (unit, Error.t) result

  (** Checks whether primary key [id] exists.
      @param id Primary key value.
      @return [Ok true] if present, [Ok false] otherwise, or error. *)
  method exists : 'pk -> (bool, Error.t) result

  (** Serializes [row] to a JSON object string.
      @param row Domain record.
      @return JSON object string or error. *)
  method to_json : 'record -> (string, Error.t) result

  (** Deserializes a JSON object string into ['record].
      @param json JSON object string.
      @return Hydrated ['record] or error. *)
  method of_json : string -> ('record, Error.t) result
end

(** Concrete OOP repository binding a sealed [schema] and an active [db] handle.
    @param schema Sealed {!Schema.t} descriptor.
    @param db Active {!Db.t} connection handle. *)
class ['record, 'pk] repository :
  ('record, 'pk) Schema.t -> _ Db.t -> ['record, 'pk] repository_ops
