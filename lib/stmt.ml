(** GADT-typed prepared & LRU-cached SQL statements and applicative row decoders. *)

open Result_syntax

(** Low-level prepared or cached statement handle. *)
type t = {
  raw : Raw_ffi.ocaml_orm_stmt;  (** Underlying custom-block C statement handle. *)
}

(** Non-shadowed alias for outer {!t} statement handle used inside {!Decoder}. *)
type stmt_handle = t

(** Strongly-typed GADT parameter specification binding heterogeneous OCaml
    tuples positionally (`1..N`). *)
module Param_spec = struct
  (** GADT describing a single SQL parameter type ['a]. *)
  type _ scalar =
    | Bool : bool scalar  (** Boolean parameter. *)
    | Int32 : int32 scalar  (** Signed 32-bit integer parameter. *)
    | Int64 : int64 scalar  (** Signed 64-bit integer parameter. *)
    | Int : int scalar  (** OCaml native integer widened safely to 64-bit. *)
    | Float : float scalar  (** IEEE-754 double parameter. *)
    | Text : string scalar  (** UTF-8 text slice parameter. *)
    | Blob : bytes scalar  (** Binary [bytes] parameter. *)
    | Bigblob : Value.bigbytes scalar  (** Zero-copy out-of-heap [Bigarray] BLOB parameter. *)
    | Decimal : Decimal.t scalar  (** Exact 38-digit fixed-point decimal parameter. *)
    | Opt : 'a scalar -> 'a option scalar  (** Nullable parameter ([None] binds SQL [NULL]). *)

  (** GADT describing an ordered sequence of positional parameters ['params]. *)
  type _ t =
    | Empty : unit t  (** Zero parameters ([()]). *)
    | One : 'a scalar -> 'a t  (** Single positional parameter. *)
    | Pair : 'a t * 'b t -> ('a * 'b) t  (** Heterogeneous pair of parameter specs. *)

  (** Zero-parameter specification ([()]). *)
  let empty : unit t = Empty

  (** Single [bool] parameter specification. *)
  let bool : bool t = One Bool

  (** Single [int32] parameter specification. *)
  let i32 : int32 t = One Int32

  (** Single [int64] parameter specification. *)
  let i64 : int64 t = One Int64

  (** Single [int] parameter specification (widened to [int64]). *)
  let int : int t = One Int

  (** Single [float] parameter specification. *)
  let f64 : float t = One Float

  (** Single UTF-8 [string] parameter specification. *)
  let text : string t = One Text

  (** Single [bytes] BLOB parameter specification. *)
  let blob : bytes t = One Blob

  (** Single zero-copy {!Value.bigbytes} BLOB parameter specification. *)
  let bigblob : Value.bigbytes t = One Bigblob

  (** Single {!Decimal.t} parameter specification. *)
  let decimal : Decimal.t t = One Decimal

  (** Lifts a scalar descriptor into a nullable ['a option] parameter spec.
      @param s Base scalar descriptor.
      @return Nullable ['a option t] parameter specification. *)
  let opt (s : 'a scalar) : 'a option t = One (Opt s)

  (** Combines two parameter specifications into a left-to-right tuple spec.
      @param left Left parameter specification.
      @param right Right parameter specification.
      @return Combined [('a * 'b) t] specification. *)
  let ( & ) (left : 'a t) (right : 'b t) : ('a * 'b) t = Pair (left, right)
end

(** Binds a single scalar value at 1-based parameter [idx].
    @param raw Raw C statement handle.
    @param idx 1-based parameter index.
    @param sc Scalar GADT witness.
    @param v Value to bind.
    @return [Ok ()] or bind error. *)
let rec bind_scalar : type a.
    Raw_ffi.ocaml_orm_stmt ->
    int ->
    a Param_spec.scalar ->
    a ->
    (unit, Error.t) result =
 fun raw idx sc v ->
  let idx32 = Int32.of_int idx in
  match sc with
  | Param_spec.Bool ->
      Error.lift_raw ~context:"Stmt.bind_bool"
        (Raw_ffi.ocaml_orm_stmt_bind_bool raw idx32 (if v then 1l else 0l))
  | Param_spec.Int32 ->
      Error.lift_raw ~context:"Stmt.bind_i32"
        (Raw_ffi.ocaml_orm_stmt_bind_i32 raw idx32 v)
  | Param_spec.Int64 ->
      Error.lift_raw ~context:"Stmt.bind_i64"
        (Raw_ffi.ocaml_orm_stmt_bind_i64 raw idx32 v)
  | Param_spec.Int ->
      Error.lift_raw ~context:"Stmt.bind_int"
        (Raw_ffi.ocaml_orm_stmt_bind_i64 raw idx32 (Int64.of_int v))
  | Param_spec.Float ->
      Error.lift_raw ~context:"Stmt.bind_f64"
        (Raw_ffi.ocaml_orm_stmt_bind_f64 raw idx32 v)
  | Param_spec.Text ->
      Error.lift_raw ~context:"Stmt.bind_text"
        (Raw_ffi.ocaml_orm_stmt_bind_text raw idx32 v (String.length v))
  | Param_spec.Blob ->
      Error.lift_raw ~context:"Stmt.bind_blob"
        (Raw_ffi.ocaml_orm_stmt_bind_blob raw idx32 v (Bytes.length v))
  | Param_spec.Bigblob ->
      let len = Bigarray.Array1.dim v in
      Error.lift_raw ~context:"Stmt.bind_bigblob"
        (Raw_ffi.ocaml_orm_stmt_bind_bigblob raw idx32 v len)
  | Param_spec.Decimal ->
      Error.lift_raw ~context:"Stmt.bind_decimal"
        (Raw_ffi.ocaml_orm_stmt_bind_decimal raw idx32 (Decimal.to_pod v))
  | Param_spec.Opt inner -> (
      match v with
      | None ->
          Error.lift_raw ~context:"Stmt.bind_null"
            (Raw_ffi.ocaml_orm_stmt_bind_null raw idx32)
      | Some sv -> bind_scalar raw idx inner sv)

(** Recursively binds a GADT parameter tree starting at 1-based [idx].
    @param raw Raw C statement handle.
    @param idx Current 1-based parameter index.
    @param spec Parameter GADT specification.
    @param params Matching parameter value(s).
    @return Next 1-based parameter index or error. *)
let rec bind_tree : type p.
    Raw_ffi.ocaml_orm_stmt ->
    int ->
    p Param_spec.t ->
    p ->
    (int, Error.t) result =
 fun raw idx spec params ->
  match spec with
  | Param_spec.Empty ->
      let () = params in
      Ok idx
  | Param_spec.One sc ->
      let+ () = bind_scalar raw idx sc params in
      idx + 1
  | Param_spec.Pair (lhs, rhs) ->
      let lp, rp = params in
      let* next_idx = bind_tree raw idx lhs lp in
      bind_tree raw next_idx rhs rp

(** Applicative positional column decoder reading 0-based result columns. *)
module Decoder = struct
  (** Composable decoder producing ['row] from an active statement row. *)
  type 'row t = Raw_ffi.ocaml_orm_stmt -> ('row, Error.t) result

  (** Constant decoder always yielding [v].
      @param v Constant value.
      @param _raw Underlying C statement handle.
      @return Pure decoder yielding [v]. *)
  let return (v : 'a) : 'a t = fun _raw -> Ok v

  (** Maps a pure function [f] over decoded output.
      @param f Mapping function.
      @param d Source decoder.
      @param raw Underlying C statement handle.
      @return Transformed decoder. *)
  let map (f : 'a -> 'b) (d : 'a t) : 'b t =
   fun raw -> Result.map f (d raw)

  (** Fallible map over decoded output.
      @param f Fallible transformation.
      @param d Source decoder.
      @param raw Underlying C statement handle.
      @return Transformed decoder propagating [Error.t]. *)
  let bind_result (f : 'a -> ('b, Error.t) result) (d : 'a t) : 'b t =
   fun raw -> Result.bind (d raw) f

  (** Pairs two decoders into a tuple decoder.
      @param a First decoder.
      @param b Second decoder.
      @param raw Underlying C statement handle.
      @return Tuple decoder. *)
  let both (a : 'a t) (b : 'b t) : ('a * 'b) t =
   fun raw ->
    let* va = a raw in
    let+ vb = b raw in
    (va, vb)

  (** Ensures column [idx] is not SQL [NULL] before reading a non-null scalar.
      @param raw Raw C statement handle.
      @param idx32 0-based column index.
      @return [Ok ()] when non-null, else {!Error.Type_mismatch}. *)
  let require_non_null (raw : Raw_ffi.ocaml_orm_stmt) (idx32 : int32) :
      (unit, Error.t) result =
    let* is_n =
      Error.lift_raw ~context:"Decoder.col_is_null"
        (Raw_ffi.ocaml_orm_stmt_col_is_null raw idx32)
    in
    guard (Int32.equal is_n 0l) Error.Type_mismatch
      "unexpected SQL NULL in non-optional column decoder"

  (** Reads 0-based boolean column [idx].
      @param idx 0-based result column index.
      @param raw Underlying C statement handle.
      @return Boolean column decoder. *)
  let col_bool (idx : int) : bool t =
   fun raw ->
    let idx32 = Int32.of_int idx in
    let* () = require_non_null raw idx32 in
    let+ v =
      Error.lift_raw ~context:"Decoder.col_bool"
        (Raw_ffi.ocaml_orm_stmt_col_bool raw idx32)
    in
    not (Int32.equal v 0l)

  (** Reads 0-based 32-bit integer column [idx].
      @param idx 0-based result column index.
      @param raw Underlying C statement handle.
      @return [int32] column decoder. *)
  let col_i32 (idx : int) : int32 t =
   fun raw ->
    let idx32 = Int32.of_int idx in
    let* () = require_non_null raw idx32 in
    Error.lift_raw ~context:"Decoder.col_i32"
      (Raw_ffi.ocaml_orm_stmt_col_i32 raw idx32)

  (** Reads 0-based 64-bit integer column [idx].
      @param idx 0-based result column index.
      @param raw Underlying C statement handle.
      @return [int64] column decoder. *)
  let col_i64 (idx : int) : int64 t =
   fun raw ->
    let idx32 = Int32.of_int idx in
    let* () = require_non_null raw idx32 in
    Error.lift_raw ~context:"Decoder.col_i64"
      (Raw_ffi.ocaml_orm_stmt_col_i64 raw idx32)

  (** Reads 0-based integer column [idx] narrowed safely to OCaml [int].
      @param idx 0-based result column index.
      @param raw Underlying C statement handle.
      @return [int] column decoder. *)
  let col_int (idx : int) : int t =
   fun raw ->
    let+ v64 = col_i64 idx raw in
    Int64.to_int v64

  (** Reads 0-based float64 column [idx].
      @param idx 0-based result column index.
      @param raw Underlying C statement handle.
      @return [float] column decoder. *)
  let col_f64 (idx : int) : float t =
   fun raw ->
    let idx32 = Int32.of_int idx in
    let* () = require_non_null raw idx32 in
    Error.lift_raw ~context:"Decoder.col_f64"
      (Raw_ffi.ocaml_orm_stmt_col_f64 raw idx32)

  (** Reads 0-based UTF-8 text column [idx].
      @param idx 0-based result column index.
      @param raw Underlying C statement handle.
      @return [string] column decoder. *)
  let col_text (idx : int) : string t =
   fun raw ->
    let idx32 = Int32.of_int idx in
    let* () = require_non_null raw idx32 in
    Error.lift_raw ~context:"Decoder.col_text"
      (Raw_ffi.ocaml_orm_stmt_col_text raw idx32)

  (** Reads 0-based binary BLOB column [idx] as [bytes].
      @param idx 0-based result column index.
      @param raw Underlying C statement handle.
      @return [bytes] column decoder. *)
  let col_blob (idx : int) : bytes t =
   fun raw ->
    let idx32 = Int32.of_int idx in
    let* () = require_non_null raw idx32 in
    Error.lift_raw ~context:"Decoder.col_blob"
      (Raw_ffi.ocaml_orm_stmt_col_blob raw idx32)

  (** Reads 0-based binary BLOB column [idx] into an out-of-heap {!Value.bigbytes}.
      @param idx 0-based result column index.
      @param raw Underlying C statement handle.
      @return {!Value.bigbytes} column decoder. *)
  let col_bigblob (idx : int) : Value.bigbytes t =
   fun raw ->
    let idx32 = Int32.of_int idx in
    let probe =
      Bigarray.Array1.create Bigarray.int8_unsigned Bigarray.c_layout 64
    in
    match Raw_ffi.ocaml_orm_stmt_col_bigblob_into raw idx32 probe 64 with
    | Ok n -> Ok (Bigarray.Array1.sub probe 0 n)
    | Error rc
      when Int.equal rc Raw_ffi.Ocaml_orm_error.ocaml_orm_error_buffer_too_small
      ->
        let+ b =
          Error.lift_raw ~context:"Decoder.col_bigblob"
            (Raw_ffi.ocaml_orm_stmt_col_blob raw idx32)
        in
        Value.bigbytes_of_bytes b
    | Error rc -> Error (Error.of_c_code ~context:"Decoder.col_bigblob" rc)

  (** Reads 0-based exact 38-digit decimal column [idx].
      @param idx 0-based result column index.
      @param raw Underlying C statement handle.
      @return {!Decimal.t} column decoder. *)
  let col_decimal (idx : int) : Decimal.t t =
   fun raw ->
    let idx32 = Int32.of_int idx in
    let* () = require_non_null raw idx32 in
    let* pod =
      Error.lift_raw ~context:"Decoder.col_decimal"
        (Raw_ffi.ocaml_orm_stmt_col_decimal raw idx32)
    in
    Decimal.of_pod pod

  (** Wraps column decoder [inner] at 0-based [idx], yielding [None] when column
      [idx] is SQL [NULL] and [Some v] otherwise.
      @param idx 0-based result column index checked for [NULL].
      @param inner Non-null decoder for column [idx].
      @param raw Underlying C statement handle.
      @return Nullable ['a option t] decoder. *)
  let col_opt (idx : int) (inner : 'a t) : 'a option t =
   fun raw ->
    let idx32 = Int32.of_int idx in
    let* is_n =
      Error.lift_raw ~context:"Decoder.col_opt"
        (Raw_ffi.ocaml_orm_stmt_col_is_null raw idx32)
    in
    if not (Int32.equal is_n 0l) then Ok None
    else
      let+ v = inner raw in
      Some v

  (** Applicative map syntax operator.
      @param d Source decoder.
      @param f Pure function.
      @return Mapped decoder. *)
  let ( let+ ) (d : 'a t) (f : 'a -> 'b) : 'b t = map f d

  (** Applicative product syntax operator.
      @param a Left decoder.
      @param b Right decoder.
      @return Paired decoder. *)
  let ( and+ ) (a : 'a t) (b : 'b t) : ('a * 'b) t = both a b

  (** Runs [dec] against the current row of low-level statement [stmt].
      @param dec Row decoder.
      @param stmt Stepped statement positioned on a row.
      @return Decoded ['row] or error. *)
  let run (dec : 'row t) (stmt : stmt_handle) : ('row, Error.t) result =
    dec stmt.raw
end

(** Prepares a parameterized SQL statement on [db].
    @param db Active database connection handle.
    @param sql Parameterized SQL query string.
    @return Prepared {!t} statement handle or error. *)
let prepare (db : _ Db.t) (sql : string) : (t, Error.t) result =
  let+ raw =
    Db.lift_db_result ~context:"Stmt.prepare" db
      (Raw_ffi.ocaml_orm_stmt_prepare (Db.to_raw db) sql)
  in
  { raw }

(** Prepares a parameterized SQL statement using [db]'s LRU statement cache.
    @param db Active database connection handle.
    @param sql Parameterized SQL query string.
    @return Cached {!t} statement handle or error. *)
let prepare_cached (db : _ Db.t) (sql : string) : (t, Error.t) result =
  let+ raw =
    Db.lift_db_result ~context:"Stmt.prepare_cached" db
      (Raw_ffi.ocaml_orm_stmt_prepare_cached (Db.to_raw db) sql)
  in
  { raw }

(** Binds [params] onto [stmt] starting at parameter index `1`.
    @param stmt Prepared statement handle.
    @param spec GADT parameter specification.
    @param params Parameter values matching [spec].
    @return [Ok ()] or bind error. *)
let bind (stmt : t) (spec : 'params Param_spec.t) (params : 'params) :
    (unit, Error.t) result =
  let+ _next = bind_tree stmt.raw 1 spec params in
  ()

(** Advances [stmt] by one row.
    @param stmt Prepared statement handle.
    @return [Ok true] if positioned on a row, [Ok false] at EOF, or step error. *)
let step (stmt : t) : (bool, Error.t) result =
  let+ has_row =
    Error.lift_raw ~context:"Stmt.step" (Raw_ffi.ocaml_orm_stmt_step stmt.raw)
  in
  not (Int32.equal has_row 0l)

(** Resets [stmt] so new parameters can be bound and re-executed.
    @param stmt Prepared statement handle.
    @return [Ok ()] or error. *)
let reset (stmt : t) : (unit, Error.t) result =
  Error.lift_raw ~context:"Stmt.reset" (Raw_ffi.ocaml_orm_stmt_reset stmt.raw)

(** Finalizes [stmt] (or returns it to [db]'s LRU cache if cached).
    @param stmt Statement handle to close.
    @return [Ok ()] or error. *)
let finalize (stmt : t) : (unit, Error.t) result =
  Error.lift_raw ~context:"Stmt.finalize"
    (Raw_ffi.ocaml_orm_stmt_finalize stmt.raw)

(** Queries the number of result columns on [stmt].
    @param stmt Active statement handle.
    @return Result column count (`>= 0`) or error. *)
let col_count (stmt : t) : (int, Error.t) result =
  let+ c =
    Error.lift_raw ~context:"Stmt.col_count"
      (Raw_ffi.ocaml_orm_stmt_col_count stmt.raw)
  in
  Int32.to_int c

(** Queries the name of 0-based result column [idx] on [stmt].
    @param stmt Active statement handle.
    @param idx 0-based column index.
    @return Column name string or error. *)
let col_name (stmt : t) (idx : int) : (string, Error.t) result =
  Error.lift_raw ~context:"Stmt.col_name"
    (Raw_ffi.ocaml_orm_stmt_col_name stmt.raw (Int32.of_int idx))

(** Internal helper preparing cached or uncached statement on [db].
    @param cached Whether to pull from LRU cache.
    @param db Database connection handle.
    @param sql SQL statement text.
    @return Prepared statement handle or error. *)
let prepare_mode ~(cached : bool) (db : _ Db.t) (sql : string) :
    (t, Error.t) result =
  if cached then prepare_cached db sql else prepare db sql

(** Prepares, binds, executes, and finalizes a non-row-returning DML statement.
    @param db Active database connection handle.
    @param sql Parameterized SQL statement.
    @param spec GADT parameter specification.
    @param params Parameter tuple matching [spec].
    @return [Ok ()] or error. *)
let execute (db : _ Db.t) (sql : string) (spec : 'params Param_spec.t)
    (params : 'params) : (unit, Error.t) result =
  protect
    ~acquire:(fun () -> prepare db sql)
    ~release:finalize
    (fun st ->
      let* () = bind st spec params in
      let+ _has_row = step st in
      ())

(** Executes a DML statement pulling from [db]'s LRU statement cache.
    @param db Active database connection handle.
    @param sql Parameterized SQL statement.
    @param spec GADT parameter specification.
    @param params Parameter tuple matching [spec].
    @return [Ok ()] or error. *)
let execute_cached (db : _ Db.t) (sql : string) (spec : 'params Param_spec.t)
    (params : 'params) : (unit, Error.t) result =
  protect
    ~acquire:(fun () -> prepare_cached db sql)
    ~release:finalize
    (fun st ->
      let* () = bind st spec params in
      let+ _has_row = step st in
      ())

(** Tail-recursive row loop for {!fold}.
    @param st Active statement handle.
    @param decoder Row decoder.
    @param f Accumulator step function.
    @param acc Current accumulator.
    @return Final accumulator or error. *)
let rec fold_rows (st : t) (decoder : 'row Decoder.t)
    (f : 'acc -> 'row -> ('acc, Error.t) result) (acc : 'acc) :
    ('acc, Error.t) result =
  let* has_row = step st in
  if not has_row then Ok acc
  else
    let* row = Decoder.run decoder st in
    let* next_acc = f acc row in
    fold_rows st decoder f next_acc

(** Streams rows from a parameterized [SELECT] query through fallible folder [f].
    @param cached Use LRU statement cache when [true] (default [true]).
    @param db Active database connection handle.
    @param sql Parameterized SQL query.
    @param spec GADT parameter specification.
    @param params Parameter tuple matching [spec].
    @param decoder Applicative row decoder.
    @param init Initial accumulator state.
    @param f Per-row accumulator function.
    @return Final accumulator or error. *)
let fold ?(cached : bool = true) (db : _ Db.t) (sql : string)
    (spec : 'params Param_spec.t) (params : 'params) (decoder : 'row Decoder.t)
    ~(init : 'acc) ~(f : 'acc -> 'row -> ('acc, Error.t) result) :
    ('acc, Error.t) result =
  protect
    ~acquire:(fun () -> prepare_mode ~cached db sql)
    ~release:finalize
    (fun st ->
      let* () = bind st spec params in
      fold_rows st decoder f init)

(** Executes a parameterized [SELECT] query and decodes all returned rows.
    @param cached Use LRU statement cache when [true] (default [true]).
    @param db Active database connection handle.
    @param sql Parameterized SQL query.
    @param spec GADT parameter specification.
    @param params Parameter tuple matching [spec].
    @param decoder Applicative row decoder.
    @return Decoded row list or error. *)
let query_all ?(cached : bool = true) (db : _ Db.t) (sql : string)
    (spec : 'params Param_spec.t) (params : 'params)
    (decoder : 'row Decoder.t) : ('row list, Error.t) result =
  let+ rev_rows =
    fold ~cached db sql spec params decoder ~init:[] ~f:(fun acc row ->
        Ok (row :: acc))
  in
  List.rev rev_rows

(** Executes a parameterized [SELECT] query returning [Ok None] on zero rows or
    [Ok (Some row)] on the first row.
    @param cached Use LRU statement cache when [true] (default [true]).
    @param db Active database connection handle.
    @param sql Parameterized SQL query.
    @param spec GADT parameter specification.
    @param params Parameter tuple matching [spec].
    @param decoder Applicative row decoder.
    @return Optional decoded row or error. *)
let query_opt ?(cached : bool = true) (db : _ Db.t) (sql : string)
    (spec : 'params Param_spec.t) (params : 'params)
    (decoder : 'row Decoder.t) : ('row option, Error.t) result =
  protect
    ~acquire:(fun () -> prepare_mode ~cached db sql)
    ~release:finalize
    (fun st ->
      let* () = bind st spec params in
      let* has_row = step st in
      if not has_row then Ok None
      else
        let+ row = Decoder.run decoder st in
        Some row)

(** Executes a parameterized [SELECT] query expecting at least one row.
    @param cached Use LRU statement cache when [true] (default [true]).
    @param db Active database connection handle.
    @param sql Parameterized SQL query.
    @param spec GADT parameter specification.
    @param params Parameter tuple matching [spec].
    @param decoder Applicative row decoder.
    @return First decoded row or {!Error.Not_found}. *)
let query_one ?(cached : bool = true) (db : _ Db.t) (sql : string)
    (spec : 'params Param_spec.t) (params : 'params)
    (decoder : 'row Decoder.t) : ('row, Error.t) result =
  let* opt = query_opt ~cached db sql spec params decoder in
  match opt with
  | Some r -> Ok r
  | None -> fail Error.Not_found "query_one: statement returned zero rows"
