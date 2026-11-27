(** Chunked and row-by-row streaming database cursors. *)

open Result_syntax

(** Mutable streaming cursor yielding decoded values of type ['row]. *)
type 'row t = {
  fetch_chunk : unit -> ('row list, Error.t) result;  (** Producer fetching next batch of rows ([Ok []] signals EOF). *)
  close_fn : unit -> (unit, Error.t) result;  (** Resource cleanup callback. *)
  mutable pending : 'row list;  (** Buffered rows from current chunk. *)
  mutable eof : bool;  (** [true] once [fetch_chunk] returned [Ok []]. *)
  mutable closed : bool;  (** [true] once {!close} has been invoked. *)
}

(** Constructs a streaming {!t} cursor from a chunk-fetching thunk and a
    cleanup callback.
    @param fetch_chunk Thunk returning the next list of rows, or [Ok []] at EOF.
    @param close_fn Idempotent resource release callback.
    @return Initialized streaming cursor. *)
let make ~(fetch_chunk : unit -> ('row list, Error.t) result)
    ~(close_fn : unit -> (unit, Error.t) result) : 'row t =
  { fetch_chunk; close_fn; pending = []; eof = false; closed = false }

(** Opens a streaming cursor backed by a prepared SQL statement on [db].
    @param db Active database connection handle.
    @param sql Parameterized SQL [SELECT] query.
    @param spec GADT parameter specification.
    @param params Parameter tuple matching [spec].
    @param decoder Applicative row decoder.
    @return Open streaming {!t} cursor or error. *)
let open_stmt (db : _ Db.t) (sql : string) (spec : 'params Stmt.Param_spec.t)
    (params : 'params) (decoder : 'row Stmt.Decoder.t) :
    ('row t, Error.t) result =
  let* st = Stmt.prepare db sql in
  match Stmt.bind st spec params with
  | Error e ->
      let _ignored : (unit, Error.t) result = Stmt.finalize st in
      Error e
  | Ok () ->
      let fetch_chunk () =
        let* has_row = Stmt.step st in
        if not has_row then Ok []
        else
          let+ row = Stmt.Decoder.run decoder st in
          [ row ]
      in
      let close_fn () = Stmt.finalize st in
      Ok (make ~fetch_chunk ~close_fn)

(** Fetches the next single decoded row from [cur], returning [Ok None] at EOF.
    @param cur Active streaming cursor.
    @return [Ok (Some row)], [Ok None] at EOF, or error. *)
let rec next (cur : 'row t) : ('row option, Error.t) result =
  if cur.closed then fail Error.Closed_handle "Cursor.next: cursor is closed"
  else
    match cur.pending with
    | r :: rest ->
        cur.pending <- rest;
        Ok (Some r)
    | [] ->
        if cur.eof then Ok None
        else
          let* chunk = cur.fetch_chunk () in
          if List.is_empty chunk then (
            cur.eof <- true;
            Ok None)
          else (
            cur.pending <- chunk;
            next cur)

(** Folds [f] across all remaining rows in [cur].
    @param init Initial accumulator state.
    @param f Fallible per-row step function.
    @param cur Active streaming cursor.
    @return Final accumulator or error. *)
let rec fold ~(init : 'acc) ~(f : 'acc -> 'row -> ('acc, Error.t) result)
    (cur : 'row t) : ('acc, Error.t) result =
  let* opt = next cur in
  match opt with
  | None -> Ok init
  | Some row ->
      let* acc' = f init row in
      fold ~init:acc' ~f cur

(** Collects all remaining rows in [cur] into an ordered list.
    @param cur Active streaming cursor.
    @return Ordered list of remaining rows or error. *)
let collect_all (cur : 'row t) : ('row list, Error.t) result =
  let+ rev = fold ~init:[] ~f:(fun acc r -> Ok (r :: acc)) cur in
  List.rev rev

(** Exposes [cur] as a demand-driven [Stdlib.Seq.t] of [('row, Error.t) result].
    @param cur Active streaming cursor.
    @param () Sequence evaluation trigger.
    @return Lazy sequence of row results. *)
let rec to_seq (cur : 'row t) : ('row, Error.t) result Seq.t =
 fun () ->
  match next cur with
  | Ok None -> Seq.Nil
  | Ok (Some r) -> Seq.Cons (Ok r, to_seq cur)
  | Error e -> Seq.Cons (Error e, Seq.empty)

(** Closes [cur] idempotently, releasing underlying statement/iterator handles.
    @param cur Cursor handle to close.
    @return [Ok ()] or cleanup error. *)
let close (cur : 'row t) : (unit, Error.t) result =
  if cur.closed then Ok ()
  else (
    cur.closed <- true;
    cur.pending <- [];
    cur.close_fn ())

(** Checks whether [cur] has been closed via {!close}.
    @param cur Cursor handle.
    @return [true] if closed, [false] if still open. *)
let is_closed (cur : 'row t) : bool = cur.closed

(** Opens a cursor via [acquire], runs [body], and guarantees {!close} on exit.
    @param acquire Thunk opening the cursor.
    @param body Scoped consumer function.
    @return Result of [body]. *)
let with_cursor ~(acquire : unit -> ('row t, Error.t) result)
    (body : 'row t -> ('a, Error.t) result) : ('a, Error.t) result =
  protect ~acquire ~release:close body
