(** Mainframe COBOL Copybook (`.cpy` & Db2 `DCLGEN`) parser, level-`88` domain
    validator, DDL emitter, binary wire packer/unpacker, and wire-to-SQL CRUD. *)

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
type t

(** Releases [cpy] deterministically (idempotent).
    @param cpy Copybook handle.
    @return [Ok ()] or error. *)
val close : t -> (unit, Error.t) result

(** Parses a `.cpy` / `DCLGEN` file from disk.
    @param format Margin layout format (default {!Auto}).
    @param path Filesystem path to `.cpy` file.
    @return Parsed {!t} handle or {!Error.Copybook_syntax} / {!Error.Io}. *)
val parse_file : ?format:format -> string -> (t, Error.t) result

(** Parses a `.cpy` / `DCLGEN` source string in memory.
    @param format Margin layout format (default {!Auto}).
    @param src COBOL Copybook source text.
    @return Parsed {!t} handle or {!Error.Copybook_syntax}. *)
val parse_string : ?format:format -> string -> (t, Error.t) result

(** Retrieves summary record metadata for [cpy].
    @param cpy Active Copybook handle.
    @return {!record_info} summary or error. *)
val info : t -> (record_info, Error.t) result

(** Retrieves ordered metadata for all flattened elementary fields in [cpy].
    @param cpy Active Copybook handle.
    @return Ordered `field_info list` or error. *)
val fields : t -> (field_info list, Error.t) result

(** Emits dialect-specific SQL `CREATE TABLE` DDL (including level-`88` `CHECK`
    constraints and exact `DECIMAL(p,s)` types) for [cpy].
    @param dialect Target SQL dialect.
    @param cpy Active Copybook handle.
    @return Rendered SQL DDL string or error. *)
val emit_ddl : Dialect.t -> t -> (string, Error.t) result

(** Generates a COBOL Copybook (`.cpy` or Db2 `DCLGEN`) from SQL `CREATE TABLE` DDL.
    @param format Output COBOL layout format (default {!Fixed}).
    @param dclgen When [true], emits `EXEC SQL DECLARE ... TABLE` header (default [false]).
    @param sql Source SQL `CREATE TABLE` DDL text.
    @return Generated COBOL Copybook source text or error. *)
val sql_to_copybook :
  ?format:format -> ?dclgen:bool -> string -> (string, Error.t) result

(** Validates a JSON field-map object against all level-`88` condition domains on [cpy].
    @param cpy Active Copybook handle.
    @param json_row JSON object mapping field names to candidate values.
    @return [Ok ()] when all level-`88` predicates pass, or {!Error.Validation}. *)
val validate_level88 : t -> string -> (unit, Error.t) result

(** Packs a JSON field-map object into a fixed-length binary COBOL wire buffer.
    @param encoding Wire character encoding (default `Ebcdic Ibm037`).
    @param big_endian When [true] (default), encodes `COMP` integers big-endian.
    @param cpy Active Copybook handle.
    @param json_row JSON object mapping field names to values.
    @return Packed binary COBOL wire record (`bytes`) or error. *)
val pack_wire :
  ?encoding:wire_encoding ->
  ?big_endian:bool ->
  t ->
  string ->
  (bytes, Error.t) result

(** Unpacks a fixed-length binary COBOL wire buffer into a JSON field-map object.
    @param encoding Wire character encoding (default `Ebcdic Ibm037`).
    @param big_endian When [true] (default), decodes `COMP` integers big-endian.
    @param cpy Active Copybook handle.
    @param wire Binary COBOL wire record bytes.
    @return Unpacked JSON object string or error. *)
val unpack_wire :
  ?encoding:wire_encoding ->
  ?big_endian:bool ->
  t ->
  bytes ->
  (string, Error.t) result

(** Creates the SQL table corresponding to [cpy] on [db].
    @param dialect Optional SQL dialect override (defaults to `Db.dialect db`).
    @param cpy Active Copybook handle.
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
val create_table :
  ?dialect:Dialect.t -> t -> _ Db.t -> (unit, Error.t) result

(** Unpacks binary COBOL [wire], validates level-`88` domains, and inserts it into [db].
    @param encoding Wire character encoding (default `Ebcdic Ibm037`).
    @param big_endian Big-endian `COMP` flag (default [true]).
    @param cpy Active Copybook handle.
    @param db Active database connection handle.
    @param wire Binary COBOL wire record.
    @return [Ok ()] or error. *)
val insert_wire :
  ?encoding:wire_encoding ->
  ?big_endian:bool ->
  t ->
  _ Db.t ->
  bytes ->
  (unit, Error.t) result

(** Unpacks binary COBOL [wire] and upserts it into [db].
    @param encoding Wire character encoding (default `Ebcdic Ibm037`).
    @param big_endian Big-endian `COMP` flag (default [true]).
    @param cpy Active Copybook handle.
    @param db Active database connection handle.
    @param wire Binary COBOL wire record.
    @return [Ok ()] or error. *)
val upsert_wire :
  ?encoding:wire_encoding ->
  ?big_endian:bool ->
  t ->
  _ Db.t ->
  bytes ->
  (unit, Error.t) result

(** Fetches a SQL row by 32-bit integer PK [pk] and packs it directly into a
    binary COBOL wire record.
    @param encoding Wire character encoding (default `Ebcdic Ibm037`).
    @param big_endian Big-endian `COMP` flag (default [true]).
    @param cpy Active Copybook handle.
    @param db Active database connection handle.
    @param pk 32-bit integer primary key.
    @return Packed binary COBOL wire record (`bytes`) or error. *)
val find_wire_i32 :
  ?encoding:wire_encoding ->
  ?big_endian:bool ->
  t ->
  _ Db.t ->
  int32 ->
  (bytes, Error.t) result

(** Fetches a SQL row by string PK [pk] and packs it directly into a binary
    COBOL wire record.
    @param encoding Wire character encoding (default `Ebcdic Ibm037`).
    @param big_endian Big-endian `COMP` flag (default [true]).
    @param cpy Active Copybook handle.
    @param db Active database connection handle.
    @param pk UTF-8 string primary key.
    @return Packed binary COBOL wire record (`bytes`) or error. *)
val find_wire_str :
  ?encoding:wire_encoding ->
  ?big_endian:bool ->
  t ->
  _ Db.t ->
  string ->
  (bytes, Error.t) result

(** Unpacks binary COBOL [wire] and updates the matching SQL row on [db].
    @param encoding Wire character encoding (default `Ebcdic Ibm037`).
    @param big_endian Big-endian `COMP` flag (default [true]).
    @param cpy Active Copybook handle.
    @param db Active database connection handle.
    @param wire Binary COBOL wire record.
    @return [Ok ()] or error. *)
val update_wire :
  ?encoding:wire_encoding ->
  ?big_endian:bool ->
  t ->
  _ Db.t ->
  bytes ->
  (unit, Error.t) result

(** Deletes a SQL row by 32-bit integer PK [pk] using [cpy]'s table metadata.
    @param cpy Active Copybook handle.
    @param db Active database connection handle.
    @param pk 32-bit integer primary key.
    @return [Ok ()] or error. *)
val delete_i32 : t -> _ Db.t -> int32 -> (unit, Error.t) result
