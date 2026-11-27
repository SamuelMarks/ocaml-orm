(** Idiomatic OCaml 5.5 object-oriented ORM classes and class types (`session`,
    `repository`, and `batch_cursor`). *)

open Result_syntax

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
class session (db : _ Db.t) : session_ops = object
  (** Bound database handle for this session object. *)
  val conn = db

  (** Executes one or more SQL statements returning no rows.
      @param sql SQL script text.
      @return [Ok ()] or SQL {!Error.t}. *)
  method exec (sql : string) : (unit, Error.t) result = Db.exec conn sql

  (** Queries the last auto-generated 64-bit row identifier on this session.
      @return Last insert rowid or error. *)
  method last_insert_rowid : (int64, Error.t) result =
    Db.last_insert_rowid conn

  (** Enables session-level LRU prepared-statement caching and identity map.
      @param max_entries Maximum cached statement slots (`>= 1`).
      @return [Ok ()] or error. *)
  method enable_cache ~(max_entries : int) : (unit, Error.t) result =
    let* () = Db.enable_statement_cache ~max_entries conn in
    Db.enable_identity_map conn

  (** Synchronizes and clears the attached session identity map.
      @return [Ok ()] or error. *)
  method sync : (unit, Error.t) result = Db.sync_session conn

  (** Checks whether the underlying database connection is currently open.
      @return [Ok true] if open, [Ok false] if closed. *)
  method is_open : (bool, Error.t) result = Db.is_open conn

  (** Closes the underlying database connection idempotently.
      @return [Ok ()] or error. *)
  method close : (unit, Error.t) result = Db.close conn
end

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
class ['row] batch_cursor (cur : 'row Cursor.t) : ['row] batch_cursor_ops =
object
  (** Wrapped functional/imperative cursor handle. *)
  val inner = cur

  (** Fetches the next single decoded row, or [Ok None] at end-of-stream.
      @return Next optional row or error. *)
  method next : ('row option, Error.t) result = Cursor.next inner

  (** Collects all remaining rows from this cursor into an ordered list.
      @return Ordered `'row list` or error. *)
  method collect_all : ('row list, Error.t) result = Cursor.collect_all inner

  (** Checks whether this cursor has been closed.
      @return [true] when closed, [false] otherwise. *)
  method is_closed : bool = Cursor.is_closed inner

  (** Closes this cursor idempotently.
      @return [Ok ()] or error. *)
  method close : (unit, Error.t) result = Cursor.close inner
end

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
class ['record, 'pk] repository (schema : ('record, 'pk) Schema.t)
  (db : _ Db.t) : ['record, 'pk] repository_ops =
object
  (** Bound sealed table schema descriptor. *)
  val tbl_schema = schema

  (** Bound database connection handle. *)
  val conn = db

  (** Creates the database table for this repository's schema.
      @param dialect Optional SQL dialect override.
      @param () Unit trigger.
      @return [Ok ()] or error. *)
  method create_table ?(dialect : Dialect.t option) () : (unit, Error.t) result
      =
    Repo.create_table ?dialect tbl_schema conn

  (** Inserts a single domain [row].
      @param row Domain record or entity to insert.
      @return [Ok ()] or error. *)
  method insert (row : 'record) : (unit, Error.t) result =
    Repo.insert tbl_schema conn row

  (** Inserts a non-empty batch of [rows].
      @param chunk_size Maximum rows per batch statement.
      @param rows Non-empty list of domain records.
      @return [Ok ()] or error. *)
  method insert_batch ?(chunk_size : int option) (rows : 'record list) :
      (unit, Error.t) result =
    Repo.insert_batch ?chunk_size tbl_schema conn rows

  (** Upserts a single domain [row].
      @param row Domain record to upsert.
      @return [Ok ()] or error. *)
  method upsert (row : 'record) : (unit, Error.t) result =
    Repo.upsert tbl_schema conn row

  (** Finds the single record matching primary key [id], or [Error Not_found].
      @param id Primary key value.
      @return Hydrated ['record] or error. *)
  method find (id : 'pk) : ('record, Error.t) result =
    Repo.find tbl_schema conn id

  (** Finds the optional record matching primary key [id].
      @param id Primary key value.
      @return [Ok (Some r)], [Ok None], or error. *)
  method find_opt (id : 'pk) : ('record option, Error.t) result =
    Repo.find_opt tbl_schema conn id

  (** Finds and locks (`FOR UPDATE`) the record matching primary key [id].
      @param id Primary key value.
      @return Locked ['record] or error. *)
  method find_for_update (id : 'pk) : ('record, Error.t) result =
    Repo.find_for_update tbl_schema conn id

  (** Fetches all rows of this repository's table.
      @return Ordered `'record list` or error. *)
  method find_all : ('record list, Error.t) result =
    Repo.find_all tbl_schema conn

  (** Opens an OOP {!batch_cursor_ops} streaming over this repository's table.
      @param custom_sql Optional custom `SELECT` query.
      @param chunk_size Rows fetched per batch step.
      @param () Unit trigger.
      @return Open `'record batch_cursor_ops` or error. *)
  method open_cursor ?(custom_sql : string option) ?(chunk_size : int option) ()
      : ('record batch_cursor_ops, Error.t) result =
    let+ cur = Repo.open_batch_cursor ?custom_sql ?chunk_size tbl_schema conn in
    (new batch_cursor cur :> 'record batch_cursor_ops)

  (** Updates [row] by primary key.
      @param row Updated domain record.
      @return [Ok ()] or error. *)
  method update (row : 'record) : (unit, Error.t) result =
    Repo.update tbl_schema conn row

  (** Updates [row] with optimistic version-column checking.
      @param row Domain record carrying expected version.
      @return [Ok ()] or version conflict error. *)
  method update_optimistic (row : 'record) : (unit, Error.t) result =
    Repo.update_optimistic tbl_schema conn row

  (** Deletes [row] by primary key.
      @param row Domain record to delete.
      @return [Ok ()] or error. *)
  method delete (row : 'record) : (unit, Error.t) result =
    Repo.delete tbl_schema conn row

  (** Deletes a row directly by primary key [id].
      @param id Primary key value.
      @return [Ok ()] or error. *)
  method delete_by_id (id : 'pk) : (unit, Error.t) result =
    Repo.delete_by_id tbl_schema conn id

  (** Checks whether primary key [id] exists.
      @param id Primary key value.
      @return [Ok true] if present, [Ok false] otherwise, or error. *)
  method exists (id : 'pk) : (bool, Error.t) result =
    Repo.exists tbl_schema conn id

  (** Serializes [row] to a JSON object string.
      @param row Domain record.
      @return JSON object string or error. *)
  method to_json (row : 'record) : (string, Error.t) result =
    Repo.to_json tbl_schema row

  (** Deserializes a JSON object string into ['record].
      @param json JSON object string.
      @return Hydrated ['record] or error. *)
  method of_json (json : string) : ('record, Error.t) result =
    Repo.of_json tbl_schema json
end
