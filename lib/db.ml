(** Phantom-typed multi-backend database connection handle, session caching,
    identity map, timezone, and diagnostic telemetry. *)

open Result_syntax

(** Phantom transaction-state marker indicating no outer transaction is active. *)
type outside_tx = private Outside_tx_phantom  (** Uninhabited phantom marker. *)

(** Phantom transaction-state marker indicating an active transaction scope. *)
type in_tx = private In_tx_phantom  (** Uninhabited phantom marker. *)

(** Database connection handle parameterized by phantom transaction state. *)
type +'tx_state t = {
  raw : Raw_ffi.ocaml_orm_db;  (** Underlying custom-block C handle. *)
  url : string;  (** Connection URL or path. *)
  dialect : Dialect.t;  (** Inferred backend SQL dialect. *)
}

(** Extracts the underlying C FFI handle.
    @param db Database connection handle.
    @return Raw FFI database handle. *)
let to_raw (db : _ t) : Raw_ffi.ocaml_orm_db = db.raw

(** Wraps a raw FFI handle as an {!outside_tx} connection handle.
    @param url Connection URL string.
    @param raw Raw FFI database handle.
    @return Wrapped {!outside_tx} handle. *)
let of_raw ~(url : string) (raw : Raw_ffi.ocaml_orm_db) : outside_tx t =
  { raw; url; dialect = Dialect.of_url url }

(** Promotes an {!outside_tx} handle into an {!in_tx} handle on [BEGIN].
    @param db Connection handle outside transaction.
    @return Phantom-retagged {!in_tx} handle. *)
let enter_tx (db : outside_tx t) : in_tx t =
  { raw = db.raw; url = db.url; dialect = db.dialect }

(** Lifts a raw FFI result performed on [db], enriching any [Error] with [db]'s
    live driver diagnostic message and trace when available.
    @param context Operation label.
    @param db Active database handle.
    @param res Raw FFI result.
    @return Enriched SDK result. *)
let lift_db_result ~(context : string) (db : _ t) (res : ('a, int) result) :
    ('a, Error.t) result =
  match res with
  | Ok v -> Ok v
  | Error rc ->
      let non_empty_opt = function
        | Ok s when not (String.equal s "") -> Some s
        | Ok _ | Error _ -> None
      in
      let drv_msg = non_empty_opt (Raw_ffi.ocaml_orm_last_error db.raw) in
      let trace = non_empty_opt (Raw_ffi.ocaml_orm_last_trace db.raw) in
      let base = Error.of_c_code ~context ?trace rc in
      let message =
        match drv_msg with
        | None -> base.message
        | Some dm -> base.message ^ " (" ^ dm ^ ")"
      in
      Error { base with message }

(** Returns the static semantic version string of [ocaml-orm].
    @param () Unit argument.
    @return Semantic version string or error. *)
let version () : (string, Error.t) result =
  Error.lift_raw ~context:"Db.version" (Raw_ffi.ocaml_orm_version ())

(** Connects to any supported [c-orm] backend URL.
    @param url Connection URL or SQLite database path.
    @return Connected {!outside_tx} database handle or connection error. *)
let connect (url : string) : (outside_tx t, Error.t) result =
  let+ raw =
    Error.lift_raw ~context:"Db.connect" (Raw_ffi.ocaml_orm_connect url)
  in
  of_raw ~url raw

(** Closes [db] idempotently, releasing underlying driver resources.
    @param db Database connection handle.
    @return [Ok ()] on clean shutdown or error. *)
let close (db : _ t) : (unit, Error.t) result =
  if not (Raw_ffi.ocaml_orm_db_is_valid db.raw) then Ok ()
  else Error.lift_raw ~context:"Db.close" (Raw_ffi.ocaml_orm_disconnect db.raw)

(** Checks whether [db] is currently open and usable.
    @param db Database connection handle.
    @return [Ok true] if open, [Ok false] if closed. *)
let is_open (db : _ t) : (bool, Error.t) result =
  if not (Raw_ffi.ocaml_orm_db_is_valid db.raw) then Ok false
  else
    let+ flag =
      Error.lift_raw ~context:"Db.is_open"
        (Raw_ffi.ocaml_orm_db_is_open db.raw)
    in
    not (Int32.equal flag 0l)

(** Connects to [url], runs [f], and guarantees {!close} on both [Ok] and
    [Error] return paths.
    @param url Connection URL or SQLite path.
    @param f Scoped function receiving the live {!outside_tx} connection.
    @return Result of [f]. *)
let with_connection (url : string)
    (f : outside_tx t -> ('a, Error.t) result) : ('a, Error.t) result =
  protect ~acquire:(fun () -> connect url) ~release:close f

(** Returns the connection URL used to open [db].
    @param db Database connection handle.
    @return Connection URL string. *)
let url (db : _ t) : string = db.url

(** Returns the inferred {!Dialect.t} for [db].
    @param db Database connection handle.
    @return Inferred SQL dialect. *)
let dialect (db : _ t) : Dialect.t = db.dialect

(** Executes one or more raw SQL statements returning no result rows.
    @param db Active database connection handle.
    @param sql NUL-free SQL script string.
    @return [Ok ()] or enriched SQL {!Error.t}. *)
let exec (db : _ t) (sql : string) : (unit, Error.t) result =
  lift_db_result ~context:"Db.exec" db (Raw_ffi.ocaml_orm_exec_raw db.raw sql)

(** Queries the last auto-generated 64-bit row identifier on [db].
    @param db Active database connection handle.
    @return 64-bit last insert rowid or error. *)
let last_insert_rowid (db : _ t) : (int64, Error.t) result =
  lift_db_result ~context:"Db.last_insert_rowid" db
    (Raw_ffi.ocaml_orm_last_insert_rowid db.raw)

(** Escapes [str] according to the active backend's SQL quoting rules.
    @param db Active database connection handle.
    @param str Unescaped input string.
    @return Driver-escaped string or error. *)
let escape_string (db : _ t) (str : string) : (string, Error.t) result =
  lift_db_result ~context:"Db.escape_string" db
    (Raw_ffi.ocaml_orm_escape_string db.raw str)

(** Enables session-level LRU prepared-statement caching on [db].
    @param max_entries Maximum cached statement slots (`>= 1`).
    @param db Active database connection handle.
    @return [Ok ()] or validation/memory error. *)
let enable_statement_cache ~(max_entries : int) (db : _ t) :
    (unit, Error.t) result =
  let* () =
    guard (max_entries >= 1) Error.Validation
      "enable_statement_cache: max_entries must be >= 1"
  in
  lift_db_result ~context:"Db.enable_statement_cache" db
    (Raw_ffi.ocaml_orm_enable_stmt_cache db.raw max_entries)

(** Disables prepared-statement caching and evicts cached statements on [db].
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
let disable_statement_cache (db : _ t) : (unit, Error.t) result =
  lift_db_result ~context:"Db.disable_statement_cache" db
    (Raw_ffi.ocaml_orm_disable_stmt_cache db.raw)

(** Attaches a session-level identity map to [db] for row deduplication.
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
let enable_identity_map (db : _ t) : (unit, Error.t) result =
  lift_db_result ~context:"Db.enable_identity_map" db
    (Raw_ffi.ocaml_orm_session_enable_identity_map db.raw)

(** Clears and synchronizes any attached session identity map on [db].
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
let sync_session (db : _ t) : (unit, Error.t) result =
  lift_db_result ~context:"Db.sync_session" db
    (Raw_ffi.ocaml_orm_session_sync db.raw)

(** Configures the session UTC offset (in minutes) and optional IANA zone name.
    @param tz_name Optional IANA timezone identifier (defaults to [""]).
    @param offset_minutes Signed offset from UTC in minutes.
    @param db Active database connection handle.
    @return [Ok ()] or error. *)
let set_timezone ?(tz_name : string = "") ~(offset_minutes : int) (db : _ t) :
    (unit, Error.t) result =
  lift_db_result ~context:"Db.set_timezone" db
    (Raw_ffi.ocaml_orm_set_timezone db.raw
       (Int32.of_int offset_minutes)
       tz_name)

(** Queries the configured session UTC offset in minutes and IANA zone name.
    @param db Active database connection handle.
    @return [(offset_minutes, tz_name)] pair or error. *)
let timezone (db : _ t) : (int * string, Error.t) result =
  let+ off32, tz =
    lift_db_result ~context:"Db.timezone" db
      (Raw_ffi.ocaml_orm_get_timezone db.raw)
  in
  (Int32.to_int off32, tz)

(** Sets the slow-query telemetry logging threshold in milliseconds ([0] disables).
    @param threshold_ms Threshold in milliseconds (`>= 0`).
    @param db Active database connection handle.
    @return [Ok ()] or validation error. *)
let set_slow_query_ms ~(threshold_ms : int) (db : _ t) : (unit, Error.t) result =
  lift_db_result ~context:"Db.set_slow_query_ms" db
    (Raw_ffi.ocaml_orm_set_slow_query_ms db.raw (Int32.of_int threshold_ms))

(** Retrieves the most recent driver diagnostic message recorded on [db].
    @param db Database connection handle.
    @return Diagnostic message string or error. *)
let last_error (db : _ t) : (string, Error.t) result =
  Error.lift_raw ~context:"Db.last_error" (Raw_ffi.ocaml_orm_last_error db.raw)

(** Retrieves the contextual error trace stack recorded on [db].
    @param db Database connection handle.
    @return Trace string or error. *)
let last_trace (db : _ t) : (string, Error.t) result =
  Error.lift_raw ~context:"Db.last_trace" (Raw_ffi.ocaml_orm_last_trace db.raw)
