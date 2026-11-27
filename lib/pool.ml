(** Thread- and OCaml 5.5 Multicore [Domain]-safe connection pool. *)

open Result_syntax

(** Live connection pool telemetry snapshot. *)
type stats = {
  active_conns : int;  (** Connections currently checked out by callers. *)
  idle_conns : int;  (** Idle connections ready in the pool. *)
  max_conns : int;  (** Configured maximum connection capacity. *)
  total_wait_ms : int64;  (** Cumulative/average wait time in milliseconds. *)
  slow_query_count : int64;  (** Aggregated slow queries observed across pooled connections. *)
}

(** Opaque multicore-safe connection pool handle. *)
type t = {
  raw : Raw_ffi.ocaml_orm_pool;  (** Underlying custom-block C pool handle. *)
  url : string;  (** Pool connection URL. *)
}

(** Creates a connection pool for [url].
    @param min_conns Minimum warm idle connections (`>= 0`, defaults to [1]).
    @param max_conns Maximum total concurrent connections (`>= 1`, defaults to [8]).
    @param timeout_ms Wait timeout in milliseconds (`>= 0`, defaults to [5000]).
    @param url Target backend connection URL.
    @return Initialized {!t} pool handle or error. *)
let create ?(min_conns : int = 1) ?(max_conns : int = 8)
    ?(timeout_ms : int = 5000) (url : string) : (t, Error.t) result =
  let+ raw =
    Error.lift_raw ~context:"Pool.create"
      (Raw_ffi.ocaml_orm_pool_create url (Int32.of_int min_conns)
         (Int32.of_int max_conns) (Int32.of_int timeout_ms))
  in
  { raw; url }

(** Acquires an exclusive {!Db.outside_tx} connection from [pool].
    @param pool Active connection pool handle.
    @return Checked-out database handle or {!Error.Timeout}. *)
let acquire (pool : t) : (Db.outside_tx Db.t, Error.t) result =
  let+ db_raw =
    Error.lift_raw ~context:"Pool.acquire"
      (Raw_ffi.ocaml_orm_pool_acquire pool.raw)
  in
  Db.of_raw ~url:pool.url db_raw

(** Releases a previously acquired connection back into [pool].
    @param pool Active connection pool handle.
    @param db Checked-out database handle to return.
    @return [Ok ()] or error. *)
let release (pool : t) (db : Db.outside_tx Db.t) : (unit, Error.t) result =
  Error.lift_raw ~context:"Pool.release"
    (Raw_ffi.ocaml_orm_pool_release pool.raw (Db.to_raw db))

(** Acquires a connection from [pool], runs [f], and guarantees {!release}.
    @param pool Active connection pool handle.
    @param f Scoped function receiving the leased connection.
    @return Result of [f]. *)
let with_connection (pool : t)
    (f : Db.outside_tx Db.t -> ('a, Error.t) result) : ('a, Error.t) result =
  protect
    ~acquire:(fun () -> acquire pool)
    ~release:(fun db -> release pool db)
    f

(** Captures a live telemetry snapshot from [pool].
    @param pool Active connection pool handle.
    @return Populated {!stats} snapshot or error. *)
let telemetry (pool : t) : (stats, Error.t) result =
  let+ raw_s =
    Error.lift_raw ~context:"Pool.telemetry"
      (Raw_ffi.ocaml_orm_pool_telemetry pool.raw)
  in
  {
    active_conns = Int64.to_int raw_s.active_conns;
    idle_conns = Int64.to_int raw_s.idle_conns;
    max_conns = Int64.to_int raw_s.max_conns;
    total_wait_ms = raw_s.total_wait_ms;
    slow_query_count = raw_s.slow_query_count;
  }

(** Destroys [pool] idempotently and closes all idle connections.
    @param pool Connection pool handle to close.
    @return [Ok ()] or error. *)
let close (pool : t) : (unit, Error.t) result =
  if not (Raw_ffi.ocaml_orm_pool_is_valid pool.raw) then Ok ()
  else
    Error.lift_raw ~context:"Pool.close"
      (Raw_ffi.ocaml_orm_pool_destroy pool.raw)

(** Checks whether [pool]'s underlying C handle is still live.
    @param pool Connection pool handle.
    @return [true] when open, [false] after {!close}. *)
let is_open (pool : t) : bool = Raw_ffi.ocaml_orm_pool_is_valid pool.raw
