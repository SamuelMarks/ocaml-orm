(** OCaml 5.5 algebraic effects (`Effect.Deep`) for ambient database sessions,
    pooled connection checkout, structured query tracing, and retryable backoff. *)

(** Strongly-typed algebraic effects performed by ambient ORM helpers. *)
type _ Effect.t +=
  | Acquire_connection : Db.outside_tx Db.t Effect.t
      (** Requests the ambient {!Db.outside_tx} database connection from the enclosing handler. *)
  | Log_query : {
      sql : string;  (** Executed SQL query text. *)
      elapsed_ns : int64;  (** Observed wall-clock duration in nanoseconds. *)
    }
      -> unit Effect.t
      (** Emits a structured SQL telemetry event to any enclosing tracer handler. *)
  | Backoff_sleep_ms : int -> unit Effect.t
      (** Requests a cooperative or fiber-friendly sleep of [ms] milliseconds during retry backoff. *)

(** Retrieves the ambient {!Db.outside_tx} connection from an enclosing
    {!with_ambient_db} or {!with_pool_provider} handler, returning
    `Error Invalid_handle` if no ambient handler is installed (never raising `Effect.Unhandled` uncaught).
    @param () Unit argument.
    @return Ambient `Db.outside_tx Db.t` or [Error Invalid_handle]. *)
val current_db : unit -> (Db.outside_tx Db.t, Error.t) result

(** Executes raw [sql] against the ambient database connection.
    @param sql SQL script text.
    @return [Ok ()] or error. *)
val exec_ambient : string -> (unit, Error.t) result

(** Runs transactional [body] inside {!Tx.with_transaction} on the ambient database connection.
    @param body Transactional callback receiving the `Db.in_tx Db.t` handle.
    @return Result of [body]. *)
val with_ambient_tx :
  (Db.in_tx Db.t -> ('a, Error.t) result) -> ('a, Error.t) result

(** Wraps fallible query [f], timing its execution and emitting {!Log_query}
    (quietly ignored when no tracer handler is installed).
    @param sql SQL label recorded in {!Log_query}.
    @param f Thunk performing the database operation.
    @return Result of [f]. *)
val traced : sql:string -> (unit -> ('a, Error.t) result) -> ('a, Error.t) result

(** Installs an `Effect.Deep` handler supplying [db] to all {!Acquire_connection}
    effects performed within [body].
    @param db Active {!Db.outside_tx} connection handle.
    @param body Computation using {!current_db} / {!exec_ambient} / {!with_ambient_tx}.
    @return Result of [body]. *)
val with_ambient_db :
  Db.outside_tx Db.t ->
  (unit -> ('a, Error.t) result) ->
  ('a, Error.t) result

(** Acquires a connection from [pool] via {!Pool.with_connection}, installs it
    as the ambient {!Acquire_connection} provider for [body], and releases it
    back to [pool] on exit.
    @param pool Active connection pool.
    @param body Computation using ambient connection effects.
    @return Result of [body]. *)
val with_pool_provider :
  Pool.t -> (unit -> ('a, Error.t) result) -> ('a, Error.t) result

(** Installs an `Effect.Deep` handler intercepting {!Log_query} telemetry events
    emitted inside [body] and forwarding them to [on_query].
    @param on_query Callback receiving `~sql` and `~elapsed_ns`.
    @param body Computation emitting {!Log_query} via {!traced}.
    @return Result of [body]. *)
val with_query_tracer :
  on_query:(sql:string -> elapsed_ns:int64 -> unit) -> (unit -> 'a) -> 'a

(** Executes [body], automatically retrying on retryable errors ({!Error.is_retryable}:
    `Busy`, `Deadlock`, `Timeout`) up to [max_retries] times with exponential
    backoff starting at [base_delay_ms], handling {!Backoff_sleep_ms} via [sleep].
    @param max_retries Maximum retry attempts after initial failure (`>= 0`).
    @param base_delay_ms Initial backoff delay in milliseconds (`>= 0`).
    @param sleep Optional custom sleep handler (defaults to `Thread.delay` / `Unix.sleepf` equivalent).
    @param body Idempotent fallible database computation.
    @return First `Ok` result or final `Error` once retries are exhausted. *)
val with_busy_retry :
  max_retries:int ->
  base_delay_ms:int ->
  ?sleep:(int -> unit) ->
  (unit -> ('a, Error.t) result) ->
  ('a, Error.t) result
