(** Dynamic schema-less query result sets, typed cell accessors, and JSON hydration. *)

open Result_syntax

(** Dynamic schema-less result-set handle backed by `c-orm` abstract rows. *)
type t = {
  raw : Raw_ffi.ocaml_orm_rs;  (** Underlying custom-block C result-set handle. *)
  mutable closed : bool;  (** Tracks idempotent explicit closure. *)
}

(** Single named dynamic cell `(column_name, value)`. *)
type row = (string * Value.t) list

(** Wraps an owned raw `ocaml_orm_rs` handle.
    @param raw Raw C result-set handle.
    @return Wrapped {!t}. *)
let of_raw (raw : Raw_ffi.ocaml_orm_rs) : t = { raw; closed = false }

(** Extracts the underlying raw `ocaml_orm_rs` handle.
    @param rs Dynamic result set.
    @return Raw C result-set handle. *)
let to_raw (rs : t) : Raw_ffi.ocaml_orm_rs = rs.raw

(** Ensures [rs] has not been explicitly closed.
    @param rs Dynamic result set.
    @return [Ok ()] when open, or [Error Closed_handle]. *)
let ensure_open (rs : t) : (unit, Error.t) result =
  if rs.closed then fail Error.Closed_handle "Abstract_row handle is closed"
  else Ok ()

(** Explicitly releases [rs] idempotently.
    @param rs Dynamic result set to free.
    @return [Ok ()] or error. *)
let close (rs : t) : (unit, Error.t) result =
  if rs.closed then Ok ()
  else (
    rs.closed <- true;
    Error.lift_raw ~context:"Abstract_row.close"
      (Raw_ffi.ocaml_orm_rs_free rs.raw))

(** Executes an arbitrary SQL `SELECT` query into a dynamic result set.
    @param db Active database connection handle.
    @param sql SQL query text.
    @return Dynamic result set {!t} or error. *)
let query (db : _ Db.t) (sql : string) : (t, Error.t) result =
  let+ raw =
    Db.lift_db_result ~context:"Abstract_row.query" db
      (Raw_ffi.ocaml_orm_query_abstract (Db.to_raw db) sql)
  in
  of_raw raw

(** Queries the number of rows in [rs].
    @param rs Dynamic result set.
    @return Row count (`>= 0`) or error. *)
let row_count (rs : t) : (int, Error.t) result =
  let* () = ensure_open rs in
  Error.lift_raw ~context:"Abstract_row.row_count"
    (Raw_ffi.ocaml_orm_rs_row_count rs.raw)

(** Queries the ordered column names of row `0` (or `[]` when [rs] has zero rows).
    @param rs Dynamic result set.
    @return Ordered column name list or error. *)
let columns (rs : t) : (string list, Error.t) result =
  let* n_rows = row_count rs in
  if n_rows <= 0 then Ok []
  else
    let* n_cols =
      Error.lift_raw ~context:"Abstract_row.col_count"
        (Raw_ffi.ocaml_orm_rs_col_count rs.raw 0)
    in
    let rec loop c acc =
      if c >= n_cols then Ok (List.rev acc)
      else
        let* name =
          Error.lift_raw ~context:"Abstract_row.col_name"
            (Raw_ffi.ocaml_orm_rs_col_name rs.raw 0 c)
        in
        loop (c + 1) (name :: acc)
    in
    loop 0 []

(** Checks whether cell `(row_idx, col_idx)` is SQL `NULL`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return [Ok true] when `NULL`, [Ok false] otherwise, or error. *)
let is_null (rs : t) ~(row_idx : int) ~(col_idx : int) : (bool, Error.t) result
    =
  let* () = ensure_open rs in
  let+ v =
    Error.lift_raw ~context:"Abstract_row.is_null"
      (Raw_ffi.ocaml_orm_rs_is_null rs.raw row_idx col_idx)
  in
  not (Int32.equal v 0l)

(** Reads boolean cell `(row_idx, col_idx)`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return Boolean value or error. *)
let get_bool (rs : t) ~(row_idx : int) ~(col_idx : int) : (bool, Error.t) result
    =
  let* () = ensure_open rs in
  let+ v =
    Error.lift_raw ~context:"Abstract_row.get_bool"
      (Raw_ffi.ocaml_orm_rs_get_bool rs.raw row_idx col_idx)
  in
  not (Int32.equal v 0l)

(** Reads 32-bit integer cell `(row_idx, col_idx)`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return 32-bit integer value or error. *)
let get_i32 (rs : t) ~(row_idx : int) ~(col_idx : int) : (int32, Error.t) result
    =
  let* () = ensure_open rs in
  Error.lift_raw ~context:"Abstract_row.get_i32"
    (Raw_ffi.ocaml_orm_rs_get_i32 rs.raw row_idx col_idx)

(** Reads 64-bit integer cell `(row_idx, col_idx)`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return 64-bit integer value or error. *)
let get_i64 (rs : t) ~(row_idx : int) ~(col_idx : int) : (int64, Error.t) result
    =
  let* () = ensure_open rs in
  Error.lift_raw ~context:"Abstract_row.get_i64"
    (Raw_ffi.ocaml_orm_rs_get_i64 rs.raw row_idx col_idx)

(** Reads double-precision float cell `(row_idx, col_idx)`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return Float value or error. *)
let get_float (rs : t) ~(row_idx : int) ~(col_idx : int) :
    (float, Error.t) result =
  let* () = ensure_open rs in
  Error.lift_raw ~context:"Abstract_row.get_float"
    (Raw_ffi.ocaml_orm_rs_get_f64 rs.raw row_idx col_idx)

(** Reads UTF-8 string cell `(row_idx, col_idx)`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return UTF-8 string value or error. *)
let get_text (rs : t) ~(row_idx : int) ~(col_idx : int) :
    (string, Error.t) result =
  let* () = ensure_open rs in
  Error.lift_raw ~context:"Abstract_row.get_text"
    (Raw_ffi.ocaml_orm_rs_get_text rs.raw row_idx col_idx)

(** Reads binary BLOB cell `(row_idx, col_idx)`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return Byte buffer or error. *)
let get_blob (rs : t) ~(row_idx : int) ~(col_idx : int) :
    (bytes, Error.t) result =
  let* () = ensure_open rs in
  Error.lift_raw ~context:"Abstract_row.get_blob"
    (Raw_ffi.ocaml_orm_rs_get_blob rs.raw row_idx col_idx)

(** Reads exact 38-digit decimal cell `(row_idx, col_idx)`.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return {!Decimal.t} value or error. *)
let get_decimal (rs : t) ~(row_idx : int) ~(col_idx : int) :
    (Decimal.t, Error.t) result =
  let* () = ensure_open rs in
  let* pod =
    Error.lift_raw ~context:"Abstract_row.get_decimal"
      (Raw_ffi.ocaml_orm_rs_get_decimal rs.raw row_idx col_idx)
  in
  Decimal.of_pod pod

(** Reads nullable cell `(row_idx, col_idx)` using typed getter [getter].
    @param getter Non-null cell accessor (`get_text`, `get_i64`, etc.).
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return [Ok None] when SQL `NULL`, [Ok (Some v)] otherwise, or error. *)
let get_opt
    (getter : t -> row_idx:int -> col_idx:int -> ('a, Error.t) result) (rs : t)
    ~(row_idx : int) ~(col_idx : int) : ('a option, Error.t) result =
  let* nul = is_null rs ~row_idx ~col_idx in
  if nul then Ok None
  else
    let+ v = getter rs ~row_idx ~col_idx in
    Some v

(** Reads dynamic cell `(row_idx, col_idx)` into {!Value.t} using its runtime tag.
    @param rs Dynamic result set.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return Dynamic {!Value.t} or error. *)
let read_dynamic_cell (rs : t) ~(row_idx : int) ~(col_idx : int) :
    (Value.t, Error.t) result =
  let* nul = is_null rs ~row_idx ~col_idx in
  if nul then Ok Value.Null
  else
    let* ct =
      Error.lift_raw ~context:"Abstract_row.col_type"
        (Raw_ffi.ocaml_orm_rs_col_type rs.raw row_idx col_idx)
    in
    if ct = Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_int64 then
      let+ n = get_i64 rs ~row_idx ~col_idx in
      Value.Int64 n
    else if ct = Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_float64 then
      let+ f = get_float rs ~row_idx ~col_idx in
      Value.Float f
    else if ct = Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_blob then
      let+ b = get_blob rs ~row_idx ~col_idx in
      Value.Blob b
    else
      let+ s = get_text rs ~row_idx ~col_idx in
      Value.Text s

(** Materializes every row and column of [rs] into a list of association lists {!row}.
    @param rs Dynamic result set.
    @return Materialized `row list` or error. *)
let to_list (rs : t) : (row list, Error.t) result =
  let* n_rows = row_count rs in
  let rec loop_rows r acc_rows =
    if r >= n_rows then Ok (List.rev acc_rows)
    else
      let* n_cols =
        Error.lift_raw ~context:"Abstract_row.col_count"
          (Raw_ffi.ocaml_orm_rs_col_count rs.raw r)
      in
      let rec loop_cols c acc_cols =
        if c >= n_cols then Ok (List.rev acc_cols)
        else
          let* name =
            Error.lift_raw ~context:"Abstract_row.col_name"
              (Raw_ffi.ocaml_orm_rs_col_name rs.raw r c)
          in
          let* v = read_dynamic_cell rs ~row_idx:r ~col_idx:c in
          loop_cols (c + 1) ((name, v) :: acc_cols)
      in
      let* cells = loop_cols 0 [] in
      loop_rows (r + 1) (cells :: acc_rows)
  in
  loop_rows 0 []

(** Serializes [rs] into a JSON array string.
    @param rs Dynamic result set.
    @return JSON string or error. *)
let to_json (rs : t) : (string, Error.t) result =
  let* () = ensure_open rs in
  Error.lift_raw ~context:"Abstract_row.to_json"
    (Raw_ffi.ocaml_orm_rs_to_json rs.raw)

(** Deserializes a JSON object string into a 1-row dynamic result set {!t}.
    @param json JSON object payload.
    @return Dynamic result set {!t} or error. *)
let of_json (json : string) : (t, Error.t) result =
  let+ raw =
    Error.lift_raw ~context:"Abstract_row.of_json"
      (Raw_ffi.ocaml_orm_rs_from_json json)
  in
  of_raw raw
