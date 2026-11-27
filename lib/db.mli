(** Phantom-typed multi-backend database connection handle, session caching,
    identity map, timezone, and diagnostic telemetry. *)

(** Phantom transaction-state marker indicating no outer transaction is active. *)
type outside_tx = private Outside_tx_phantom  (** Uninhabited phantom marker. *)

(** Phantom transaction-state marker indicating an active transaction scope. *)
type in_tx = private In_tx_phantom  (** Uninhabited phantom marker. *)

(** Database connection handle parameterized by phantom transaction state
    (['tx_state]). General query functions accept ['state t], while transaction
    boundaries enforce {!outside_tx} vs {!in_tx} statically. *)
type +'tx_state t

(** Returns the static semantic version string of [ocaml-orm].
    @param () Unit argument.
    @return Semantic version string or error. *)
val version : unit -> (string, Error.t) result

(** Connects to any supported [c-orm] backend URL ([sqlite://], [memory://],
    [postgres://], [mysql://], [odbc://], [db2://], or file path).
    @param url Connection URL or SQLite database path.
    @return Connected {!outside_tx} database handle or connection error. *)
val connect : string -> (outside_tx t, Error.t) result

(** Closes [db] idempotently, releasing underlying driver resources.
    @param db Database connection handle.
    @return [Ok ()] on clean shutdown or error. *)
val close : _ t -> (unit, Error.t) result

(** Checks whether [db] is currently open and usable.
    @param db Database connection handle.
    @return [Ok true] if open, [Ok false] if closed. *)
val is_open : _ t -> (bool, Error.t) result

(** Connects to [url], runs [f], and guarantees {!close} on both [Ok] and
    [Error] return paths.
    @param url Connection URL or SQLite path.
    @param f Scoped function receiving the live {!outside_tx} connection.
    @return Result of [f]. *)
val with_connection :
  string -> (outside_tx t -> ('a, Error.t) result) -> ('a, Error.t) result

(** Returns the connection URL used to open [db].
    @param db Database connection handle.
    @return Connection URL string. *)
val url : _ t -> string

(** Returns the inferred {!Dialect.t} for [db].
    @param db Database connection handle.
    @return Inferred SQL dialect. *)
val dialect : _ t -> Dialect.t

(** Executes one or more raw SQL statements returning no result rows.
    @param db Active database connection handle.
    @param sql NUL-free SQL script string.
    @return [Ok ()] or enriched SQL {!Error.t}. *)
val exec : _ t -> string -> (unit, Error.t) result

(** Queries the last auto-generated 64-bit row identifier on [db].
    @param db Active database connection handle.
    @return 64-bit last insert rowid or error. *)
val last_insert_rowid : _ t -> (int64, Error.t) result

(** Escapes [str] according to the active backend's SQL quoting rules.
    @param db Active database connection handle.
    @param str Unescaped input string.
    @return Driver-escaped string or error. *)
val escape_string : _ t -> string -> (string, Error.t) result

(** Enables session-level LRU prepared-statement caching on [db].
    @param max_entries Maximum cached statement slots (`>= 1`).
    @param db Active database connection handle.
    @return [Ok ()] or validation/memory error. *)
val enable_statement_cache : max_entries:int -> _ t -> (unit, Error.t) result

(** Disables prepared-statement caching and evicts cached statements on [db].
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
val disable_statement_cache : _ t -> (unit, Error.t) result

(** Attaches a session-level identity map to [db] for row deduplication.
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
val enable_identity_map : _ t -> (unit, Error.t) result

(** Clears and synchronizes any attached session identity map on [db].
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
val sync_session : _ t -> (unit, Error.t) result

(** Configures the session UTC offset (in minutes) and optional IANA zone name.
    @param tz_name Optional IANA timezone identifier (defaults to [""]).
    @param offset_minutes Signed offset from UTC in minutes.
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
val set_timezone :
  ?tz_name:string -> offset_minutes:int -> _ t -> (unit, Error.t) result

(** Queries the configured session UTC offset in minutes and IANA zone name.
    @param db Active database connection handle.
    @return [(offset_minutes, tz_name)] pair or error. *)
val timezone : _ t -> (int * string, Error.t) result

(** Sets the slow-query telemetry logging threshold in milliseconds ([0] disables).
    @param threshold_ms Threshold in milliseconds (`>= 0`).
    @param db Active database connection handle.
    @return [Ok ()] or validation error. *)
val set_slow_query_ms : threshold_ms:int -> _ t -> (unit, Error.t) result

(** Retrieves the most recent driver diagnostic message recorded on [db].
    @param db Database connection handle.
    @return Diagnostic message string or error. *)
val last_error : _ t -> (string, Error.t) result

(** Retrieves the contextual error trace stack recorded on [db].
    @param db Database connection handle.
    @return Trace string or error. *)
val last_trace : _ t -> (string, Error.t) result

(** {1 Internal SDK Interop} *)

(** Extracts the underlying C FFI handle (internal to [ocaml-orm] modules).
    @param db Database connection handle.
    @return Raw FFI database handle. *)
val to_raw : _ t -> Raw_ffi.ocaml_orm_db

(** Wraps a raw FFI handle (e.g. acquired from {!Pool}) as an {!outside_tx}
    connection handle.
    @param url Connection URL string.
    @param raw Raw FFI database handle.
    @return Wrapped {!outside_tx} handle. *)
val of_raw : url:string -> Raw_ffi.ocaml_orm_db -> outside_tx t

(** Promotes an {!outside_tx} handle into an {!in_tx} handle on [BEGIN].
    @param db Connection handle outside transaction.
    @return Phantom-retagged {!in_tx} handle sharing the same underlying connection. *)
val enter_tx : outside_tx t -> in_tx t

(** Lifts a raw FFI result performed on [db], enriching any [Error] with [db]'s
    live driver diagnostic message and trace when available.
    @param context Operation label.
    @param db Active database handle.
    @param res Raw FFI result.
    @return Enriched SDK result. *)
val lift_db_result :
  context:string -> _ t -> ('a, int) result -> ('a, Error.t) result
