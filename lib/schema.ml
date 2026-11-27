(** Zero-PPX strongly-typed table, column, primary-key, and relationship descriptors. *)

open Result_syntax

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
type 'record column = {
  col_name : string;  (** SQL column name. *)
  c_col_type : int;  (** `Raw_ffi.Ocaml_orm_col_type` constant. *)
  is_pk : bool;  (** True if column participates in primary key. *)
  is_auto_inc : bool;  (** True if auto-incrementing PK. *)
  is_nullable : bool;  (** True if SQL [NULL] is permitted. *)
  is_version : bool;  (** True if optimistic concurrency version column. *)
  precision : int;  (** Decimal total digits (`0` for non-decimal). *)
  scale : int;  (** Decimal fractional digits (`0` for non-decimal). *)
  write_cell :
    Raw_ffi.ocaml_orm_row_buf -> int -> int32 -> 'record -> (unit, Error.t) result;  (** Writes column value from ['record] into `(row_idx, col_idx)`. *)
  read_cell :
    Raw_ffi.ocaml_orm_row_buf -> int -> int32 -> 'record -> ('record, Error.t) result;  (** Reads column value at `(row_idx, col_idx)` and updates ['record]. *)
}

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
type ('record, 'pk) t = {
  table_name : string;  (** SQL table identifier. *)
  empty : 'record;  (** Prototype accumulator record for decoding. *)
  columns : 'record column list;  (** Ordered list of column descriptors. *)
  relations : relation_spec list;  (** Registered relationship specs. *)
  pk : ('record, 'pk) pk_strategy;  (** Primary key strategy witness. *)
  raw : Raw_ffi.ocaml_orm_schema option;  (** Sealed C schema handle when sealed. *)
}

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

(** Resolves C metadata tuple `(c_col_type, is_nullable, precision, scale)` for [ty].
    @param ty Column GADT type.
    @return Metadata 4-tuple. *)
let rec col_type_meta : type a. a col_type -> int * bool * int * int = function
  | Bool -> (Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_bool, false, 0, 0)
  | Int32 -> (Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_int32, false, 0, 0)
  | Int64 -> (Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_int64, false, 0, 0)
  | Int -> (Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_int64, false, 0, 0)
  | Float -> (Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_float64, false, 0, 0)
  | Text -> (Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_text, false, 0, 0)
  | Blob -> (Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_blob, false, 0, 0)
  | Decimal { precision; scale } ->
      (Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_decimal, false, precision, scale)
  | Nullable inner ->
      let ct, _, p, s = col_type_meta inner in
      (ct, true, p, s)

(** Writes a single typed scalar/nullable value [v] of [ty] into `(row_idx, col_idx)` of [buf].
    @param ty Column GADT type.
    @param buf Destination C row buffer.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @param v OCaml field value.
    @return [Ok ()] or error. *)
let rec write_value :
    type a.
    a col_type ->
    Raw_ffi.ocaml_orm_row_buf ->
    int ->
    int32 ->
    a ->
    (unit, Error.t) result =
 fun ty buf row_idx col_idx v ->
  match ty with
  | Bool ->
      Error.lift_raw ~context:"Schema.write_bool"
        (Raw_ffi.ocaml_orm_row_buf_set_bool buf row_idx col_idx
           (if v then 1l else 0l))
  | Int32 ->
      Error.lift_raw ~context:"Schema.write_i32"
        (Raw_ffi.ocaml_orm_row_buf_set_i32 buf row_idx col_idx v)
  | Int64 ->
      Error.lift_raw ~context:"Schema.write_i64"
        (Raw_ffi.ocaml_orm_row_buf_set_i64 buf row_idx col_idx v)
  | Int ->
      Error.lift_raw ~context:"Schema.write_int"
        (Raw_ffi.ocaml_orm_row_buf_set_i64 buf row_idx col_idx (Int64.of_int v))
  | Float ->
      Error.lift_raw ~context:"Schema.write_float"
        (Raw_ffi.ocaml_orm_row_buf_set_f64 buf row_idx col_idx v)
  | Text ->
      Error.lift_raw ~context:"Schema.write_text"
        (Raw_ffi.ocaml_orm_row_buf_set_text buf row_idx col_idx v)
  | Blob ->
      Error.lift_raw ~context:"Schema.write_blob"
        (Raw_ffi.ocaml_orm_row_buf_set_blob buf row_idx col_idx v
           (Bytes.length v))
  | Decimal _ ->
      Error.lift_raw ~context:"Schema.write_decimal"
        (Raw_ffi.ocaml_orm_row_buf_set_decimal buf row_idx col_idx
           (Decimal.to_pod v))
  | Nullable inner -> (
      match v with
      | None ->
          Error.lift_raw ~context:"Schema.write_null"
            (Raw_ffi.ocaml_orm_row_buf_set_null buf row_idx col_idx)
      | Some x -> write_value inner buf row_idx col_idx x)

(** Reads a single typed scalar/nullable value of [ty] from `(row_idx, col_idx)` of [buf].
    @param ty Column GADT type.
    @param buf Source C row buffer.
    @param row_idx 0-based row index.
    @param col_idx 0-based column index.
    @return Decoded OCaml field value or error. *)
let rec read_value :
    type a.
    a col_type ->
    Raw_ffi.ocaml_orm_row_buf ->
    int ->
    int32 ->
    (a, Error.t) result =
 fun ty buf row_idx col_idx ->
  match ty with
  | Bool ->
      let+ flag =
        Error.lift_raw ~context:"Schema.read_bool"
          (Raw_ffi.ocaml_orm_row_buf_get_bool buf row_idx col_idx)
      in
      not (Int32.equal flag 0l)
  | Int32 ->
      Error.lift_raw ~context:"Schema.read_i32"
        (Raw_ffi.ocaml_orm_row_buf_get_i32 buf row_idx col_idx)
  | Int64 ->
      Error.lift_raw ~context:"Schema.read_i64"
        (Raw_ffi.ocaml_orm_row_buf_get_i64 buf row_idx col_idx)
  | Int ->
      let* i64 =
        Error.lift_raw ~context:"Schema.read_int"
          (Raw_ffi.ocaml_orm_row_buf_get_i64 buf row_idx col_idx)
      in
      if
        Int64.compare i64 (Int64.of_int min_int) < 0
        || Int64.compare i64 (Int64.of_int max_int) > 0
      then
        fail Error.Overflow
          "Schema.read_int: 64-bit column value overflows OCaml int"
      else Ok (Int64.to_int i64)
  | Float ->
      Error.lift_raw ~context:"Schema.read_float"
        (Raw_ffi.ocaml_orm_row_buf_get_f64 buf row_idx col_idx)
  | Text ->
      Error.lift_raw ~context:"Schema.read_text"
        (Raw_ffi.ocaml_orm_row_buf_get_text buf row_idx col_idx)
  | Blob ->
      Error.lift_raw ~context:"Schema.read_blob"
        (Raw_ffi.ocaml_orm_row_buf_get_blob buf row_idx col_idx)
  | Decimal _ ->
      let* pod =
        Error.lift_raw ~context:"Schema.read_decimal"
          (Raw_ffi.ocaml_orm_row_buf_get_decimal buf row_idx col_idx)
      in
      Decimal.of_pod pod
  | Nullable inner ->
      let* is_n =
        Error.lift_raw ~context:"Schema.read_nullable"
          (Raw_ffi.ocaml_orm_row_buf_is_null buf row_idx col_idx)
      in
      if not (Int32.equal is_n 0l) then Ok None
      else
        let+ x = read_value inner buf row_idx col_idx in
        Some x

(** Internal builder for column descriptors.
    @param is_pk Primary key flag.
    @param is_auto_inc Auto-increment flag.
    @param is_version Optimistic version flag.
    @param name SQL column name.
    @param ty Column GADT type.
    @param get Field projection.
    @param set Field updater.
    @return Constructed {!column}. *)
let make_column ~(is_pk : bool) ~(is_auto_inc : bool) ~(is_version : bool)
    (name : string) (ty : 'field col_type) ~(get : 'record -> 'field)
    ~(set : 'record -> 'field -> 'record) : 'record column =
  let c_col_type, is_nullable, precision, scale = col_type_meta ty in
  {
    col_name = name;
    c_col_type;
    is_pk;
    is_auto_inc;
    is_nullable;
    is_version;
    precision;
    scale;
    write_cell =
      (fun buf row_idx col_idx rec_val ->
        write_value ty buf row_idx col_idx (get rec_val));
    read_cell =
      (fun buf row_idx col_idx rec_val ->
        let+ fld = read_value ty buf row_idx col_idx in
        set rec_val fld);
  }

(** Creates a regular (non-PK) column descriptor.
    @param name SQL column identifier.
    @param ty Column GADT type descriptor.
    @param get Total field projection from ['record].
    @param set Pure functional field updater on ['record].
    @return Encapsulated {!column} descriptor. *)
let col (name : string) (ty : 'field col_type) ~(get : 'record -> 'field)
    ~(set : 'record -> 'field -> 'record) : 'record column =
  make_column ~is_pk:false ~is_auto_inc:false ~is_version:false name ty ~get
    ~set

(** Creates an optimistic-concurrency integer version column descriptor.
    @param name SQL version column identifier.
    @param get Total version projection from ['record].
    @param set Pure functional version updater on ['record].
    @return Encapsulated version {!column} descriptor. *)
let version_col (name : string) ~(get : 'record -> int32)
    ~(set : 'record -> int32 -> 'record) : 'record column =
  make_column ~is_pk:false ~is_auto_inc:false ~is_version:true name Int32 ~get
    ~set

(** Starts an unkeyed table schema definition with prototype record [empty].
    @param empty Prototype default record value used as initial accumulator when hydrating rows.
    @param table_name SQL table identifier.
    @return Unsealed [('record, unit) t] schema builder. *)
let table ~(empty : 'record) (table_name : string) : ('record, unit) t =
  { table_name; empty; columns = []; relations = []; pk = Pk_none; raw = None }

(** Adds a single 32-bit integer primary key column to [schema].
    @param auto_inc When [true] (default [false]), marks the PK as auto-incrementing.
    @param name SQL primary key column name.
    @param get Total PK getter on ['record].
    @param set Functional PK setter on ['record].
    @param schema Existing schema builder.
    @return Updated [('record, int32) t] schema builder. *)
let primary_key_i32 ?(auto_inc : bool = false) (name : string)
    ~(get : 'record -> int32) ~(set : 'record -> int32 -> 'record)
    (schema : ('record, _) t) : ('record, int32) t =
  let c =
    make_column ~is_pk:true ~is_auto_inc:auto_inc ~is_version:false name Int32
      ~get ~set
  in
  {
    table_name = schema.table_name;
    empty = schema.empty;
    columns = schema.columns @ [ c ];
    relations = schema.relations;
    pk = Pk_i32 { col_name = name; get };
    raw = None;
  }

(** Convenience alias for [primary_key_i32 ~auto_inc:true].
    @param name SQL primary key column name.
    @param get Total PK getter on ['record].
    @param set Functional PK setter on ['record].
    @param schema Existing schema builder.
    @return Updated [('record, int32) t] schema builder. *)
let auto_primary_key (name : string) ~(get : 'record -> int32)
    ~(set : 'record -> int32 -> 'record) (schema : ('record, _) t) :
    ('record, int32) t =
  primary_key_i32 ~auto_inc:true name ~get ~set schema

(** Adds a single UTF-8 string primary key column to [schema].
    @param name SQL primary key column name.
    @param get Total PK getter on ['record].
    @param set Functional PK setter on ['record].
    @param schema Existing schema builder.
    @return Updated [('record, string) t] schema builder. *)
let primary_key_text (name : string) ~(get : 'record -> string)
    ~(set : 'record -> string -> 'record) (schema : ('record, _) t) :
    ('record, string) t =
  let c =
    make_column ~is_pk:true ~is_auto_inc:false ~is_version:false name Text ~get
      ~set
  in
  {
    table_name = schema.table_name;
    empty = schema.empty;
    columns = schema.columns @ [ c ];
    relations = schema.relations;
    pk = Pk_text { col_name = name; get };
    raw = None;
  }

(** Adds a single exact 38-digit decimal primary key column to [schema].
    @param precision Total decimal digits ([1..38]).
    @param scale Fractional decimal digits ([0..precision]).
    @param name SQL primary key column name.
    @param get Total PK getter on ['record].
    @param set Functional PK setter on ['record].
    @param schema Existing schema builder.
    @return Updated [('record, Decimal.t) t] schema builder. *)
let primary_key_decimal ~(precision : int) ~(scale : int) (name : string)
    ~(get : 'record -> Decimal.t) ~(set : 'record -> Decimal.t -> 'record)
    (schema : ('record, _) t) : ('record, Decimal.t) t =
  let c =
    make_column ~is_pk:true ~is_auto_inc:false ~is_version:false name
      (Decimal { precision; scale }) ~get ~set
  in
  {
    table_name = schema.table_name;
    empty = schema.empty;
    columns = schema.columns @ [ c ];
    relations = schema.relations;
    pk = Pk_decimal { col_name = name; get };
    raw = None;
  }

(** Appends a non-key or version {!column} to [schema].
    @param c Column descriptor created via {!col} or {!version_col}.
    @param schema Existing schema builder.
    @return Updated schema builder preserving ['pk]. *)
let column (c : 'record column) (schema : ('record, 'pk) t) : ('record, 'pk) t =
  { schema with columns = schema.columns @ [ c ]; raw = None }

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
let composite_key2 ~(col1_name : string) ~(col1_type : 'k1 col_type)
    ~(get1 : 'record -> 'k1) ~(set1 : 'record -> 'k1 -> 'record)
    ~(col2_name : string) ~(col2_type : 'k2 col_type) ~(get2 : 'record -> 'k2)
    ~(set2 : 'record -> 'k2 -> 'record) (schema : ('record, _) t) :
    ('record, 'k1 * 'k2) t =
  let idx1 = Int32.of_int (List.length schema.columns) in
  let idx2 = Int32.add idx1 1l in
  let c1 =
    make_column ~is_pk:true ~is_auto_inc:false ~is_version:false col1_name
      col1_type ~get:get1 ~set:set1
  in
  let c2 =
    make_column ~is_pk:true ~is_auto_inc:false ~is_version:false col2_name
      col2_type ~get:get2 ~set:set2
  in
  let encode_key buf (v1, v2) =
    let* () = write_value col1_type buf 0 idx1 v1 in
    write_value col2_type buf 0 idx2 v2
  in
  let extract_key r = (get1 r, get2 r) in
  {
    table_name = schema.table_name;
    empty = schema.empty;
    columns = schema.columns @ [ c1; c2 ];
    relations = schema.relations;
    pk =
      Pk_composite
        { col_names = [ col1_name; col2_name ]; encode_key; extract_key };
    raw = None;
  }

(** Extracts the underlying sealed C `ocaml_orm_schema` handle.
    @param schema Schema descriptor.
    @return [Ok raw_schema] when sealed, or [Error Invalid_handle] when unsealed. *)
let to_raw (schema : (_, _) t) : (Raw_ffi.ocaml_orm_schema, Error.t) result =
  match schema.raw with
  | Some r -> Ok r
  | None ->
      fail Error.Invalid_handle
        ("Schema '" ^ schema.table_name ^ "' must be sealed with Schema.seal")

(** Internal helper registering a relationship spec on [schema].
    @param rel_kind Cardinality kind.
    @param name Relationship name.
    @param target Sealed target schema.
    @param local_col Local key column.
    @param foreign_col Target key column.
    @param through_table Intermediate join table.
    @param join_local_col Join-table local FK.
    @param join_foreign_col Join-table target FK.
    @param schema Existing schema builder.
    @return Updated schema builder or error. *)
let add_rel ~(rel_kind : rel_kind) ~(name : string) ~(target : (_, _) t)
    ~(local_col : string) ~(foreign_col : string) ~(through_table : string)
    ~(join_local_col : string) ~(join_foreign_col : string)
    (schema : ('record, 'pk) t) : (('record, 'pk) t, Error.t) result =
  let+ target_raw = to_raw target in
  let spec =
    {
      rel_name = name;
      rel_kind;
      target_raw;
      local_col;
      foreign_col;
      through_table;
      join_local_col;
      join_foreign_col;
    }
  in
  { schema with relations = schema.relations @ [ spec ]; raw = None }

(** Registers a `1:1` (`ONE_TO_ONE`) relationship on [schema].
    @param name Logical relationship name.
    @param target Sealed target schema.
    @param local_col Local column name.
    @param foreign_col Foreign column name on [target].
    @param schema Existing schema builder.
    @return Updated schema builder or error if [target] is unsealed. *)
let has_one ~(name : string) ~(target : (_, _) t) ~(local_col : string)
    ~(foreign_col : string) (schema : ('record, 'pk) t) :
    (('record, 'pk) t, Error.t) result =
  add_rel ~rel_kind:One_to_one ~name ~target ~local_col ~foreign_col
    ~through_table:"" ~join_local_col:"" ~join_foreign_col:"" schema

(** Registers an `N:1` (`BELONGS_TO`) relationship on [schema].
    @param name Logical relationship name.
    @param target Sealed parent schema.
    @param local_col Local foreign-key column name.
    @param foreign_col Target parent PK column name.
    @param schema Existing schema builder.
    @return Updated schema builder or error if [target] is unsealed. *)
let belongs_to ~(name : string) ~(target : (_, _) t) ~(local_col : string)
    ~(foreign_col : string) (schema : ('record, 'pk) t) :
    (('record, 'pk) t, Error.t) result =
  add_rel ~rel_kind:Belongs_to ~name ~target ~local_col ~foreign_col
    ~through_table:"" ~join_local_col:"" ~join_foreign_col:"" schema

(** Registers a `1:N` (`ONE_TO_MANY`) child collection relationship on [schema].
    @param name Logical relationship name.
    @param target Sealed child schema.
    @param local_col Local PK column name.
    @param foreign_col Child foreign-key column name on [target].
    @param schema Existing schema builder.
    @return Updated schema builder or error if [target] is unsealed. *)
let has_many ~(name : string) ~(target : (_, _) t) ~(local_col : string)
    ~(foreign_col : string) (schema : ('record, 'pk) t) :
    (('record, 'pk) t, Error.t) result =
  add_rel ~rel_kind:One_to_many ~name ~target ~local_col ~foreign_col
    ~through_table:"" ~join_local_col:"" ~join_foreign_col:"" schema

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
let many_to_many ~(name : string) ~(target : (_, _) t) ~(local_col : string)
    ~(foreign_col : string) ~(through_table : string) ~(join_local_col : string)
    ~(join_foreign_col : string) (schema : ('record, 'pk) t) :
    (('record, 'pk) t, Error.t) result =
  add_rel ~rel_kind:Many_to_many ~name ~target ~local_col ~foreign_col
    ~through_table ~join_local_col ~join_foreign_col schema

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
let has_many_through ~(name : string) ~(target : (_, _) t) ~(local_col : string)
    ~(foreign_col : string) ~(through_table : string) ~(join_local_col : string)
    ~(join_foreign_col : string) (schema : ('record, 'pk) t) :
    (('record, 'pk) t, Error.t) result =
  add_rel ~rel_kind:Has_many_through ~name ~target ~local_col ~foreign_col
    ~through_table ~join_local_col ~join_foreign_col schema

(** Maps {!rel_kind} to `Raw_ffi.Ocaml_orm_rel_kind` integer constant.
    @param k Cardinality kind.
    @return C enum integer constant. *)
let rel_kind_to_c : rel_kind -> int = function
  | One_to_one -> Raw_ffi.Ocaml_orm_rel_kind.ocaml_orm_rel_one_to_one
  | Belongs_to -> Raw_ffi.Ocaml_orm_rel_kind.ocaml_orm_rel_belongs_to
  | One_to_many -> Raw_ffi.Ocaml_orm_rel_kind.ocaml_orm_rel_one_to_many
  | Many_to_many -> Raw_ffi.Ocaml_orm_rel_kind.ocaml_orm_rel_many_to_many
  | Has_many_through ->
      Raw_ffi.Ocaml_orm_rel_kind.ocaml_orm_rel_has_many_through

(** Compiles and seals [schema] into an immutable live C `ocaml_orm_schema_t` handle.
    @param schema Unsealed schema builder.
    @return Sealed [('record, 'pk) t] ready for DDL, CRUD, AST, and diff operations, or error. *)
let seal (schema : ('record, 'pk) t) : (('record, 'pk) t, Error.t) result =
  let* () =
    guard (schema.columns <> []) Error.Validation
      ("Schema.seal: table '" ^ schema.table_name ^ "' has no columns")
  in
  let* raw =
    Error.lift_raw ~context:"Schema.seal"
      (Raw_ffi.ocaml_orm_schema_new schema.table_name)
  in
  let* () =
    iter_list
      (fun (c : 'record column) ->
        let* col_idx =
          Error.lift_raw ~context:"Schema.add_col"
            (Raw_ffi.ocaml_orm_schema_add_col raw c.col_name c.c_col_type
               (if c.is_pk then 1l else 0l)
               (if c.is_auto_inc then 1l else 0l)
               (if c.is_nullable then 1l else 0l)
               (Int32.of_int c.precision) (Int32.of_int c.scale))
        in
        if c.is_version then
          Error.lift_raw ~context:"Schema.set_version_col"
            (Raw_ffi.ocaml_orm_schema_set_version_col raw col_idx)
        else Ok ())
      schema.columns
  in
  let* () =
    iter_list
      (fun (r : relation_spec) ->
        Error.lift_raw ~context:"Schema.add_relation"
          (Raw_ffi.ocaml_orm_schema_add_relation raw r.rel_name
             (rel_kind_to_c r.rel_kind) r.target_raw r.local_col r.foreign_col
             r.through_table r.join_local_col r.join_foreign_col))
      schema.relations
  in
  let+ () =
    Error.lift_raw ~context:"Schema.seal" (Raw_ffi.ocaml_orm_schema_seal raw)
  in
  { schema with raw = Some raw }

(** Returns the SQL table name of [schema].
    @param schema Schema descriptor.
    @return SQL table identifier string. *)
let table_name (schema : (_, _) t) : string = schema.table_name

(** Returns the ordered list of SQL column names defined on [schema].
    @param schema Schema descriptor.
    @return Ordered column name list. *)
let column_names (schema : (_, _) t) : string list =
  List.map (fun c -> c.col_name) schema.columns

(** Returns whether [schema] has been sealed into a C metadata handle.
    @param schema Schema descriptor.
    @return [true] when sealed, [false] otherwise. *)
let is_sealed (schema : (_, _) t) : bool = Option.is_some schema.raw

(** Returns the primary key dispatch strategy of [schema].
    @param schema Schema descriptor.
    @return {!pk_strategy} witness. *)
let pk_strategy (schema : ('record, 'pk) t) : ('record, 'pk) pk_strategy =
  schema.pk

(** Writes [record] into row [row_idx] of [buf].
    @param schema Schema descriptor.
    @param buf Target C row buffer.
    @param row_idx 0-based row index.
    @param record Source OCaml record.
    @return [Ok ()] or error. *)
let write_record_at (schema : ('record, _) t) (buf : Raw_ffi.ocaml_orm_row_buf)
    (row_idx : int) (record : 'record) : (unit, Error.t) result =
  let rec loop idx = function
    | [] -> Ok ()
    | (c : 'record column) :: rest ->
        let* () = c.write_cell buf row_idx idx record in
        loop (Int32.add idx 1l) rest
  in
  loop 0l schema.columns

(** Encodes a single OCaml record into a freshly allocated 1-row C row buffer.
    @param schema Sealed schema descriptor.
    @param record Source OCaml record.
    @return Populated 1-row [Raw_ffi.ocaml_orm_row_buf] or error. *)
let encode_one (schema : ('record, _) t) (record : 'record) :
    (Raw_ffi.ocaml_orm_row_buf, Error.t) result =
  let* raw = to_raw schema in
  let* buf =
    Error.lift_raw ~context:"Schema.encode_one"
      (Raw_ffi.ocaml_orm_row_buf_new raw 1)
  in
  let+ () = write_record_at schema buf 0 record in
  buf

(** Encodes a non-empty list of OCaml records into a contiguous multi-row C buffer.
    @param schema Sealed schema descriptor.
    @param records Source OCaml record list.
    @return Populated [Raw_ffi.ocaml_orm_row_buf] or error. *)
let encode_batch (schema : ('record, _) t) (records : 'record list) :
    (Raw_ffi.ocaml_orm_row_buf, Error.t) result =
  let n = List.length records in
  let* () =
    guard (n > 0) Error.Validation
      "Schema.encode_batch: batch record list must be non-empty"
  in
  let* raw = to_raw schema in
  let* buf =
    Error.lift_raw ~context:"Schema.encode_batch"
      (Raw_ffi.ocaml_orm_row_buf_new raw n)
  in
  let rec fill row_idx = function
    | [] -> Ok buf
    | r :: rest ->
        let* () = write_record_at schema buf row_idx r in
        fill (row_idx + 1) rest
  in
  fill 0 records

(** Decodes row [row_idx] from C row buffer [buf] into an OCaml ['record].
    @param schema Sealed schema descriptor.
    @param buf Source C row buffer.
    @param row_idx 0-based row index inside [buf].
    @return Hydrated ['record] value or error. *)
let decode_at (schema : ('record, _) t) (buf : Raw_ffi.ocaml_orm_row_buf)
    (row_idx : int) : ('record, Error.t) result =
  let rec loop idx acc = function
    | [] -> Ok acc
    | (c : 'record column) :: rest ->
        let* next_acc = c.read_cell buf row_idx idx acc in
        loop (Int32.add idx 1l) next_acc rest
  in
  loop 0l schema.empty schema.columns

(** Decodes the first [count] rows (or all rows when [count] is omitted) from [buf]
    and frees [buf] deterministically.
    @param count Optional explicit row count override (e.g. from batch cursor).
    @param schema Sealed schema descriptor.
    @param buf Owned C row buffer to decode and release.
    @return Decoded ['record list] in row order, or error. *)
let decode_all_and_free ?(count : int option) (schema : ('record, _) t)
    (buf : Raw_ffi.ocaml_orm_row_buf) : ('record list, Error.t) result =
  let run () =
    let* n =
      match count with
      | Some explicit_n -> Ok explicit_n
      | None ->
          Error.lift_raw ~context:"Schema.row_buf_count"
            (Raw_ffi.ocaml_orm_row_buf_count buf)
    in
    let rec collect idx acc =
      if idx >= n then Ok (List.rev acc)
      else
        let* row = decode_at schema buf idx in
        collect (idx + 1) (row :: acc)
    in
    collect 0 []
  in
  let res = run () in
  let _ = Raw_ffi.ocaml_orm_row_buf_free buf in
  res
