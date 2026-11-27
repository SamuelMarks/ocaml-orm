(** GADT-typed prepared & LRU-cached SQL statements and applicative row decoders. *)

(** Low-level prepared or cached statement handle. *)
type t

(** Non-shadowed alias for outer {!t} statement handle used inside {!Decoder}. *)
type stmt_handle = t

(** Strongly-typed GADT parameter specification binding heterogeneous OCaml
    tuples positionally (`1..N`) with zero boxing overhead or runtime type tags. *)
module Param_spec : sig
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
  val empty : unit t

  (** Single [bool] parameter specification. *)
  val bool : bool t

  (** Single [int32] parameter specification. *)
  val i32 : int32 t

  (** Single [int64] parameter specification. *)
  val i64 : int64 t

  (** Single [int] parameter specification (widened to [int64]). *)
  val int : int t

  (** Single [float] parameter specification. *)
  val f64 : float t

  (** Single UTF-8 [string] parameter specification. *)
  val text : string t

  (** Single [bytes] BLOB parameter specification. *)
  val blob : bytes t

  (** Single zero-copy {!Value.bigbytes} BLOB parameter specification. *)
  val bigblob : Value.bigbytes t

  (** Single {!Decimal.t} parameter specification. *)
  val decimal : Decimal.t t

  (** Lifts a scalar descriptor into a nullable ['a option] parameter spec.
      @param s Base scalar descriptor.
      @return Nullable ['a option t] parameter specification. *)
  val opt : 'a scalar -> 'a option t

  (** Combines two parameter specifications into a left-to-right tuple spec.
      @param left Left parameter specification.
      @param right Right parameter specification.
      @return Combined [('a * 'b) t] specification. *)
  val ( & ) : 'a t -> 'b t -> ('a * 'b) t
end

(** Applicative positional column decoder reading 0-based result columns into
    strongly-typed OCaml records, tuples, or domain objects. *)
module Decoder : sig
  (** Composable decoder producing ['row] from an active statement row. *)
  type 'row t

  (** Constant decoder always yielding [v].
      @param v Constant value.
      @return Pure decoder yielding [v]. *)
  val return : 'a -> 'a t

  (** Maps a pure function [f] over decoded output.
      @param f Mapping function.
      @param d Source decoder.
      @return Transformed decoder. *)
  val map : ('a -> 'b) -> 'a t -> 'b t

  (** Fallible map over decoded output.
      @param f Fallible transformation.
      @param d Source decoder.
      @return Transformed decoder propagating [Error.t]. *)
  val bind_result : ('a -> ('b, Error.t) result) -> 'a t -> 'b t

  (** Pairs two decoders into a tuple decoder.
      @param a First decoder.
      @param b Second decoder.
      @return Tuple decoder. *)
  val both : 'a t -> 'b t -> ('a * 'b) t

  (** Applicative map syntax operator.
      @param d Source decoder.
      @param f Pure function.
      @return Mapped decoder. *)
  val ( let+ ) : 'a t -> ('a -> 'b) -> 'b t

  (** Applicative product syntax operator.
      @param a Left decoder.
      @param b Right decoder.
      @return Paired decoder. *)
  val ( and+ ) : 'a t -> 'b t -> ('a * 'b) t

  (** Reads 0-based boolean column [idx].
      @param idx 0-based result column index.
      @return Boolean column decoder. *)
  val col_bool : int -> bool t

  (** Reads 0-based 32-bit integer column [idx].
      @param idx 0-based result column index.
      @return [int32] column decoder. *)
  val col_i32 : int -> int32 t

  (** Reads 0-based 64-bit integer column [idx].
      @param idx 0-based result column index.
      @return [int64] column decoder. *)
  val col_i64 : int -> int64 t

  (** Reads 0-based integer column [idx] narrowed safely to OCaml [int].
      @param idx 0-based result column index.
      @return [int] column decoder. *)
  val col_int : int -> int t

  (** Reads 0-based float64 column [idx].
      @param idx 0-based result column index.
      @return [float] column decoder. *)
  val col_f64 : int -> float t

  (** Reads 0-based UTF-8 text column [idx].
      @param idx 0-based result column index.
      @return [string] column decoder. *)
  val col_text : int -> string t

  (** Reads 0-based binary BLOB column [idx] as [bytes].
      @param idx 0-based result column index.
      @return [bytes] column decoder. *)
  val col_blob : int -> bytes t

  (** Reads 0-based binary BLOB column [idx] into an out-of-heap {!Value.bigbytes}.
      @param idx 0-based result column index.
      @return {!Value.bigbytes} column decoder. *)
  val col_bigblob : int -> Value.bigbytes t

  (** Reads 0-based exact 38-digit decimal column [idx].
      @param idx 0-based result column index.
      @return {!Decimal.t} column decoder. *)
  val col_decimal : int -> Decimal.t t

  (** Wraps column decoder [inner] at 0-based [idx], yielding [None] when column
      [idx] is SQL [NULL] and [Some v] otherwise.
      @param idx 0-based result column index checked for [NULL].
      @param inner Non-null decoder for column [idx].
      @return Nullable ['a option t] decoder. *)
  val col_opt : int -> 'a t -> 'a option t

  (** Runs [dec] against the current row of low-level statement [stmt].
      @param dec Row decoder.
      @param stmt Stepped statement positioned on a row.
      @return Decoded ['row] or error. *)
  val run : 'row t -> stmt_handle -> ('row, Error.t) result
end

(** Prepares a parameterized SQL statement on [db].
    @param db Active database connection handle.
    @param sql Parameterized SQL query string.
    @return Prepared {!t} statement handle or error. *)
val prepare : _ Db.t -> string -> (t, Error.t) result

(** Prepares a parameterized SQL statement using [db]'s LRU statement cache when
    enabled.
    @param db Active database connection handle.
    @param sql Parameterized SQL query string.
    @return Cached {!t} statement handle or error. *)
val prepare_cached : _ Db.t -> string -> (t, Error.t) result

(** Binds [params] onto [stmt] starting at parameter index `1` according to
    GADT specification [spec].
    @param stmt Prepared statement handle.
    @param spec GADT parameter specification.
    @param params Parameter values matching [spec].
    @return [Ok ()] or bind error. *)
val bind : t -> 'params Param_spec.t -> 'params -> (unit, Error.t) result

(** Advances [stmt] by one row.
    @param stmt Prepared statement handle.
    @return [Ok true] if positioned on a row, [Ok false] at EOF, or step error. *)
val step : t -> (bool, Error.t) result

(** Resets [stmt] so new parameters can be bound and re-executed.
    @param stmt Prepared statement handle.
    @return [Ok ()] or error. *)
val reset : t -> (unit, Error.t) result

(** Finalizes [stmt] (or returns it to [db]'s LRU cache if cached).
    @param stmt Statement handle to close.
    @return [Ok ()] or error. *)
val finalize : t -> (unit, Error.t) result

(** Queries the number of result columns on [stmt].
    @param stmt Active statement handle.
    @return Result column count (`>= 0`) or error. *)
val col_count : t -> (int, Error.t) result

(** Queries the name of 0-based result column [idx] on [stmt].
    @param stmt Active statement handle.
    @param idx 0-based column index.
    @return Column name string or error. *)
val col_name : t -> int -> (string, Error.t) result

(** Prepares, binds, executes, and finalizes a non-row-returning DML statement.
    @param db Active database connection handle.
    @param sql Parameterized SQL statement.
    @param spec GADT parameter specification.
    @param params Parameter tuple matching [spec].
    @return [Ok ()] or error. *)
val execute :
  _ Db.t -> string -> 'params Param_spec.t -> 'params -> (unit, Error.t) result

(** Executes a DML statement pulling from [db]'s LRU statement cache.
    @param db Active database connection handle.
    @param sql Parameterized SQL statement.
    @param spec GADT parameter specification.
    @param params Parameter tuple matching [spec].
    @return [Ok ()] or error. *)
val execute_cached :
  _ Db.t -> string -> 'params Param_spec.t -> 'params -> (unit, Error.t) result

(** Executes a parameterized [SELECT] query and decodes all returned rows into a
    list in order.
    @param cached Use LRU statement cache when [true] (default [true]).
    @param db Active database connection handle.
    @param sql Parameterized SQL query.
    @param spec GADT parameter specification.
    @param params Parameter tuple matching [spec].
    @param decoder Applicative row decoder.
    @return Decoded row list or error. *)
val query_all :
  ?cached:bool ->
  _ Db.t ->
  string ->
  'params Param_spec.t ->
  'params ->
  'row Decoder.t ->
  ('row list, Error.t) result

(** Executes a parameterized [SELECT] query expecting at least one row,
    returning {!Error.Not_found} if zero rows match.
    @param cached Use LRU statement cache when [true] (default [true]).
    @param db Active database connection handle.
    @param sql Parameterized SQL query.
    @param spec GADT parameter specification.
    @param params Parameter tuple matching [spec].
    @param decoder Applicative row decoder.
    @return First decoded row or {!Error.Not_found}. *)
val query_one :
  ?cached:bool ->
  _ Db.t ->
  string ->
  'params Param_spec.t ->
  'params ->
  'row Decoder.t ->
  ('row, Error.t) result

(** Executes a parameterized [SELECT] query returning [Ok None] on zero rows or
    [Ok (Some row)] on the first row.
    @param cached Use LRU statement cache when [true] (default [true]).
    @param db Active database connection handle.
    @param sql Parameterized SQL query.
    @param spec GADT parameter specification.
    @param params Parameter tuple matching [spec].
    @param decoder Applicative row decoder.
    @return Optional decoded row or error. *)
val query_opt :
  ?cached:bool ->
  _ Db.t ->
  string ->
  'params Param_spec.t ->
  'params ->
  'row Decoder.t ->
  ('row option, Error.t) result

(** Streams rows from a parameterized [SELECT] query through fallible folder [f]
    with constant memory overhead.
    @param cached Use LRU statement cache when [true] (default [true]).
    @param db Active database connection handle.
    @param sql Parameterized SQL query.
    @param spec GADT parameter specification.
    @param params Parameter tuple matching [spec].
    @param decoder Applicative row decoder.
    @param init Initial accumulator state.
    @param f Per-row accumulator function.
    @return Final accumulator or error. *)
val fold :
  ?cached:bool ->
  _ Db.t ->
  string ->
  'params Param_spec.t ->
  'params ->
  'row Decoder.t ->
  init:'acc ->
  f:('acc -> 'row -> ('acc, Error.t) result) ->
  ('acc, Error.t) result
