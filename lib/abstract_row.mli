(** Dynamic schema-less query result sets, typed cell accessors, and JSON hydration. *)

(** Dynamic schema-less result-set handle backed by `c-orm` abstract rows. *)
type t

(** Single named dynamic cell `(column_name, value)`. *)
type row = (string * Value.t) list

(** Wraps an owned raw `ocaml_orm_rs` handle.
    @param raw Raw C result-set handle.
    @return Wrapped {!t}. *)
val of_raw : Raw_ffi.ocaml_orm_rs -> t

(** Extracts the underlying raw `ocaml_orm_rs` handle.
    @param rs Dynamic result set.
    @return Raw C result-set handle. *)
val to_raw : t -> Raw_ffi.ocaml_orm_rs

(** Explicitly releases [rs] idempotently.
    @param rs Dynamic result set to free.
    @return [Ok ()] or error. *)
val close : t -> (unit, Error.t) result

(** Executes an arbitrary SQL `SELECT` query into a dynamic result set.
    @param db Active database connection handle.
    @param sql SQL query text.
    @return Dynamic result set {!t} or error. *)
val query : _ Db.t -> string -> (t, Error.t) result

(** Queries the number of rows in [rs].
    @param rs Dynamic result set.
    @return Row count (`>= 0`) or error. *)
val row_count : t -> (int, Error.t) result

(** Queries the ordered column names of row `0` (or `[]` when [rs] has zero rows).
    @param rs Dynamic result set.
    @return Ordered column name list or error. *)
val columns : t -> (string list, Error.t) result

(** Checks whether cell `(row_idx, col_idx)` is SQL `NULL`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return [Ok true] when `NULL`, [Ok false] otherwise, or error. *)
val is_null : t -> row_idx:int -> col_idx:int -> (bool, Error.t) result

(** Reads boolean cell `(row_idx, col_idx)`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return Boolean value or error. *)
val get_bool : t -> row_idx:int -> col_idx:int -> (bool, Error.t) result

(** Reads 32-bit integer cell `(row_idx, col_idx)`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return 32-bit integer value or error. *)
val get_i32 : t -> row_idx:int -> col_idx:int -> (int32, Error.t) result

(** Reads 64-bit integer cell `(row_idx, col_idx)`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return 64-bit integer value or error. *)
val get_i64 : t -> row_idx:int -> col_idx:int -> (int64, Error.t) result

(** Reads double-precision float cell `(row_idx, col_idx)`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return Float value or error. *)
val get_float : t -> row_idx:int -> col_idx:int -> (float, Error.t) result

(** Reads UTF-8 string cell `(row_idx, col_idx)`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return UTF-8 string value or error. *)
val get_text : t -> row_idx:int -> col_idx:int -> (string, Error.t) result

(** Reads binary BLOB cell `(row_idx, col_idx)`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return Byte buffer or error. *)
val get_blob : t -> row_idx:int -> col_idx:int -> (bytes, Error.t) result

(** Reads exact 38-digit decimal cell `(row_idx, col_idx)`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return {!Decimal.t} value or error. *)
val get_decimal : t -> row_idx:int -> col_idx:int -> (Decimal.t, Error.t) result

(** Reads nullable cell `(row_idx, col_idx)` using typed getter [getter].
    @param getter Non-null cell accessor (`get_text`, `get_i64`, etc.).
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return [Ok None] when SQL `NULL`, [Ok (Some v)] otherwise, or error. *)
val get_opt :
  (t -> row_idx:int -> col_idx:int -> ('a, Error.t) result) ->
  t ->
  row_idx:int ->
  col_idx:int ->
  ('a option, Error.t) result

(** Materializes every row and column of [rs] into a list of association lists {!row}.
    @param rs Dynamic result set.
    @return Materialized `row list` or error. *)
val to_list : t -> (row list, Error.t) result

(** Serializes [rs] into a JSON array string.
    @param rs Dynamic result set.
    @return JSON string or error. *)
val to_json : t -> (string, Error.t) result

(** Deserializes a JSON object string into a 1-row dynamic result set {!t}.
    @param json JSON object payload.
    @return Dynamic result set {!t} or error. *)
val of_json : string -> (t, Error.t) result
