(** First-class polymorphic and functorial ([Repo.Make]) ORM repositories. *)

open Result_syntax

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

  (** Serializes [row] to a JSON object string via `c_orm_to_json`.
      @param row Domain record to serialize.
      @return JSON object string or error. *)
  val to_json : record -> (string, Error.t) result

  (** Deserializes a JSON object string into {!record} via `c_orm_from_json`.
      @param json JSON object string.
      @return Hydrated {!record} or error. *)
  val of_json : string -> (record, Error.t) result
end

(** Helper freeing a C row buffer cleanly inside {!Result_syntax.protect}.
    @param buf Row buffer handle.
    @return [Ok ()] or error. *)
let free_row_buf (buf : Raw_ffi.ocaml_orm_row_buf) : (unit, Error.t) result =
  Error.lift_raw ~context:"Repo.free_row_buf"
    (Raw_ffi.ocaml_orm_row_buf_free buf)

(** Decodes row [0] from an owned 1-row C buffer and frees it.
    @param schema Sealed table schema.
    @param buf Owned 1-row C buffer.
    @return Hydrated ['record] or error. *)
let decode_single_and_free (schema : ('record, _) Schema.t)
    (buf : Raw_ffi.ocaml_orm_row_buf) : ('record, Error.t) result =
  protect
    ~acquire:(fun () -> Ok buf)
    ~release:free_row_buf
    (fun b -> Schema.decode_at schema b 0)

(** Allocates and populates a 1-row composite key buffer for [id].
    @param schema Sealed composite-PK schema.
    @param encode_key Composite key encoder.
    @param id Composite PK tuple.
    @return Populated 1-row key buffer or error. *)
let make_composite_key_buf (schema : ('record, 'pk) Schema.t)
    (encode_key : Raw_ffi.ocaml_orm_row_buf -> 'pk -> (unit, Error.t) result)
    (id : 'pk) : (Raw_ffi.ocaml_orm_row_buf, Error.t) result =
  let* raw = Schema.to_raw schema in
  let* buf =
    Error.lift_raw ~context:"Repo.composite_key_buf"
      (Raw_ffi.ocaml_orm_row_buf_new raw 1)
  in
  match encode_key buf id with
  | Ok () -> Ok buf
  | Error e ->
      let _ = free_row_buf buf in
      Error e

(** Emits dialect-specific `CREATE TABLE` DDL SQL for [schema].
    @param schema Sealed table schema.
    @param dialect Target SQL dialect.
    @return Rendered `CREATE TABLE` SQL string or error. *)
let create_table_sql (schema : ('record, _) Schema.t) (dialect : Dialect.t) :
    (string, Error.t) result =
  let* raw = Schema.to_raw schema in
  Error.lift_raw ~context:"Repo.create_table_sql"
    (Raw_ffi.ocaml_orm_schema_emit_create_table_sql raw (Dialect.to_c dialect))

(** Creates the table described by [schema] on [db].
    @param dialect Optional dialect override (defaults to `Db.dialect db`).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
let create_table ?(dialect : Dialect.t option) (schema : ('record, _) Schema.t)
    (db : _ Db.t) : (unit, Error.t) result =
  let eff_dialect =
    match dialect with Some d -> d | None -> Db.dialect db
  in
  let* raw = Schema.to_raw schema in
  Db.lift_db_result ~context:"Repo.create_table" db
    (Raw_ffi.ocaml_orm_schema_create_table (Db.to_raw db) raw
       (Dialect.to_c eff_dialect))

(** Validates [row] against [schema] `NOT NULL` and decimal precision constraints.
    @param schema Sealed table schema.
    @param row Candidate domain record.
    @return [Ok ()] when valid, or error. *)
let validate (schema : ('record, _) Schema.t) (row : 'record) :
    (unit, Error.t) result =
  let* raw = Schema.to_raw schema in
  protect
    ~acquire:(fun () -> Schema.encode_one schema row)
    ~release:free_row_buf
    (fun buf ->
      Error.lift_raw ~context:"Repo.validate"
        (Raw_ffi.ocaml_orm_schema_validate raw buf))

(** Inserts [row] into [db] under [schema].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param row Domain record to insert.
    @return [Ok ()] or error. *)
let insert (schema : ('record, _) Schema.t) (db : _ Db.t) (row : 'record) :
    (unit, Error.t) result =
  let* raw = Schema.to_raw schema in
  protect
    ~acquire:(fun () -> Schema.encode_one schema row)
    ~release:free_row_buf
    (fun buf ->
      Db.lift_db_result ~context:"Repo.insert" db
        (Raw_ffi.ocaml_orm_schema_insert (Db.to_raw db) raw buf))

(** Inserts a non-empty list of [rows] in bulk chunks under [schema].
    @param chunk_size Maximum rows per batch statement (default `100`).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param rows Non-empty list of domain records.
    @return [Ok ()] or error. *)
let insert_batch ?(chunk_size : int = 100) (schema : ('record, _) Schema.t)
    (db : _ Db.t) (rows : 'record list) : (unit, Error.t) result =
  let* () =
    guard (chunk_size > 0) Error.Validation
      "Repo.insert_batch: chunk_size must be >= 1"
  in
  let* raw = Schema.to_raw schema in
  protect
    ~acquire:(fun () -> Schema.encode_batch schema rows)
    ~release:free_row_buf
    (fun buf ->
      Db.lift_db_result ~context:"Repo.insert_batch" db
        (Raw_ffi.ocaml_orm_schema_insert_batch (Db.to_raw db) raw buf chunk_size))

(** Saves [row] into [db] under [schema].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param row Domain record to save.
    @return [Ok ()] or error. *)
let save (schema : ('record, _) Schema.t) (db : _ Db.t) (row : 'record) :
    (unit, Error.t) result =
  let* raw = Schema.to_raw schema in
  protect
    ~acquire:(fun () -> Schema.encode_one schema row)
    ~release:free_row_buf
    (fun buf ->
      Db.lift_db_result ~context:"Repo.save" db
        (Raw_ffi.ocaml_orm_schema_save (Db.to_raw db) raw buf))

(** Upserts [row] into [db] under [schema].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param row Domain record to upsert.
    @return [Ok ()] or error. *)
let upsert (schema : ('record, _) Schema.t) (db : _ Db.t) (row : 'record) :
    (unit, Error.t) result =
  let* raw = Schema.to_raw schema in
  protect
    ~acquire:(fun () -> Schema.encode_one schema row)
    ~release:free_row_buf
    (fun buf ->
      Db.lift_db_result ~context:"Repo.upsert" db
        (Raw_ffi.ocaml_orm_schema_upsert (Db.to_raw db) raw buf))

(** Upserts a non-empty list of [rows] in bulk chunks under [schema].
    @param chunk_size Maximum rows per batch statement (default `100`).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param rows Non-empty list of domain records.
    @return [Ok ()] or error. *)
let upsert_batch ?(chunk_size : int = 100) (schema : ('record, _) Schema.t)
    (db : _ Db.t) (rows : 'record list) : (unit, Error.t) result =
  let* () =
    guard (chunk_size > 0) Error.Validation
      "Repo.upsert_batch: chunk_size must be >= 1"
  in
  let* raw = Schema.to_raw schema in
  protect
    ~acquire:(fun () -> Schema.encode_batch schema rows)
    ~release:free_row_buf
    (fun buf ->
      Db.lift_db_result ~context:"Repo.upsert_batch" db
        (Raw_ffi.ocaml_orm_schema_upsert_batch (Db.to_raw db) raw buf chunk_size))

(** Explicitly fetches a record by composite primary key [id].
    @param schema Sealed composite-PK table schema.
    @param db Active database connection handle.
    @param id Composite primary key tuple.
    @return Hydrated ['record] or error. *)
let find_by_composite :
    type record pk. (record, pk) Schema.t -> _ Db.t -> pk -> (record, Error.t) result
    =
 fun schema db id ->
  let* raw = Schema.to_raw schema in
  match Schema.pk_strategy schema with
  | Schema.Pk_composite { encode_key; _ } ->
      protect
        ~acquire:(fun () -> make_composite_key_buf schema encode_key id)
        ~release:free_row_buf
        (fun key_buf ->
          let* out_buf =
            Db.lift_db_result ~context:"Repo.find_by_composite" db
              (Raw_ffi.ocaml_orm_schema_find_by_composite (Db.to_raw db) raw
                 key_buf)
          in
          decode_single_and_free schema out_buf)
  | _ ->
      fail Error.Invalid_handle
        "Repo.find_by_composite requires a composite_key2 schema"

(** Fetches the single record matching primary key [id], or [Error Not_found].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param id Primary key value.
    @return Hydrated ['record] or error. *)
let find :
    type record pk. (record, pk) Schema.t -> _ Db.t -> pk -> (record, Error.t) result
    =
 fun schema db id ->
  let* raw = Schema.to_raw schema in
  match Schema.pk_strategy schema with
  | Schema.Pk_i32 _ ->
      let* out_buf =
        Db.lift_db_result ~context:"Repo.find_i32" db
          (Raw_ffi.ocaml_orm_schema_find_by_i32 (Db.to_raw db) raw id)
      in
      decode_single_and_free schema out_buf
  | Schema.Pk_text _ ->
      let* out_buf =
        Db.lift_db_result ~context:"Repo.find_text" db
          (Raw_ffi.ocaml_orm_schema_find_by_str (Db.to_raw db) raw id)
      in
      decode_single_and_free schema out_buf
  | Schema.Pk_decimal _ ->
      let* out_buf =
        Db.lift_db_result ~context:"Repo.find_decimal" db
          (Raw_ffi.ocaml_orm_schema_find_by_decimal (Db.to_raw db) raw
             (Decimal.to_pod id))
      in
      decode_single_and_free schema out_buf
  | Schema.Pk_composite _ -> find_by_composite schema db id
  | Schema.Pk_none ->
      fail Error.Invalid_handle "Repo.find requires a schema with a primary key"

(** Fetches the optional record matching primary key [id] ([Ok None] when absent).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param id Primary key value.
    @return [Ok (Some row)], [Ok None], or driver error. *)
let find_opt (schema : ('record, 'pk) Schema.t) (db : _ Db.t) (id : 'pk) :
    ('record option, Error.t) result =
  match find schema db id with
  | Ok r -> Ok (Some r)
  | Error e when Error.is_not_found e -> Ok None
  | Error e -> Error e

(** Fetches and row-locks (`FOR UPDATE`) the record matching primary key [id].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param id Primary key value.
    @return Hydrated locked ['record] or error. *)
let find_for_update :
    type record pk. (record, pk) Schema.t -> _ Db.t -> pk -> (record, Error.t) result
    =
 fun schema db id ->
  let* raw = Schema.to_raw schema in
  match Schema.pk_strategy schema with
  | Schema.Pk_i32 _ ->
      let* out_buf =
        Db.lift_db_result ~context:"Repo.find_for_update_i32" db
          (Raw_ffi.ocaml_orm_schema_find_for_update_i32 (Db.to_raw db) raw id)
      in
      decode_single_and_free schema out_buf
  | Schema.Pk_text _ ->
      let* out_buf =
        Db.lift_db_result ~context:"Repo.find_for_update_str" db
          (Raw_ffi.ocaml_orm_schema_find_for_update_str (Db.to_raw db) raw id)
      in
      decode_single_and_free schema out_buf
  | _ ->
      fail Error.Not_implemented
        "Repo.find_for_update requires an int32 or text primary key"

(** Checks whether a row with primary key [id] exists in [db].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param id Primary key value.
    @return [Ok true] if present, [Ok false] if absent, or error. *)
let exists :
    type record pk. (record, pk) Schema.t -> _ Db.t -> pk -> (bool, Error.t) result
    =
 fun schema db id ->
  let* raw = Schema.to_raw schema in
  match Schema.pk_strategy schema with
  | Schema.Pk_i32 _ ->
      let+ ex =
        Db.lift_db_result ~context:"Repo.exists_i32" db
          (Raw_ffi.ocaml_orm_schema_exists_i32 (Db.to_raw db) raw id)
      in
      not (Int32.equal ex 0l)
  | Schema.Pk_text _ ->
      let+ ex =
        Db.lift_db_result ~context:"Repo.exists_str" db
          (Raw_ffi.ocaml_orm_schema_exists_str (Db.to_raw db) raw id)
      in
      not (Int32.equal ex 0l)
  | Schema.Pk_decimal _ | Schema.Pk_composite _ ->
      let+ opt = find_opt schema db id in
      Option.is_some opt
  | Schema.Pk_none ->
      fail Error.Invalid_handle
        "Repo.exists requires a schema with a primary key"

(** Fetches all rows of [schema] from [db].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @return Ordered `'record list` or error. *)
let find_all (schema : ('record, _) Schema.t) (db : _ Db.t) :
    ('record list, Error.t) result =
  let* raw = Schema.to_raw schema in
  let* buf =
    Db.lift_db_result ~context:"Repo.find_all" db
      (Raw_ffi.ocaml_orm_schema_find_all (Db.to_raw db) raw)
  in
  Schema.decode_all_and_free schema buf

(** Opens a streaming chunked batch {!Cursor.t} over [schema].
    @param custom_sql Optional custom `SELECT` query (`""` uses default table scan).
    @param chunk_size Rows fetched per C batch step (default `64`).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @return Open streaming `'record Cursor.t` or error. *)
let open_batch_cursor ?(custom_sql : string = "") ?(chunk_size : int = 64)
    (schema : ('record, _) Schema.t) (db : _ Db.t) :
    ('record Cursor.t, Error.t) result =
  let* () =
    guard (chunk_size > 0) Error.Validation
      "Repo.open_batch_cursor: chunk_size must be >= 1"
  in
  let* raw = Schema.to_raw schema in
  let+ iter =
    Db.lift_db_result ~context:"Repo.open_batch_cursor" db
      (Raw_ffi.ocaml_orm_schema_iter_open (Db.to_raw db) raw custom_sql
         chunk_size)
  in
  let at_eof = ref false in
  let fetch_chunk () =
    if !at_eof then Ok []
    else
      let* chunk_buf, fetched =
        Db.lift_db_result ~context:"Repo.iter_next" db
          (Raw_ffi.ocaml_orm_schema_iter_next iter)
      in
      if fetched < chunk_size then at_eof := true;
      if fetched <= 0 then
        let+ () = free_row_buf chunk_buf in
        []
      else Schema.decode_all_and_free ~count:fetched schema chunk_buf
  in
  let close_fn () =
    Error.lift_raw ~context:"Repo.iter_close"
      (Raw_ffi.ocaml_orm_schema_iter_close iter)
  in
  Cursor.make ~fetch_chunk ~close_fn

(** Scoped bracket around {!open_batch_cursor} guaranteeing `Cursor.close`.
    @param custom_sql Optional custom `SELECT` query.
    @param chunk_size Rows fetched per C batch step (default `64`).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param f Consumer callback receiving the open `'record Cursor.t`.
    @return Result of [f]. *)
let with_batch_cursor ?(custom_sql : string = "") ?(chunk_size : int = 64)
    (schema : ('record, _) Schema.t) (db : _ Db.t)
    (f : 'record Cursor.t -> ('a, Error.t) result) : ('a, Error.t) result =
  Cursor.with_cursor
    ~acquire:(fun () -> open_batch_cursor ~custom_sql ~chunk_size schema db)
    f

(** Updates [row] in [db] matching its primary key.
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param row Updated domain record.
    @return [Ok ()] or error. *)
let update :
    type record pk.
    (record, pk) Schema.t -> _ Db.t -> record -> (unit, Error.t) result =
 fun schema db row ->
  let* raw = Schema.to_raw schema in
  protect
    ~acquire:(fun () -> Schema.encode_one schema row)
    ~release:free_row_buf
    (fun buf ->
      match Schema.pk_strategy schema with
      | Schema.Pk_composite _ ->
          Db.lift_db_result ~context:"Repo.update_composite" db
            (Raw_ffi.ocaml_orm_schema_update_by_composite (Db.to_raw db) raw buf)
      | Schema.Pk_i32 _ | Schema.Pk_text _ | Schema.Pk_decimal _ ->
          Db.lift_db_result ~context:"Repo.update" db
            (Raw_ffi.ocaml_orm_schema_update (Db.to_raw db) raw buf)
      | Schema.Pk_none ->
          fail Error.Invalid_handle
            "Repo.update requires a schema with a primary key")

(** Updates only the specified [columns] of [row] in [db].
    @param columns Non-empty list of SQL column names to update.
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param row Domain record carrying PK and updated fields.
    @return [Ok ()] or error. *)
let update_partial ~(columns : string list) (schema : ('record, _) Schema.t)
    (db : _ Db.t) (row : 'record) : (unit, Error.t) result =
  let* () =
    guard (columns <> []) Error.Validation
      "Repo.update_partial: columns list must be non-empty"
  in
  let cols_csv = String.concat "," columns in
  let* raw = Schema.to_raw schema in
  protect
    ~acquire:(fun () -> Schema.encode_one schema row)
    ~release:free_row_buf
    (fun buf ->
      Db.lift_db_result ~context:"Repo.update_partial" db
        (Raw_ffi.ocaml_orm_schema_update_partial (Db.to_raw db) raw buf cols_csv))

(** Updates [row] using optimistic concurrency version checking.
    @param schema Sealed table schema with a {!Schema.version_col}.
    @param db Active database connection handle.
    @param row Domain record carrying expected version column value.
    @return [Ok ()], or [Error Not_found] / [Error Constraint] on version conflict. *)
let update_optimistic (schema : ('record, _) Schema.t) (db : _ Db.t)
    (row : 'record) : (unit, Error.t) result =
  let* raw = Schema.to_raw schema in
  protect
    ~acquire:(fun () -> Schema.encode_one schema row)
    ~release:free_row_buf
    (fun buf ->
      Db.lift_db_result ~context:"Repo.update_optimistic" db
        (Raw_ffi.ocaml_orm_schema_update_optimistic (Db.to_raw db) raw buf))

(** Updates a non-empty list of [rows] in bulk chunks.
    @param chunk_size Maximum rows per batch statement (default `100`).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param rows Non-empty list of domain records.
    @return [Ok ()] or error. *)
let update_batch ?(chunk_size : int = 100) (schema : ('record, _) Schema.t)
    (db : _ Db.t) (rows : 'record list) : (unit, Error.t) result =
  let* () =
    guard (chunk_size > 0) Error.Validation
      "Repo.update_batch: chunk_size must be >= 1"
  in
  let* raw = Schema.to_raw schema in
  protect
    ~acquire:(fun () -> Schema.encode_batch schema rows)
    ~release:free_row_buf
    (fun buf ->
      Db.lift_db_result ~context:"Repo.update_batch" db
        (Raw_ffi.ocaml_orm_schema_update_batch (Db.to_raw db) raw buf chunk_size))

(** Explicitly deletes a row by composite primary key [id].
    @param schema Sealed composite-PK table schema.
    @param db Active database connection handle.
    @param id Composite primary key tuple.
    @return [Ok ()] or error. *)
let delete_by_composite :
    type record pk.
    (record, pk) Schema.t -> _ Db.t -> pk -> (unit, Error.t) result =
 fun schema db id ->
  let* raw = Schema.to_raw schema in
  match Schema.pk_strategy schema with
  | Schema.Pk_composite { encode_key; _ } ->
      protect
        ~acquire:(fun () -> make_composite_key_buf schema encode_key id)
        ~release:free_row_buf
        (fun key_buf ->
          Db.lift_db_result ~context:"Repo.delete_by_composite" db
            (Raw_ffi.ocaml_orm_schema_delete_by_composite (Db.to_raw db) raw
               key_buf))
  | _ ->
      fail Error.Invalid_handle
        "Repo.delete_by_composite requires a composite_key2 schema"

(** Deletes a row directly by primary key [id].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param id Primary key value.
    @return [Ok ()] or error. *)
let delete_by_id :
    type record pk.
    (record, pk) Schema.t -> _ Db.t -> pk -> (unit, Error.t) result =
 fun schema db id ->
  let* raw = Schema.to_raw schema in
  match Schema.pk_strategy schema with
  | Schema.Pk_i32 _ ->
      Db.lift_db_result ~context:"Repo.delete_by_i32" db
        (Raw_ffi.ocaml_orm_schema_delete_by_i32 (Db.to_raw db) raw id)
  | Schema.Pk_text _ ->
      Db.lift_db_result ~context:"Repo.delete_by_str" db
        (Raw_ffi.ocaml_orm_schema_delete_by_str (Db.to_raw db) raw id)
  | Schema.Pk_decimal { col_name; _ } ->
      let* dec_s = Decimal.to_string id in
      let sql =
        "DELETE FROM " ^ Schema.table_name schema ^ " WHERE " ^ col_name
        ^ " = ?"
      in
      let+ _ = Stmt.execute db sql Stmt.Param_spec.text dec_s in
      ()
  | Schema.Pk_composite _ -> delete_by_composite schema db id
  | Schema.Pk_none ->
      fail Error.Invalid_handle
        "Repo.delete_by_id requires a schema with a primary key"

(** Deletes [row] from [db] using its primary key.
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param row Domain record whose PK identifies the row to delete.
    @return [Ok ()] or error. *)
let delete :
    type record pk.
    (record, pk) Schema.t -> _ Db.t -> record -> (unit, Error.t) result =
 fun schema db row ->
  match Schema.pk_strategy schema with
  | Schema.Pk_i32 { get; _ } -> delete_by_id schema db (get row)
  | Schema.Pk_text { get; _ } -> delete_by_id schema db (get row)
  | Schema.Pk_decimal { get; _ } -> delete_by_id schema db (get row)
  | Schema.Pk_composite { extract_key; _ } ->
      delete_by_composite schema db (extract_key row)
  | Schema.Pk_none ->
      fail Error.Invalid_handle
        "Repo.delete requires a schema with a primary key"

(** Deletes a non-empty list of [rows] in bulk chunks.
    @param chunk_size Maximum rows per batch statement (default `100`).
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @param rows Non-empty list of domain records to delete.
    @return [Ok ()] or error. *)
let delete_batch ?(chunk_size : int = 100) (schema : ('record, _) Schema.t)
    (db : _ Db.t) (rows : 'record list) : (unit, Error.t) result =
  let* () =
    guard (chunk_size > 0) Error.Validation
      "Repo.delete_batch: chunk_size must be >= 1"
  in
  let* raw = Schema.to_raw schema in
  protect
    ~acquire:(fun () -> Schema.encode_batch schema rows)
    ~release:free_row_buf
    (fun buf ->
      Db.lift_db_result ~context:"Repo.delete_batch" db
        (Raw_ffi.ocaml_orm_schema_delete_batch (Db.to_raw db) raw buf chunk_size))

(** Deletes all rows from [schema]'s table on [db].
    @param schema Sealed table schema.
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
let delete_all (schema : ('record, _) Schema.t) (db : _ Db.t) :
    (unit, Error.t) result =
  let* raw = Schema.to_raw schema in
  Db.lift_db_result ~context:"Repo.delete_all" db
    (Raw_ffi.ocaml_orm_schema_delete_all (Db.to_raw db) raw)

(** Fetches parent record [pk] from [parent_schema] and eagerly loads related
    [child_schema] rows registered under [rel_name].
    @param parent_schema Sealed parent schema with `int32` PK.
    @param child_schema Sealed child schema.
    @param rel_name Registered relationship name on [parent_schema].
    @param db Active database connection handle.
    @param pk Parent 32-bit integer primary key.
    @return `(parent_row, child_rows)` pair or error. *)
let find_with_relation ~(parent_schema : ('parent, int32) Schema.t)
    ~(child_schema : ('child, _) Schema.t) ~(rel_name : string) (db : _ Db.t)
    (pk : int32) : ('parent * 'child list, Error.t) result =
  let* parent_raw = Schema.to_raw parent_schema in
  let* _ = Schema.to_raw child_schema in
  let* parent_buf, child_buf =
    Db.lift_db_result ~context:"Repo.find_with_relation" db
      (Raw_ffi.ocaml_orm_schema_find_with_relation_i32 (Db.to_raw db) parent_raw
         pk rel_name)
  in
  let parent_res = decode_single_and_free parent_schema parent_buf in
  let child_res = Schema.decode_all_and_free child_schema child_buf in
  let* p = parent_res in
  let+ cs = child_res in
  (p, cs)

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
let lazy_load_paginated ~(parent_schema : ('parent, _) Schema.t)
    ~(child_schema : ('child, _) Schema.t) ~(rel_name : string) ~(limit : int)
    ~(offset : int) (db : _ Db.t) (parent : 'parent) :
    ('child list, Error.t) result =
  let* parent_raw = Schema.to_raw parent_schema in
  let* _ = Schema.to_raw child_schema in
  protect
    ~acquire:(fun () -> Schema.encode_one parent_schema parent)
    ~release:free_row_buf
    (fun p_buf ->
      let* child_buf =
        Db.lift_db_result ~context:"Repo.lazy_load_paginated" db
          (Raw_ffi.ocaml_orm_schema_lazy_load_paginated (Db.to_raw db)
             parent_raw p_buf rel_name limit offset)
      in
      Schema.decode_all_and_free child_schema child_buf)

(** Serializes [row] to a JSON object string via `c_orm_to_json`.
    @param schema Sealed table schema.
    @param row Domain record to serialize.
    @return JSON object string or error. *)
let to_json (schema : ('record, _) Schema.t) (row : 'record) :
    (string, Error.t) result =
  let* raw = Schema.to_raw schema in
  protect
    ~acquire:(fun () -> Schema.encode_one schema row)
    ~release:free_row_buf
    (fun buf ->
      Error.lift_raw ~context:"Repo.to_json"
        (Raw_ffi.ocaml_orm_schema_to_json raw buf 0))

(** Deserializes a JSON object string into ['record] via `c_orm_from_json`.
    @param schema Sealed table schema.
    @param json JSON object string.
    @return Hydrated ['record] or error. *)
let of_json (schema : ('record, _) Schema.t) (json : string) :
    ('record, Error.t) result =
  let* raw = Schema.to_raw schema in
  let* buf =
    Error.lift_raw ~context:"Repo.of_json"
      (Raw_ffi.ocaml_orm_schema_from_json raw json)
  in
  decode_single_and_free schema buf

(** Instantiates a strongly-typed repository module {!S} for model [M].
    @param M Sealed model descriptor implementing {!Schema.MODEL}.
    @return Repository module specialized to `M.t` and `M.pk`. *)
module Make (M : Schema.MODEL) :
  S with type record = M.t and type pk = M.pk = struct
  (** Domain record or object representation for one database row. *)
  type record = M.t

  (** Primary key type for {!record}. *)
  type pk = M.pk

  (** Sealed schema descriptor backing this repository. *)
  let schema = M.schema

  (** Emits dialect-specific `CREATE TABLE` DDL SQL for {!schema}.
      @param dialect Target SQL dialect.
      @return Rendered `CREATE TABLE` SQL string or error. *)
  let create_table_sql dialect = create_table_sql schema dialect

  (** Creates the table for {!schema} on [db].
      @param dialect Optional dialect override (defaults to `Db.dialect db`).
      @param db Active database connection handle.
      @return [Ok ()] or SQL/schema error. *)
  let create_table ?dialect db = create_table ?dialect schema db

  (** Validates [row] against {!schema} `NOT NULL` and decimal precision constraints.
      @param row Candidate record.
      @return [Ok ()] when valid, or [Error Validation] / [Error Decimal_overflow]. *)
  let validate row = validate schema row

  (** Inserts [row] into [db].
      @param db Active database connection handle.
      @param row Domain record to insert.
      @return [Ok ()] or error. *)
  let insert db row = insert schema db row

  (** Inserts a non-empty list of [rows] in bulk chunks.
      @param chunk_size Maximum rows per batch statement (default `100`).
      @param db Active database connection handle.
      @param rows Non-empty list of domain records.
      @return [Ok ()] or error. *)
  let insert_batch ?chunk_size db rows = insert_batch ?chunk_size schema db rows

  (** Saves [row] into [db] (`INSERT` or `UPDATE` via `c_orm_save`).
      @param db Active database connection handle.
      @param row Domain record to save.
      @return [Ok ()] or error. *)
  let save db row = save schema db row

  (** Upserts [row] into [db] (`ON CONFLICT` / `ON DUPLICATE KEY` / `MERGE`).
      @param db Active database connection handle.
      @param row Domain record to upsert.
      @return [Ok ()] or error. *)
  let upsert db row = upsert schema db row

  (** Upserts a non-empty list of [rows] in bulk chunks.
      @param chunk_size Maximum rows per batch statement (default `100`).
      @param db Active database connection handle.
      @param rows Non-empty list of domain records.
      @return [Ok ()] or error. *)
  let upsert_batch ?chunk_size db rows = upsert_batch ?chunk_size schema db rows

  (** Fetches the single record matching primary key [id], or [Error Not_found].
      @param db Active database connection handle.
      @param id Primary key value.
      @return Hydrated {!record} or error. *)
  let find db id = find schema db id

  (** Fetches the optional record matching primary key [id] ([Ok None] when absent).
      @param db Active database connection handle.
      @param id Primary key value.
      @return [Ok (Some row)], [Ok None], or driver error. *)
  let find_opt db id = find_opt schema db id

  (** Explicitly fetches a record by composite primary key [id].
      @param db Active database connection handle.
      @param id Composite primary key tuple.
      @return Hydrated {!record} or error. *)
  let find_by_composite db id = find_by_composite schema db id

  (** Fetches and row-locks (`FOR UPDATE`) the record matching primary key [id].
      @param db Active database connection handle.
      @param id Primary key value (`int32` or `string` PK).
      @return Hydrated locked {!record} or error. *)
  let find_for_update db id = find_for_update schema db id

  (** Checks whether a row with primary key [id] exists in [db].
      @param db Active database connection handle.
      @param id Primary key value.
      @return [Ok true] if present, [Ok false] if absent, or error. *)
  let exists db id = exists schema db id

  (** Fetches all rows of {!schema} from [db].
      @param db Active database connection handle.
      @return Ordered `record list` or error. *)
  let find_all db = find_all schema db

  (** Opens a streaming chunked batch {!Cursor.t} over {!schema}.
      @param custom_sql Optional custom `SELECT` query (`""` uses default table scan).
      @param chunk_size Rows fetched per C batch step (default `64`).
      @param db Active database connection handle.
      @return Open streaming `record Cursor.t` or error. *)
  let open_batch_cursor ?custom_sql ?chunk_size db =
    open_batch_cursor ?custom_sql ?chunk_size schema db

  (** Scoped bracket around {!open_batch_cursor} guaranteeing `Cursor.close`.
      @param custom_sql Optional custom `SELECT` query.
      @param chunk_size Rows fetched per C batch step (default `64`).
      @param db Active database connection handle.
      @param f Consumer callback receiving the open `record Cursor.t`.
      @return Result of [f]. *)
  let with_batch_cursor ?custom_sql ?chunk_size db f =
    with_batch_cursor ?custom_sql ?chunk_size schema db f

  (** Updates [row] in [db] matching its primary key.
      @param db Active database connection handle.
      @param row Updated domain record.
      @return [Ok ()] or error. *)
  let update db row = update schema db row

  (** Updates only the specified [columns] of [row] in [db].
      @param columns Non-empty list of SQL column names to update.
      @param db Active database connection handle.
      @param row Domain record carrying PK and updated fields.
      @return [Ok ()] or error. *)
  let update_partial ~columns db row = update_partial ~columns schema db row

  (** Updates [row] using optimistic concurrency version checking.
      @param db Active database connection handle.
      @param row Domain record carrying expected version column value.
      @return [Ok ()], or [Error Not_found] / [Error Constraint] on version conflict. *)
  let update_optimistic db row = update_optimistic schema db row

  (** Updates a non-empty list of [rows] in bulk chunks.
      @param chunk_size Maximum rows per batch statement (default `100`).
      @param db Active database connection handle.
      @param rows Non-empty list of domain records.
      @return [Ok ()] or error. *)
  let update_batch ?chunk_size db rows = update_batch ?chunk_size schema db rows

  (** Deletes [row] from [db] using its primary key.
      @param db Active database connection handle.
      @param row Domain record whose PK identifies the row to delete.
      @return [Ok ()] or error. *)
  let delete db row = delete schema db row

  (** Deletes a row directly by primary key [id].
      @param db Active database connection handle.
      @param id Primary key value.
      @return [Ok ()] or error. *)
  let delete_by_id db id = delete_by_id schema db id

  (** Explicitly deletes a row by composite primary key [id].
      @param db Active database connection handle.
      @param id Composite primary key tuple.
      @return [Ok ()] or error. *)
  let delete_by_composite db id = delete_by_composite schema db id

  (** Deletes a non-empty list of [rows] in bulk chunks.
      @param chunk_size Maximum rows per batch statement (default `100`).
      @param db Active database connection handle.
      @param rows Non-empty list of domain records to delete.
      @return [Ok ()] or error. *)
  let delete_batch ?chunk_size db rows = delete_batch ?chunk_size schema db rows

  (** Deletes all rows from {!schema}'s table on [db].
      @param db Active database connection handle.
      @return [Ok ()] or error. *)
  let delete_all db = delete_all schema db

  (** Serializes [row] to a JSON object string via `c_orm_to_json`.
      @param row Domain record to serialize.
      @return JSON object string or error. *)
  let to_json row = to_json schema row

  (** Deserializes a JSON object string into {!record} via `c_orm_from_json`.
      @param json JSON object string.
      @return Hydrated {!record} or error. *)
  let of_json json = of_json schema json
end
