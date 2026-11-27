(** Chunked and row-by-row streaming database cursors.

    Unifies prepared-statement row streaming and [c-orm]'s chunked
    [c_orm_find_batch_init] cursors behind a single strongly-typed interface. *)

(** Mutable streaming cursor yielding decoded values of type ['row]. *)
type 'row t

(** Constructs a streaming {!t} cursor from a chunk-fetching thunk and a
    cleanup callback.
    @param fetch_chunk Thunk returning the next non-empty list of rows, or [Ok []] at EOF.
    @param close_fn Idempotent resource release callback.
    @return Initialized streaming cursor. *)
val make :
  fetch_chunk:(unit -> ('row list, Error.t) result) ->
  close_fn:(unit -> (unit, Error.t) result) ->
  'row t

(** Opens a streaming cursor backed by a prepared SQL statement on [db].
    @param db Active database connection handle.
    @param sql Parameterized SQL [SELECT] query.
    @param spec GADT parameter specification.
    @param params Parameter tuple matching [spec].
    @param decoder Applicative row decoder.
    @return Open streaming {!t} cursor or error. *)
val open_stmt :
  _ Db.t ->
  string ->
  'params Stmt.Param_spec.t ->
  'params ->
  'row Stmt.Decoder.t ->
  ('row t, Error.t) result

(** Fetches the next single decoded row from [cur], returning [Ok None] at EOF.
    @param cur Active streaming cursor.
    @return [Ok (Some row)], [Ok None] at EOF, or {!Error.Closed_handle} / driver error. *)
val next : 'row t -> ('row option, Error.t) result

(** Folds [f] across all remaining rows in [cur].
    @param init Initial accumulator state.
    @param f Fallible per-row step function.
    @param cur Active streaming cursor.
    @return Final accumulator or error. *)
val fold :
  init:'acc ->
  f:('acc -> 'row -> ('acc, Error.t) result) ->
  'row t ->
  ('acc, Error.t) result

(** Collects all remaining rows in [cur] into an ordered list.
    @param cur Active streaming cursor.
    @return Ordered list of remaining rows or error. *)
val collect_all : 'row t -> ('row list, Error.t) result

(** Exposes [cur] as a demand-driven [Stdlib.Seq.t] of [('row, Error.t) result]
    elements (halting cleanly at EOF or after the first error).
    @param cur Active streaming cursor.
    @return Lazy sequence of row results. *)
val to_seq : 'row t -> ('row, Error.t) result Seq.t

(** Closes [cur] idempotently, releasing underlying statement/iterator handles.
    @param cur Cursor handle to close.
    @return [Ok ()] or cleanup error. *)
val close : 'row t -> (unit, Error.t) result

(** Checks whether [cur] has been closed via {!close}.
    @param cur Cursor handle.
    @return [true] if closed, [false] if still open. *)
val is_closed : 'row t -> bool

(** Opens a cursor via [acquire], runs [body], and guarantees {!close} on exit.
    @param acquire Thunk opening the cursor.
    @param body Scoped consumer function.
    @return Result of [body]. *)
val with_cursor :
  acquire:(unit -> ('row t, Error.t) result) ->
  ('row t -> ('a, Error.t) result) ->
  ('a, Error.t) result
