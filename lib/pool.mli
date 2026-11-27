(** Thread- and OCaml 5.5 Multicore [Domain]-safe connection pool. *)

(** Live connection pool telemetry snapshot. *)
type stats = {
  active_conns : int;  (** Connections currently checked out by callers. *)
  idle_conns : int;  (** Idle connections ready in the pool. *)
  max_conns : int;  (** Configured maximum connection capacity. *)
  total_wait_ms : int64;  (** Cumulative/average wait time in milliseconds. *)
  slow_query_count : int64;  (** Aggregated slow queries observed across pooled connections. *)
}

(** Opaque multicore-safe connection pool handle. *)
type t

(** Creates a connection pool for [url].
    @param min_conns Minimum warm idle connections (`>= 0`, defaults to [1]).
    @param max_conns Maximum total concurrent connections (`>= 1`, defaults to [8]).
    @param timeout_ms Wait timeout in milliseconds before {!Error.Timeout} (`>= 0`, defaults to [5000]).
    @param url Target backend connection URL.
    @return Initialized {!t} pool handle or error. *)
val create :
  ?min_conns:int ->
  ?max_conns:int ->
  ?timeout_ms:int ->
  string ->
  (t, Error.t) result

(** Acquires an exclusive {!Db.outside_tx} connection from [pool], releasing the
    OCaml 5 runtime lock while waiting on C pool mutex/condvar synchronization.
    @param pool Active connection pool handle.
    @return Checked-out database handle or {!Error.Timeout}. *)
val acquire : t -> (Db.outside_tx Db.t, Error.t) result

(** Releases a previously acquired connection back into [pool].
    @param pool Active connection pool handle.
    @param db Checked-out database handle to return.
    @return [Ok ()] or error. *)
val release : t -> Db.outside_tx Db.t -> (unit, Error.t) result

(** Acquires a connection from [pool], runs [f], and guarantees {!release} on
    both [Ok] and [Error] outcomes.
    @param pool Active connection pool handle.
    @param f Scoped function receiving the leased connection.
    @return Result of [f]. *)
val with_connection :
  t -> (Db.outside_tx Db.t -> ('a, Error.t) result) -> ('a, Error.t) result

(** Captures a live telemetry snapshot from [pool].
    @param pool Active connection pool handle.
    @return Populated {!stats} snapshot or error. *)
val telemetry : t -> (stats, Error.t) result

(** Destroys [pool] idempotently and closes all idle connections.
    @param pool Connection pool handle to close.
    @return [Ok ()] or error. *)
val close : t -> (unit, Error.t) result

(** Checks whether [pool]'s underlying C handle is still live.
    @param pool Connection pool handle.
    @return [true] when open, [false] after {!close}. *)
val is_open : t -> bool
