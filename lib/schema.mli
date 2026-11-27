(** Zero-PPX strongly-typed table, column, primary-key, and relationship descriptors. *)

(** GADT describing the SQL and OCaml type of a single model column ['a]. *)
type _ col_type =
  | Bool : bool col_type  (** Boolean column ([BOOLEAN]). *)
  | Int32 : int32 col_type  (** 32-bit signed integer column ([INTEGER]). *)
  | Int64 : int64 col_type  (** 64-bit signed integer column ([BIGINT]). *)
  | Int : int col_type  (** OCaml native integer column widened safely to 64-bit. *)
  | Float : float col_type  (** IEEE-754 double-precision float column ([DOUBLE PRECISION]). *)
  | Text : string col_type  (** UTF-8 text column ([TEXT] / [VARCHAR]). *)
  | Blob : bytes col_type  (** Binary byte slice column ([BLOB] / [BYTEA]). *)
  | Decimal : {
      precision : int;  (** Total base-10 significant digits ([1..38]). *)
      scale : int;  (** Fractional digits after decimal point ([0..precision]). *)
    }
      -> Decimal.t col_type  (** Exact fixed-point [DECIMAL(precision, scale)] column. *)
  | Nullable : 'a col_type -> 'a option col_type  (** Nullable wrapper allowing SQL [NULL]. *)

(** Relationship cardinality classification. *)
type rel_kind =
  | One_to_one  (** 1:1 foreign-key relationship. *)
  | Belongs_to  (** N:1 parent foreign-key relationship. *)
  | One_to_many  (** 1:N child collection relationship. *)
  | Many_to_many  (** M:N join-table relationship. *)
  | Has_many_through  (** 1:N indirect relationship through an intermediate table. *)

(** Primary-key dispatch strategy for ['pk] over record ['record]. *)
type ('record, 'pk) pk_strategy =
  | Pk_none : ('record, unit) pk_strategy  (** Unkeyed table descriptor. *)
  | Pk_i32 : {
      col_name : string;  (** SQL primary key column name. *)
      get : 'record -> int32;  (** Extracts 32-bit integer PK from record. *)
    }
      -> ('record, int32) pk_strategy  (** Single 32-bit integer primary key. *)
  | Pk_text : {
      col_name : string;  (** SQL primary key column name. *)
      get : 'record -> string;  (** Extracts UTF-8 string PK from record. *)
    }
      -> ('record, string) pk_strategy  (** Single UTF-8 string primary key. *)
  | Pk_decimal : {
      col_name : string;  (** SQL primary key column name. *)
      get : 'record -> Decimal.t;  (** Extracts exact decimal PK from record. *)
    }
      -> ('record, Decimal.t) pk_strategy  (** Single exact 38-digit decimal primary key. *)
  | Pk_composite : {
      col_names : string list;  (** Ordered SQL column names forming the composite key. *)
      encode_key :
        Raw_ffi.ocaml_orm_row_buf -> 'pk -> (unit, Error.t) result;
          (** Writes composite key fields into row [0] of a key buffer. *)
      extract_key : 'record -> 'pk;  (** Extracts composite key tuple from a record. *)
    }
      -> ('record, 'pk) pk_strategy  (** Multi-column or custom-typed composite primary key. *)

(** Existentially quantified column descriptor over record type ['record]. *)
type 'record column

(** Relationship metadata attached to a schema. *)
type relation_spec = {
  rel_name : string;  (** Logical relationship name. *)
  rel_kind : rel_kind;  (** Cardinality kind. *)
  target_raw : Raw_ffi.ocaml_orm_schema;  (** Target sealed C schema handle. *)
  local_col : string;  (** Local key column name. *)
  foreign_col : string;  (** Target foreign key column name. *)
  through_table : string;  (** Join table name (empty when direct). *)
  join_local_col : string;  (** Join-table column referencing local PK. *)
  join_foreign_col : string;  (** Join-table column referencing target PK. *)
}

(** Strongly-typed table schema mapping OCaml record ['record] with primary key ['pk]. *)
type ('record, 'pk) t

(** Non-shadowed alias for outer {!t} used inside {!MODEL}. *)
type ('record, 'pk) schema_t = ('record, 'pk) t

(** Functor input signature pairing a record type [t], primary key [pk], and sealed {!t}. *)
module type MODEL = sig
  (** Domain record or object representation for one database row. *)
  type t

  (** Primary key type for {!t}. *)
  type pk

  (** Sealed table schema descriptor for {!t}. *)
  val schema : (t, pk) schema_t
end

(** Creates a regular (non-PK) column descriptor.
    @param name SQL column identifier.
    @param ty Column GADT type descriptor.
    @param get Total field projection from ['record].
    @param set Pure functional field updater on ['record].
    @return Encapsulated {!type-column} descriptor. *)
val col :
  string ->
  'field col_type ->
  get:('record -> 'field) ->
  set:('record -> 'field -> 'record) ->
  'record column

(** Creates an optimistic-concurrency integer version column descriptor.
    @param name SQL version column identifier.
    @param get Total version projection from ['record].
    @param set Pure functional version updater on ['record].
    @return Encapsulated version {!type-column} descriptor. *)
val version_col :
  string ->
  get:('record -> int32) ->
  set:('record -> int32 -> 'record) ->
  'record column

(** Starts an unkeyed table schema definition with prototype record [empty].
    @param empty Prototype default record value used as initial accumulator when hydrating rows.
    @param table_name SQL table identifier.
    @return Unsealed [('record, unit) t] schema builder. *)
val table : empty:'record -> string -> ('record, unit) t

(** Adds a single 32-bit integer primary key column to [schema].
    @param auto_inc When [true] (default [false]), marks the PK as auto-incrementing.
    @param name SQL primary key column name.
    @param get Total PK getter on ['record].
    @param set Functional PK setter on ['record].
    @param schema Existing schema builder.
    @return Updated [('record, int32) t] schema builder. *)
val primary_key_i32 :
  ?auto_inc:bool ->
  string ->
  get:('record -> int32) ->
  set:('record -> int32 -> 'record) ->
  ('record, _) t ->
  ('record, int32) t

(** Convenience alias for [primary_key_i32 ~auto_inc:true].
    @param name SQL primary key column name.
    @param get Total PK getter on ['record].
    @param set Functional PK setter on ['record].
    @param schema Existing schema builder.
    @return Updated [('record, int32) t] schema builder. *)
val auto_primary_key :
  string ->
  get:('record -> int32) ->
  set:('record -> int32 -> 'record) ->
  ('record, _) t ->
  ('record, int32) t

(** Adds a single UTF-8 string primary key column to [schema].
    @param name SQL primary key column name.
    @param get Total PK getter on ['record].
    @param set Functional PK setter on ['record].
    @param schema Existing schema builder.
    @return Updated [('record, string) t] schema builder. *)
val primary_key_text :
  string ->
  get:('record -> string) ->
  set:('record -> string -> 'record) ->
  ('record, _) t ->
  ('record, string) t

(** Adds a single exact 38-digit decimal primary key column to [schema].
    @param precision Total decimal digits ([1..38]).
    @param scale Fractional decimal digits ([0..precision]).
    @param name SQL primary key column name.
    @param get Total PK getter on ['record].
    @param set Functional PK setter on ['record].
    @param schema Existing schema builder.
    @return Updated [('record, Decimal.t) t] schema builder. *)
val primary_key_decimal :
  precision:int ->
  scale:int ->
  string ->
  get:('record -> Decimal.t) ->
  set:('record -> Decimal.t -> 'record) ->
  ('record, _) t ->
  ('record, Decimal.t) t

(** Appends a non-key or version {!type-column} to [schema].
    @param c Column descriptor created via {!col} or {!version_col}.
    @param schema Existing schema builder.
    @return Updated schema builder preserving ['pk]. *)
val column : 'record column -> ('record, 'pk) t -> ('record, 'pk) t

(** Configures a two-column composite primary key [(k1 * k2)] on [schema].
    @param col1_name First PK column SQL name.
    @param col1_type First PK scalar column type.
    @param get1 Projection for first PK component.
    @param set1 Functional updater for first PK component.
    @param col2_name Second PK column SQL name.
    @param col2_type Second PK scalar column type.
    @param get2 Projection for second PK component.
    @param set2 Functional updater for second PK component.
    @param schema Existing schema builder.
    @return Updated [('record, 'k1 * 'k2) t] schema builder. *)
val composite_key2 :
  col1_name:string ->
  col1_type:'k1 col_type ->
  get1:('record -> 'k1) ->
  set1:('record -> 'k1 -> 'record) ->
  col2_name:string ->
  col2_type:'k2 col_type ->
  get2:('record -> 'k2) ->
  set2:('record -> 'k2 -> 'record) ->
  ('record, _) t ->
  ('record, 'k1 * 'k2) t

(** Registers a `1:1` (`ONE_TO_ONE`) relationship on [schema].
    @param name Logical relationship name.
    @param target Sealed target schema.
    @param local_col Local column name.
    @param foreign_col Foreign column name on [target].
    @param schema Existing schema builder.
    @return Updated schema builder or error if [target] is unsealed. *)
val has_one :
  name:string ->
  target:(_, _) t ->
  local_col:string ->
  foreign_col:string ->
  ('record, 'pk) t ->
  (('record, 'pk) t, Error.t) result

(** Registers an `N:1` (`BELONGS_TO`) relationship on [schema].
    @param name Logical relationship name.
    @param target Sealed parent schema.
    @param local_col Local foreign-key column name.
    @param foreign_col Target parent PK column name.
    @param schema Existing schema builder.
    @return Updated schema builder or error if [target] is unsealed. *)
val belongs_to :
  name:string ->
  target:(_, _) t ->
  local_col:string ->
  foreign_col:string ->
  ('record, 'pk) t ->
  (('record, 'pk) t, Error.t) result

(** Registers a `1:N` (`ONE_TO_MANY`) child collection relationship on [schema].
    @param name Logical relationship name.
    @param target Sealed child schema.
    @param local_col Local PK column name.
    @param foreign_col Child foreign-key column name on [target].
    @param schema Existing schema builder.
    @return Updated schema builder or error if [target] is unsealed. *)
val has_many :
  name:string ->
  target:(_, _) t ->
  local_col:string ->
  foreign_col:string ->
  ('record, 'pk) t ->
  (('record, 'pk) t, Error.t) result

(** Registers an `M:N` (`MANY_TO_MANY`) join-table relationship on [schema].
    @param name Logical relationship name.
    @param target Sealed target schema.
    @param local_col Local PK column name.
    @param foreign_col Target PK column name.
    @param through_table Intermediate join table name.
    @param join_local_col Join-table column referencing [local_col].
    @param join_foreign_col Join-table column referencing [foreign_col].
    @param schema Existing schema builder.
    @return Updated schema builder or error if [target] is unsealed. *)
val many_to_many :
  name:string ->
  target:(_, _) t ->
  local_col:string ->
  foreign_col:string ->
  through_table:string ->
  join_local_col:string ->
  join_foreign_col:string ->
  ('record, 'pk) t ->
  (('record, 'pk) t, Error.t) result

(** Registers a `1:N` indirect (`HAS_MANY_THROUGH`) relationship on [schema].
    @param name Logical relationship name.
    @param target Sealed target schema.
    @param local_col Local PK column name.
    @param foreign_col Target key column name.
    @param through_table Intermediate table name.
    @param join_local_col Intermediate column referencing [local_col].
    @param join_foreign_col Intermediate column referencing [foreign_col].
    @param schema Existing schema builder.
    @return Updated schema builder or error if [target] is unsealed. *)
val has_many_through :
  name:string ->
  target:(_, _) t ->
  local_col:string ->
  foreign_col:string ->
  through_table:string ->
  join_local_col:string ->
  join_foreign_col:string ->
  ('record, 'pk) t ->
  (('record, 'pk) t, Error.t) result

(** Compiles and seals [schema] into an immutable live C `ocaml_orm_schema_t` handle.
    @param schema Unsealed schema builder.
    @return Sealed [('record, 'pk) t] ready for DDL, CRUD, AST, and diff operations, or error. *)
val seal : ('record, 'pk) t -> (('record, 'pk) t, Error.t) result

(** Returns the SQL table name of [schema].
    @param schema Schema descriptor.
    @return SQL table identifier string. *)
val table_name : (_, _) t -> string

(** Returns the ordered list of SQL column names defined on [schema].
    @param schema Schema descriptor.
    @return Ordered column name list. *)
val column_names : (_, _) t -> string list

(** Returns whether [schema] has been sealed into a C metadata handle.
    @param schema Schema descriptor.
    @return [true] when sealed, [false] otherwise. *)
val is_sealed : (_, _) t -> bool

(** Returns the primary key dispatch strategy of [schema].
    @param schema Schema descriptor.
    @return {!type-pk_strategy} witness. *)
val pk_strategy : ('record, 'pk) t -> ('record, 'pk) pk_strategy

(** Extracts the underlying sealed C `ocaml_orm_schema` handle.
    @param schema Schema descriptor.
    @return [Ok raw_schema] when sealed, or [Error Invalid_handle] when unsealed. *)
val to_raw : (_, _) t -> (Raw_ffi.ocaml_orm_schema, Error.t) result

(** Encodes a single OCaml record into a freshly allocated 1-row C row buffer.
    @param schema Sealed schema descriptor.
    @param record Source OCaml record.
    @return Populated 1-row [Raw_ffi.ocaml_orm_row_buf] or error. *)
val encode_one :
  ('record, _) t -> 'record -> (Raw_ffi.ocaml_orm_row_buf, Error.t) result

(** Encodes a non-empty list of OCaml records into a contiguous multi-row C buffer.
    @param schema Sealed schema descriptor.
    @param records Source OCaml record list.
    @return Populated [Raw_ffi.ocaml_orm_row_buf] or error. *)
val encode_batch :
  ('record, _) t -> 'record list -> (Raw_ffi.ocaml_orm_row_buf, Error.t) result

(** Decodes row [row_idx] from C row buffer [buf] into an OCaml ['record].
    @param schema Sealed schema descriptor.
    @param buf Source C row buffer.
    @param row_idx 0-based row index inside [buf].
    @return Hydrated ['record] value or error. *)
val decode_at :
  ('record, _) t ->
  Raw_ffi.ocaml_orm_row_buf ->
  int ->
  ('record, Error.t) result

(** Decodes the first [limit] rows (or all rows when [limit] is omitted) from [buf]
    and frees [buf] deterministically.
    @param count Optional explicit row count override (e.g. from batch cursor).
    @param schema Sealed schema descriptor.
    @param buf Owned C row buffer to decode and release.
    @return Decoded ['record list] in row order, or error. *)
val decode_all_and_free :
  ?count:int ->
  ('record, _) t ->
  Raw_ffi.ocaml_orm_row_buf ->
  ('record list, Error.t) result
