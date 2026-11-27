(** Mainframe COBOL Copybook (`.cpy` & Db2 `DCLGEN`) parser, level-`88` domain
    validator, DDL emitter, binary wire packer/unpacker, and wire-to-SQL CRUD. *)

open Result_syntax

(** COBOL source margin layout format. *)
type format =
  | Auto  (** Auto-detect fixed 80-column vs free-format source. *)
  | Fixed  (** Traditional columns `8..72` fixed-format COBOL. *)
  | Free  (** Modern ISO 2002+ `>>SOURCE FORMAT FREE` layout. *)

(** Character encoding used on binary COBOL wire records. *)
type wire_encoding =
  | Utf8  (** UTF-8 text bytes (`0x20` space pad). *)
  | Ascii  (** 7-bit ASCII text bytes (`0x20` space pad). *)
  | Ebcdic of Ebcdic.codepage  (** Mainframe EBCDIC codepage (`0x40` space pad). *)

(** COBOL elementary field `USAGE` storage representation. *)
type usage =
  | Display  (** `USAGE DISPLAY` — alphanumeric `PIC X` or zoned numeric. *)
  | Comp  (** `USAGE COMP` / `COMP-4` / `BINARY` — big-endian binary integer. *)
  | Comp3  (** `USAGE COMP-3` / `PACKED-DECIMAL` — BCD nibbles + sign nibble. *)
  | Comp5  (** `USAGE COMP-5` — host-endian native binary integer. *)
  | Comp1  (** `USAGE COMP-1` — single-precision IEEE-754 float. *)
  | Comp2  (** `USAGE COMP-2` — double-precision IEEE-754 float. *)
  | Display1  (** `USAGE DISPLAY-1` / `NATIONAL` — UTF-16 `GRAPHIC` DBCS. *)

(** Summary metadata for a parsed `01`-level COBOL Copybook record. *)
type record_info = {
  record_name : string;  (** Original `01` COBOL record identifier. *)
  sql_table_name : string;  (** Normalized `snake_case` or `DCLGEN` SQL table name. *)
  total_byte_size : int;  (** Total static binary wire record byte size. *)
  field_count : int;  (** Count of flattened elementary leaf fields. *)
  has_exec_sql : bool;  (** True if `EXEC SQL DECLARE ... TABLE` was parsed. *)
}

(** Metadata describing one flattened elementary COBOL leaf field. *)
type field_info = {
  name : string;  (** Normalized `snake_case` SQL/OCaml field identifier. *)
  cobol_name : string;  (** Original uppercase hyphenated COBOL data-name. *)
  usage : usage;  (** COBOL `USAGE` wire encoding kind. *)
  col_type_code : int;  (** Mapped `Raw_ffi.Ocaml_orm_col_type` constant. *)
  byte_offset : int;  (** 0-based byte offset within the binary wire record. *)
  byte_size : int;  (** Static byte width within the binary wire record. *)
  precision : int;  (** Total decimal digits (`1..38`, or `0` for non-numeric). *)
  scale : int;  (** Fractional decimal digits (`0..38`). *)
  is_signed : bool;  (** True if numeric `PIC S9(...)` carries a sign. *)
  is_nullable : bool;  (** True if nullable indicator applies. *)
  is_pk : bool;  (** True if inferred/declared primary key column. *)
  condition_count : int;  (** Number of attached level-`88` condition names. *)
}

(** Parsed COBOL Copybook handle with synthesized `c-orm` table metadata. *)
type t = {
  raw : Raw_ffi.ocaml_orm_copybook;  (** Underlying custom-block C Copybook handle. *)
  mutable closed : bool;  (** Tracks idempotent explicit closure. *)
}

(** Ensures [cpy] has not been explicitly closed.
    @param cpy Copybook handle.
    @return [Ok ()] when open, or [Error Closed_handle]. *)
let ensure_open (cpy : t) : (unit, Error.t) result =
  if cpy.closed then fail Error.Closed_handle "Copybook handle is closed"
  else Ok ()

(** Maps {!format} to C `ocaml_orm_cpy_format_t` integer constant.
    @param f Layout format.
    @return Integer C enum constant. *)
let format_to_c : format -> int = function
  | Auto -> Raw_ffi.Ocaml_orm_cpy_format.ocaml_orm_cpy_auto
  | Fixed -> Raw_ffi.Ocaml_orm_cpy_format.ocaml_orm_cpy_fixed
  | Free -> Raw_ffi.Ocaml_orm_cpy_format.ocaml_orm_cpy_free

(** Maps {!wire_encoding} to C `ocaml_orm_codepage_t` integer constant.
    @param enc Wire character encoding.
    @return Integer C enum constant. *)
let encoding_to_c : wire_encoding -> int = function
  | Utf8 -> Raw_ffi.Ocaml_orm_codepage.ocaml_orm_cp_utf8
  | Ascii -> Raw_ffi.Ocaml_orm_codepage.ocaml_orm_cp_ascii
  | Ebcdic cp -> Ebcdic.to_c cp

(** Maps C `c_orm_cobol_usage_t` code to {!usage}.
    @param u Raw usage integer from `ocaml_orm_col_info`.
    @return Decoded {!usage}. *)
let usage_of_c (u : int32) : usage =
  match Int32.to_int u with
  | 1 -> Comp
  | 2 -> Comp3
  | 3 -> Comp5
  | 4 -> Comp1
  | 5 -> Comp2
  | 6 -> Display1
  | _ -> Display

(** Releases [cpy] deterministically (idempotent).
    @param cpy Copybook handle.
    @return [Ok ()] or error. *)
let close (cpy : t) : (unit, Error.t) result =
  if cpy.closed then Ok ()
  else (
    cpy.closed <- true;
    Error.lift_raw ~context:"Copybook.close"
      (Raw_ffi.ocaml_orm_cpy_free cpy.raw))

(** Parses a `.cpy` / `DCLGEN` file from disk.
    @param format Margin layout format (default {!Auto}).
    @param path Filesystem path to `.cpy` file.
    @return Parsed {!t} handle or {!Error.Copybook_syntax} / {!Error.Io}. *)
let parse_file ?(format : format = Auto) (path : string) : (t, Error.t) result =
  let+ raw =
    Error.lift_raw ~context:"Copybook.parse_file"
      (Raw_ffi.ocaml_orm_cpy_parse_file path (format_to_c format))
  in
  { raw; closed = false }

(** Parses a `.cpy` / `DCLGEN` source string in memory.
    @param format Margin layout format (default {!Auto}).
    @param src COBOL Copybook source text.
    @return Parsed {!t} handle or {!Error.Copybook_syntax}. *)
let parse_string ?(format : format = Auto) (src : string) : (t, Error.t) result
    =
  let+ raw =
    Error.lift_raw ~context:"Copybook.parse_string"
      (Raw_ffi.ocaml_orm_cpy_parse_str src (format_to_c format))
  in
  { raw; closed = false }

(** Retrieves summary record metadata for [cpy].
    @param cpy Active Copybook handle.
    @return {!record_info} summary or error. *)
let info (cpy : t) : (record_info, Error.t) result =
  let* () = ensure_open cpy in
  let+ ci =
    Error.lift_raw ~context:"Copybook.info"
      (Raw_ffi.ocaml_orm_cpy_get_info cpy.raw)
  in
  {
    record_name = ci.record_name;
    sql_table_name = ci.sql_table_name;
    total_byte_size = Int64.to_int ci.total_byte_size;
    field_count = Int64.to_int ci.field_count;
    has_exec_sql = not (Int32.equal ci.has_exec_sql 0l);
  }

(** Retrieves ordered metadata for all flattened elementary fields in [cpy].
    @param cpy Active Copybook handle.
    @return Ordered `field_info list` or error. *)
let fields (cpy : t) : (field_info list, Error.t) result =
  let* ri = info cpy in
  let rec loop idx acc =
    if idx >= ri.field_count then Ok (List.rev acc)
    else
      let* fi =
        Error.lift_raw ~context:"Copybook.fields"
          (Raw_ffi.ocaml_orm_cpy_get_field_info cpy.raw idx)
      in
      let item =
        {
          name = fi.name;
          cobol_name = fi.cobol_name;
          usage = usage_of_c fi.usage;
          col_type_code = Int32.to_int fi.col_type;
          byte_offset = Int32.to_int fi.byte_offset;
          byte_size = Int32.to_int fi.byte_size;
          precision = Int32.to_int fi.precision;
          scale = Int32.to_int fi.scale;
          is_signed = not (Int32.equal fi.is_signed 0l);
          is_nullable = not (Int32.equal fi.is_nullable 0l);
          is_pk = not (Int32.equal fi.is_pk 0l);
          condition_count = Int32.to_int fi.condition_cnt;
        }
      in
      loop (idx + 1) (item :: acc)
  in
  loop 0 []

(** Emits dialect-specific SQL `CREATE TABLE` DDL (including level-`88` `CHECK`
    constraints and exact `DECIMAL(p,s)` types) for [cpy].
    @param dialect Target SQL dialect.
    @param cpy Active Copybook handle.
    @return Rendered SQL DDL string or error. *)
let emit_ddl (dialect : Dialect.t) (cpy : t) : (string, Error.t) result =
  let* () = ensure_open cpy in
  Error.lift_raw ~context:"Copybook.emit_ddl"
    (Raw_ffi.ocaml_orm_cpy_emit_ddl cpy.raw (Dialect.to_c dialect))

(** Generates a COBOL Copybook (`.cpy` or Db2 `DCLGEN`) from SQL `CREATE TABLE` DDL.
    @param format Output COBOL layout format (default {!Fixed}).
    @param dclgen When [true], emits `EXEC SQL DECLARE ... TABLE` header (default [false]).
    @param sql Source SQL `CREATE TABLE` DDL text.
    @return Generated COBOL Copybook source text or error. *)
let sql_to_copybook ?(format : format = Fixed) ?(dclgen : bool = false)
    (sql : string) : (string, Error.t) result =
  Error.lift_raw ~context:"Copybook.sql_to_copybook"
    (Raw_ffi.ocaml_orm_sql_to_cpy sql (format_to_c format)
       (if dclgen then 1l else 0l))

(** Validates a JSON field-map object against all level-`88` condition domains on [cpy].
    @param cpy Active Copybook handle.
    @param json_row JSON object mapping field names to candidate values.
    @return [Ok ()] when all level-`88` predicates pass, or {!Error.Validation}. *)
let validate_level88 (cpy : t) (json_row : string) : (unit, Error.t) result =
  let* () = ensure_open cpy in
  Error.lift_raw ~context:"Copybook.validate_level88"
    (Raw_ffi.ocaml_orm_cpy_validate_88 cpy.raw json_row)

(** Packs a JSON field-map object into a fixed-length binary COBOL wire buffer.
    @param encoding Wire character encoding (default `Ebcdic Ibm037`).
    @param big_endian When [true] (default), encodes `COMP` integers big-endian.
    @param cpy Active Copybook handle.
    @param json_row JSON object mapping field names to values.
    @return Packed binary COBOL wire record (`bytes`) or error. *)
let pack_wire ?(encoding : wire_encoding = Ebcdic Ebcdic.Ibm037)
    ?(big_endian : bool = true) (cpy : t) (json_row : string) :
    (bytes, Error.t) result =
  let* () = ensure_open cpy in
  Error.lift_raw ~context:"Copybook.pack_wire"
    (Raw_ffi.ocaml_orm_cpy_pack_wire cpy.raw json_row (encoding_to_c encoding)
       (if big_endian then 1l else 0l))

(** Unpacks a fixed-length binary COBOL wire buffer into a JSON field-map object.
    @param encoding Wire character encoding (default `Ebcdic Ibm037`).
    @param big_endian When [true] (default), decodes `COMP` integers big-endian.
    @param cpy Active Copybook handle.
    @param wire Binary COBOL wire record bytes.
    @return Unpacked JSON object string or error. *)
let unpack_wire ?(encoding : wire_encoding = Ebcdic Ebcdic.Ibm037)
    ?(big_endian : bool = true) (cpy : t) (wire : bytes) :
    (string, Error.t) result =
  let* () = ensure_open cpy in
  Error.lift_raw ~context:"Copybook.unpack_wire"
    (Raw_ffi.ocaml_orm_cpy_unpack_wire cpy.raw wire (Bytes.length wire)
       (encoding_to_c encoding)
       (if big_endian then 1l else 0l))

(** Creates the SQL table corresponding to [cpy] on [db].
    @param dialect Optional SQL dialect override (defaults to `Db.dialect db`).
    @param cpy Active Copybook handle.
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
let create_table ?(dialect : Dialect.t option) (cpy : t) (db : _ Db.t) :
    (unit, Error.t) result =
  let* () = ensure_open cpy in
  let eff_d = match dialect with Some d -> d | None -> Db.dialect db in
  Db.lift_db_result ~context:"Copybook.create_table" db
    (Raw_ffi.ocaml_orm_cpy_crud_create_table (Db.to_raw db) cpy.raw
       (Dialect.to_c eff_d))

(** Unpacks binary COBOL [wire], validates level-`88` domains, and inserts it into [db].
    @param encoding Wire character encoding (default `Ebcdic Ibm037`).
    @param big_endian Big-endian `COMP` flag (default [true]).
    @param cpy Active Copybook handle.
    @param db Active database connection handle.
    @param wire Binary COBOL wire record.
    @return [Ok ()] or error. *)
let insert_wire ?(encoding : wire_encoding = Ebcdic Ebcdic.Ibm037)
    ?(big_endian : bool = true) (cpy : t) (db : _ Db.t) (wire : bytes) :
    (unit, Error.t) result =
  let* () = ensure_open cpy in
  Db.lift_db_result ~context:"Copybook.insert_wire" db
    (Raw_ffi.ocaml_orm_cpy_crud_insert (Db.to_raw db) cpy.raw wire
       (Bytes.length wire) (encoding_to_c encoding)
       (if big_endian then 1l else 0l))

(** Unpacks binary COBOL [wire] and upserts it into [db].
    @param encoding Wire character encoding (default `Ebcdic Ibm037`).
    @param big_endian Big-endian `COMP` flag (default [true]).
    @param cpy Active Copybook handle.
    @param db Active database connection handle.
    @param wire Binary COBOL wire record.
    @return [Ok ()] or error. *)
let upsert_wire ?(encoding : wire_encoding = Ebcdic Ebcdic.Ibm037)
    ?(big_endian : bool = true) (cpy : t) (db : _ Db.t) (wire : bytes) :
    (unit, Error.t) result =
  let* () = ensure_open cpy in
  Db.lift_db_result ~context:"Copybook.upsert_wire" db
    (Raw_ffi.ocaml_orm_cpy_crud_upsert (Db.to_raw db) cpy.raw wire
       (Bytes.length wire) (encoding_to_c encoding)
       (if big_endian then 1l else 0l))

(** Fetches a SQL row by 32-bit integer PK [pk] and packs it directly into a
    binary COBOL wire record.
    @param encoding Wire character encoding (default `Ebcdic Ibm037`).
    @param big_endian Big-endian `COMP` flag (default [true]).
    @param cpy Active Copybook handle.
    @param db Active database connection handle.
    @param pk 32-bit integer primary key.
    @return Packed binary COBOL wire record (`bytes`) or error. *)
let find_wire_i32 ?(encoding : wire_encoding = Ebcdic Ebcdic.Ibm037)
    ?(big_endian : bool = true) (cpy : t) (db : _ Db.t) (pk : int32) :
    (bytes, Error.t) result =
  let* () = ensure_open cpy in
  Db.lift_db_result ~context:"Copybook.find_wire_i32" db
    (Raw_ffi.ocaml_orm_cpy_crud_find_i32 (Db.to_raw db) cpy.raw pk
       (encoding_to_c encoding)
       (if big_endian then 1l else 0l))

(** Fetches a SQL row by string PK [pk] and packs it directly into a binary
    COBOL wire record.
    @param encoding Wire character encoding (default `Ebcdic Ibm037`).
    @param big_endian Big-endian `COMP` flag (default [true]).
    @param cpy Active Copybook handle.
    @param db Active database connection handle.
    @param pk UTF-8 string primary key.
    @return Packed binary COBOL wire record (`bytes`) or error. *)
let find_wire_str ?(encoding : wire_encoding = Ebcdic Ebcdic.Ibm037)
    ?(big_endian : bool = true) (cpy : t) (db : _ Db.t) (pk : string) :
    (bytes, Error.t) result =
  let* () = ensure_open cpy in
  Db.lift_db_result ~context:"Copybook.find_wire_str" db
    (Raw_ffi.ocaml_orm_cpy_crud_find_str (Db.to_raw db) cpy.raw pk
       (encoding_to_c encoding)
       (if big_endian then 1l else 0l))

(** Unpacks binary COBOL [wire] and updates the matching SQL row on [db].
    @param encoding Wire character encoding (default `Ebcdic Ibm037`).
    @param big_endian Big-endian `COMP` flag (default [true]).
    @param cpy Active Copybook handle.
    @param db Active database connection handle.
    @param wire Binary COBOL wire record.
    @return [Ok ()] or error. *)
let update_wire ?(encoding : wire_encoding = Ebcdic Ebcdic.Ibm037)
    ?(big_endian : bool = true) (cpy : t) (db : _ Db.t) (wire : bytes) :
    (unit, Error.t) result =
  let* () = ensure_open cpy in
  Db.lift_db_result ~context:"Copybook.update_wire" db
    (Raw_ffi.ocaml_orm_cpy_crud_update (Db.to_raw db) cpy.raw wire
       (Bytes.length wire) (encoding_to_c encoding)
       (if big_endian then 1l else 0l))

(** Deletes a SQL row by 32-bit integer PK [pk] using [cpy]'s table metadata.
    @param cpy Active Copybook handle.
    @param db Active database connection handle.
    @param pk 32-bit integer primary key.
    @return [Ok ()] or error. *)
let delete_i32 (cpy : t) (db : _ Db.t) (pk : int32) : (unit, Error.t) result =
  let* () = ensure_open cpy in
  Db.lift_db_result ~context:"Copybook.delete_i32" db
    (Raw_ffi.ocaml_orm_cpy_crud_delete_i32 (Db.to_raw db) cpy.raw pk)
