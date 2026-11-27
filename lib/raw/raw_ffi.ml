(** Zero-dependency OCaml 5.5 native FFI bindings for ocaml_orm_c. *)

(** C enumeration constants. *)
module Ocaml_orm_error = struct
  (** Enumerator (OCAML_ORM_OK). *)
  let ocaml_orm_ok = 0

  (** Enumerator (OCAML_ORM_ERROR_MEMORY). *)
  let ocaml_orm_error_memory = 1

  (** Enumerator (OCAML_ORM_ERROR_CONNECTION). *)
  let ocaml_orm_error_connection = 2

  (** Enumerator (OCAML_ORM_ERROR_SQL). *)
  let ocaml_orm_error_sql = 3

  (** Enumerator (OCAML_ORM_ERROR_BIND). *)
  let ocaml_orm_error_bind = 4

  (** Enumerator (OCAML_ORM_ERROR_STEP). *)
  let ocaml_orm_error_step = 5

  (** Enumerator (OCAML_ORM_ERROR_TYPE_MISMATCH). *)
  let ocaml_orm_error_type_mismatch = 6

  (** Enumerator (OCAML_ORM_ERROR_NOT_FOUND). *)
  let ocaml_orm_error_not_found = 7

  (** Enumerator (OCAML_ORM_ERROR_NOT_IMPLEMENTED). *)
  let ocaml_orm_error_not_implemented = 8

  (** Enumerator (OCAML_ORM_ERROR_UNKNOWN). *)
  let ocaml_orm_error_unknown = 9

  (** Enumerator (OCAML_ORM_ERROR_EXPIRED). *)
  let ocaml_orm_error_expired = 10

  (** Enumerator (OCAML_ORM_ERROR_VALIDATION). *)
  let ocaml_orm_error_validation = 11

  (** Enumerator (OCAML_ORM_ERROR_RECURSION). *)
  let ocaml_orm_error_recursion = 12

  (** Enumerator (OCAML_ORM_ERROR_READ_ONLY). *)
  let ocaml_orm_error_read_only = 13

  (** Enumerator (OCAML_ORM_ERROR_NULL_POINTER). *)
  let ocaml_orm_error_null_pointer = 14

  (** Enumerator (OCAML_ORM_ERROR_IO). *)
  let ocaml_orm_error_io = 15

  (** Enumerator (OCAML_ORM_ERROR_PARSE). *)
  let ocaml_orm_error_parse = 16

  (** Enumerator (OCAML_ORM_ERROR_OVERFLOW). *)
  let ocaml_orm_error_overflow = 17

  (** Enumerator (OCAML_ORM_ERROR_CYCLE). *)
  let ocaml_orm_error_cycle = 18

  (** Enumerator (OCAML_ORM_ERROR_BUSY). *)
  let ocaml_orm_error_busy = 19

  (** Enumerator (OCAML_ORM_ERROR_CRYPTO). *)
  let ocaml_orm_error_crypto = 20

  (** Enumerator (OCAML_ORM_ERROR_CONSTRAINT). *)
  let ocaml_orm_error_constraint = 21

  (** Enumerator (OCAML_ORM_ERROR_DRIVER_LOAD). *)
  let ocaml_orm_error_driver_load = 22

  (** Enumerator (OCAML_ORM_ERROR_ODBC_DIAG). *)
  let ocaml_orm_error_odbc_diag = 23

  (** Enumerator (OCAML_ORM_ERROR_TIMEOUT). *)
  let ocaml_orm_error_timeout = 24

  (** Enumerator (OCAML_ORM_ERROR_DEADLOCK). *)
  let ocaml_orm_error_deadlock = 25

  (** Enumerator (OCAML_ORM_ERROR_TRUNCATION). *)
  let ocaml_orm_error_truncation = 26

  (** Enumerator (OCAML_ORM_ERROR_DECIMAL_SYNTAX). *)
  let ocaml_orm_error_decimal_syntax = 27

  (** Enumerator (OCAML_ORM_ERROR_DECIMAL_OVERFLOW). *)
  let ocaml_orm_error_decimal_overflow = 28

  (** Enumerator (OCAML_ORM_ERROR_DECIMAL_INEXACT). *)
  let ocaml_orm_error_decimal_inexact = 29

  (** Enumerator (OCAML_ORM_ERROR_CODEPAGE). *)
  let ocaml_orm_error_codepage = 30

  (** Enumerator (OCAML_ORM_ERROR_COPYBOOK_SYNTAX). *)
  let ocaml_orm_error_copybook_syntax = 31

  (** Enumerator (OCAML_ORM_ERROR_CLOSED_HANDLE). *)
  let ocaml_orm_error_closed_handle = 32

  (** Enumerator (OCAML_ORM_ERROR_INVALID_HANDLE). *)
  let ocaml_orm_error_invalid_handle = 33

  (** Enumerator (OCAML_ORM_ERROR_BUFFER_TOO_SMALL). *)
  let ocaml_orm_error_buffer_too_small = 34

  (** Enumerator (OCAML_ORM_ERROR_SCHEMA_MISMATCH). *)
  let ocaml_orm_error_schema_mismatch = 35

  (** Enumerator (OCAML_ORM_ERROR_OUT_OF_RANGE). *)
  let ocaml_orm_error_out_of_range = 36
end

(** Integer representation of (ocaml_orm_error). *)
type ocaml_orm_error = int

(** C typedef alias. *)
type ocaml_orm_error_t = ocaml_orm_error

(**  Resolves an `ocaml_orm_error_t` status code to a static human-readable   string.
    @param err Input parameter.
    @return Operation result. *)
external ocaml_orm_error_to_string : int -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_error_to_string"

(**  Translates a raw `c-orm` integer status code into `ocaml_orm_error_t`.
    @param c_orm_rc Input parameter.
    @return Operation result. *)
external ocaml_orm_error_from_c_orm : int32 -> (int, int) result = "cdd_ocaml_nat_ocaml_orm_error_from_c_orm"

(**  Schedules a deterministic allocation failure on the `step`-th future   allocation (`<= 0` disables fault injection).
    @param step Input parameter.
    @return Operation result. *)
external ocaml_orm_test_set_fail_alloc_at : int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_test_set_fail_alloc_at"

(**  Resets custom fault-injection allocators and returns active live   allocation count.
    @param () Unit argument.
    @return Operation result. *)
external ocaml_orm_test_reset_alloc : unit -> (int64, int) result = "cdd_ocaml_nat_ocaml_orm_test_reset_alloc"

(**  Queries the static semantic version string of `ocaml-orm`.
    @param () Unit argument.
    @return Operation result. *)
external ocaml_orm_version : unit -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_version"

(**  Opaque database connection handle. *)
type ocaml_orm_db = external "cdd_ocaml_ocaml_orm_db"

(** Wraps a raw C pointer address into opaque handle (ocaml_orm_db).
    @param ptr Raw C pointer address (`0n` for NULL).
    @return Boxed opaque handle. *)
external ocaml_orm_db_of_ptr : nativeint -> ocaml_orm_db = "cdd_ocaml_ocaml_orm_db_of_ptr"

(** Extracts the raw C pointer address from opaque handle (ocaml_orm_db).
    @param h Opaque handle to inspect.
    @return Raw C pointer address (`0n` when closed/NULL). *)
external ocaml_orm_db_to_ptr : ocaml_orm_db -> nativeint = "cdd_ocaml_ocaml_orm_db_to_ptr"

(** Checks whether opaque handle (ocaml_orm_db) points to a live C object.
    @param h Opaque handle to inspect.
    @return True when live and non-null, false when closed. *)
external ocaml_orm_db_is_valid : ocaml_orm_db -> bool = "cdd_ocaml_ocaml_orm_db_is_valid"

(**  Typedef for opaque database connection handle. *)
type ocaml_orm_db_t = ocaml_orm_db

(**  Connects to any `c-orm` backend (`sqlite://`, `memory://`,   `postgres://`, `mysql://`, `odbc://`, `db2://`).
    @param url Input parameter.
    @return Operation result. *)
external ocaml_orm_connect : string -> (ocaml_orm_db, int) result = "cdd_ocaml_nat_ocaml_orm_connect"

(**  Closes a database connection handle idempotently.
    @param db Input parameter.
    @return Operation result. *)
external ocaml_orm_disconnect : ocaml_orm_db -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_disconnect"

(**  Checks whether a database handle is open and active.
    @param db Input parameter.
    @return Operation result. *)
external ocaml_orm_db_is_open : ocaml_orm_db -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_db_is_open"

(**  Executes one or more raw SQL statements returning no result rows.
    @param db Input parameter.
    @param sql Input parameter.
    @return Operation result. *)
external ocaml_orm_exec_raw : ocaml_orm_db -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_exec_raw"

(**  Retrieves the last auto-generated row identifier on `db`.
    @param db Input parameter.
    @return Operation result. *)
external ocaml_orm_last_insert_rowid : ocaml_orm_db -> (int64, int) result = "cdd_ocaml_nat_ocaml_orm_last_insert_rowid"

(**  Escapes a string literal according to the active driver's quoting   rules.
    @param db Input parameter.
    @param raw_str Input parameter.
    @return Operation result. *)
external ocaml_orm_escape_string : ocaml_orm_db -> string -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_escape_string"

(**  Retrieves the most recent driver diagnostic message on `db`.
    @param db Input parameter.
    @return Operation result. *)
external ocaml_orm_last_error : ocaml_orm_db -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_last_error"

(**  Retrieves the contextual error trace stack on `db`.
    @param db Input parameter.
    @return Operation result. *)
external ocaml_orm_last_trace : ocaml_orm_db -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_last_trace"

(**  Enables prepared-statement LRU caching on `db`.
    @param db Input parameter.
    @param max_entries Input parameter.
    @return Operation result. *)
external ocaml_orm_enable_stmt_cache : ocaml_orm_db -> int -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_enable_stmt_cache"

(**  Disables prepared-statement caching and evicts cached statements.
    @param db Input parameter.
    @return Operation result. *)
external ocaml_orm_disable_stmt_cache : ocaml_orm_db -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_disable_stmt_cache"

(**  Initializes and attaches a session-level identity map on `db`.
    @param db Input parameter.
    @return Operation result. *)
external ocaml_orm_session_enable_identity_map : ocaml_orm_db -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_session_enable_identity_map"

(**  Clears and resets any attached session identity map on `db`.
    @param db Input parameter.
    @return Operation result. *)
external ocaml_orm_session_sync : ocaml_orm_db -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_session_sync"

(**  Configures session UTC offset in minutes and optional IANA zone name.
    @param db Input parameter.
    @param offset_minutes Input parameter.
    @param tz_name Input parameter.
    @return Operation result. *)
external ocaml_orm_set_timezone : ocaml_orm_db -> int32 -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_set_timezone"

(**  Queries the configured session UTC offset and IANA zone name.
    @param db Input parameter.
    @return Operation result. *)
external ocaml_orm_get_timezone : ocaml_orm_db -> ((int32 * string), int) result = "cdd_ocaml_nat_ocaml_orm_get_timezone"

(**  Sets the slow-query logging threshold in milliseconds (`0` disables).
    @param db Input parameter.
    @param threshold_ms Input parameter.
    @return Operation result. *)
external ocaml_orm_set_slow_query_ms : ocaml_orm_db -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_set_slow_query_ms"

(**  Opaque thread- and Domain-safe connection pool handle. *)
type ocaml_orm_pool = external "cdd_ocaml_ocaml_orm_pool"

(** Wraps a raw C pointer address into opaque handle (ocaml_orm_pool).
    @param ptr Raw C pointer address (`0n` for NULL).
    @return Boxed opaque handle. *)
external ocaml_orm_pool_of_ptr : nativeint -> ocaml_orm_pool = "cdd_ocaml_ocaml_orm_pool_of_ptr"

(** Extracts the raw C pointer address from opaque handle (ocaml_orm_pool).
    @param h Opaque handle to inspect.
    @return Raw C pointer address (`0n` when closed/NULL). *)
external ocaml_orm_pool_to_ptr : ocaml_orm_pool -> nativeint = "cdd_ocaml_ocaml_orm_pool_to_ptr"

(** Checks whether opaque handle (ocaml_orm_pool) points to a live C object.
    @param h Opaque handle to inspect.
    @return True when live and non-null, false when closed. *)
external ocaml_orm_pool_is_valid : ocaml_orm_pool -> bool = "cdd_ocaml_ocaml_orm_pool_is_valid"

(**  Typedef for opaque connection pool handle. *)
type ocaml_orm_pool_t = ocaml_orm_pool

(**  Initializes a thread- and OCaml 5 `Domain`-safe connection pool.
    @param url Input parameter.
    @param min_conns Input parameter.
    @param max_conns Input parameter.
    @param timeout_ms Input parameter.
    @return Operation result. *)
external ocaml_orm_pool_create : string -> int32 -> int32 -> int32 -> (ocaml_orm_pool, int) result = "cdd_ocaml_nat_ocaml_orm_pool_create"

(**  Acquires an exclusive connection handle from `pool`.
    @param pool Input parameter.
    @return Operation result. *)
external ocaml_orm_pool_acquire : ocaml_orm_pool -> (ocaml_orm_db, int) result = "cdd_ocaml_nat_ocaml_orm_pool_acquire"

(**  Returns a previously acquired connection handle back to `pool`.
    @param pool Input parameter.
    @param db Input parameter.
    @return Operation result. *)
external ocaml_orm_pool_release : ocaml_orm_pool -> ocaml_orm_db -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_pool_release"

(** Foreign C struct binding. *)
type ocaml_orm_pool_stats = {
  active_conns : int64;  (**  Currently checked-out connections *)
  idle_conns : int64;  (**  Currently idle pooled connections *)
  max_conns : int64;  (**  Configured maximum connection capacity *)
  total_wait_ms : int64;  (**  Observed wait time in milliseconds *)
  slow_query_count : int64;  (**  Total slow queries logged *)
}

(** Queries host C `sizeof(struct ocaml_orm_pool_stats)` in bytes.
    @param () Unit argument.
    @return Size of `struct ocaml_orm_pool_stats` in bytes. *)
external sizeof_ocaml_orm_pool_stats : unit -> int = "cdd_ocaml_sizeof_ocaml_orm_pool_stats"

(** Queries host C `offsetof(struct ocaml_orm_pool_stats, active_conns)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `active_conns`. *)
external offsetof_ocaml_orm_pool_stats_active_conns : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_pool_stats_active_conns"

(** Queries host C `offsetof(struct ocaml_orm_pool_stats, idle_conns)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `idle_conns`. *)
external offsetof_ocaml_orm_pool_stats_idle_conns : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_pool_stats_idle_conns"

(** Queries host C `offsetof(struct ocaml_orm_pool_stats, max_conns)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `max_conns`. *)
external offsetof_ocaml_orm_pool_stats_max_conns : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_pool_stats_max_conns"

(** Queries host C `offsetof(struct ocaml_orm_pool_stats, total_wait_ms)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `total_wait_ms`. *)
external offsetof_ocaml_orm_pool_stats_total_wait_ms : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_pool_stats_total_wait_ms"

(** Queries host C `offsetof(struct ocaml_orm_pool_stats, slow_query_count)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `slow_query_count`. *)
external offsetof_ocaml_orm_pool_stats_slow_query_count : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_pool_stats_slow_query_count"

(**  Typedef for POD connection pool telemetry stats. *)
type ocaml_orm_pool_stats_t = ocaml_orm_pool_stats

(**  Captures live pool telemetry statistics.
    @param pool Input parameter.
    @return Operation result. *)
external ocaml_orm_pool_telemetry : ocaml_orm_pool -> (ocaml_orm_pool_stats, int) result = "cdd_ocaml_nat_ocaml_orm_pool_telemetry"

(**  Destroys a connection pool and closes all idle connections.
    @param pool Input parameter.
    @return Operation result. *)
external ocaml_orm_pool_destroy : ocaml_orm_pool -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_pool_destroy"

(**  Begins a database transaction on `db`.
    @param db Input parameter.
    @return Operation result. *)
external ocaml_orm_tx_begin : ocaml_orm_db -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_tx_begin"

(**  Commits the active database transaction on `db`.
    @param db Input parameter.
    @return Operation result. *)
external ocaml_orm_tx_commit : ocaml_orm_db -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_tx_commit"

(**  Rolls back the active database transaction on `db`.
    @param db Input parameter.
    @return Operation result. *)
external ocaml_orm_tx_rollback : ocaml_orm_db -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_tx_rollback"

(**  Creates a named savepoint within an active transaction.
    @param db Input parameter.
    @param name Input parameter.
    @return Operation result. *)
external ocaml_orm_tx_savepoint : ocaml_orm_db -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_tx_savepoint"

(**  Releases a named savepoint within an active transaction.
    @param db Input parameter.
    @param name Input parameter.
    @return Operation result. *)
external ocaml_orm_tx_release_savepoint : ocaml_orm_db -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_tx_release_savepoint"

(**  Rolls back to a named savepoint within an active transaction.
    @param db Input parameter.
    @param name Input parameter.
    @return Operation result. *)
external ocaml_orm_tx_rollback_to_savepoint : ocaml_orm_db -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_tx_rollback_to_savepoint"

(**  Opaque prepared or cached SQL statement handle. *)
type ocaml_orm_stmt = external "cdd_ocaml_ocaml_orm_stmt"

(** Wraps a raw C pointer address into opaque handle (ocaml_orm_stmt).
    @param ptr Raw C pointer address (`0n` for NULL).
    @return Boxed opaque handle. *)
external ocaml_orm_stmt_of_ptr : nativeint -> ocaml_orm_stmt = "cdd_ocaml_ocaml_orm_stmt_of_ptr"

(** Extracts the raw C pointer address from opaque handle (ocaml_orm_stmt).
    @param h Opaque handle to inspect.
    @return Raw C pointer address (`0n` when closed/NULL). *)
external ocaml_orm_stmt_to_ptr : ocaml_orm_stmt -> nativeint = "cdd_ocaml_ocaml_orm_stmt_to_ptr"

(** Checks whether opaque handle (ocaml_orm_stmt) points to a live C object.
    @param h Opaque handle to inspect.
    @return True when live and non-null, false when closed. *)
external ocaml_orm_stmt_is_valid : ocaml_orm_stmt -> bool = "cdd_ocaml_ocaml_orm_stmt_is_valid"

(**  Typedef for opaque SQL statement handle. *)
type ocaml_orm_stmt_t = ocaml_orm_stmt

(**  Prepares a parameterized SQL statement on `db`.
    @param db Input parameter.
    @param sql Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_prepare : ocaml_orm_db -> string -> (ocaml_orm_stmt, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_prepare"

(**  Prepares a SQL statement pulling from `db`'s LRU statement cache when   enabled.
    @param db Input parameter.
    @param sql Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_prepare_cached : ocaml_orm_db -> string -> (ocaml_orm_stmt, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_prepare_cached"

(**  Advances `stmt` by one row.
    @param stmt Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_step : ocaml_orm_stmt -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_step"

(**  Resets `stmt` for re-binding and re-execution.
    @param stmt Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_reset : ocaml_orm_stmt -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_reset"

(**  Finalizes (or returns to LRU cache) a prepared statement handle.
    @param stmt Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_finalize : ocaml_orm_stmt -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_finalize"

(**  Binds SQL `NULL` at 1-based parameter `idx`.
    @param stmt Input parameter.
    @param idx Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_bind_null : ocaml_orm_stmt -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_bind_null"

(**  Binds a boolean value at 1-based parameter `idx`.
    @param stmt Input parameter.
    @param idx Input parameter.
    @param val_ Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_bind_bool : ocaml_orm_stmt -> int32 -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_bind_bool"

(**  Binds a 32-bit signed integer at 1-based parameter `idx`.
    @param stmt Input parameter.
    @param idx Input parameter.
    @param val_ Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_bind_i32 : ocaml_orm_stmt -> int32 -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_bind_i32"

(**  Binds a 64-bit signed integer at 1-based parameter `idx`.
    @param stmt Input parameter.
    @param idx Input parameter.
    @param val_ Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_bind_i64 : ocaml_orm_stmt -> int32 -> int64 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_bind_i64"

(**  Binds an IEEE-754 double at 1-based parameter `idx`.
    @param stmt Input parameter.
    @param idx Input parameter.
    @param val_ Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_bind_f64 : ocaml_orm_stmt -> int32 -> float -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_bind_f64"

(**  Binds a UTF-8 string slice of explicit `len` bytes at 1-based `idx`.
    @param stmt Input parameter.
    @param idx Input parameter.
    @param text Input parameter.
    @param len Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_bind_text : ocaml_orm_stmt -> int32 -> string -> int -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_bind_text"

(**  Binds a binary byte buffer at 1-based parameter `idx`.
    @param stmt Input parameter.
    @param idx Input parameter.
    @param data Input parameter.
    @param len Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_bind_blob : ocaml_orm_stmt -> int32 -> bytes -> int -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_bind_blob"

(**  Marker byte alias mapped to zero-copy OCaml `Bigarray.Array1`. *)
type ocaml_orm_bigbytes_t = (int, Bigarray.int8_unsigned_elt, Bigarray.c_layout) Bigarray.Array1.t

(**  Binds an out-of-heap OCaml `Bigarray` byte buffer with zero copying at   1-based parameter `idx`.
    @param stmt Input parameter.
    @param idx Input parameter.
    @param data Input parameter.
    @param len Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_bind_bigblob : ocaml_orm_stmt -> int32 -> (int, Bigarray.int8_unsigned_elt, Bigarray.c_layout) Bigarray.Array1.t -> int -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_bind_bigblob"

(** Foreign C struct binding. *)
type ocaml_orm_decimal_pod = {
  limbs : int64 array;  (**  Little-endian 128-bit unsigned unscaled mantissa *)
  scale : int32;  (**  Fractional base-10 digits after radix point (0..38) *)
  sign : int32;  (**  0 for non-negative, 1 for negative *)
  is_nan : int32;  (**  Non-zero if NaN sentinel (rejected by SQL/COBOL) *)
}

(** Queries host C `sizeof(struct ocaml_orm_decimal_pod)` in bytes.
    @param () Unit argument.
    @return Size of `struct ocaml_orm_decimal_pod` in bytes. *)
external sizeof_ocaml_orm_decimal_pod : unit -> int = "cdd_ocaml_sizeof_ocaml_orm_decimal_pod"

(** Queries host C `offsetof(struct ocaml_orm_decimal_pod, limbs)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `limbs`. *)
external offsetof_ocaml_orm_decimal_pod_limbs : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_decimal_pod_limbs"

(** Queries host C `offsetof(struct ocaml_orm_decimal_pod, scale)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `scale`. *)
external offsetof_ocaml_orm_decimal_pod_scale : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_decimal_pod_scale"

(** Queries host C `offsetof(struct ocaml_orm_decimal_pod, sign)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `sign`. *)
external offsetof_ocaml_orm_decimal_pod_sign : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_decimal_pod_sign"

(** Queries host C `offsetof(struct ocaml_orm_decimal_pod, is_nan)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `is_nan`. *)
external offsetof_ocaml_orm_decimal_pod_is_nan : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_decimal_pod_is_nan"

(**  Typedef for POD 38-digit decimal value. *)
type ocaml_orm_decimal_pod_t = ocaml_orm_decimal_pod

(**  Binds an exact 38-digit decimal value at 1-based parameter `idx`.
    @param stmt Input parameter.
    @param idx Input parameter.
    @param dec Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_bind_decimal : ocaml_orm_stmt -> int32 -> ocaml_orm_decimal_pod -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_bind_decimal"

(**  Queries the number of result columns on `stmt`.
    @param stmt Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_col_count : ocaml_orm_stmt -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_col_count"

(**  Queries the 0-based result column name on `stmt`.
    @param stmt Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_col_name : ocaml_orm_stmt -> int32 -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_col_name"

(**  Checks whether 0-based result column `col_idx` is SQL `NULL`.
    @param stmt Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_col_is_null : ocaml_orm_stmt -> int32 -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_col_is_null"

(**  Reads a boolean value from 0-based column `col_idx`.
    @param stmt Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_col_bool : ocaml_orm_stmt -> int32 -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_col_bool"

(**  Reads a 32-bit signed integer from 0-based column `col_idx`.
    @param stmt Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_col_i32 : ocaml_orm_stmt -> int32 -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_col_i32"

(**  Reads a 64-bit signed integer from 0-based column `col_idx`.
    @param stmt Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_col_i64 : ocaml_orm_stmt -> int32 -> (int64, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_col_i64"

(**  Reads an IEEE-754 double from 0-based column `col_idx`.
    @param stmt Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_col_f64 : ocaml_orm_stmt -> int32 -> (float, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_col_f64"

(**  Reads a UTF-8 text column at 0-based `col_idx`.
    @param stmt Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_col_text : ocaml_orm_stmt -> int32 -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_col_text"

(**  Reads a binary BLOB column at 0-based `col_idx` into a heap byte   buffer.
    @param stmt Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_col_blob : ocaml_orm_stmt -> int32 -> (bytes, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_col_blob"

(**  Queries the byte length of a BLOB column at 0-based `col_idx` and   copies it directly into a caller-allocated `Bigarray` buffer when `cap`   suffices.
    @param stmt Input parameter.
    @param col_idx Input parameter.
    @param dst Input parameter.
    @param cap Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_col_bigblob_into : ocaml_orm_stmt -> int32 -> (int, Bigarray.int8_unsigned_elt, Bigarray.c_layout) Bigarray.Array1.t -> int -> (int, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_col_bigblob_into"

(**  Reads an exact 38-digit decimal from 0-based column `col_idx`.
    @param stmt Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_stmt_col_decimal : ocaml_orm_stmt -> int32 -> (ocaml_orm_decimal_pod, int) result = "cdd_ocaml_nat_ocaml_orm_stmt_col_decimal"

(**  Opaque dynamic ORM table and relation metadata handle. *)
type ocaml_orm_schema = external "cdd_ocaml_ocaml_orm_schema"

(** Wraps a raw C pointer address into opaque handle (ocaml_orm_schema).
    @param ptr Raw C pointer address (`0n` for NULL).
    @return Boxed opaque handle. *)
external ocaml_orm_schema_of_ptr : nativeint -> ocaml_orm_schema = "cdd_ocaml_ocaml_orm_schema_of_ptr"

(** Extracts the raw C pointer address from opaque handle (ocaml_orm_schema).
    @param h Opaque handle to inspect.
    @return Raw C pointer address (`0n` when closed/NULL). *)
external ocaml_orm_schema_to_ptr : ocaml_orm_schema -> nativeint = "cdd_ocaml_ocaml_orm_schema_to_ptr"

(** Checks whether opaque handle (ocaml_orm_schema) points to a live C object.
    @param h Opaque handle to inspect.
    @return True when live and non-null, false when closed. *)
external ocaml_orm_schema_is_valid : ocaml_orm_schema -> bool = "cdd_ocaml_ocaml_orm_schema_is_valid"

(**  Typedef for opaque ORM schema handle. *)
type ocaml_orm_schema_t = ocaml_orm_schema

(**  Allocates a mutable ORM table schema builder for `table_name`.
    @param table_name Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_new : string -> (ocaml_orm_schema, int) result = "cdd_ocaml_nat_ocaml_orm_schema_new"

(** C enumeration constants. *)
module Ocaml_orm_col_type = struct
  (** Enumerator (OCAML_ORM_COL_NULL). *)
  let ocaml_orm_col_null = 0

  (** Enumerator (OCAML_ORM_COL_BOOL). *)
  let ocaml_orm_col_bool = 1

  (** Enumerator (OCAML_ORM_COL_INT32). *)
  let ocaml_orm_col_int32 = 2

  (** Enumerator (OCAML_ORM_COL_INT64). *)
  let ocaml_orm_col_int64 = 3

  (** Enumerator (OCAML_ORM_COL_FLOAT64). *)
  let ocaml_orm_col_float64 = 4

  (** Enumerator (OCAML_ORM_COL_TEXT). *)
  let ocaml_orm_col_text = 5

  (** Enumerator (OCAML_ORM_COL_BLOB). *)
  let ocaml_orm_col_blob = 6

  (** Enumerator (OCAML_ORM_COL_DECIMAL). *)
  let ocaml_orm_col_decimal = 7
end

(** Integer representation of (ocaml_orm_col_type). *)
type ocaml_orm_col_type = int

(** C typedef alias. *)
type ocaml_orm_col_type_t = ocaml_orm_col_type

(**  Appends a typed column definition to an unsealed `schema`.
    @param schema Input parameter.
    @param col_name Input parameter.
    @param col_type Input parameter.
    @param is_pk Input parameter.
    @param is_auto_inc Input parameter.
    @param is_nullable Input parameter.
    @param precision Input parameter.
    @param scale Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_add_col : ocaml_orm_schema -> string -> int -> int32 -> int32 -> int32 -> int32 -> int32 -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_schema_add_col_byte" "cdd_ocaml_nat_ocaml_orm_schema_add_col"

(**  Designates `col_idx` as the optimistic concurrency version column.
    @param schema Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_set_version_col : ocaml_orm_schema -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_set_version_col"

(** C enumeration constants. *)
module Ocaml_orm_rel_kind = struct
  (** Enumerator (OCAML_ORM_REL_ONE_TO_ONE). *)
  let ocaml_orm_rel_one_to_one = 0

  (** Enumerator (OCAML_ORM_REL_BELONGS_TO). *)
  let ocaml_orm_rel_belongs_to = 1

  (** Enumerator (OCAML_ORM_REL_ONE_TO_MANY). *)
  let ocaml_orm_rel_one_to_many = 2

  (** Enumerator (OCAML_ORM_REL_MANY_TO_MANY). *)
  let ocaml_orm_rel_many_to_many = 3

  (** Enumerator (OCAML_ORM_REL_HAS_MANY_THROUGH). *)
  let ocaml_orm_rel_has_many_through = 4
end

(** Integer representation of (ocaml_orm_rel_kind). *)
type ocaml_orm_rel_kind = int

(** C typedef alias. *)
type ocaml_orm_rel_kind_t = ocaml_orm_rel_kind

(**  Registers a relationship descriptor on an unsealed `schema`.
    @param schema Input parameter.
    @param rel_name Input parameter.
    @param rel_kind Input parameter.
    @param target_schema Input parameter.
    @param local_col Input parameter.
    @param foreign_col Input parameter.
    @param through_table Input parameter.
    @param join_local_col Input parameter.
    @param join_foreign_col Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_add_relation : ocaml_orm_schema -> string -> int -> ocaml_orm_schema -> string -> string -> string -> string -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_add_relation_byte" "cdd_ocaml_nat_ocaml_orm_schema_add_relation"

(**  Seals `schema`, computing aligned C struct offsets and query   templates.
    @param schema Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_seal : ocaml_orm_schema -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_seal"

(**  Frees a schema handle and all owned metadata strings/templates.
    @param schema Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_free : ocaml_orm_schema -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_free"

(**  Opaque contiguous row buffer handle for single and batch CRUD. *)
type ocaml_orm_row_buf = external "cdd_ocaml_ocaml_orm_row_buf"

(** Wraps a raw C pointer address into opaque handle (ocaml_orm_row_buf).
    @param ptr Raw C pointer address (`0n` for NULL).
    @return Boxed opaque handle. *)
external ocaml_orm_row_buf_of_ptr : nativeint -> ocaml_orm_row_buf = "cdd_ocaml_ocaml_orm_row_buf_of_ptr"

(** Extracts the raw C pointer address from opaque handle (ocaml_orm_row_buf).
    @param h Opaque handle to inspect.
    @return Raw C pointer address (`0n` when closed/NULL). *)
external ocaml_orm_row_buf_to_ptr : ocaml_orm_row_buf -> nativeint = "cdd_ocaml_ocaml_orm_row_buf_to_ptr"

(** Checks whether opaque handle (ocaml_orm_row_buf) points to a live C object.
    @param h Opaque handle to inspect.
    @return True when live and non-null, false when closed. *)
external ocaml_orm_row_buf_is_valid : ocaml_orm_row_buf -> bool = "cdd_ocaml_ocaml_orm_row_buf_is_valid"

(**  Typedef for opaque row buffer handle. *)
type ocaml_orm_row_buf_t = ocaml_orm_row_buf

(**  Allocates a contiguous `c-orm` row buffer for `row_count` records of   sealed `schema`.
    @param schema Input parameter.
    @param row_count Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_new : ocaml_orm_schema -> int -> (ocaml_orm_row_buf, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_new"

(**  Queries the active row count stored inside `buf`.
    @param buf Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_count : ocaml_orm_row_buf -> (int, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_count"

(**  Frees a row buffer and all nested column/relation heap allocations.
    @param buf Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_free : ocaml_orm_row_buf -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_free"

(**  Marks `(row_idx, col_idx)` as SQL `NULL` inside `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_set_null : ocaml_orm_row_buf -> int -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_set_null"

(**  Sets boolean column `col_idx` on `row_idx` inside `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @param val_ Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_set_bool : ocaml_orm_row_buf -> int -> int32 -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_set_bool"

(**  Sets 32-bit integer column `col_idx` on `row_idx` inside `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @param val_ Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_set_i32 : ocaml_orm_row_buf -> int -> int32 -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_set_i32"

(**  Sets 64-bit integer column `col_idx` on `row_idx` inside `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @param val_ Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_set_i64 : ocaml_orm_row_buf -> int -> int32 -> int64 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_set_i64"

(**  Sets double-precision column `col_idx` on `row_idx` inside `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @param val_ Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_set_f64 : ocaml_orm_row_buf -> int -> int32 -> float -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_set_f64"

(**  Sets UTF-8 text column `col_idx` on `row_idx` inside `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @param text Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_set_text : ocaml_orm_row_buf -> int -> int32 -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_set_text"

(**  Sets binary BLOB column `col_idx` on `row_idx` inside `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @param data Input parameter.
    @param len Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_set_blob : ocaml_orm_row_buf -> int -> int32 -> bytes -> int -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_set_blob"

(**  Sets exact 38-digit decimal column `col_idx` on `row_idx` inside   `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @param dec Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_set_decimal : ocaml_orm_row_buf -> int -> int32 -> ocaml_orm_decimal_pod -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_set_decimal"

(**  Checks whether `(row_idx, col_idx)` is SQL `NULL` inside `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_is_null : ocaml_orm_row_buf -> int -> int32 -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_is_null"

(**  Reads boolean column `col_idx` from `row_idx` inside `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_get_bool : ocaml_orm_row_buf -> int -> int32 -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_get_bool"

(**  Reads 32-bit integer column `col_idx` from `row_idx` inside `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_get_i32 : ocaml_orm_row_buf -> int -> int32 -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_get_i32"

(**  Reads 64-bit integer column `col_idx` from `row_idx` inside `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_get_i64 : ocaml_orm_row_buf -> int -> int32 -> (int64, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_get_i64"

(**  Reads double-precision column `col_idx` from `row_idx` inside `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_get_f64 : ocaml_orm_row_buf -> int -> int32 -> (float, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_get_f64"

(**  Reads UTF-8 text column `col_idx` from `row_idx` inside `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_get_text : ocaml_orm_row_buf -> int -> int32 -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_get_text"

(**  Reads binary BLOB column `col_idx` from `row_idx` inside `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_get_blob : ocaml_orm_row_buf -> int -> int32 -> (bytes, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_get_blob"

(**  Reads exact 38-digit decimal column `col_idx` from `row_idx` inside   `buf`.
    @param buf Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_row_buf_get_decimal : ocaml_orm_row_buf -> int -> int32 -> (ocaml_orm_decimal_pod, int) result = "cdd_ocaml_nat_ocaml_orm_row_buf_get_decimal"

(** C enumeration constants. *)
module Ocaml_orm_dialect = struct
  (** Enumerator (OCAML_ORM_DIALECT_SQLITE). *)
  let ocaml_orm_dialect_sqlite = 0

  (** Enumerator (OCAML_ORM_DIALECT_POSTGRES). *)
  let ocaml_orm_dialect_postgres = 1

  (** Enumerator (OCAML_ORM_DIALECT_MYSQL). *)
  let ocaml_orm_dialect_mysql = 2

  (** Enumerator (OCAML_ORM_DIALECT_DB2). *)
  let ocaml_orm_dialect_db2 = 3

  (** Enumerator (OCAML_ORM_DIALECT_ODBC). *)
  let ocaml_orm_dialect_odbc = 4

  (** Enumerator (OCAML_ORM_DIALECT_MEMORY). *)
  let ocaml_orm_dialect_memory = 5
end

(** Integer representation of (ocaml_orm_dialect). *)
type ocaml_orm_dialect = int

(** C typedef alias. *)
type ocaml_orm_dialect_t = ocaml_orm_dialect

(**  Emits dialect-specific `CREATE TABLE` DDL SQL for `schema`.
    @param schema Input parameter.
    @param dialect Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_emit_create_table_sql : ocaml_orm_schema -> int -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_schema_emit_create_table_sql"

(**  Creates the table described by `schema` on `db` (`IF NOT EXISTS` when   supported).
    @param db Input parameter.
    @param schema Input parameter.
    @param dialect Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_create_table : ocaml_orm_db -> ocaml_orm_schema -> int -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_create_table"

(**  Validates row `0` in `row_buf` against `schema` NOT NULL and precision   rules.
    @param schema Input parameter.
    @param row_buf Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_validate : ocaml_orm_schema -> ocaml_orm_row_buf -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_validate"

(**  Inserts row `0` of `row_buf` into `db` via `c_orm_insert`.
    @param db Input parameter.
    @param schema Input parameter.
    @param row_buf Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_insert : ocaml_orm_db -> ocaml_orm_schema -> ocaml_orm_row_buf -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_insert"

(**  Inserts all rows of `batch_buf` in bulk via `c_orm_insert_batch`.
    @param db Input parameter.
    @param schema Input parameter.
    @param batch_buf Input parameter.
    @param chunk_size Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_insert_batch : ocaml_orm_db -> ocaml_orm_schema -> ocaml_orm_row_buf -> int -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_insert_batch"

(**  Saves row `0` of `row_buf` via `c_orm_save`.
    @param db Input parameter.
    @param schema Input parameter.
    @param row_buf Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_save : ocaml_orm_db -> ocaml_orm_schema -> ocaml_orm_row_buf -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_save"

(**  Upserts row `0` of `row_buf` via `c_orm_upsert`.
    @param db Input parameter.
    @param schema Input parameter.
    @param row_buf Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_upsert : ocaml_orm_db -> ocaml_orm_schema -> ocaml_orm_row_buf -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_upsert"

(**  Upserts all rows of `batch_buf` in bulk via `c_orm_upsert_batch`.
    @param db Input parameter.
    @param schema Input parameter.
    @param batch_buf Input parameter.
    @param chunk_size Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_upsert_batch : ocaml_orm_db -> ocaml_orm_schema -> ocaml_orm_row_buf -> int -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_upsert_batch"

(**  Fetches a single record by 32-bit integer primary key.
    @param db Input parameter.
    @param schema Input parameter.
    @param pk Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_find_by_i32 : ocaml_orm_db -> ocaml_orm_schema -> int32 -> (ocaml_orm_row_buf, int) result = "cdd_ocaml_nat_ocaml_orm_schema_find_by_i32"

(**  Fetches a single record by UTF-8 string primary key.
    @param db Input parameter.
    @param schema Input parameter.
    @param pk Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_find_by_str : ocaml_orm_db -> ocaml_orm_schema -> string -> (ocaml_orm_row_buf, int) result = "cdd_ocaml_nat_ocaml_orm_schema_find_by_str"

(**  Fetches a single record by exact 38-digit decimal primary key.
    @param db Input parameter.
    @param schema Input parameter.
    @param pk Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_find_by_decimal : ocaml_orm_db -> ocaml_orm_schema -> ocaml_orm_decimal_pod -> (ocaml_orm_row_buf, int) result = "cdd_ocaml_nat_ocaml_orm_schema_find_by_decimal"

(**  Fetches a single record matching all PK columns set on row `0` of   `key_buf` via `c_orm_find_by_composite_key`.
    @param db Input parameter.
    @param schema Input parameter.
    @param key_buf Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_find_by_composite : ocaml_orm_db -> ocaml_orm_schema -> ocaml_orm_row_buf -> (ocaml_orm_row_buf, int) result = "cdd_ocaml_nat_ocaml_orm_schema_find_by_composite"

(**  Fetches and locks (`FOR UPDATE`) a record by 32-bit integer PK.
    @param db Input parameter.
    @param schema Input parameter.
    @param pk Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_find_for_update_i32 : ocaml_orm_db -> ocaml_orm_schema -> int32 -> (ocaml_orm_row_buf, int) result = "cdd_ocaml_nat_ocaml_orm_schema_find_for_update_i32"

(**  Fetches and locks (`FOR UPDATE`) a record by string PK.
    @param db Input parameter.
    @param schema Input parameter.
    @param pk Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_find_for_update_str : ocaml_orm_db -> ocaml_orm_schema -> string -> (ocaml_orm_row_buf, int) result = "cdd_ocaml_nat_ocaml_orm_schema_find_for_update_str"

(**  Checks whether a record with 32-bit integer `pk` exists.
    @param db Input parameter.
    @param schema Input parameter.
    @param pk Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_exists_i32 : ocaml_orm_db -> ocaml_orm_schema -> int32 -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_schema_exists_i32"

(**  Checks whether a record with string `pk` exists.
    @param db Input parameter.
    @param schema Input parameter.
    @param pk Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_exists_str : ocaml_orm_db -> ocaml_orm_schema -> string -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_schema_exists_str"

(**  Fetches all records of `schema` into a multi-row buffer.
    @param db Input parameter.
    @param schema Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_find_all : ocaml_orm_db -> ocaml_orm_schema -> (ocaml_orm_row_buf, int) result = "cdd_ocaml_nat_ocaml_orm_schema_find_all"

(**  Opaque streaming chunked batch iterator handle. *)
type ocaml_orm_iter = external "cdd_ocaml_ocaml_orm_iter"

(** Wraps a raw C pointer address into opaque handle (ocaml_orm_iter).
    @param ptr Raw C pointer address (`0n` for NULL).
    @return Boxed opaque handle. *)
external ocaml_orm_iter_of_ptr : nativeint -> ocaml_orm_iter = "cdd_ocaml_ocaml_orm_iter_of_ptr"

(** Extracts the raw C pointer address from opaque handle (ocaml_orm_iter).
    @param h Opaque handle to inspect.
    @return Raw C pointer address (`0n` when closed/NULL). *)
external ocaml_orm_iter_to_ptr : ocaml_orm_iter -> nativeint = "cdd_ocaml_ocaml_orm_iter_to_ptr"

(** Checks whether opaque handle (ocaml_orm_iter) points to a live C object.
    @param h Opaque handle to inspect.
    @return True when live and non-null, false when closed. *)
external ocaml_orm_iter_is_valid : ocaml_orm_iter -> bool = "cdd_ocaml_ocaml_orm_iter_is_valid"

(**  Typedef for opaque batch iterator handle. *)
type ocaml_orm_iter_t = ocaml_orm_iter

(**  Opens a streaming chunked batch iterator (`c_orm_find_batch_init`) for   `schema`.
    @param db Input parameter.
    @param schema Input parameter.
    @param custom_sql Input parameter.
    @param chunk_size Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_iter_open : ocaml_orm_db -> ocaml_orm_schema -> string -> int -> (ocaml_orm_iter, int) result = "cdd_ocaml_nat_ocaml_orm_schema_iter_open"

(**  Fetches the next chunk of rows from `iter`.
    @param iter Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_iter_next : ocaml_orm_iter -> ((ocaml_orm_row_buf * int), int) result = "cdd_ocaml_nat_ocaml_orm_schema_iter_next"

(**  Closes and releases a streaming batch iterator handle.
    @param iter Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_iter_close : ocaml_orm_iter -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_iter_close"

(**  Updates row `0` of `row_buf` by primary key via `c_orm_update`.
    @param db Input parameter.
    @param schema Input parameter.
    @param row_buf Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_update : ocaml_orm_db -> ocaml_orm_schema -> ocaml_orm_row_buf -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_update"

(**  Partially updates only the comma-separated `cols_csv` columns of row   `0` via `c_orm_update_partial`.
    @param db Input parameter.
    @param schema Input parameter.
    @param row_buf Input parameter.
    @param cols_csv Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_update_partial : ocaml_orm_db -> ocaml_orm_schema -> ocaml_orm_row_buf -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_update_partial"

(**  Updates row `0` of `row_buf` using optimistic version-column checking   via `c_orm_update_optimistic`.
    @param db Input parameter.
    @param schema Input parameter.
    @param row_buf Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_update_optimistic : ocaml_orm_db -> ocaml_orm_schema -> ocaml_orm_row_buf -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_update_optimistic"

(**  Updates all rows in `batch_buf` in bulk via `c_orm_update_batch`.
    @param db Input parameter.
    @param schema Input parameter.
    @param batch_buf Input parameter.
    @param chunk_size Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_update_batch : ocaml_orm_db -> ocaml_orm_schema -> ocaml_orm_row_buf -> int -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_update_batch"

(**  Updates a record by composite primary key via   `c_orm_update_by_composite_key`.
    @param db Input parameter.
    @param schema Input parameter.
    @param row_buf Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_update_by_composite : ocaml_orm_db -> ocaml_orm_schema -> ocaml_orm_row_buf -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_update_by_composite"

(**  Deletes a record by 32-bit integer primary key.
    @param db Input parameter.
    @param schema Input parameter.
    @param pk Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_delete_by_i32 : ocaml_orm_db -> ocaml_orm_schema -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_delete_by_i32"

(**  Deletes a record by string primary key.
    @param db Input parameter.
    @param schema Input parameter.
    @param pk Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_delete_by_str : ocaml_orm_db -> ocaml_orm_schema -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_delete_by_str"

(**  Deletes a record matching composite PK columns on row `0` of   `key_buf`.
    @param db Input parameter.
    @param schema Input parameter.
    @param key_buf Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_delete_by_composite : ocaml_orm_db -> ocaml_orm_schema -> ocaml_orm_row_buf -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_delete_by_composite"

(**  Deletes all records matching PKs in `batch_buf` via   `c_orm_delete_batch`.
    @param db Input parameter.
    @param schema Input parameter.
    @param batch_buf Input parameter.
    @param chunk_size Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_delete_batch : ocaml_orm_db -> ocaml_orm_schema -> ocaml_orm_row_buf -> int -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_delete_batch"

(**  Deletes all rows from `schema`'s table via `c_orm_delete_all`.
    @param db Input parameter.
    @param schema Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_delete_all : ocaml_orm_db -> ocaml_orm_schema -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_schema_delete_all"

(**  Fetches parent record `pk` and eagerly loads `rel_name` children into   `out_children_buf`.
    @param db Input parameter.
    @param schema Input parameter.
    @param pk Input parameter.
    @param rel_name Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_find_with_relation_i32 : ocaml_orm_db -> ocaml_orm_schema -> int32 -> string -> ((ocaml_orm_row_buf * ocaml_orm_row_buf), int) result = "cdd_ocaml_nat_ocaml_orm_schema_find_with_relation_i32"

(**  Lazily loads a paginated slice of `rel_name` related rows for parent   row `0` in `parent_buf`.
    @param db Input parameter.
    @param schema Input parameter.
    @param parent_buf Input parameter.
    @param rel_name Input parameter.
    @param limit Input parameter.
    @param offset Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_lazy_load_paginated : ocaml_orm_db -> ocaml_orm_schema -> ocaml_orm_row_buf -> string -> int -> int -> (ocaml_orm_row_buf, int) result = "cdd_ocaml_nat_ocaml_orm_schema_lazy_load_paginated_byte" "cdd_ocaml_nat_ocaml_orm_schema_lazy_load_paginated"

(**  Serializes row `row_idx` of `row_buf` to JSON via `c_orm_to_json`.
    @param schema Input parameter.
    @param row_buf Input parameter.
    @param row_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_to_json : ocaml_orm_schema -> ocaml_orm_row_buf -> int -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_schema_to_json"

(**  Deserializes a JSON object string into a 1-row buffer via   `c_orm_from_json`.
    @param schema Input parameter.
    @param json_str Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_from_json : ocaml_orm_schema -> string -> (ocaml_orm_row_buf, int) result = "cdd_ocaml_nat_ocaml_orm_schema_from_json"

(**  Opaque dynamic schema-less result-set handle. *)
type ocaml_orm_rs = external "cdd_ocaml_ocaml_orm_rs"

(** Wraps a raw C pointer address into opaque handle (ocaml_orm_rs).
    @param ptr Raw C pointer address (`0n` for NULL).
    @return Boxed opaque handle. *)
external ocaml_orm_rs_of_ptr : nativeint -> ocaml_orm_rs = "cdd_ocaml_ocaml_orm_rs_of_ptr"

(** Extracts the raw C pointer address from opaque handle (ocaml_orm_rs).
    @param h Opaque handle to inspect.
    @return Raw C pointer address (`0n` when closed/NULL). *)
external ocaml_orm_rs_to_ptr : ocaml_orm_rs -> nativeint = "cdd_ocaml_ocaml_orm_rs_to_ptr"

(** Checks whether opaque handle (ocaml_orm_rs) points to a live C object.
    @param h Opaque handle to inspect.
    @return True when live and non-null, false when closed. *)
external ocaml_orm_rs_is_valid : ocaml_orm_rs -> bool = "cdd_ocaml_ocaml_orm_rs_is_valid"

(**  Typedef for opaque dynamic result-set handle. *)
type ocaml_orm_rs_t = ocaml_orm_rs

(**  Executes an arbitrary SQL SELECT query into a dynamic schema-less   result set (`c_orm_find_all_abstract`).
    @param db Input parameter.
    @param sql Input parameter.
    @return Operation result. *)
external ocaml_orm_query_abstract : ocaml_orm_db -> string -> (ocaml_orm_rs, int) result = "cdd_ocaml_nat_ocaml_orm_query_abstract"

(**  Queries the number of rows in dynamic result set `rs`.
    @param rs Input parameter.
    @return Operation result. *)
external ocaml_orm_rs_row_count : ocaml_orm_rs -> (int, int) result = "cdd_ocaml_nat_ocaml_orm_rs_row_count"

(**  Queries the number of columns on row `row_idx` (or `0` when non-empty)   in `rs`.
    @param rs Input parameter.
    @param row_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_rs_col_count : ocaml_orm_rs -> int -> (int, int) result = "cdd_ocaml_nat_ocaml_orm_rs_col_count"

(**  Queries the column name at `(row_idx, col_idx)` in `rs`.
    @param rs Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_rs_col_name : ocaml_orm_rs -> int -> int -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_rs_col_name"

(**  Queries the variant column type at `(row_idx, col_idx)` in `rs`.
    @param rs Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_rs_col_type : ocaml_orm_rs -> int -> int -> (int, int) result = "cdd_ocaml_nat_ocaml_orm_rs_col_type"

(**  Checks whether `(row_idx, col_idx)` is `NULL` in `rs`.
    @param rs Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_rs_is_null : ocaml_orm_rs -> int -> int -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_rs_is_null"

(**  Reads boolean value at `(row_idx, col_idx)` in `rs`.
    @param rs Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_rs_get_bool : ocaml_orm_rs -> int -> int -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_rs_get_bool"

(**  Reads 32-bit integer value at `(row_idx, col_idx)` in `rs`.
    @param rs Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_rs_get_i32 : ocaml_orm_rs -> int -> int -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_rs_get_i32"

(**  Reads 64-bit integer value at `(row_idx, col_idx)` in `rs`.
    @param rs Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_rs_get_i64 : ocaml_orm_rs -> int -> int -> (int64, int) result = "cdd_ocaml_nat_ocaml_orm_rs_get_i64"

(**  Reads double value at `(row_idx, col_idx)` in `rs`.
    @param rs Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_rs_get_f64 : ocaml_orm_rs -> int -> int -> (float, int) result = "cdd_ocaml_nat_ocaml_orm_rs_get_f64"

(**  Reads UTF-8 string value at `(row_idx, col_idx)` in `rs`.
    @param rs Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_rs_get_text : ocaml_orm_rs -> int -> int -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_rs_get_text"

(**  Reads binary BLOB value at `(row_idx, col_idx)` in `rs`.
    @param rs Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_rs_get_blob : ocaml_orm_rs -> int -> int -> (bytes, int) result = "cdd_ocaml_nat_ocaml_orm_rs_get_blob"

(**  Reads exact 38-digit decimal value at `(row_idx, col_idx)` in `rs`.
    @param rs Input parameter.
    @param row_idx Input parameter.
    @param col_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_rs_get_decimal : ocaml_orm_rs -> int -> int -> (ocaml_orm_decimal_pod, int) result = "cdd_ocaml_nat_ocaml_orm_rs_get_decimal"

(**  Serializes dynamic result set `rs` to a JSON array string.
    @param rs Input parameter.
    @return Operation result. *)
external ocaml_orm_rs_to_json : ocaml_orm_rs -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_rs_to_json"

(**  Deserializes a JSON object or single-row payload into a 1-row dynamic   result set.
    @param json_str Input parameter.
    @return Operation result. *)
external ocaml_orm_rs_from_json : string -> (ocaml_orm_rs, int) result = "cdd_ocaml_nat_ocaml_orm_rs_from_json"

(**  Frees a dynamic result-set handle.
    @param rs Input parameter.
    @return Operation result. *)
external ocaml_orm_rs_free : ocaml_orm_rs -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_rs_free"

(**  Opaque arena-backed fluent SQL AST query handle. *)
type ocaml_orm_ast = external "cdd_ocaml_ocaml_orm_ast"

(** Wraps a raw C pointer address into opaque handle (ocaml_orm_ast).
    @param ptr Raw C pointer address (`0n` for NULL).
    @return Boxed opaque handle. *)
external ocaml_orm_ast_of_ptr : nativeint -> ocaml_orm_ast = "cdd_ocaml_ocaml_orm_ast_of_ptr"

(** Extracts the raw C pointer address from opaque handle (ocaml_orm_ast).
    @param h Opaque handle to inspect.
    @return Raw C pointer address (`0n` when closed/NULL). *)
external ocaml_orm_ast_to_ptr : ocaml_orm_ast -> nativeint = "cdd_ocaml_ocaml_orm_ast_to_ptr"

(** Checks whether opaque handle (ocaml_orm_ast) points to a live C object.
    @param h Opaque handle to inspect.
    @return True when live and non-null, false when closed. *)
external ocaml_orm_ast_is_valid : ocaml_orm_ast -> bool = "cdd_ocaml_ocaml_orm_ast_is_valid"

(**  Typedef for opaque SQL AST handle. *)
type ocaml_orm_ast_t = ocaml_orm_ast

(**  Creates a new `SELECT` AST query builder for `table_name`.
    @param table_name Input parameter.
    @param alias Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_new_select : string -> string -> (ocaml_orm_ast, int) result = "cdd_ocaml_nat_ocaml_orm_ast_new_select"

(**  Creates a new `INSERT INTO` AST query builder for `table_name`.
    @param table_name Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_new_insert : string -> (ocaml_orm_ast, int) result = "cdd_ocaml_nat_ocaml_orm_ast_new_insert"

(**  Creates a new `UPDATE` AST query builder for `table_name`.
    @param table_name Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_new_update : string -> (ocaml_orm_ast, int) result = "cdd_ocaml_nat_ocaml_orm_ast_new_update"

(**  Creates a new `DELETE FROM` AST query builder for `table_name`.
    @param table_name Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_new_delete : string -> (ocaml_orm_ast, int) result = "cdd_ocaml_nat_ocaml_orm_ast_new_delete"

(**  Creates an upsert (`ON CONFLICT` / `ON DUPLICATE KEY` / `MERGE INTO`)   AST builder for sealed `schema`.
    @param schema Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_new_upsert : ocaml_orm_schema -> (ocaml_orm_ast, int) result = "cdd_ocaml_nat_ocaml_orm_ast_new_upsert"

(**  Enables `SELECT DISTINCT` on `ast`.
    @param ast Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_set_distinct : ocaml_orm_ast -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_set_distinct"

(**  Sets or appends projection column(s) on `ast`.
    @param ast Input parameter.
    @param col_expr Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_add_column : ocaml_orm_ast -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_add_column"

(**  Appends an aggregate or scalar SQL function projection `FUNC(arg) AS   alias`.
    @param ast Input parameter.
    @param func_name Input parameter.
    @param arg_expr Input parameter.
    @param alias Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_add_func_col : ocaml_orm_ast -> string -> string -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_add_func_col"

(**  Appends a `CAST(col AS target_type)` projection column on `ast`.
    @param ast Input parameter.
    @param col_expr Input parameter.
    @param target_type Input parameter.
    @param alias Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_add_cast_col : ocaml_orm_ast -> string -> string -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_add_cast_col"

(**  Appends a window function `FUNC OVER (PARTITION BY ... ORDER BY ...)`   projection column on `ast`.
    @param ast Input parameter.
    @param func_expr Input parameter.
    @param partition_by Input parameter.
    @param order_by Input parameter.
    @param alias Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_add_window_col : ocaml_orm_ast -> string -> string -> string -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_add_window_col"

(**  Adds a comparison predicate (`=`, `!=`, `<`, `<=`, `>`, `>=`, `LIKE`)   with a string or unquoted literal operand, combined via `AND` (`is_or == 0`)   or `OR` (`is_or != 0`).
    @param ast Input parameter.
    @param is_or Input parameter.
    @param col Input parameter.
    @param op_str Input parameter.
    @param val_str Input parameter.
    @param is_string_lit Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_where_cmp : ocaml_orm_ast -> int32 -> string -> string -> string -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_where_cmp_byte" "cdd_ocaml_nat_ocaml_orm_ast_where_cmp"

(**  Adds an exact decimal comparison predicate on `ast`.
    @param ast Input parameter.
    @param is_or Input parameter.
    @param col Input parameter.
    @param op_str Input parameter.
    @param dec Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_where_cmp_decimal : ocaml_orm_ast -> int32 -> string -> string -> ocaml_orm_decimal_pod -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_where_cmp_decimal"

(**  Adds a `col BETWEEN low AND high` 64-bit integer predicate on `ast`.
    @param ast Input parameter.
    @param is_or Input parameter.
    @param col Input parameter.
    @param low Input parameter.
    @param high Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_where_between_i64 : ocaml_orm_ast -> int32 -> string -> int64 -> int64 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_where_between_i64"

(**  Adds `col IS \[NOT\] NULL` predicate on `ast`.
    @param ast Input parameter.
    @param is_or Input parameter.
    @param col Input parameter.
    @param is_not Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_where_is_null : ocaml_orm_ast -> int32 -> string -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_where_is_null"

(**  Adds `col IN (...)` predicate from a comma-separated list on `ast`.
    @param ast Input parameter.
    @param is_or Input parameter.
    @param col Input parameter.
    @param csv_values Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_where_in_csv : ocaml_orm_ast -> int32 -> string -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_where_in_csv"

(**  Adds `\[NOT\] EXISTS (subquery)` predicate on `ast`.
    @param ast Input parameter.
    @param is_or Input parameter.
    @param subquery Input parameter.
    @param is_not Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_where_exists : ocaml_orm_ast -> int32 -> ocaml_orm_ast -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_where_exists"

(**  Adds a raw SQL `WHERE` predicate expression on `ast`.
    @param ast Input parameter.
    @param is_or Input parameter.
    @param raw_pred Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_where_raw : ocaml_orm_ast -> int32 -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_where_raw"

(**  Appends a `JOIN` clause (`INNER`, `LEFT`, `RIGHT`) on `ast`.
    @param ast Input parameter.
    @param join_kind Input parameter.
    @param table_name Input parameter.
    @param on_left Input parameter.
    @param on_right Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_add_join : ocaml_orm_ast -> string -> string -> string -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_add_join"

(**  Sets the `GROUP BY` column list on `ast`.
    @param ast Input parameter.
    @param cols_csv Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_add_group_by : ocaml_orm_ast -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_add_group_by"

(**  Sets the `HAVING` predicate expression on `ast`.
    @param ast Input parameter.
    @param having_sql Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_set_having : ocaml_orm_ast -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_set_having"

(**  Appends an `ORDER BY column \[ASC|DESC\]` clause on `ast`.
    @param ast Input parameter.
    @param col Input parameter.
    @param is_desc Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_add_order_by : ocaml_orm_ast -> string -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_add_order_by"

(**  Sets `LIMIT` and/or `OFFSET` (`< 0` leaves unset) on `ast`.
    @param ast Input parameter.
    @param limit_rows Input parameter.
    @param offset_rows Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_set_limit_offset : ocaml_orm_ast -> int64 -> int64 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_set_limit_offset"

(**  Prepends a `WITH alias AS (cte_query)` Common Table Expression on   `ast`.
    @param ast Input parameter.
    @param alias Input parameter.
    @param cte_query Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_add_cte : ocaml_orm_ast -> string -> ocaml_orm_ast -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_add_cte"

(**  Appends a `UNION` or `UNION ALL` branch query on `ast`.
    @param ast Input parameter.
    @param other_query Input parameter.
    @param is_all Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_add_union : ocaml_orm_ast -> ocaml_orm_ast -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_add_union"

(**  Appends a column assignment (`INSERT` / `UPDATE`) on `ast`.
    @param ast Input parameter.
    @param col Input parameter.
    @param val_str Input parameter.
    @param is_string_lit Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_assign : ocaml_orm_ast -> string -> string -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_assign"

(**  Appends an exact decimal column assignment (`INSERT` / `UPDATE`) on   `ast`.
    @param ast Input parameter.
    @param col Input parameter.
    @param dec Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_assign_decimal : ocaml_orm_ast -> string -> ocaml_orm_decimal_pod -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_assign_decimal"

(**  Enables row-level locking (`FOR UPDATE` / `FOR FETCH ONLY`) on `ast`.
    @param ast Input parameter.
    @param read_only Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_set_for_update : ocaml_orm_ast -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_set_for_update"

(** C enumeration constants. *)
module Ocaml_orm_isolation = struct
  (** Enumerator (OCAML_ORM_ISOLATION_UR). *)
  let ocaml_orm_isolation_ur = 0

  (** Enumerator (OCAML_ORM_ISOLATION_CS). *)
  let ocaml_orm_isolation_cs = 1

  (** Enumerator (OCAML_ORM_ISOLATION_RS). *)
  let ocaml_orm_isolation_rs = 2

  (** Enumerator (OCAML_ORM_ISOLATION_RR). *)
  let ocaml_orm_isolation_rr = 3
end

(** Integer representation of (ocaml_orm_isolation). *)
type ocaml_orm_isolation = int

(** C typedef alias. *)
type ocaml_orm_isolation_t = ocaml_orm_isolation

(**  Sets an IBM Db2 query-level isolation clause (`WITH   UR`/`CS`/`RS`/`RR`) on `ast`.
    @param ast Input parameter.
    @param iso Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_set_db2_isolation : ocaml_orm_ast -> int -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_set_db2_isolation"

(**  Appends a `RETURNING` (or Db2 `SELECT ... FROM FINAL TABLE`) clause on   `ast`.
    @param ast Input parameter.
    @param cols_csv Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_add_returning : ocaml_orm_ast -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_add_returning"

(**  Renders `ast` into a dialect-specific SQL string (inlining bound   literals safely or emitting dialect SQL).
    @param ast Input parameter.
    @param dialect Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_to_sql : ocaml_orm_ast -> int -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_ast_to_sql"

(**  Executes `ast` against `db` and returns any produced rows as a dynamic   result set.
    @param db Input parameter.
    @param ast Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_exec : ocaml_orm_db -> ocaml_orm_ast -> (ocaml_orm_rs, int) result = "cdd_ocaml_nat_ocaml_orm_ast_exec"

(**  Releases an AST query handle and its arena memory.
    @param ast Input parameter.
    @return Operation result. *)
external ocaml_orm_ast_free : ocaml_orm_ast -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_ast_free"

(**  Parses an ASCII base-10 or scientific string into a 38-digit POD   decimal.
    @param str Input parameter.
    @return Operation result. *)
external ocaml_orm_dec_from_str : string -> (ocaml_orm_decimal_pod, int) result = "cdd_ocaml_nat_ocaml_orm_dec_from_str"

(**  Formats a POD decimal into its canonical base-10 string.
    @param dec Input parameter.
    @return Operation result. *)
external ocaml_orm_dec_to_str : ocaml_orm_decimal_pod -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_dec_to_str"

(**  Converts a signed 64-bit integer into a scale-0 POD decimal.
    @param val_ Input parameter.
    @return Operation result. *)
external ocaml_orm_dec_from_i64 : int64 -> (ocaml_orm_decimal_pod, int) result = "cdd_ocaml_nat_ocaml_orm_dec_from_i64"

(** C enumeration constants. *)
module Ocaml_orm_round_mode = struct
  (** Enumerator (OCAML_ORM_ROUND_TRUNCATE). *)
  let ocaml_orm_round_truncate = 0

  (** Enumerator (OCAML_ORM_ROUND_HALF_UP). *)
  let ocaml_orm_round_half_up = 1

  (** Enumerator (OCAML_ORM_ROUND_HALF_EVEN). *)
  let ocaml_orm_round_half_even = 2

  (** Enumerator (OCAML_ORM_ROUND_ERROR_IF_INEXACT). *)
  let ocaml_orm_round_error_if_inexact = 3
end

(** Integer representation of (ocaml_orm_round_mode). *)
type ocaml_orm_round_mode = int

(** C typedef alias. *)
type ocaml_orm_round_mode_t = ocaml_orm_round_mode

(**  Converts a POD decimal to a signed 64-bit integer under `mode`.
    @param dec Input parameter.
    @param mode Input parameter.
    @return Operation result. *)
external ocaml_orm_dec_to_i64 : ocaml_orm_decimal_pod -> int -> (int64, int) result = "cdd_ocaml_nat_ocaml_orm_dec_to_i64"

(**  Computes exact fixed-point sum `a + b`.
    @param a Input parameter.
    @param b Input parameter.
    @return Operation result. *)
external ocaml_orm_dec_add : ocaml_orm_decimal_pod -> ocaml_orm_decimal_pod -> (ocaml_orm_decimal_pod, int) result = "cdd_ocaml_nat_ocaml_orm_dec_add"

(**  Computes exact fixed-point difference `a - b`.
    @param a Input parameter.
    @param b Input parameter.
    @return Operation result. *)
external ocaml_orm_dec_sub : ocaml_orm_decimal_pod -> ocaml_orm_decimal_pod -> (ocaml_orm_decimal_pod, int) result = "cdd_ocaml_nat_ocaml_orm_dec_sub"

(**  Computes fixed-point product `a  b` bounded to `max_scale`.
    @param a Input parameter.
    @param b Input parameter.
    @param max_scale Input parameter.
    @param mode Input parameter.
    @return Operation result. *)
external ocaml_orm_dec_mul : ocaml_orm_decimal_pod -> ocaml_orm_decimal_pod -> int32 -> int -> (ocaml_orm_decimal_pod, int) result = "cdd_ocaml_nat_ocaml_orm_dec_mul"

(**  Computes fixed-point quotient `a / b` rounded to `result_scale`.
    @param a Input parameter.
    @param b Input parameter.
    @param result_scale Input parameter.
    @param mode Input parameter.
    @return Operation result. *)
external ocaml_orm_dec_div : ocaml_orm_decimal_pod -> ocaml_orm_decimal_pod -> int32 -> int -> (ocaml_orm_decimal_pod, int) result = "cdd_ocaml_nat_ocaml_orm_dec_div"

(**  Numerically compares two POD decimals (`-1`, `0`, or `1`).
    @param a Input parameter.
    @param b Input parameter.
    @return Operation result. *)
external ocaml_orm_dec_cmp : ocaml_orm_decimal_pod -> ocaml_orm_decimal_pod -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_dec_cmp"

(**  Rescales `dec` to `(precision, scale)` using `mode`.
    @param dec Input parameter.
    @param precision Input parameter.
    @param scale Input parameter.
    @param mode Input parameter.
    @return Operation result. *)
external ocaml_orm_dec_rescale : ocaml_orm_decimal_pod -> int32 -> int32 -> int -> (ocaml_orm_decimal_pod, int) result = "cdd_ocaml_nat_ocaml_orm_dec_rescale"

(**  Packs a POD decimal into COBOL `COMP-3` (`PACKED-DECIMAL`) bytes.
    @param dec Input parameter.
    @param int_digits Input parameter.
    @param frac_digits Input parameter.
    @param is_signed Input parameter.
    @return Operation result. *)
external ocaml_orm_dec_to_comp3 : ocaml_orm_decimal_pod -> int32 -> int32 -> int32 -> (bytes, int) result = "cdd_ocaml_nat_ocaml_orm_dec_to_comp3"

(**  Unpacks COBOL `COMP-3` (`PACKED-DECIMAL`) bytes into a POD decimal.
    @param buf Input parameter.
    @param len Input parameter.
    @param frac_digits Input parameter.
    @return Operation result. *)
external ocaml_orm_dec_from_comp3 : bytes -> int -> int32 -> (ocaml_orm_decimal_pod, int) result = "cdd_ocaml_nat_ocaml_orm_dec_from_comp3"

(**  Packs a POD decimal into COBOL Zoned Decimal (`USAGE DISPLAY`) bytes.
    @param dec Input parameter.
    @param int_digits Input parameter.
    @param frac_digits Input parameter.
    @param is_signed Input parameter.
    @param sign_leading Input parameter.
    @param sign_separate Input parameter.
    @param use_ebcdic Input parameter.
    @return Operation result. *)
external ocaml_orm_dec_to_zoned : ocaml_orm_decimal_pod -> int32 -> int32 -> int32 -> int32 -> int32 -> int32 -> (bytes, int) result = "cdd_ocaml_nat_ocaml_orm_dec_to_zoned_byte" "cdd_ocaml_nat_ocaml_orm_dec_to_zoned"

(**  Unpacks COBOL Zoned Decimal (`USAGE DISPLAY`) bytes into a POD   decimal.
    @param buf Input parameter.
    @param len Input parameter.
    @param frac_digits Input parameter.
    @param is_signed Input parameter.
    @param sign_leading Input parameter.
    @param sign_separate Input parameter.
    @param use_ebcdic Input parameter.
    @return Operation result. *)
external ocaml_orm_dec_from_zoned : bytes -> int -> int32 -> int32 -> int32 -> int32 -> int32 -> (ocaml_orm_decimal_pod, int) result = "cdd_ocaml_nat_ocaml_orm_dec_from_zoned_byte" "cdd_ocaml_nat_ocaml_orm_dec_from_zoned"

(**  Encodes a 64-bit integer into a 2-, 4-, or 8-byte COBOL `COMP` /   `COMP-5` buffer.
    @param val_ Input parameter.
    @param byte_width Input parameter.
    @param big_endian Input parameter.
    @return Operation result. *)
external ocaml_orm_i64_to_comp : int64 -> int -> int32 -> (bytes, int) result = "cdd_ocaml_nat_ocaml_orm_i64_to_comp"

(**  Decodes a 2-, 4-, or 8-byte COBOL `COMP` / `COMP-5` buffer into   `int64_t`.
    @param buf Input parameter.
    @param byte_width Input parameter.
    @param is_signed Input parameter.
    @param big_endian Input parameter.
    @return Operation result. *)
external ocaml_orm_i64_from_comp : bytes -> int -> int32 -> int32 -> (int64, int) result = "cdd_ocaml_nat_ocaml_orm_i64_from_comp"

(** C enumeration constants. *)
module Ocaml_orm_codepage = struct
  (** Enumerator (OCAML_ORM_CP_UTF8). *)
  let ocaml_orm_cp_utf8 = 0

  (** Enumerator (OCAML_ORM_CP_ASCII). *)
  let ocaml_orm_cp_ascii = 1

  (** Enumerator (OCAML_ORM_CP_IBM037). *)
  let ocaml_orm_cp_ibm037 = 2

  (** Enumerator (OCAML_ORM_CP_IBM1047). *)
  let ocaml_orm_cp_ibm1047 = 3

  (** Enumerator (OCAML_ORM_CP_IBM500). *)
  let ocaml_orm_cp_ibm500 = 4

  (** Enumerator (OCAML_ORM_CP_IBM1140). *)
  let ocaml_orm_cp_ibm1140 = 5
end

(** Integer representation of (ocaml_orm_codepage). *)
type ocaml_orm_codepage = int

(** C typedef alias. *)
type ocaml_orm_codepage_t = ocaml_orm_codepage

(**  Transcodes single-byte EBCDIC/ASCII bytes into a NUL-terminated UTF-8   string.
    @param cp Input parameter.
    @param src Input parameter.
    @param len Input parameter.
    @return Operation result. *)
external ocaml_orm_ebcdic_to_utf8 : int -> bytes -> int -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_ebcdic_to_utf8"

(**  Transcodes a UTF-8 string into single-byte EBCDIC/ASCII bytes.
    @param cp Input parameter.
    @param utf8 Input parameter.
    @param len Input parameter.
    @return Operation result. *)
external ocaml_orm_utf8_to_ebcdic : int -> string -> int -> (bytes, int) result = "cdd_ocaml_nat_ocaml_orm_utf8_to_ebcdic"

(**  Formats a UTF-8 string into a fixed-width space-padded COBOL `PIC X`   byte field (`0x40` pad in EBCDIC, `0x20` in ASCII/UTF-8).
    @param utf8 Input parameter.
    @param width Input parameter.
    @param cp Input parameter.
    @param allow_truncate Input parameter.
    @param justify_right Input parameter.
    @return Operation result. *)
external ocaml_orm_format_alpha : string -> int -> int -> int32 -> int32 -> (bytes, int) result = "cdd_ocaml_nat_ocaml_orm_format_alpha"

(**  Extracts a fixed-width COBOL `PIC X` byte field into a UTF-8 string.
    @param raw_buf Input parameter.
    @param width Input parameter.
    @param cp Input parameter.
    @param trim_spaces Input parameter.
    @return Operation result. *)
external ocaml_orm_extract_alpha : bytes -> int -> int -> int32 -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_extract_alpha"

(**  Encodes UTF-8 text into UTF-16LE or UTF-16BE (`GRAPHIC` CCSID 1200)   bytes.
    @param utf8 Input parameter.
    @param len Input parameter.
    @param big_endian Input parameter.
    @return Operation result. *)
external ocaml_orm_utf8_to_utf16 : string -> int -> int32 -> (bytes, int) result = "cdd_ocaml_nat_ocaml_orm_utf8_to_utf16"

(**  Decodes UTF-16LE or UTF-16BE (`GRAPHIC` CCSID 1200) bytes into UTF-8.
    @param raw_u16 Input parameter.
    @param byte_len Input parameter.
    @param big_endian Input parameter.
    @return Operation result. *)
external ocaml_orm_utf16_to_utf8 : bytes -> int -> int32 -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_utf16_to_utf8"

(** C enumeration constants. *)
module Ocaml_orm_cpy_format = struct
  (** Enumerator (OCAML_ORM_CPY_AUTO). *)
  let ocaml_orm_cpy_auto = 0

  (** Enumerator (OCAML_ORM_CPY_FIXED). *)
  let ocaml_orm_cpy_fixed = 1

  (** Enumerator (OCAML_ORM_CPY_FREE). *)
  let ocaml_orm_cpy_free = 2
end

(** Integer representation of (ocaml_orm_cpy_format). *)
type ocaml_orm_cpy_format = int

(** C typedef alias. *)
type ocaml_orm_cpy_format_t = ocaml_orm_cpy_format

(**  Opaque parsed COBOL Copybook (`.cpy` / `DCLGEN`) handle. *)
type ocaml_orm_copybook = external "cdd_ocaml_ocaml_orm_copybook"

(** Wraps a raw C pointer address into opaque handle (ocaml_orm_copybook).
    @param ptr Raw C pointer address (`0n` for NULL).
    @return Boxed opaque handle. *)
external ocaml_orm_copybook_of_ptr : nativeint -> ocaml_orm_copybook = "cdd_ocaml_ocaml_orm_copybook_of_ptr"

(** Extracts the raw C pointer address from opaque handle (ocaml_orm_copybook).
    @param h Opaque handle to inspect.
    @return Raw C pointer address (`0n` when closed/NULL). *)
external ocaml_orm_copybook_to_ptr : ocaml_orm_copybook -> nativeint = "cdd_ocaml_ocaml_orm_copybook_to_ptr"

(** Checks whether opaque handle (ocaml_orm_copybook) points to a live C object.
    @param h Opaque handle to inspect.
    @return True when live and non-null, false when closed. *)
external ocaml_orm_copybook_is_valid : ocaml_orm_copybook -> bool = "cdd_ocaml_ocaml_orm_copybook_is_valid"

(**  Typedef for opaque COBOL Copybook handle. *)
type ocaml_orm_copybook_t = ocaml_orm_copybook

(**  Parses a COBOL Copybook (`.cpy`) file from disk.
    @param path Input parameter.
    @param fmt Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_parse_file : string -> int -> (ocaml_orm_copybook, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_parse_file"

(**  Parses a COBOL Copybook (`.cpy` / `DCLGEN`) source string.
    @param src Input parameter.
    @param fmt Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_parse_str : string -> int -> (ocaml_orm_copybook, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_parse_str"

(** Foreign C struct binding. *)
type ocaml_orm_cpy_info = {
  record_name : string;  (**  COBOL `01` record identifier *)
  sql_table_name : string;  (**  Derived or `DCLGEN` SQL table identifier *)
  total_byte_size : int64;  (**  Total static wire byte length *)
  field_count : int64;  (**  Number of flattened elementary leaf fields *)
  has_exec_sql : int32;  (**  Non-zero if `EXEC SQL DECLARE` was present *)
}

(** Queries host C `sizeof(struct ocaml_orm_cpy_info)` in bytes.
    @param () Unit argument.
    @return Size of `struct ocaml_orm_cpy_info` in bytes. *)
external sizeof_ocaml_orm_cpy_info : unit -> int = "cdd_ocaml_sizeof_ocaml_orm_cpy_info"

(** Queries host C `offsetof(struct ocaml_orm_cpy_info, record_name)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `record_name`. *)
external offsetof_ocaml_orm_cpy_info_record_name : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_cpy_info_record_name"

(** Queries host C `offsetof(struct ocaml_orm_cpy_info, sql_table_name)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `sql_table_name`. *)
external offsetof_ocaml_orm_cpy_info_sql_table_name : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_cpy_info_sql_table_name"

(** Queries host C `offsetof(struct ocaml_orm_cpy_info, total_byte_size)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `total_byte_size`. *)
external offsetof_ocaml_orm_cpy_info_total_byte_size : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_cpy_info_total_byte_size"

(** Queries host C `offsetof(struct ocaml_orm_cpy_info, field_count)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `field_count`. *)
external offsetof_ocaml_orm_cpy_info_field_count : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_cpy_info_field_count"

(** Queries host C `offsetof(struct ocaml_orm_cpy_info, has_exec_sql)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `has_exec_sql`. *)
external offsetof_ocaml_orm_cpy_info_has_exec_sql : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_cpy_info_has_exec_sql"

(**  Typedef for POD COBOL Copybook summary. *)
type ocaml_orm_cpy_info_t = ocaml_orm_cpy_info

(**  Retrieves summary metadata for `cpy`.
    @param cpy Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_get_info : ocaml_orm_copybook -> (ocaml_orm_cpy_info, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_get_info"

(** Foreign C struct binding. *)
type ocaml_orm_col_info = {
  name : string;  (**  Normalized field or SQL column name *)
  cobol_name : string;  (**  Original COBOL identifier (or SQL type name) *)
  col_type : int32;  (**  Mapped `ocaml_orm_col_type_t` code *)
  usage : int32;  (**  COBOL `USAGE` code (`0` for plain SQL column) *)
  byte_offset : int32;  (**  0-based wire byte offset *)
  byte_size : int32;  (**  Wire or display byte length *)
  precision : int32;  (**  Total numeric digits (`1..38`, or `0`) *)
  scale : int32;  (**  Fractional numeric digits (`0..38`) *)
  is_signed : int32;  (**  Non-zero if signed numeric field *)
  is_nullable : int32;  (**  Non-zero if SQL `NULL` is allowed *)
  is_pk : int32;  (**  Non-zero if primary key column *)
  condition_cnt : int32;  (**  Attached level-`88` condition count *)
}

(** Queries host C `sizeof(struct ocaml_orm_col_info)` in bytes.
    @param () Unit argument.
    @return Size of `struct ocaml_orm_col_info` in bytes. *)
external sizeof_ocaml_orm_col_info : unit -> int = "cdd_ocaml_sizeof_ocaml_orm_col_info"

(** Queries host C `offsetof(struct ocaml_orm_col_info, name)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `name`. *)
external offsetof_ocaml_orm_col_info_name : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_col_info_name"

(** Queries host C `offsetof(struct ocaml_orm_col_info, cobol_name)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `cobol_name`. *)
external offsetof_ocaml_orm_col_info_cobol_name : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_col_info_cobol_name"

(** Queries host C `offsetof(struct ocaml_orm_col_info, col_type)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `col_type`. *)
external offsetof_ocaml_orm_col_info_col_type : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_col_info_col_type"

(** Queries host C `offsetof(struct ocaml_orm_col_info, usage)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `usage`. *)
external offsetof_ocaml_orm_col_info_usage : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_col_info_usage"

(** Queries host C `offsetof(struct ocaml_orm_col_info, byte_offset)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `byte_offset`. *)
external offsetof_ocaml_orm_col_info_byte_offset : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_col_info_byte_offset"

(** Queries host C `offsetof(struct ocaml_orm_col_info, byte_size)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `byte_size`. *)
external offsetof_ocaml_orm_col_info_byte_size : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_col_info_byte_size"

(** Queries host C `offsetof(struct ocaml_orm_col_info, precision)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `precision`. *)
external offsetof_ocaml_orm_col_info_precision : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_col_info_precision"

(** Queries host C `offsetof(struct ocaml_orm_col_info, scale)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `scale`. *)
external offsetof_ocaml_orm_col_info_scale : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_col_info_scale"

(** Queries host C `offsetof(struct ocaml_orm_col_info, is_signed)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `is_signed`. *)
external offsetof_ocaml_orm_col_info_is_signed : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_col_info_is_signed"

(** Queries host C `offsetof(struct ocaml_orm_col_info, is_nullable)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `is_nullable`. *)
external offsetof_ocaml_orm_col_info_is_nullable : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_col_info_is_nullable"

(** Queries host C `offsetof(struct ocaml_orm_col_info, is_pk)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `is_pk`. *)
external offsetof_ocaml_orm_col_info_is_pk : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_col_info_is_pk"

(** Queries host C `offsetof(struct ocaml_orm_col_info, condition_cnt)` in bytes.
    @param () Unit argument.
    @return Byte offset of field `condition_cnt`. *)
external offsetof_ocaml_orm_col_info_condition_cnt : unit -> int = "cdd_ocaml_offsetof_ocaml_orm_col_info_condition_cnt"

(**  Typedef for POD column / Copybook field descriptor. *)
type ocaml_orm_col_info_t = ocaml_orm_col_info

(**  Retrieves metadata for 0-based flattened elementary field `field_idx`   in `cpy`.
    @param cpy Input parameter.
    @param field_idx Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_get_field_info : ocaml_orm_copybook -> int -> (ocaml_orm_col_info, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_get_field_info"

(**  Emits dialect-specific SQL `CREATE TABLE` DDL (including level-`88`   `CHECK` constraints) from `cpy`.
    @param cpy Input parameter.
    @param dialect Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_emit_ddl : ocaml_orm_copybook -> int -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_emit_ddl"

(**  Generates a COBOL Copybook (`.cpy` or Db2 `DCLGEN`) from SQL `CREATE   TABLE` DDL.
    @param sql_ddl Input parameter.
    @param fmt Input parameter.
    @param emit_dclgen Input parameter.
    @return Operation result. *)
external ocaml_orm_sql_to_cpy : string -> int -> int32 -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_sql_to_cpy"

(**  Validates a JSON field-map record against all level-`88` condition   domains on `cpy`.
    @param cpy Input parameter.
    @param json_row Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_validate_88 : ocaml_orm_copybook -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_validate_88"

(**  Packs a JSON field-map record into a binary mainframe COBOL wire   buffer (`COMP-3`, `COMP`, Zoned, `EBCDIC`, `GRAPHIC`).
    @param cpy Input parameter.
    @param json_row Input parameter.
    @param cp Input parameter.
    @param big_endian Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_pack_wire : ocaml_orm_copybook -> string -> int -> int32 -> (bytes, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_pack_wire"

(**  Unpacks a binary mainframe COBOL wire buffer into a JSON field-map   object.
    @param cpy Input parameter.
    @param wire Input parameter.
    @param wire_len Input parameter.
    @param cp Input parameter.
    @param big_endian Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_unpack_wire : ocaml_orm_copybook -> bytes -> int -> int -> int32 -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_unpack_wire"

(**  Creates the SQL table corresponding to `cpy` on `db`.
    @param db Input parameter.
    @param cpy Input parameter.
    @param dialect Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_crud_create_table : ocaml_orm_db -> ocaml_orm_copybook -> int -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_crud_create_table"

(**  Unpacks a binary COBOL wire record, validates level-`88` domains, and   inserts it into `db`.
    @param db Input parameter.
    @param cpy Input parameter.
    @param wire Input parameter.
    @param wire_len Input parameter.
    @param cp Input parameter.
    @param big_endian Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_crud_insert : ocaml_orm_db -> ocaml_orm_copybook -> bytes -> int -> int -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_crud_insert_byte" "cdd_ocaml_nat_ocaml_orm_cpy_crud_insert"

(**  Unpacks a binary COBOL wire record and upserts it into `db`.
    @param db Input parameter.
    @param cpy Input parameter.
    @param wire Input parameter.
    @param wire_len Input parameter.
    @param cp Input parameter.
    @param big_endian Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_crud_upsert : ocaml_orm_db -> ocaml_orm_copybook -> bytes -> int -> int -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_crud_upsert_byte" "cdd_ocaml_nat_ocaml_orm_cpy_crud_upsert"

(**  Fetches a SQL row by 32-bit integer PK and packs it directly into a   binary COBOL wire record.
    @param db Input parameter.
    @param cpy Input parameter.
    @param pk Input parameter.
    @param cp Input parameter.
    @param big_endian Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_crud_find_i32 : ocaml_orm_db -> ocaml_orm_copybook -> int32 -> int -> int32 -> (bytes, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_crud_find_i32"

(**  Fetches a SQL row by string PK and packs it directly into a binary   COBOL wire record.
    @param db Input parameter.
    @param cpy Input parameter.
    @param pk Input parameter.
    @param cp Input parameter.
    @param big_endian Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_crud_find_str : ocaml_orm_db -> ocaml_orm_copybook -> string -> int -> int32 -> (bytes, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_crud_find_str"

(**  Unpacks a binary COBOL wire record and updates the matching SQL row on   `db`.
    @param db Input parameter.
    @param cpy Input parameter.
    @param wire Input parameter.
    @param wire_len Input parameter.
    @param cp Input parameter.
    @param big_endian Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_crud_update : ocaml_orm_db -> ocaml_orm_copybook -> bytes -> int -> int -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_crud_update_byte" "cdd_ocaml_nat_ocaml_orm_cpy_crud_update"

(**  Deletes a SQL row by 32-bit integer PK using `cpy`'s table metadata.
    @param db Input parameter.
    @param cpy Input parameter.
    @param pk Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_crud_delete_i32 : ocaml_orm_db -> ocaml_orm_copybook -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_crud_delete_i32"

(**  Releases a parsed COBOL Copybook handle and its synthesized metadata.
    @param cpy Input parameter.
    @return Operation result. *)
external ocaml_orm_cpy_free : ocaml_orm_copybook -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_cpy_free"

(**  Opaque schema migration runner handle. *)
type ocaml_orm_migration = external "cdd_ocaml_ocaml_orm_migration"

(** Wraps a raw C pointer address into opaque handle (ocaml_orm_migration).
    @param ptr Raw C pointer address (`0n` for NULL).
    @return Boxed opaque handle. *)
external ocaml_orm_migration_of_ptr : nativeint -> ocaml_orm_migration = "cdd_ocaml_ocaml_orm_migration_of_ptr"

(** Extracts the raw C pointer address from opaque handle (ocaml_orm_migration).
    @param h Opaque handle to inspect.
    @return Raw C pointer address (`0n` when closed/NULL). *)
external ocaml_orm_migration_to_ptr : ocaml_orm_migration -> nativeint = "cdd_ocaml_ocaml_orm_migration_to_ptr"

(** Checks whether opaque handle (ocaml_orm_migration) points to a live C object.
    @param h Opaque handle to inspect.
    @return True when live and non-null, false when closed. *)
external ocaml_orm_migration_is_valid : ocaml_orm_migration -> bool = "cdd_ocaml_ocaml_orm_migration_is_valid"

(**  Typedef for opaque migration runner handle. *)
type ocaml_orm_migration_t = ocaml_orm_migration

(**  Initializes a migration runner scanning SQL migration scripts in   `dir_path` and ensuring the tracking table exists on `db`.
    @param db Input parameter.
    @param dir_path Input parameter.
    @return Operation result. *)
external ocaml_orm_mig_init : ocaml_orm_db -> string -> (ocaml_orm_migration, int) result = "cdd_ocaml_nat_ocaml_orm_mig_init"

(**  Applies pending UP migrations from `mig`'s directory.
    @param mig Input parameter.
    @param dry_run Input parameter.
    @return Operation result. *)
external ocaml_orm_mig_up : ocaml_orm_migration -> int32 -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_mig_up"

(**  Rolls back the last `steps` applied migrations using DOWN scripts.
    @param mig Input parameter.
    @param steps Input parameter.
    @param dry_run Input parameter.
    @return Operation result. *)
external ocaml_orm_mig_down : ocaml_orm_migration -> int -> int32 -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_mig_down"

(**  Verifies SHA-256 checksums of all applied migrations against on-disk   files in `mig`'s directory.
    @param mig Input parameter.
    @return Operation result. *)
external ocaml_orm_mig_verify : ocaml_orm_migration -> (int32, int) result = "cdd_ocaml_nat_ocaml_orm_mig_verify"

(**  Queries the latest applied migration version string and total applied   count.
    @param mig Input parameter.
    @return Operation result. *)
external ocaml_orm_mig_version : ocaml_orm_migration -> ((string * int32), int) result = "cdd_ocaml_nat_ocaml_orm_mig_version"

(**  Releases a migration runner handle.
    @param mig Input parameter.
    @return Operation result. *)
external ocaml_orm_mig_free : ocaml_orm_migration -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_mig_free"

(**  Introspects live columns of `table_name` on `db` into a dynamic result   set.
    @param db Input parameter.
    @param table_name Input parameter.
    @return Operation result. *)
external ocaml_orm_inspect_table : ocaml_orm_db -> string -> (ocaml_orm_rs, int) result = "cdd_ocaml_nat_ocaml_orm_inspect_table"

(**  Parses SQL `CREATE TABLE` DDL statements using `c-orm`'s SQL parser   and returns a structured JSON array describing tables, columns, types, PKs,   nullability, precision/scale, and foreign keys (for `Codegen.sql_to_ocaml`).
    @param sql_ddl Input parameter.
    @return Operation result. *)
external ocaml_orm_sql_parse_ddl_json : string -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_sql_parse_ddl_json"

(**  Computes UP and DOWN SQL migration scripts between `old_schema` and   `new_schema` via `cdd_c_meta_diff_to_sql`.
    @param old_schema Input parameter.
    @param new_schema Input parameter.
    @param dialect Input parameter.
    @return Operation result. *)
external ocaml_orm_schema_diff_sql : ocaml_orm_schema -> ocaml_orm_schema -> int -> ((string * string), int) result = "cdd_ocaml_nat_ocaml_orm_schema_diff_sql"

(**  Emits a `CREATE \[UNIQUE\] INDEX` SQL statement.
    @param table_name Input parameter.
    @param index_name Input parameter.
    @param column_name Input parameter.
    @param is_unique Input parameter.
    @return Operation result. *)
external ocaml_orm_emit_create_index_sql : string -> string -> string -> int32 -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_emit_create_index_sql"

(**  Emits a `DROP INDEX` SQL statement.
    @param index_name Input parameter.
    @return Operation result. *)
external ocaml_orm_emit_drop_index_sql : string -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_emit_drop_index_sql"

(**  Opaque hash-routed database shard manager handle. *)
type ocaml_orm_shard = external "cdd_ocaml_ocaml_orm_shard"

(** Wraps a raw C pointer address into opaque handle (ocaml_orm_shard).
    @param ptr Raw C pointer address (`0n` for NULL).
    @return Boxed opaque handle. *)
external ocaml_orm_shard_of_ptr : nativeint -> ocaml_orm_shard = "cdd_ocaml_ocaml_orm_shard_of_ptr"

(** Extracts the raw C pointer address from opaque handle (ocaml_orm_shard).
    @param h Opaque handle to inspect.
    @return Raw C pointer address (`0n` when closed/NULL). *)
external ocaml_orm_shard_to_ptr : ocaml_orm_shard -> nativeint = "cdd_ocaml_ocaml_orm_shard_to_ptr"

(** Checks whether opaque handle (ocaml_orm_shard) points to a live C object.
    @param h Opaque handle to inspect.
    @return True when live and non-null, false when closed. *)
external ocaml_orm_shard_is_valid : ocaml_orm_shard -> bool = "cdd_ocaml_ocaml_orm_shard_is_valid"

(**  Typedef for opaque shard manager handle. *)
type ocaml_orm_shard_t = ocaml_orm_shard

(**  Creates a hash-routed database shard manager with `num_shards` slots.
    @param num_shards Input parameter.
    @return Operation result. *)
external ocaml_orm_shard_create : int -> (ocaml_orm_shard, int) result = "cdd_ocaml_nat_ocaml_orm_shard_create"

(**  Binds database connection `node_db` to 0-based `shard_idx`.
    @param shard Input parameter.
    @param shard_idx Input parameter.
    @param node_db Input parameter.
    @return Operation result. *)
external ocaml_orm_shard_add_node : ocaml_orm_shard -> int -> ocaml_orm_db -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_shard_add_node"

(**  Computes deterministic shard slot index for a 64-bit integer key.
    @param shard Input parameter.
    @param key_i64 Input parameter.
    @return Operation result. *)
external ocaml_orm_shard_route_i64 : ocaml_orm_shard -> int64 -> (int, int) result = "cdd_ocaml_nat_ocaml_orm_shard_route_i64"

(**  Computes deterministic shard slot index for a string routing key via   `c_orm_shard_route_hash`.
    @param shard Input parameter.
    @param key_str Input parameter.
    @return Operation result. *)
external ocaml_orm_shard_route_str : ocaml_orm_shard -> string -> (int, int) result = "cdd_ocaml_nat_ocaml_orm_shard_route_str"

(**  Executes `sql` across all configured shards and merges all returned   rows into a single dynamic result set.
    @param shard Input parameter.
    @param sql Input parameter.
    @return Operation result. *)
external ocaml_orm_shard_scatter_gather_sql : ocaml_orm_shard -> string -> (ocaml_orm_rs, int) result = "cdd_ocaml_nat_ocaml_orm_shard_scatter_gather_sql"

(**  Releases a shard manager handle (without closing caller-owned node   connections).
    @param shard Input parameter.
    @return Operation result. *)
external ocaml_orm_shard_free : ocaml_orm_shard -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_shard_free"

(**  Generates a cryptographically random RFC 4122 UUID v4 string.
    @param () Unit argument.
    @return Operation result. *)
external ocaml_orm_uuid_v4 : unit -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_uuid_v4"

(**  Retrieves the 5-character ANSI SQLSTATE on an ODBC or Db2 connection   (`"00000"` when none or non-ODBC).
    @param db Input parameter.
    @return Operation result. *)
external ocaml_orm_odbc_get_sqlstate : ocaml_orm_db -> (string, int) result = "cdd_ocaml_nat_ocaml_orm_odbc_get_sqlstate"

(**  Sets the transaction isolation level on an ODBC connection.
    @param db Input parameter.
    @param iso Input parameter.
    @return Operation result. *)
external ocaml_orm_odbc_set_isolation : ocaml_orm_db -> int -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_odbc_set_isolation"

(**  Configures IBM Db2 Workload Manager (WLM) client registers.
    @param db Input parameter.
    @param userid Input parameter.
    @param wrkstn Input parameter.
    @param applname Input parameter.
    @param acctstr Input parameter.
    @return Operation result. *)
external ocaml_orm_db2_set_client_info : ocaml_orm_db -> string -> string -> string -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_db2_set_client_info"

(**  Sets `CURRENT SCHEMA` on an IBM Db2 connection.
    @param db Input parameter.
    @param schema_name Input parameter.
    @return Operation result. *)
external ocaml_orm_db2_set_schema : ocaml_orm_db -> string -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_db2_set_schema"

(**  Sets the IBM Db2 isolation level (`UR`, `CS`, `RS`, `RR`) on `db`.
    @param db Input parameter.
    @param iso Input parameter.
    @return Operation result. *)
external ocaml_orm_db2_set_isolation : ocaml_orm_db -> int -> (unit, int) result = "cdd_ocaml_nat_ocaml_orm_db2_set_isolation"

