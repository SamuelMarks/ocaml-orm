(** OCaml 5.5 algebraic effects (`Effect.Deep`) for ambient database sessions,
    pooled connection checkout, structured query tracing, and retryable backoff. *)

open Result_syntax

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
let current_db () : (Db.outside_tx Db.t, Error.t) result =
  try Ok (Effect.perform Acquire_connection)
  with Effect.Unhandled _ ->
    fail Error.Invalid_handle
      "Effects.current_db: no ambient database handler installed"

(** Executes raw [sql] against the ambient database connection.
    @param sql SQL script text.
    @return [Ok ()] or error. *)
let exec_ambient (sql : string) : (unit, Error.t) result =
  let* db = current_db () in
  Db.exec db sql

(** Runs transactional [body] inside {!Tx.with_transaction} on the ambient database connection.
    @param body Transactional callback receiving the `Db.in_tx Db.t` handle.
    @return Result of [body]. *)
let with_ambient_tx (body : Db.in_tx Db.t -> ('a, Error.t) result) :
    ('a, Error.t) result =
  let* db = current_db () in
  Tx.with_transaction db body

(** Wraps fallible query [f], timing its execution and emitting {!Log_query}
    (quietly ignored when no tracer handler is installed).
    @param sql SQL label recorded in {!Log_query}.
    @param f Thunk performing the database operation.
    @return Result of [f]. *)
let traced ~(sql : string) (f : unit -> ('a, Error.t) result) :
    ('a, Error.t) result =
  let t0 = Sys.time () in
  let res = f () in
  let elapsed_s = Float.max 0.0 (Sys.time () -. t0) in
  let elapsed_ns = Int64.of_float (elapsed_s *. 1_000_000_000.0) in
  (try Effect.perform (Log_query { sql; elapsed_ns })
   with Effect.Unhandled _ -> ());
  res

(** Installs an `Effect.Deep` handler supplying [db] to all {!Acquire_connection}
    effects performed within [body].
    @param db Active {!Db.outside_tx} connection handle.
    @param body Computation using {!current_db} / {!exec_ambient} / {!with_ambient_tx}.
    @return Result of [body]. *)
let with_ambient_db (db : Db.outside_tx Db.t)
    (body : unit -> ('a, Error.t) result) : ('a, Error.t) result =
  Effect.Deep.try_with body ()
    {
      effc =
        (fun (type b) (eff : b Effect.t) ->
          match eff with
          | Acquire_connection ->
              Some
                (fun (k : (b, _) Effect.Deep.continuation) ->
                  Effect.Deep.continue k db)
          | _ -> None);
    }

(** Acquires a connection from [pool] via {!Pool.with_connection}, installs it
    as the ambient {!Acquire_connection} provider for [body], and releases it
    back to [pool] on exit.
    @param pool Active connection pool.
    @param body Computation using ambient connection effects.
    @return Result of [body]. *)
let with_pool_provider (pool : Pool.t) (body : unit -> ('a, Error.t) result) :
    ('a, Error.t) result =
  Pool.with_connection pool (fun db -> with_ambient_db db body)

(** Installs an `Effect.Deep` handler intercepting {!Log_query} telemetry events
    emitted inside [body] and forwarding them to [on_query].
    @param on_query Callback receiving `~sql` and `~elapsed_ns`.
    @param body Computation emitting {!Log_query} via {!traced}.
    @return Result of [body]. *)
let with_query_tracer ~(on_query : sql:string -> elapsed_ns:int64 -> unit)
    (body : unit -> 'a) : 'a =
  Effect.Deep.try_with body ()
    {
      effc =
        (fun (type b) (eff : b Effect.t) ->
          match eff with
          | Log_query { sql; elapsed_ns } ->
              Some
                (fun (k : (b, _) Effect.Deep.continuation) ->
                  on_query ~sql ~elapsed_ns;
                  Effect.Deep.continue k ())
          | _ -> None);
    }

(** Default millisecond sleep implementation using cooperative yield when `<= 0`.
    @param ms Delay duration in milliseconds.
    @return Unit after delay. *)
let default_sleep_ms (ms : int) : unit =
  if ms > 0 then
    let deadline = Sys.time () +. (Float.of_int ms /. 1000.0) in
    while Sys.time () < deadline do
      Domain.cpu_relax ()
    done

(** Runs [thunk] while handling {!Backoff_sleep_ms} via [sleep_fn].
    @param sleep_fn Sleep callback in milliseconds.
    @param thunk Computation that may perform {!Backoff_sleep_ms}.
    @return Result of [thunk]. *)
let run_with_sleep_handler (sleep_fn : int -> unit) (thunk : unit -> 'a) : 'a =
  Effect.Deep.try_with thunk ()
    {
      effc =
        (fun (type b) (eff : b Effect.t) ->
          match eff with
          | Backoff_sleep_ms ms ->
              Some
                (fun (k : (b, _) Effect.Deep.continuation) ->
                  sleep_fn ms;
                  Effect.Deep.continue k ())
          | _ -> None);
    }

(** Executes [body], automatically retrying on retryable errors ({!Error.is_retryable}:
    `Busy`, `Deadlock`, `Timeout`) up to [max_retries] times with exponential
    backoff starting at [base_delay_ms], handling {!Backoff_sleep_ms} via [sleep].
    @param max_retries Maximum retry attempts after initial failure (`>= 0`).
    @param base_delay_ms Initial backoff delay in milliseconds (`>= 0`).
    @param sleep Optional custom sleep handler (defaults to spin/cpu_relax timer).
    @param body Idempotent fallible database computation.
    @return First `Ok` result or final `Error` once retries are exhausted. *)
let with_busy_retry ~(max_retries : int) ~(base_delay_ms : int)
    ?(sleep : (int -> unit) option) (body : unit -> ('a, Error.t) result) :
    ('a, Error.t) result =
  let* () =
    guard
      (max_retries >= 0 && base_delay_ms >= 0)
      Error.Validation
      "Effects.with_busy_retry: max_retries and base_delay_ms must be >= 0"
  in
  let sleep_fn = match sleep with Some fn -> fn | None -> default_sleep_ms in
  run_with_sleep_handler sleep_fn (fun () ->
      let rec attempt n delay_ms =
        match body () with
        | Ok v -> Ok v
        | Error err when Error.is_retryable err && n < max_retries ->
            Effect.perform (Backoff_sleep_ms delay_ms);
            attempt (n + 1) (delay_ms * 2)
        | Error err -> Error err
      in
      attempt 0 base_delay_ms)
