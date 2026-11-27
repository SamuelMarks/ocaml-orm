(** Auto-generated OCaml Ctypes interface for ocaml_orm_c *)

open! Ctypes

(** Opens the shared foreign library handle.
    @param () Unit trigger.
    @return Loaded dynamic library handle. *)
val _open_lib : unit -> Dl.library

(** Built-in FFI error struct tag. *)
type cdd_ffi_error_t

(** Ctypes descriptor for cdd_ffi_error_t. *)
val cdd_ffi_error_t : cdd_ffi_error_t structure typ

(** Error status code field. *)
val cdd_ffi_error_t_code : (int, cdd_ffi_error_t structure) field

(** Optional error message field. *)
val cdd_ffi_error_t_message : (string option, cdd_ffi_error_t structure) field

(** Foreign C declaration. *)
module Ocaml_orm_error : sig
  (** Enumerator constant. *)
  val ocaml_orm_ok : int

  (** Enumerator constant. *)
  val ocaml_orm_error_memory : int

  (** Enumerator constant. *)
  val ocaml_orm_error_connection : int

  (** Enumerator constant. *)
  val ocaml_orm_error_sql : int

  (** Enumerator constant. *)
  val ocaml_orm_error_bind : int

  (** Enumerator constant. *)
  val ocaml_orm_error_step : int

  (** Enumerator constant. *)
  val ocaml_orm_error_type_mismatch : int

  (** Enumerator constant. *)
  val ocaml_orm_error_not_found : int

  (** Enumerator constant. *)
  val ocaml_orm_error_not_implemented : int

  (** Enumerator constant. *)
  val ocaml_orm_error_unknown : int

  (** Enumerator constant. *)
  val ocaml_orm_error_expired : int

  (** Enumerator constant. *)
  val ocaml_orm_error_validation : int

  (** Enumerator constant. *)
  val ocaml_orm_error_recursion : int

  (** Enumerator constant. *)
  val ocaml_orm_error_read_only : int

  (** Enumerator constant. *)
  val ocaml_orm_error_null_pointer : int

  (** Enumerator constant. *)
  val ocaml_orm_error_io : int

  (** Enumerator constant. *)
  val ocaml_orm_error_parse : int

  (** Enumerator constant. *)
  val ocaml_orm_error_overflow : int

  (** Enumerator constant. *)
  val ocaml_orm_error_cycle : int

  (** Enumerator constant. *)
  val ocaml_orm_error_busy : int

  (** Enumerator constant. *)
  val ocaml_orm_error_crypto : int

  (** Enumerator constant. *)
  val ocaml_orm_error_constraint : int

  (** Enumerator constant. *)
  val ocaml_orm_error_driver_load : int

  (** Enumerator constant. *)
  val ocaml_orm_error_odbc_diag : int

  (** Enumerator constant. *)
  val ocaml_orm_error_timeout : int

  (** Enumerator constant. *)
  val ocaml_orm_error_deadlock : int

  (** Enumerator constant. *)
  val ocaml_orm_error_truncation : int

  (** Enumerator constant. *)
  val ocaml_orm_error_decimal_syntax : int

  (** Enumerator constant. *)
  val ocaml_orm_error_decimal_overflow : int

  (** Enumerator constant. *)
  val ocaml_orm_error_decimal_inexact : int

  (** Enumerator constant. *)
  val ocaml_orm_error_codepage : int

  (** Enumerator constant. *)
  val ocaml_orm_error_copybook_syntax : int

  (** Enumerator constant. *)
  val ocaml_orm_error_closed_handle : int

  (** Enumerator constant. *)
  val ocaml_orm_error_invalid_handle : int

  (** Enumerator constant. *)
  val ocaml_orm_error_buffer_too_small : int

  (** Enumerator constant. *)
  val ocaml_orm_error_schema_mismatch : int

  (** Enumerator constant. *)
  val ocaml_orm_error_out_of_range : int

  (** Polymorphic variant representation. *)
  type t = [
    | `OCAML_ORM_OK  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_MEMORY  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_CONNECTION  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_SQL  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_BIND  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_STEP  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_TYPE_MISMATCH  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_NOT_FOUND  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_NOT_IMPLEMENTED  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_UNKNOWN  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_EXPIRED  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_VALIDATION  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_RECURSION  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_READ_ONLY  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_NULL_POINTER  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_IO  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_PARSE  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_OVERFLOW  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_CYCLE  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_BUSY  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_CRYPTO  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_CONSTRAINT  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_DRIVER_LOAD  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_ODBC_DIAG  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_TIMEOUT  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_DEADLOCK  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_TRUNCATION  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_DECIMAL_SYNTAX  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_DECIMAL_OVERFLOW  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_DECIMAL_INEXACT  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_CODEPAGE  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_COPYBOOK_SYNTAX  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_CLOSED_HANDLE  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_INVALID_HANDLE  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_BUFFER_TOO_SMALL  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_SCHEMA_MISMATCH  (** Enumerator tag. *)
    | `OCAML_ORM_ERROR_OUT_OF_RANGE  (** Enumerator tag. *)
    | `Unknown of int  (** Unrecognized integer code. *)
  ]

  (** Converts integer code to variant.
      @param v Integer code.
      @return Decoded variant tag. *)
  val of_int : int -> t

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  val to_int : t -> int

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  val to_result : t -> 'a -> ('a, t) result

  (** Ctypes view for enum values. *)
  val t_view : t typ
end

(** Foreign C declaration. *)
type ocaml_orm_error = Ocaml_orm_error.t

(** Ctypes view for ocaml_orm_error. *)
val ocaml_orm_error : ocaml_orm_error typ

(** Foreign C declaration. *)
type ocaml_orm_error_t = ocaml_orm_error

(** Ctypes descriptor for ocaml_orm_error_t. *)
val ocaml_orm_error_t : ocaml_orm_error_t typ

(**  Resolves an `ocaml_orm_error_t` status code to a static human-readable   string.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_error_to_string : ocaml_orm_error_t -> (char ptr, ocaml_orm_error_t) result

(**  Translates a raw `c-orm` integer status code into `ocaml_orm_error_t`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_error_from_c_orm : int32 -> (ocaml_orm_error_t, ocaml_orm_error_t) result

(** Foreign C declaration. *)
val ocaml_orm_no_discard : int

(**  Schedules a deterministic allocation failure on the `step`-th future   allocation (`<= 0` disables fault injection).
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_test_set_fail_alloc_at : int32 -> (unit, ocaml_orm_error_t) result

(**  Resets custom fault-injection allocators and returns active live   allocation count.
    @param () Unit argument.
    @return Wrapped call result. *)
val ocaml_orm_test_reset_alloc : unit -> (int64, ocaml_orm_error_t) result

(**  Queries the static semantic version string of `ocaml-orm`.
    @param () Unit argument.
    @return Wrapped call result. *)
val ocaml_orm_version : unit -> (char ptr, ocaml_orm_error_t) result

(**  Opaque database connection handle. *)
type ocaml_orm_db

(** Ctypes structure descriptor for ocaml_orm_db. *)
val ocaml_orm_db : ocaml_orm_db structure typ

(**  Typedef for opaque database connection handle. *)
type ocaml_orm_db_t = ocaml_orm_db structure

(** Ctypes descriptor for ocaml_orm_db_t. *)
val ocaml_orm_db_t : ocaml_orm_db_t typ

(**  Connects to any `c-orm` backend (`sqlite://`, `memory://`,   `postgres://`, `mysql://`, `odbc://`, `db2://`).
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_connect : string -> (ocaml_orm_db_t ptr, ocaml_orm_error_t) result

(**  Closes a database connection handle idempotently.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_disconnect : ocaml_orm_db_t ptr -> (unit, ocaml_orm_error_t) result

(**  Checks whether a database handle is open and active.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_db_is_open : ocaml_orm_db_t ptr -> (int32, ocaml_orm_error_t) result

(**  Executes one or more raw SQL statements returning no result rows.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_exec_raw : ocaml_orm_db_t ptr -> string -> (unit, ocaml_orm_error_t) result

(**  Retrieves the last auto-generated row identifier on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_last_insert_rowid : ocaml_orm_db_t ptr -> (int64, ocaml_orm_error_t) result

(**  Escapes a string literal according to the active driver's quoting   rules.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_escape_string : ocaml_orm_db_t ptr -> string -> (char ptr, ocaml_orm_error_t) result

(**  Retrieves the most recent driver diagnostic message on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_last_error : ocaml_orm_db_t ptr -> (char ptr, ocaml_orm_error_t) result

(**  Retrieves the contextual error trace stack on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_last_trace : ocaml_orm_db_t ptr -> (char ptr, ocaml_orm_error_t) result

(**  Enables prepared-statement LRU caching on `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_enable_stmt_cache : ocaml_orm_db_t ptr -> Unsigned.size_t -> (unit, ocaml_orm_error_t) result

(**  Disables prepared-statement caching and evicts cached statements.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_disable_stmt_cache : ocaml_orm_db_t ptr -> (unit, ocaml_orm_error_t) result

(**  Initializes and attaches a session-level identity map on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_session_enable_identity_map : ocaml_orm_db_t ptr -> (unit, ocaml_orm_error_t) result

(**  Clears and resets any attached session identity map on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_session_sync : ocaml_orm_db_t ptr -> (unit, ocaml_orm_error_t) result

(**  Configures session UTC offset in minutes and optional IANA zone name.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_set_timezone : ocaml_orm_db_t ptr -> int32 -> string -> (unit, ocaml_orm_error_t) result

(**  Queries the configured session UTC offset and IANA zone name.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_get_timezone : ocaml_orm_db_t ptr -> ((int32 * char ptr), ocaml_orm_error_t) result

(**  Sets the slow-query logging threshold in milliseconds (`0` disables).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_set_slow_query_ms : ocaml_orm_db_t ptr -> int32 -> (unit, ocaml_orm_error_t) result

(**  Opaque thread- and Domain-safe connection pool handle. *)
type ocaml_orm_pool

(** Ctypes structure descriptor for ocaml_orm_pool. *)
val ocaml_orm_pool : ocaml_orm_pool structure typ

(**  Typedef for opaque connection pool handle. *)
type ocaml_orm_pool_t = ocaml_orm_pool structure

(** Ctypes descriptor for ocaml_orm_pool_t. *)
val ocaml_orm_pool_t : ocaml_orm_pool_t typ

(**  Initializes a thread- and OCaml 5 `Domain`-safe connection pool.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_pool_create : string -> int32 -> int32 -> int32 -> (ocaml_orm_pool_t ptr, ocaml_orm_error_t) result

(**  Acquires an exclusive connection handle from `pool`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_pool_acquire : ocaml_orm_pool_t ptr -> (ocaml_orm_db_t ptr, ocaml_orm_error_t) result

(**  Returns a previously acquired connection handle back to `pool`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_pool_release : ocaml_orm_pool_t ptr -> ocaml_orm_db_t ptr -> (unit, ocaml_orm_error_t) result

(** Foreign C declaration. *)
type ocaml_orm_pool_stats

(** Ctypes structure descriptor for ocaml_orm_pool_stats. *)
val ocaml_orm_pool_stats : ocaml_orm_pool_stats structure typ

(**  Currently checked-out connections *)
val ocaml_orm_pool_stats_active_conns : (Unsigned.uint32, ocaml_orm_pool_stats structure) field

(**  Currently idle pooled connections *)
val ocaml_orm_pool_stats_idle_conns : (Unsigned.uint32, ocaml_orm_pool_stats structure) field

(**  Configured maximum connection capacity *)
val ocaml_orm_pool_stats_max_conns : (Unsigned.uint32, ocaml_orm_pool_stats structure) field

(**  Observed wait time in milliseconds *)
val ocaml_orm_pool_stats_total_wait_ms : (int64, ocaml_orm_pool_stats structure) field

(**  Total slow queries logged *)
val ocaml_orm_pool_stats_slow_query_count : (int64, ocaml_orm_pool_stats structure) field

(**  Typedef for POD connection pool telemetry stats. *)
type ocaml_orm_pool_stats_t = ocaml_orm_pool_stats structure

(** Ctypes descriptor for ocaml_orm_pool_stats_t. *)
val ocaml_orm_pool_stats_t : ocaml_orm_pool_stats_t typ

(**  Captures live pool telemetry statistics.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_pool_telemetry : ocaml_orm_pool_t ptr -> (ocaml_orm_pool_stats_t, ocaml_orm_error_t) result

(**  Destroys a connection pool and closes all idle connections.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_pool_destroy : ocaml_orm_pool_t ptr -> (unit, ocaml_orm_error_t) result

(**  Begins a database transaction on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_tx_begin : ocaml_orm_db_t ptr -> (unit, ocaml_orm_error_t) result

(**  Commits the active database transaction on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_tx_commit : ocaml_orm_db_t ptr -> (unit, ocaml_orm_error_t) result

(**  Rolls back the active database transaction on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_tx_rollback : ocaml_orm_db_t ptr -> (unit, ocaml_orm_error_t) result

(**  Creates a named savepoint within an active transaction.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_tx_savepoint : ocaml_orm_db_t ptr -> string -> (unit, ocaml_orm_error_t) result

(**  Releases a named savepoint within an active transaction.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_tx_release_savepoint : ocaml_orm_db_t ptr -> string -> (unit, ocaml_orm_error_t) result

(**  Rolls back to a named savepoint within an active transaction.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_tx_rollback_to_savepoint : ocaml_orm_db_t ptr -> string -> (unit, ocaml_orm_error_t) result

(**  Opaque prepared or cached SQL statement handle. *)
type ocaml_orm_stmt

(** Ctypes structure descriptor for ocaml_orm_stmt. *)
val ocaml_orm_stmt : ocaml_orm_stmt structure typ

(**  Typedef for opaque SQL statement handle. *)
type ocaml_orm_stmt_t = ocaml_orm_stmt structure

(** Ctypes descriptor for ocaml_orm_stmt_t. *)
val ocaml_orm_stmt_t : ocaml_orm_stmt_t typ

(**  Prepares a parameterized SQL statement on `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_prepare : ocaml_orm_db_t ptr -> string -> (ocaml_orm_stmt_t ptr, ocaml_orm_error_t) result

(**  Prepares a SQL statement pulling from `db`'s LRU statement cache when   enabled.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_prepare_cached : ocaml_orm_db_t ptr -> string -> (ocaml_orm_stmt_t ptr, ocaml_orm_error_t) result

(**  Advances `stmt` by one row.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_step : ocaml_orm_stmt_t ptr -> (int32, ocaml_orm_error_t) result

(**  Resets `stmt` for re-binding and re-execution.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_reset : ocaml_orm_stmt_t ptr -> (unit, ocaml_orm_error_t) result

(**  Finalizes (or returns to LRU cache) a prepared statement handle.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_finalize : ocaml_orm_stmt_t ptr -> (unit, ocaml_orm_error_t) result

(**  Binds SQL `NULL` at 1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_bind_null : ocaml_orm_stmt_t ptr -> int32 -> (unit, ocaml_orm_error_t) result

(**  Binds a boolean value at 1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_bind_bool : ocaml_orm_stmt_t ptr -> int32 -> int32 -> (unit, ocaml_orm_error_t) result

(**  Binds a 32-bit signed integer at 1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_bind_i32 : ocaml_orm_stmt_t ptr -> int32 -> int32 -> (unit, ocaml_orm_error_t) result

(**  Binds a 64-bit signed integer at 1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_bind_i64 : ocaml_orm_stmt_t ptr -> int32 -> int64 -> (unit, ocaml_orm_error_t) result

(**  Binds an IEEE-754 double at 1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_bind_f64 : ocaml_orm_stmt_t ptr -> int32 -> float -> (unit, ocaml_orm_error_t) result

(**  Binds a UTF-8 string slice of explicit `len` bytes at 1-based `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_bind_text : ocaml_orm_stmt_t ptr -> int32 -> string -> Unsigned.size_t -> (unit, ocaml_orm_error_t) result

(**  Binds a binary byte buffer at 1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_bind_blob : ocaml_orm_stmt_t ptr -> int32 -> string -> Unsigned.size_t -> (unit, ocaml_orm_error_t) result

(**  Marker byte alias mapped to zero-copy OCaml `Bigarray.Array1`. *)
type ocaml_orm_bigbytes_t = Unsigned.uint8

(** Ctypes descriptor for ocaml_orm_bigbytes_t. *)
val ocaml_orm_bigbytes_t : ocaml_orm_bigbytes_t typ

(**  Binds an out-of-heap OCaml `Bigarray` byte buffer with zero copying at   1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_bind_bigblob : ocaml_orm_stmt_t ptr -> int32 -> ocaml_orm_bigbytes_t ptr -> Unsigned.size_t -> (unit, ocaml_orm_error_t) result

(** Foreign C declaration. *)
type ocaml_orm_decimal_pod

(** Ctypes structure descriptor for ocaml_orm_decimal_pod. *)
val ocaml_orm_decimal_pod : ocaml_orm_decimal_pod structure typ

(**  Little-endian 128-bit unsigned unscaled mantissa *)
val ocaml_orm_decimal_pod_limbs : (Unsigned.uint32 Ctypes.carray, ocaml_orm_decimal_pod structure) field

(**  Fractional base-10 digits after radix point (0..38) *)
val ocaml_orm_decimal_pod_scale : (int32, ocaml_orm_decimal_pod structure) field

(**  0 for non-negative, 1 for negative *)
val ocaml_orm_decimal_pod_sign : (int32, ocaml_orm_decimal_pod structure) field

(**  Non-zero if NaN sentinel (rejected by SQL/COBOL) *)
val ocaml_orm_decimal_pod_is_nan : (int32, ocaml_orm_decimal_pod structure) field

(**  Typedef for POD 38-digit decimal value. *)
type ocaml_orm_decimal_pod_t = ocaml_orm_decimal_pod structure

(** Ctypes descriptor for ocaml_orm_decimal_pod_t. *)
val ocaml_orm_decimal_pod_t : ocaml_orm_decimal_pod_t typ

(**  Binds an exact 38-digit decimal value at 1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_bind_decimal : ocaml_orm_stmt_t ptr -> int32 -> ocaml_orm_decimal_pod_t ptr -> (unit, ocaml_orm_error_t) result

(**  Queries the number of result columns on `stmt`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_col_count : ocaml_orm_stmt_t ptr -> (int32, ocaml_orm_error_t) result

(**  Queries the 0-based result column name on `stmt`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_col_name : ocaml_orm_stmt_t ptr -> int32 -> (char ptr, ocaml_orm_error_t) result

(**  Checks whether 0-based result column `col_idx` is SQL `NULL`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_col_is_null : ocaml_orm_stmt_t ptr -> int32 -> (int32, ocaml_orm_error_t) result

(**  Reads a boolean value from 0-based column `col_idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_col_bool : ocaml_orm_stmt_t ptr -> int32 -> (int32, ocaml_orm_error_t) result

(**  Reads a 32-bit signed integer from 0-based column `col_idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_col_i32 : ocaml_orm_stmt_t ptr -> int32 -> (int32, ocaml_orm_error_t) result

(**  Reads a 64-bit signed integer from 0-based column `col_idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_col_i64 : ocaml_orm_stmt_t ptr -> int32 -> (int64, ocaml_orm_error_t) result

(**  Reads an IEEE-754 double from 0-based column `col_idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_col_f64 : ocaml_orm_stmt_t ptr -> int32 -> (float, ocaml_orm_error_t) result

(**  Reads a UTF-8 text column at 0-based `col_idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_col_text : ocaml_orm_stmt_t ptr -> int32 -> (char ptr, ocaml_orm_error_t) result

(**  Reads a binary BLOB column at 0-based `col_idx` into a heap byte   buffer.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_col_blob : ocaml_orm_stmt_t ptr -> int32 -> ((Unsigned.uint8 ptr * Unsigned.size_t), ocaml_orm_error_t) result

(**  Queries the byte length of a BLOB column at 0-based `col_idx` and   copies it directly into a caller-allocated `Bigarray` buffer when `cap`   suffices.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_col_bigblob_into : ocaml_orm_stmt_t ptr -> int32 -> ocaml_orm_bigbytes_t ptr -> Unsigned.size_t -> (Unsigned.size_t, ocaml_orm_error_t) result

(**  Reads an exact 38-digit decimal from 0-based column `col_idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_stmt_col_decimal : ocaml_orm_stmt_t ptr -> int32 -> (ocaml_orm_decimal_pod_t, ocaml_orm_error_t) result

(**  Opaque dynamic ORM table and relation metadata handle. *)
type ocaml_orm_schema

(** Ctypes structure descriptor for ocaml_orm_schema. *)
val ocaml_orm_schema : ocaml_orm_schema structure typ

(**  Typedef for opaque ORM schema handle. *)
type ocaml_orm_schema_t = ocaml_orm_schema structure

(** Ctypes descriptor for ocaml_orm_schema_t. *)
val ocaml_orm_schema_t : ocaml_orm_schema_t typ

(**  Allocates a mutable ORM table schema builder for `table_name`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_new : string -> (ocaml_orm_schema_t ptr, ocaml_orm_error_t) result

(** Foreign C declaration. *)
module Ocaml_orm_col_type : sig
  (** Enumerator constant. *)
  val ocaml_orm_col_null : int

  (** Enumerator constant. *)
  val ocaml_orm_col_bool : int

  (** Enumerator constant. *)
  val ocaml_orm_col_int32 : int

  (** Enumerator constant. *)
  val ocaml_orm_col_int64 : int

  (** Enumerator constant. *)
  val ocaml_orm_col_float64 : int

  (** Enumerator constant. *)
  val ocaml_orm_col_text : int

  (** Enumerator constant. *)
  val ocaml_orm_col_blob : int

  (** Enumerator constant. *)
  val ocaml_orm_col_decimal : int

  (** Polymorphic variant representation. *)
  type t = [
    | `OCAML_ORM_COL_NULL  (** Enumerator tag. *)
    | `OCAML_ORM_COL_BOOL  (** Enumerator tag. *)
    | `OCAML_ORM_COL_INT32  (** Enumerator tag. *)
    | `OCAML_ORM_COL_INT64  (** Enumerator tag. *)
    | `OCAML_ORM_COL_FLOAT64  (** Enumerator tag. *)
    | `OCAML_ORM_COL_TEXT  (** Enumerator tag. *)
    | `OCAML_ORM_COL_BLOB  (** Enumerator tag. *)
    | `OCAML_ORM_COL_DECIMAL  (** Enumerator tag. *)
    | `Unknown of int  (** Unrecognized integer code. *)
  ]

  (** Converts integer code to variant.
      @param v Integer code.
      @return Decoded variant tag. *)
  val of_int : int -> t

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  val to_int : t -> int

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  val to_result : t -> 'a -> ('a, t) result

  (** Ctypes view for enum values. *)
  val t_view : t typ
end

(** Foreign C declaration. *)
type ocaml_orm_col_type = Ocaml_orm_col_type.t

(** Ctypes view for ocaml_orm_col_type. *)
val ocaml_orm_col_type : ocaml_orm_col_type typ

(** Foreign C declaration. *)
type ocaml_orm_col_type_t = ocaml_orm_col_type

(** Ctypes descriptor for ocaml_orm_col_type_t. *)
val ocaml_orm_col_type_t : ocaml_orm_col_type_t typ

(**  Appends a typed column definition to an unsealed `schema`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @param _arg_6 Input argument.
    @param _arg_7 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_add_col : ocaml_orm_schema_t ptr -> string -> ocaml_orm_col_type_t -> int32 -> int32 -> int32 -> int32 -> int32 -> (int32, ocaml_orm_error_t) result

(**  Designates `col_idx` as the optimistic concurrency version column.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_set_version_col : ocaml_orm_schema_t ptr -> int32 -> (unit, ocaml_orm_error_t) result

(** Foreign C declaration. *)
module Ocaml_orm_rel_kind : sig
  (** Enumerator constant. *)
  val ocaml_orm_rel_one_to_one : int

  (** Enumerator constant. *)
  val ocaml_orm_rel_belongs_to : int

  (** Enumerator constant. *)
  val ocaml_orm_rel_one_to_many : int

  (** Enumerator constant. *)
  val ocaml_orm_rel_many_to_many : int

  (** Enumerator constant. *)
  val ocaml_orm_rel_has_many_through : int

  (** Polymorphic variant representation. *)
  type t = [
    | `OCAML_ORM_REL_ONE_TO_ONE  (** Enumerator tag. *)
    | `OCAML_ORM_REL_BELONGS_TO  (** Enumerator tag. *)
    | `OCAML_ORM_REL_ONE_TO_MANY  (** Enumerator tag. *)
    | `OCAML_ORM_REL_MANY_TO_MANY  (** Enumerator tag. *)
    | `OCAML_ORM_REL_HAS_MANY_THROUGH  (** Enumerator tag. *)
    | `Unknown of int  (** Unrecognized integer code. *)
  ]

  (** Converts integer code to variant.
      @param v Integer code.
      @return Decoded variant tag. *)
  val of_int : int -> t

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  val to_int : t -> int

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  val to_result : t -> 'a -> ('a, t) result

  (** Ctypes view for enum values. *)
  val t_view : t typ
end

(** Foreign C declaration. *)
type ocaml_orm_rel_kind = Ocaml_orm_rel_kind.t

(** Ctypes view for ocaml_orm_rel_kind. *)
val ocaml_orm_rel_kind : ocaml_orm_rel_kind typ

(** Foreign C declaration. *)
type ocaml_orm_rel_kind_t = ocaml_orm_rel_kind

(** Ctypes descriptor for ocaml_orm_rel_kind_t. *)
val ocaml_orm_rel_kind_t : ocaml_orm_rel_kind_t typ

(**  Registers a relationship descriptor on an unsealed `schema`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @param _arg_6 Input argument.
    @param _arg_7 Input argument.
    @param _arg_8 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_add_relation : ocaml_orm_schema_t ptr -> string -> ocaml_orm_rel_kind_t -> ocaml_orm_schema_t ptr -> string -> string -> string -> string -> string -> (unit, ocaml_orm_error_t) result

(**  Seals `schema`, computing aligned C struct offsets and query   templates.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_seal : ocaml_orm_schema_t ptr -> (unit, ocaml_orm_error_t) result

(**  Frees a schema handle and all owned metadata strings/templates.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_free : ocaml_orm_schema_t ptr -> (unit, ocaml_orm_error_t) result

(**  Opaque contiguous row buffer handle for single and batch CRUD. *)
type ocaml_orm_row_buf

(** Ctypes structure descriptor for ocaml_orm_row_buf. *)
val ocaml_orm_row_buf : ocaml_orm_row_buf structure typ

(**  Typedef for opaque row buffer handle. *)
type ocaml_orm_row_buf_t = ocaml_orm_row_buf structure

(** Ctypes descriptor for ocaml_orm_row_buf_t. *)
val ocaml_orm_row_buf_t : ocaml_orm_row_buf_t typ

(**  Allocates a contiguous `c-orm` row buffer for `row_count` records of   sealed `schema`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_new : ocaml_orm_schema_t ptr -> Unsigned.size_t -> (ocaml_orm_row_buf_t ptr, ocaml_orm_error_t) result

(**  Queries the active row count stored inside `buf`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_count : ocaml_orm_row_buf_t ptr -> (Unsigned.size_t, ocaml_orm_error_t) result

(**  Frees a row buffer and all nested column/relation heap allocations.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_free : ocaml_orm_row_buf_t ptr -> (unit, ocaml_orm_error_t) result

(**  Marks `(row_idx, col_idx)` as SQL `NULL` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_set_null : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> (unit, ocaml_orm_error_t) result

(**  Sets boolean column `col_idx` on `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_set_bool : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> int32 -> (unit, ocaml_orm_error_t) result

(**  Sets 32-bit integer column `col_idx` on `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_set_i32 : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> int32 -> (unit, ocaml_orm_error_t) result

(**  Sets 64-bit integer column `col_idx` on `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_set_i64 : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> int64 -> (unit, ocaml_orm_error_t) result

(**  Sets double-precision column `col_idx` on `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_set_f64 : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> float -> (unit, ocaml_orm_error_t) result

(**  Sets UTF-8 text column `col_idx` on `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_set_text : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> string -> (unit, ocaml_orm_error_t) result

(**  Sets binary BLOB column `col_idx` on `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_set_blob : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> string -> Unsigned.size_t -> (unit, ocaml_orm_error_t) result

(**  Sets exact 38-digit decimal column `col_idx` on `row_idx` inside   `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_set_decimal : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> ocaml_orm_decimal_pod_t ptr -> (unit, ocaml_orm_error_t) result

(**  Checks whether `(row_idx, col_idx)` is SQL `NULL` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_is_null : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> (int32, ocaml_orm_error_t) result

(**  Reads boolean column `col_idx` from `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_get_bool : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> (int32, ocaml_orm_error_t) result

(**  Reads 32-bit integer column `col_idx` from `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_get_i32 : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> (int32, ocaml_orm_error_t) result

(**  Reads 64-bit integer column `col_idx` from `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_get_i64 : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> (int64, ocaml_orm_error_t) result

(**  Reads double-precision column `col_idx` from `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_get_f64 : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> (float, ocaml_orm_error_t) result

(**  Reads UTF-8 text column `col_idx` from `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_get_text : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> (char ptr, ocaml_orm_error_t) result

(**  Reads binary BLOB column `col_idx` from `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_get_blob : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> ((Unsigned.uint8 ptr * Unsigned.size_t), ocaml_orm_error_t) result

(**  Reads exact 38-digit decimal column `col_idx` from `row_idx` inside   `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_row_buf_get_decimal : ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> int32 -> (ocaml_orm_decimal_pod_t, ocaml_orm_error_t) result

(** Foreign C declaration. *)
module Ocaml_orm_dialect : sig
  (** Enumerator constant. *)
  val ocaml_orm_dialect_sqlite : int

  (** Enumerator constant. *)
  val ocaml_orm_dialect_postgres : int

  (** Enumerator constant. *)
  val ocaml_orm_dialect_mysql : int

  (** Enumerator constant. *)
  val ocaml_orm_dialect_db2 : int

  (** Enumerator constant. *)
  val ocaml_orm_dialect_odbc : int

  (** Enumerator constant. *)
  val ocaml_orm_dialect_memory : int

  (** Polymorphic variant representation. *)
  type t = [
    | `OCAML_ORM_DIALECT_SQLITE  (** Enumerator tag. *)
    | `OCAML_ORM_DIALECT_POSTGRES  (** Enumerator tag. *)
    | `OCAML_ORM_DIALECT_MYSQL  (** Enumerator tag. *)
    | `OCAML_ORM_DIALECT_DB2  (** Enumerator tag. *)
    | `OCAML_ORM_DIALECT_ODBC  (** Enumerator tag. *)
    | `OCAML_ORM_DIALECT_MEMORY  (** Enumerator tag. *)
    | `Unknown of int  (** Unrecognized integer code. *)
  ]

  (** Converts integer code to variant.
      @param v Integer code.
      @return Decoded variant tag. *)
  val of_int : int -> t

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  val to_int : t -> int

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  val to_result : t -> 'a -> ('a, t) result

  (** Ctypes view for enum values. *)
  val t_view : t typ
end

(** Foreign C declaration. *)
type ocaml_orm_dialect = Ocaml_orm_dialect.t

(** Ctypes view for ocaml_orm_dialect. *)
val ocaml_orm_dialect : ocaml_orm_dialect typ

(** Foreign C declaration. *)
type ocaml_orm_dialect_t = ocaml_orm_dialect

(** Ctypes descriptor for ocaml_orm_dialect_t. *)
val ocaml_orm_dialect_t : ocaml_orm_dialect_t typ

(**  Emits dialect-specific `CREATE TABLE` DDL SQL for `schema`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_emit_create_table_sql : ocaml_orm_schema_t ptr -> ocaml_orm_dialect_t -> (char ptr, ocaml_orm_error_t) result

(**  Creates the table described by `schema` on `db` (`IF NOT EXISTS` when   supported).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_create_table : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_dialect_t -> (unit, ocaml_orm_error_t) result

(**  Validates row `0` in `row_buf` against `schema` NOT NULL and precision   rules.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_validate : ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> (unit, ocaml_orm_error_t) result

(**  Inserts row `0` of `row_buf` into `db` via `c_orm_insert`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_insert : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> (unit, ocaml_orm_error_t) result

(**  Inserts all rows of `batch_buf` in bulk via `c_orm_insert_batch`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_insert_batch : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> (unit, ocaml_orm_error_t) result

(**  Saves row `0` of `row_buf` via `c_orm_save`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_save : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> (unit, ocaml_orm_error_t) result

(**  Upserts row `0` of `row_buf` via `c_orm_upsert`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_upsert : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> (unit, ocaml_orm_error_t) result

(**  Upserts all rows of `batch_buf` in bulk via `c_orm_upsert_batch`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_upsert_batch : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> (unit, ocaml_orm_error_t) result

(**  Fetches a single record by 32-bit integer primary key.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_find_by_i32 : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> int32 -> (ocaml_orm_row_buf_t ptr, ocaml_orm_error_t) result

(**  Fetches a single record by UTF-8 string primary key.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_find_by_str : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> string -> (ocaml_orm_row_buf_t ptr, ocaml_orm_error_t) result

(**  Fetches a single record by exact 38-digit decimal primary key.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_find_by_decimal : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_decimal_pod_t ptr -> (ocaml_orm_row_buf_t ptr, ocaml_orm_error_t) result

(**  Fetches a single record matching all PK columns set on row `0` of   `key_buf` via `c_orm_find_by_composite_key`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_find_by_composite : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> (ocaml_orm_row_buf_t ptr, ocaml_orm_error_t) result

(**  Fetches and locks (`FOR UPDATE`) a record by 32-bit integer PK.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_find_for_update_i32 : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> int32 -> (ocaml_orm_row_buf_t ptr, ocaml_orm_error_t) result

(**  Fetches and locks (`FOR UPDATE`) a record by string PK.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_find_for_update_str : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> string -> (ocaml_orm_row_buf_t ptr, ocaml_orm_error_t) result

(**  Checks whether a record with 32-bit integer `pk` exists.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_exists_i32 : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> int32 -> (int32, ocaml_orm_error_t) result

(**  Checks whether a record with string `pk` exists.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_exists_str : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> string -> (int32, ocaml_orm_error_t) result

(**  Fetches all records of `schema` into a multi-row buffer.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_find_all : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> (ocaml_orm_row_buf_t ptr, ocaml_orm_error_t) result

(**  Opaque streaming chunked batch iterator handle. *)
type ocaml_orm_iter

(** Ctypes structure descriptor for ocaml_orm_iter. *)
val ocaml_orm_iter : ocaml_orm_iter structure typ

(**  Typedef for opaque batch iterator handle. *)
type ocaml_orm_iter_t = ocaml_orm_iter structure

(** Ctypes descriptor for ocaml_orm_iter_t. *)
val ocaml_orm_iter_t : ocaml_orm_iter_t typ

(**  Opens a streaming chunked batch iterator (`c_orm_find_batch_init`) for   `schema`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_iter_open : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> string -> Unsigned.size_t -> (ocaml_orm_iter_t ptr, ocaml_orm_error_t) result

(**  Fetches the next chunk of rows from `iter`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_iter_next : ocaml_orm_iter_t ptr -> ((ocaml_orm_row_buf_t ptr * Unsigned.size_t), ocaml_orm_error_t) result

(**  Closes and releases a streaming batch iterator handle.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_iter_close : ocaml_orm_iter_t ptr -> (unit, ocaml_orm_error_t) result

(**  Updates row `0` of `row_buf` by primary key via `c_orm_update`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_update : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> (unit, ocaml_orm_error_t) result

(**  Partially updates only the comma-separated `cols_csv` columns of row   `0` via `c_orm_update_partial`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_update_partial : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> string -> (unit, ocaml_orm_error_t) result

(**  Updates row `0` of `row_buf` using optimistic version-column checking   via `c_orm_update_optimistic`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_update_optimistic : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> (unit, ocaml_orm_error_t) result

(**  Updates all rows in `batch_buf` in bulk via `c_orm_update_batch`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_update_batch : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> (unit, ocaml_orm_error_t) result

(**  Updates a record by composite primary key via   `c_orm_update_by_composite_key`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_update_by_composite : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> (unit, ocaml_orm_error_t) result

(**  Deletes a record by 32-bit integer primary key.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_delete_by_i32 : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> int32 -> (unit, ocaml_orm_error_t) result

(**  Deletes a record by string primary key.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_delete_by_str : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> string -> (unit, ocaml_orm_error_t) result

(**  Deletes a record matching composite PK columns on row `0` of   `key_buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_delete_by_composite : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> (unit, ocaml_orm_error_t) result

(**  Deletes all records matching PKs in `batch_buf` via   `c_orm_delete_batch`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_delete_batch : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> (unit, ocaml_orm_error_t) result

(**  Deletes all rows from `schema`'s table via `c_orm_delete_all`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_delete_all : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> (unit, ocaml_orm_error_t) result

(**  Fetches parent record `pk` and eagerly loads `rel_name` children into   `out_children_buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_find_with_relation_i32 : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> int32 -> string -> ((ocaml_orm_row_buf_t ptr * ocaml_orm_row_buf_t ptr), ocaml_orm_error_t) result

(**  Lazily loads a paginated slice of `rel_name` related rows for parent   row `0` in `parent_buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_lazy_load_paginated : ocaml_orm_db_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> string -> Unsigned.size_t -> Unsigned.size_t -> (ocaml_orm_row_buf_t ptr, ocaml_orm_error_t) result

(**  Serializes row `row_idx` of `row_buf` to JSON via `c_orm_to_json`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_to_json : ocaml_orm_schema_t ptr -> ocaml_orm_row_buf_t ptr -> Unsigned.size_t -> (char ptr, ocaml_orm_error_t) result

(**  Deserializes a JSON object string into a 1-row buffer via   `c_orm_from_json`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_from_json : ocaml_orm_schema_t ptr -> string -> (ocaml_orm_row_buf_t ptr, ocaml_orm_error_t) result

(**  Opaque dynamic schema-less result-set handle. *)
type ocaml_orm_rs

(** Ctypes structure descriptor for ocaml_orm_rs. *)
val ocaml_orm_rs : ocaml_orm_rs structure typ

(**  Typedef for opaque dynamic result-set handle. *)
type ocaml_orm_rs_t = ocaml_orm_rs structure

(** Ctypes descriptor for ocaml_orm_rs_t. *)
val ocaml_orm_rs_t : ocaml_orm_rs_t typ

(**  Executes an arbitrary SQL SELECT query into a dynamic schema-less   result set (`c_orm_find_all_abstract`).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_query_abstract : ocaml_orm_db_t ptr -> string -> (ocaml_orm_rs_t ptr, ocaml_orm_error_t) result

(**  Queries the number of rows in dynamic result set `rs`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_rs_row_count : ocaml_orm_rs_t ptr -> (Unsigned.size_t, ocaml_orm_error_t) result

(**  Queries the number of columns on row `row_idx` (or `0` when non-empty)   in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_rs_col_count : ocaml_orm_rs_t ptr -> Unsigned.size_t -> (Unsigned.size_t, ocaml_orm_error_t) result

(**  Queries the column name at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_rs_col_name : ocaml_orm_rs_t ptr -> Unsigned.size_t -> Unsigned.size_t -> (char ptr, ocaml_orm_error_t) result

(**  Queries the variant column type at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_rs_col_type : ocaml_orm_rs_t ptr -> Unsigned.size_t -> Unsigned.size_t -> (ocaml_orm_col_type_t, ocaml_orm_error_t) result

(**  Checks whether `(row_idx, col_idx)` is `NULL` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_rs_is_null : ocaml_orm_rs_t ptr -> Unsigned.size_t -> Unsigned.size_t -> (int32, ocaml_orm_error_t) result

(**  Reads boolean value at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_rs_get_bool : ocaml_orm_rs_t ptr -> Unsigned.size_t -> Unsigned.size_t -> (int32, ocaml_orm_error_t) result

(**  Reads 32-bit integer value at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_rs_get_i32 : ocaml_orm_rs_t ptr -> Unsigned.size_t -> Unsigned.size_t -> (int32, ocaml_orm_error_t) result

(**  Reads 64-bit integer value at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_rs_get_i64 : ocaml_orm_rs_t ptr -> Unsigned.size_t -> Unsigned.size_t -> (int64, ocaml_orm_error_t) result

(**  Reads double value at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_rs_get_f64 : ocaml_orm_rs_t ptr -> Unsigned.size_t -> Unsigned.size_t -> (float, ocaml_orm_error_t) result

(**  Reads UTF-8 string value at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_rs_get_text : ocaml_orm_rs_t ptr -> Unsigned.size_t -> Unsigned.size_t -> (char ptr, ocaml_orm_error_t) result

(**  Reads binary BLOB value at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_rs_get_blob : ocaml_orm_rs_t ptr -> Unsigned.size_t -> Unsigned.size_t -> ((Unsigned.uint8 ptr * Unsigned.size_t), ocaml_orm_error_t) result

(**  Reads exact 38-digit decimal value at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_rs_get_decimal : ocaml_orm_rs_t ptr -> Unsigned.size_t -> Unsigned.size_t -> (ocaml_orm_decimal_pod_t, ocaml_orm_error_t) result

(**  Serializes dynamic result set `rs` to a JSON array string.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_rs_to_json : ocaml_orm_rs_t ptr -> (char ptr, ocaml_orm_error_t) result

(**  Deserializes a JSON object or single-row payload into a 1-row dynamic   result set.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_rs_from_json : string -> (ocaml_orm_rs_t ptr, ocaml_orm_error_t) result

(**  Frees a dynamic result-set handle.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_rs_free : ocaml_orm_rs_t ptr -> (unit, ocaml_orm_error_t) result

(**  Opaque arena-backed fluent SQL AST query handle. *)
type ocaml_orm_ast

(** Ctypes structure descriptor for ocaml_orm_ast. *)
val ocaml_orm_ast : ocaml_orm_ast structure typ

(**  Typedef for opaque SQL AST handle. *)
type ocaml_orm_ast_t = ocaml_orm_ast structure

(** Ctypes descriptor for ocaml_orm_ast_t. *)
val ocaml_orm_ast_t : ocaml_orm_ast_t typ

(**  Creates a new `SELECT` AST query builder for `table_name`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_new_select : string -> string -> (ocaml_orm_ast_t ptr, ocaml_orm_error_t) result

(**  Creates a new `INSERT INTO` AST query builder for `table_name`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_new_insert : string -> (ocaml_orm_ast_t ptr, ocaml_orm_error_t) result

(**  Creates a new `UPDATE` AST query builder for `table_name`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_new_update : string -> (ocaml_orm_ast_t ptr, ocaml_orm_error_t) result

(**  Creates a new `DELETE FROM` AST query builder for `table_name`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_new_delete : string -> (ocaml_orm_ast_t ptr, ocaml_orm_error_t) result

(**  Creates an upsert (`ON CONFLICT` / `ON DUPLICATE KEY` / `MERGE INTO`)   AST builder for sealed `schema`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_new_upsert : ocaml_orm_schema_t ptr -> (ocaml_orm_ast_t ptr, ocaml_orm_error_t) result

(**  Enables `SELECT DISTINCT` on `ast`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_set_distinct : ocaml_orm_ast_t ptr -> (unit, ocaml_orm_error_t) result

(**  Sets or appends projection column(s) on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_add_column : ocaml_orm_ast_t ptr -> string -> (unit, ocaml_orm_error_t) result

(**  Appends an aggregate or scalar SQL function projection `FUNC(arg) AS   alias`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_add_func_col : ocaml_orm_ast_t ptr -> string -> string -> string -> (unit, ocaml_orm_error_t) result

(**  Appends a `CAST(col AS target_type)` projection column on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_add_cast_col : ocaml_orm_ast_t ptr -> string -> string -> string -> (unit, ocaml_orm_error_t) result

(**  Appends a window function `FUNC OVER (PARTITION BY ... ORDER BY ...)`   projection column on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_add_window_col : ocaml_orm_ast_t ptr -> string -> string -> string -> string -> (unit, ocaml_orm_error_t) result

(**  Adds a comparison predicate (`=`, `!=`, `<`, `<=`, `>`, `>=`, `LIKE`)   with a string or unquoted literal operand, combined via `AND` (`is_or == 0`)   or `OR` (`is_or != 0`).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_where_cmp : ocaml_orm_ast_t ptr -> int32 -> string -> string -> string -> int32 -> (unit, ocaml_orm_error_t) result

(**  Adds an exact decimal comparison predicate on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_where_cmp_decimal : ocaml_orm_ast_t ptr -> int32 -> string -> string -> ocaml_orm_decimal_pod_t ptr -> (unit, ocaml_orm_error_t) result

(**  Adds a `col BETWEEN low AND high` 64-bit integer predicate on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_where_between_i64 : ocaml_orm_ast_t ptr -> int32 -> string -> int64 -> int64 -> (unit, ocaml_orm_error_t) result

(**  Adds `col IS \[NOT\] NULL` predicate on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_where_is_null : ocaml_orm_ast_t ptr -> int32 -> string -> int32 -> (unit, ocaml_orm_error_t) result

(**  Adds `col IN (...)` predicate from a comma-separated list on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_where_in_csv : ocaml_orm_ast_t ptr -> int32 -> string -> string -> (unit, ocaml_orm_error_t) result

(**  Adds `\[NOT\] EXISTS (subquery)` predicate on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_where_exists : ocaml_orm_ast_t ptr -> int32 -> ocaml_orm_ast_t ptr -> int32 -> (unit, ocaml_orm_error_t) result

(**  Adds a raw SQL `WHERE` predicate expression on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_where_raw : ocaml_orm_ast_t ptr -> int32 -> string -> (unit, ocaml_orm_error_t) result

(**  Appends a `JOIN` clause (`INNER`, `LEFT`, `RIGHT`) on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_add_join : ocaml_orm_ast_t ptr -> string -> string -> string -> string -> (unit, ocaml_orm_error_t) result

(**  Sets the `GROUP BY` column list on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_add_group_by : ocaml_orm_ast_t ptr -> string -> (unit, ocaml_orm_error_t) result

(**  Sets the `HAVING` predicate expression on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_set_having : ocaml_orm_ast_t ptr -> string -> (unit, ocaml_orm_error_t) result

(**  Appends an `ORDER BY column \[ASC|DESC\]` clause on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_add_order_by : ocaml_orm_ast_t ptr -> string -> int32 -> (unit, ocaml_orm_error_t) result

(**  Sets `LIMIT` and/or `OFFSET` (`< 0` leaves unset) on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_set_limit_offset : ocaml_orm_ast_t ptr -> int64 -> int64 -> (unit, ocaml_orm_error_t) result

(**  Prepends a `WITH alias AS (cte_query)` Common Table Expression on   `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_add_cte : ocaml_orm_ast_t ptr -> string -> ocaml_orm_ast_t ptr -> (unit, ocaml_orm_error_t) result

(**  Appends a `UNION` or `UNION ALL` branch query on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_add_union : ocaml_orm_ast_t ptr -> ocaml_orm_ast_t ptr -> int32 -> (unit, ocaml_orm_error_t) result

(**  Appends a column assignment (`INSERT` / `UPDATE`) on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_assign : ocaml_orm_ast_t ptr -> string -> string -> int32 -> (unit, ocaml_orm_error_t) result

(**  Appends an exact decimal column assignment (`INSERT` / `UPDATE`) on   `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_assign_decimal : ocaml_orm_ast_t ptr -> string -> ocaml_orm_decimal_pod_t ptr -> (unit, ocaml_orm_error_t) result

(**  Enables row-level locking (`FOR UPDATE` / `FOR FETCH ONLY`) on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_set_for_update : ocaml_orm_ast_t ptr -> int32 -> (unit, ocaml_orm_error_t) result

(** Foreign C declaration. *)
module Ocaml_orm_isolation : sig
  (** Enumerator constant. *)
  val ocaml_orm_isolation_ur : int

  (** Enumerator constant. *)
  val ocaml_orm_isolation_cs : int

  (** Enumerator constant. *)
  val ocaml_orm_isolation_rs : int

  (** Enumerator constant. *)
  val ocaml_orm_isolation_rr : int

  (** Polymorphic variant representation. *)
  type t = [
    | `OCAML_ORM_ISOLATION_UR  (** Enumerator tag. *)
    | `OCAML_ORM_ISOLATION_CS  (** Enumerator tag. *)
    | `OCAML_ORM_ISOLATION_RS  (** Enumerator tag. *)
    | `OCAML_ORM_ISOLATION_RR  (** Enumerator tag. *)
    | `Unknown of int  (** Unrecognized integer code. *)
  ]

  (** Converts integer code to variant.
      @param v Integer code.
      @return Decoded variant tag. *)
  val of_int : int -> t

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  val to_int : t -> int

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  val to_result : t -> 'a -> ('a, t) result

  (** Ctypes view for enum values. *)
  val t_view : t typ
end

(** Foreign C declaration. *)
type ocaml_orm_isolation = Ocaml_orm_isolation.t

(** Ctypes view for ocaml_orm_isolation. *)
val ocaml_orm_isolation : ocaml_orm_isolation typ

(** Foreign C declaration. *)
type ocaml_orm_isolation_t = ocaml_orm_isolation

(** Ctypes descriptor for ocaml_orm_isolation_t. *)
val ocaml_orm_isolation_t : ocaml_orm_isolation_t typ

(**  Sets an IBM Db2 query-level isolation clause (`WITH   UR`/`CS`/`RS`/`RR`) on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_set_db2_isolation : ocaml_orm_ast_t ptr -> ocaml_orm_isolation_t -> (unit, ocaml_orm_error_t) result

(**  Appends a `RETURNING` (or Db2 `SELECT ... FROM FINAL TABLE`) clause on   `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_add_returning : ocaml_orm_ast_t ptr -> string -> (unit, ocaml_orm_error_t) result

(**  Renders `ast` into a dialect-specific SQL string (inlining bound   literals safely or emitting dialect SQL).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_to_sql : ocaml_orm_ast_t ptr -> ocaml_orm_dialect_t -> (char ptr, ocaml_orm_error_t) result

(**  Executes `ast` against `db` and returns any produced rows as a dynamic   result set.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_exec : ocaml_orm_db_t ptr -> ocaml_orm_ast_t ptr -> (ocaml_orm_rs_t ptr, ocaml_orm_error_t) result

(**  Releases an AST query handle and its arena memory.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ast_free : ocaml_orm_ast_t ptr -> (unit, ocaml_orm_error_t) result

(**  Parses an ASCII base-10 or scientific string into a 38-digit POD   decimal.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_dec_from_str : string -> (ocaml_orm_decimal_pod_t, ocaml_orm_error_t) result

(**  Formats a POD decimal into its canonical base-10 string.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_dec_to_str : ocaml_orm_decimal_pod_t ptr -> (char ptr, ocaml_orm_error_t) result

(**  Converts a signed 64-bit integer into a scale-0 POD decimal.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_dec_from_i64 : int64 -> (ocaml_orm_decimal_pod_t, ocaml_orm_error_t) result

(** Foreign C declaration. *)
module Ocaml_orm_round_mode : sig
  (** Enumerator constant. *)
  val ocaml_orm_round_truncate : int

  (** Enumerator constant. *)
  val ocaml_orm_round_half_up : int

  (** Enumerator constant. *)
  val ocaml_orm_round_half_even : int

  (** Enumerator constant. *)
  val ocaml_orm_round_error_if_inexact : int

  (** Polymorphic variant representation. *)
  type t = [
    | `OCAML_ORM_ROUND_TRUNCATE  (** Enumerator tag. *)
    | `OCAML_ORM_ROUND_HALF_UP  (** Enumerator tag. *)
    | `OCAML_ORM_ROUND_HALF_EVEN  (** Enumerator tag. *)
    | `OCAML_ORM_ROUND_ERROR_IF_INEXACT  (** Enumerator tag. *)
    | `Unknown of int  (** Unrecognized integer code. *)
  ]

  (** Converts integer code to variant.
      @param v Integer code.
      @return Decoded variant tag. *)
  val of_int : int -> t

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  val to_int : t -> int

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  val to_result : t -> 'a -> ('a, t) result

  (** Ctypes view for enum values. *)
  val t_view : t typ
end

(** Foreign C declaration. *)
type ocaml_orm_round_mode = Ocaml_orm_round_mode.t

(** Ctypes view for ocaml_orm_round_mode. *)
val ocaml_orm_round_mode : ocaml_orm_round_mode typ

(** Foreign C declaration. *)
type ocaml_orm_round_mode_t = ocaml_orm_round_mode

(** Ctypes descriptor for ocaml_orm_round_mode_t. *)
val ocaml_orm_round_mode_t : ocaml_orm_round_mode_t typ

(**  Converts a POD decimal to a signed 64-bit integer under `mode`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_dec_to_i64 : ocaml_orm_decimal_pod_t ptr -> ocaml_orm_round_mode_t -> (int64, ocaml_orm_error_t) result

(**  Computes exact fixed-point sum `a + b`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_dec_add : ocaml_orm_decimal_pod_t ptr -> ocaml_orm_decimal_pod_t ptr -> (ocaml_orm_decimal_pod_t, ocaml_orm_error_t) result

(**  Computes exact fixed-point difference `a - b`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_dec_sub : ocaml_orm_decimal_pod_t ptr -> ocaml_orm_decimal_pod_t ptr -> (ocaml_orm_decimal_pod_t, ocaml_orm_error_t) result

(**  Computes fixed-point product `a  b` bounded to `max_scale`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_dec_mul : ocaml_orm_decimal_pod_t ptr -> ocaml_orm_decimal_pod_t ptr -> int32 -> ocaml_orm_round_mode_t -> (ocaml_orm_decimal_pod_t, ocaml_orm_error_t) result

(**  Computes fixed-point quotient `a / b` rounded to `result_scale`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_dec_div : ocaml_orm_decimal_pod_t ptr -> ocaml_orm_decimal_pod_t ptr -> int32 -> ocaml_orm_round_mode_t -> (ocaml_orm_decimal_pod_t, ocaml_orm_error_t) result

(**  Numerically compares two POD decimals (`-1`, `0`, or `1`).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_dec_cmp : ocaml_orm_decimal_pod_t ptr -> ocaml_orm_decimal_pod_t ptr -> (int32, ocaml_orm_error_t) result

(**  Rescales `dec` to `(precision, scale)` using `mode`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_dec_rescale : ocaml_orm_decimal_pod_t ptr -> int32 -> int32 -> ocaml_orm_round_mode_t -> (ocaml_orm_decimal_pod_t, ocaml_orm_error_t) result

(**  Packs a POD decimal into COBOL `COMP-3` (`PACKED-DECIMAL`) bytes.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_dec_to_comp3 : ocaml_orm_decimal_pod_t ptr -> int32 -> int32 -> int32 -> ((Unsigned.uint8 ptr * Unsigned.size_t), ocaml_orm_error_t) result

(**  Unpacks COBOL `COMP-3` (`PACKED-DECIMAL`) bytes into a POD decimal.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_dec_from_comp3 : string -> Unsigned.size_t -> int32 -> (ocaml_orm_decimal_pod_t, ocaml_orm_error_t) result

(**  Packs a POD decimal into COBOL Zoned Decimal (`USAGE DISPLAY`) bytes.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @param _arg_6 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_dec_to_zoned : ocaml_orm_decimal_pod_t ptr -> int32 -> int32 -> int32 -> int32 -> int32 -> int32 -> ((Unsigned.uint8 ptr * Unsigned.size_t), ocaml_orm_error_t) result

(**  Unpacks COBOL Zoned Decimal (`USAGE DISPLAY`) bytes into a POD   decimal.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @param _arg_6 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_dec_from_zoned : string -> Unsigned.size_t -> int32 -> int32 -> int32 -> int32 -> int32 -> (ocaml_orm_decimal_pod_t, ocaml_orm_error_t) result

(**  Encodes a 64-bit integer into a 2-, 4-, or 8-byte COBOL `COMP` /   `COMP-5` buffer.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_i64_to_comp : int64 -> Unsigned.size_t -> int32 -> ((Unsigned.uint8 ptr * Unsigned.size_t), ocaml_orm_error_t) result

(**  Decodes a 2-, 4-, or 8-byte COBOL `COMP` / `COMP-5` buffer into   `int64_t`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_i64_from_comp : string -> Unsigned.size_t -> int32 -> int32 -> (int64, ocaml_orm_error_t) result

(** Foreign C declaration. *)
module Ocaml_orm_codepage : sig
  (** Enumerator constant. *)
  val ocaml_orm_cp_utf8 : int

  (** Enumerator constant. *)
  val ocaml_orm_cp_ascii : int

  (** Enumerator constant. *)
  val ocaml_orm_cp_ibm037 : int

  (** Enumerator constant. *)
  val ocaml_orm_cp_ibm1047 : int

  (** Enumerator constant. *)
  val ocaml_orm_cp_ibm500 : int

  (** Enumerator constant. *)
  val ocaml_orm_cp_ibm1140 : int

  (** Polymorphic variant representation. *)
  type t = [
    | `OCAML_ORM_CP_UTF8  (** Enumerator tag. *)
    | `OCAML_ORM_CP_ASCII  (** Enumerator tag. *)
    | `OCAML_ORM_CP_IBM037  (** Enumerator tag. *)
    | `OCAML_ORM_CP_IBM1047  (** Enumerator tag. *)
    | `OCAML_ORM_CP_IBM500  (** Enumerator tag. *)
    | `OCAML_ORM_CP_IBM1140  (** Enumerator tag. *)
    | `Unknown of int  (** Unrecognized integer code. *)
  ]

  (** Converts integer code to variant.
      @param v Integer code.
      @return Decoded variant tag. *)
  val of_int : int -> t

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  val to_int : t -> int

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  val to_result : t -> 'a -> ('a, t) result

  (** Ctypes view for enum values. *)
  val t_view : t typ
end

(** Foreign C declaration. *)
type ocaml_orm_codepage = Ocaml_orm_codepage.t

(** Ctypes view for ocaml_orm_codepage. *)
val ocaml_orm_codepage : ocaml_orm_codepage typ

(** Foreign C declaration. *)
type ocaml_orm_codepage_t = ocaml_orm_codepage

(** Ctypes descriptor for ocaml_orm_codepage_t. *)
val ocaml_orm_codepage_t : ocaml_orm_codepage_t typ

(**  Transcodes single-byte EBCDIC/ASCII bytes into a NUL-terminated UTF-8   string.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_ebcdic_to_utf8 : ocaml_orm_codepage_t -> string -> Unsigned.size_t -> (char ptr, ocaml_orm_error_t) result

(**  Transcodes a UTF-8 string into single-byte EBCDIC/ASCII bytes.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_utf8_to_ebcdic : ocaml_orm_codepage_t -> string -> Unsigned.size_t -> ((Unsigned.uint8 ptr * Unsigned.size_t), ocaml_orm_error_t) result

(**  Formats a UTF-8 string into a fixed-width space-padded COBOL `PIC X`   byte field (`0x40` pad in EBCDIC, `0x20` in ASCII/UTF-8).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_format_alpha : string -> Unsigned.size_t -> ocaml_orm_codepage_t -> int32 -> int32 -> ((Unsigned.uint8 ptr * Unsigned.size_t), ocaml_orm_error_t) result

(**  Extracts a fixed-width COBOL `PIC X` byte field into a UTF-8 string.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_extract_alpha : string -> Unsigned.size_t -> ocaml_orm_codepage_t -> int32 -> (char ptr, ocaml_orm_error_t) result

(**  Encodes UTF-8 text into UTF-16LE or UTF-16BE (`GRAPHIC` CCSID 1200)   bytes.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_utf8_to_utf16 : string -> Unsigned.size_t -> int32 -> ((Unsigned.uint8 ptr * Unsigned.size_t), ocaml_orm_error_t) result

(**  Decodes UTF-16LE or UTF-16BE (`GRAPHIC` CCSID 1200) bytes into UTF-8.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_utf16_to_utf8 : string -> Unsigned.size_t -> int32 -> (char ptr, ocaml_orm_error_t) result

(** Foreign C declaration. *)
module Ocaml_orm_cpy_format : sig
  (** Enumerator constant. *)
  val ocaml_orm_cpy_auto : int

  (** Enumerator constant. *)
  val ocaml_orm_cpy_fixed : int

  (** Enumerator constant. *)
  val ocaml_orm_cpy_free : int

  (** Polymorphic variant representation. *)
  type t = [
    | `OCAML_ORM_CPY_AUTO  (** Enumerator tag. *)
    | `OCAML_ORM_CPY_FIXED  (** Enumerator tag. *)
    | `OCAML_ORM_CPY_FREE  (** Enumerator tag. *)
    | `Unknown of int  (** Unrecognized integer code. *)
  ]

  (** Converts integer code to variant.
      @param v Integer code.
      @return Decoded variant tag. *)
  val of_int : int -> t

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  val to_int : t -> int

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  val to_result : t -> 'a -> ('a, t) result

  (** Ctypes view for enum values. *)
  val t_view : t typ
end

(** Foreign C declaration. *)
type ocaml_orm_cpy_format = Ocaml_orm_cpy_format.t

(** Ctypes view for ocaml_orm_cpy_format. *)
val ocaml_orm_cpy_format : ocaml_orm_cpy_format typ

(** Foreign C declaration. *)
type ocaml_orm_cpy_format_t = ocaml_orm_cpy_format

(** Ctypes descriptor for ocaml_orm_cpy_format_t. *)
val ocaml_orm_cpy_format_t : ocaml_orm_cpy_format_t typ

(**  Opaque parsed COBOL Copybook (`.cpy` / `DCLGEN`) handle. *)
type ocaml_orm_copybook

(** Ctypes structure descriptor for ocaml_orm_copybook. *)
val ocaml_orm_copybook : ocaml_orm_copybook structure typ

(**  Typedef for opaque COBOL Copybook handle. *)
type ocaml_orm_copybook_t = ocaml_orm_copybook structure

(** Ctypes descriptor for ocaml_orm_copybook_t. *)
val ocaml_orm_copybook_t : ocaml_orm_copybook_t typ

(**  Parses a COBOL Copybook (`.cpy`) file from disk.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_parse_file : string -> ocaml_orm_cpy_format_t -> (ocaml_orm_copybook_t ptr, ocaml_orm_error_t) result

(**  Parses a COBOL Copybook (`.cpy` / `DCLGEN`) source string.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_parse_str : string -> ocaml_orm_cpy_format_t -> (ocaml_orm_copybook_t ptr, ocaml_orm_error_t) result

(** Foreign C declaration. *)
type ocaml_orm_cpy_info

(** Ctypes structure descriptor for ocaml_orm_cpy_info. *)
val ocaml_orm_cpy_info : ocaml_orm_cpy_info structure typ

(**  COBOL `01` record identifier *)
val ocaml_orm_cpy_info_record_name : (char Ctypes.carray, ocaml_orm_cpy_info structure) field

(**  Derived or `DCLGEN` SQL table identifier *)
val ocaml_orm_cpy_info_sql_table_name : (char Ctypes.carray, ocaml_orm_cpy_info structure) field

(**  Total static wire byte length *)
val ocaml_orm_cpy_info_total_byte_size : (Unsigned.uint32, ocaml_orm_cpy_info structure) field

(**  Number of flattened elementary leaf fields *)
val ocaml_orm_cpy_info_field_count : (Unsigned.uint32, ocaml_orm_cpy_info structure) field

(**  Non-zero if `EXEC SQL DECLARE` was present *)
val ocaml_orm_cpy_info_has_exec_sql : (int32, ocaml_orm_cpy_info structure) field

(**  Typedef for POD COBOL Copybook summary. *)
type ocaml_orm_cpy_info_t = ocaml_orm_cpy_info structure

(** Ctypes descriptor for ocaml_orm_cpy_info_t. *)
val ocaml_orm_cpy_info_t : ocaml_orm_cpy_info_t typ

(**  Retrieves summary metadata for `cpy`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_get_info : ocaml_orm_copybook_t ptr -> (ocaml_orm_cpy_info_t, ocaml_orm_error_t) result

(** Foreign C declaration. *)
type ocaml_orm_col_info

(** Ctypes structure descriptor for ocaml_orm_col_info. *)
val ocaml_orm_col_info : ocaml_orm_col_info structure typ

(**  Normalized field or SQL column name *)
val ocaml_orm_col_info_name : (char Ctypes.carray, ocaml_orm_col_info structure) field

(**  Original COBOL identifier (or SQL type name) *)
val ocaml_orm_col_info_cobol_name : (char Ctypes.carray, ocaml_orm_col_info structure) field

(**  Mapped `ocaml_orm_col_type_t` code *)
val ocaml_orm_col_info_col_type : (int32, ocaml_orm_col_info structure) field

(**  COBOL `USAGE` code (`0` for plain SQL column) *)
val ocaml_orm_col_info_usage : (int32, ocaml_orm_col_info structure) field

(**  0-based wire byte offset *)
val ocaml_orm_col_info_byte_offset : (int32, ocaml_orm_col_info structure) field

(**  Wire or display byte length *)
val ocaml_orm_col_info_byte_size : (int32, ocaml_orm_col_info structure) field

(**  Total numeric digits (`1..38`, or `0`) *)
val ocaml_orm_col_info_precision : (int32, ocaml_orm_col_info structure) field

(**  Fractional numeric digits (`0..38`) *)
val ocaml_orm_col_info_scale : (int32, ocaml_orm_col_info structure) field

(**  Non-zero if signed numeric field *)
val ocaml_orm_col_info_is_signed : (int32, ocaml_orm_col_info structure) field

(**  Non-zero if SQL `NULL` is allowed *)
val ocaml_orm_col_info_is_nullable : (int32, ocaml_orm_col_info structure) field

(**  Non-zero if primary key column *)
val ocaml_orm_col_info_is_pk : (int32, ocaml_orm_col_info structure) field

(**  Attached level-`88` condition count *)
val ocaml_orm_col_info_condition_cnt : (int32, ocaml_orm_col_info structure) field

(**  Typedef for POD column / Copybook field descriptor. *)
type ocaml_orm_col_info_t = ocaml_orm_col_info structure

(** Ctypes descriptor for ocaml_orm_col_info_t. *)
val ocaml_orm_col_info_t : ocaml_orm_col_info_t typ

(**  Retrieves metadata for 0-based flattened elementary field `field_idx`   in `cpy`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_get_field_info : ocaml_orm_copybook_t ptr -> Unsigned.size_t -> (ocaml_orm_col_info_t, ocaml_orm_error_t) result

(**  Emits dialect-specific SQL `CREATE TABLE` DDL (including level-`88`   `CHECK` constraints) from `cpy`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_emit_ddl : ocaml_orm_copybook_t ptr -> ocaml_orm_dialect_t -> (char ptr, ocaml_orm_error_t) result

(**  Generates a COBOL Copybook (`.cpy` or Db2 `DCLGEN`) from SQL `CREATE   TABLE` DDL.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_sql_to_cpy : string -> ocaml_orm_cpy_format_t -> int32 -> (char ptr, ocaml_orm_error_t) result

(**  Validates a JSON field-map record against all level-`88` condition   domains on `cpy`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_validate_88 : ocaml_orm_copybook_t ptr -> string -> (unit, ocaml_orm_error_t) result

(**  Packs a JSON field-map record into a binary mainframe COBOL wire   buffer (`COMP-3`, `COMP`, Zoned, `EBCDIC`, `GRAPHIC`).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_pack_wire : ocaml_orm_copybook_t ptr -> string -> ocaml_orm_codepage_t -> int32 -> ((Unsigned.uint8 ptr * Unsigned.size_t), ocaml_orm_error_t) result

(**  Unpacks a binary mainframe COBOL wire buffer into a JSON field-map   object.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_unpack_wire : ocaml_orm_copybook_t ptr -> string -> Unsigned.size_t -> ocaml_orm_codepage_t -> int32 -> (char ptr, ocaml_orm_error_t) result

(**  Creates the SQL table corresponding to `cpy` on `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_crud_create_table : ocaml_orm_db_t ptr -> ocaml_orm_copybook_t ptr -> ocaml_orm_dialect_t -> (unit, ocaml_orm_error_t) result

(**  Unpacks a binary COBOL wire record, validates level-`88` domains, and   inserts it into `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_crud_insert : ocaml_orm_db_t ptr -> ocaml_orm_copybook_t ptr -> string -> Unsigned.size_t -> ocaml_orm_codepage_t -> int32 -> (unit, ocaml_orm_error_t) result

(**  Unpacks a binary COBOL wire record and upserts it into `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_crud_upsert : ocaml_orm_db_t ptr -> ocaml_orm_copybook_t ptr -> string -> Unsigned.size_t -> ocaml_orm_codepage_t -> int32 -> (unit, ocaml_orm_error_t) result

(**  Fetches a SQL row by 32-bit integer PK and packs it directly into a   binary COBOL wire record.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_crud_find_i32 : ocaml_orm_db_t ptr -> ocaml_orm_copybook_t ptr -> int32 -> ocaml_orm_codepage_t -> int32 -> ((Unsigned.uint8 ptr * Unsigned.size_t), ocaml_orm_error_t) result

(**  Fetches a SQL row by string PK and packs it directly into a binary   COBOL wire record.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_crud_find_str : ocaml_orm_db_t ptr -> ocaml_orm_copybook_t ptr -> string -> ocaml_orm_codepage_t -> int32 -> ((Unsigned.uint8 ptr * Unsigned.size_t), ocaml_orm_error_t) result

(**  Unpacks a binary COBOL wire record and updates the matching SQL row on   `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_crud_update : ocaml_orm_db_t ptr -> ocaml_orm_copybook_t ptr -> string -> Unsigned.size_t -> ocaml_orm_codepage_t -> int32 -> (unit, ocaml_orm_error_t) result

(**  Deletes a SQL row by 32-bit integer PK using `cpy`'s table metadata.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_crud_delete_i32 : ocaml_orm_db_t ptr -> ocaml_orm_copybook_t ptr -> int32 -> (unit, ocaml_orm_error_t) result

(**  Releases a parsed COBOL Copybook handle and its synthesized metadata.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_cpy_free : ocaml_orm_copybook_t ptr -> (unit, ocaml_orm_error_t) result

(**  Opaque schema migration runner handle. *)
type ocaml_orm_migration

(** Ctypes structure descriptor for ocaml_orm_migration. *)
val ocaml_orm_migration : ocaml_orm_migration structure typ

(**  Typedef for opaque migration runner handle. *)
type ocaml_orm_migration_t = ocaml_orm_migration structure

(** Ctypes descriptor for ocaml_orm_migration_t. *)
val ocaml_orm_migration_t : ocaml_orm_migration_t typ

(**  Initializes a migration runner scanning SQL migration scripts in   `dir_path` and ensuring the tracking table exists on `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_mig_init : ocaml_orm_db_t ptr -> string -> (ocaml_orm_migration_t ptr, ocaml_orm_error_t) result

(**  Applies pending UP migrations from `mig`'s directory.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_mig_up : ocaml_orm_migration_t ptr -> int32 -> (int32, ocaml_orm_error_t) result

(**  Rolls back the last `steps` applied migrations using DOWN scripts.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_mig_down : ocaml_orm_migration_t ptr -> Unsigned.size_t -> int32 -> (unit, ocaml_orm_error_t) result

(**  Verifies SHA-256 checksums of all applied migrations against on-disk   files in `mig`'s directory.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_mig_verify : ocaml_orm_migration_t ptr -> (int32, ocaml_orm_error_t) result

(**  Queries the latest applied migration version string and total applied   count.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_mig_version : ocaml_orm_migration_t ptr -> ((char ptr * int32), ocaml_orm_error_t) result

(**  Releases a migration runner handle.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_mig_free : ocaml_orm_migration_t ptr -> (unit, ocaml_orm_error_t) result

(**  Introspects live columns of `table_name` on `db` into a dynamic result   set.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_inspect_table : ocaml_orm_db_t ptr -> string -> (ocaml_orm_rs_t ptr, ocaml_orm_error_t) result

(**  Parses SQL `CREATE TABLE` DDL statements using `c-orm`'s SQL parser   and returns a structured JSON array describing tables, columns, types, PKs,   nullability, precision/scale, and foreign keys (for `Codegen.sql_to_ocaml`).
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_sql_parse_ddl_json : string -> (char ptr, ocaml_orm_error_t) result

(**  Computes UP and DOWN SQL migration scripts between `old_schema` and   `new_schema` via `cdd_c_meta_diff_to_sql`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_schema_diff_sql : ocaml_orm_schema_t ptr -> ocaml_orm_schema_t ptr -> ocaml_orm_dialect_t -> ((char ptr * char ptr), ocaml_orm_error_t) result

(**  Emits a `CREATE \[UNIQUE\] INDEX` SQL statement.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_emit_create_index_sql : string -> string -> string -> int32 -> (char ptr, ocaml_orm_error_t) result

(**  Emits a `DROP INDEX` SQL statement.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_emit_drop_index_sql : string -> (char ptr, ocaml_orm_error_t) result

(**  Opaque hash-routed database shard manager handle. *)
type ocaml_orm_shard

(** Ctypes structure descriptor for ocaml_orm_shard. *)
val ocaml_orm_shard : ocaml_orm_shard structure typ

(**  Typedef for opaque shard manager handle. *)
type ocaml_orm_shard_t = ocaml_orm_shard structure

(** Ctypes descriptor for ocaml_orm_shard_t. *)
val ocaml_orm_shard_t : ocaml_orm_shard_t typ

(**  Creates a hash-routed database shard manager with `num_shards` slots.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_shard_create : Unsigned.size_t -> (ocaml_orm_shard_t ptr, ocaml_orm_error_t) result

(**  Binds database connection `node_db` to 0-based `shard_idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_shard_add_node : ocaml_orm_shard_t ptr -> Unsigned.size_t -> ocaml_orm_db_t ptr -> (unit, ocaml_orm_error_t) result

(**  Computes deterministic shard slot index for a 64-bit integer key.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_shard_route_i64 : ocaml_orm_shard_t ptr -> int64 -> (Unsigned.size_t, ocaml_orm_error_t) result

(**  Computes deterministic shard slot index for a string routing key via   `c_orm_shard_route_hash`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_shard_route_str : ocaml_orm_shard_t ptr -> string -> (Unsigned.size_t, ocaml_orm_error_t) result

(**  Executes `sql` across all configured shards and merges all returned   rows into a single dynamic result set.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_shard_scatter_gather_sql : ocaml_orm_shard_t ptr -> string -> (ocaml_orm_rs_t ptr, ocaml_orm_error_t) result

(**  Releases a shard manager handle (without closing caller-owned node   connections).
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_shard_free : ocaml_orm_shard_t ptr -> (unit, ocaml_orm_error_t) result

(**  Generates a cryptographically random RFC 4122 UUID v4 string.
    @param () Unit argument.
    @return Wrapped call result. *)
val ocaml_orm_uuid_v4 : unit -> (char ptr, ocaml_orm_error_t) result

(**  Retrieves the 5-character ANSI SQLSTATE on an ODBC or Db2 connection   (`"00000"` when none or non-ODBC).
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_odbc_get_sqlstate : ocaml_orm_db_t ptr -> (char ptr, ocaml_orm_error_t) result

(**  Sets the transaction isolation level on an ODBC connection.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_odbc_set_isolation : ocaml_orm_db_t ptr -> ocaml_orm_isolation_t -> (unit, ocaml_orm_error_t) result

(**  Configures IBM Db2 Workload Manager (WLM) client registers.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_db2_set_client_info : ocaml_orm_db_t ptr -> string -> string -> string -> string -> (unit, ocaml_orm_error_t) result

(**  Sets `CURRENT SCHEMA` on an IBM Db2 connection.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_db2_set_schema : ocaml_orm_db_t ptr -> string -> (unit, ocaml_orm_error_t) result

(**  Sets the IBM Db2 isolation level (`UR`, `CS`, `RS`, `RR`) on `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
val ocaml_orm_db2_set_isolation : ocaml_orm_db_t ptr -> ocaml_orm_isolation_t -> (unit, ocaml_orm_error_t) result

(** Companion C-stub ABI verification primitives. *)
module Stubs : sig
  (** Queries compiled C-stub ABI version.
      @param () Unit argument.
      @return Stub ABI version integer. *)
  val stub_abi_version : unit -> int

  (** Stub symbol ping for ocaml_orm_error_to_string.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_error_to_string : unit -> int

  (** Stub symbol ping for ocaml_orm_error_from_c_orm.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_error_from_c_orm : unit -> int

  (** Stub symbol ping for ocaml_orm_test_set_fail_alloc_at.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_test_set_fail_alloc_at : unit -> int

  (** Stub symbol ping for ocaml_orm_test_reset_alloc.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_test_reset_alloc : unit -> int

  (** Stub symbol ping for ocaml_orm_version.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_version : unit -> int

  (** Stub symbol ping for ocaml_orm_connect.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_connect : unit -> int

  (** Stub symbol ping for ocaml_orm_disconnect.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_disconnect : unit -> int

  (** Stub symbol ping for ocaml_orm_db_is_open.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_db_is_open : unit -> int

  (** Stub symbol ping for ocaml_orm_exec_raw.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_exec_raw : unit -> int

  (** Stub symbol ping for ocaml_orm_last_insert_rowid.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_last_insert_rowid : unit -> int

  (** Stub symbol ping for ocaml_orm_escape_string.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_escape_string : unit -> int

  (** Stub symbol ping for ocaml_orm_last_error.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_last_error : unit -> int

  (** Stub symbol ping for ocaml_orm_last_trace.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_last_trace : unit -> int

  (** Stub symbol ping for ocaml_orm_enable_stmt_cache.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_enable_stmt_cache : unit -> int

  (** Stub symbol ping for ocaml_orm_disable_stmt_cache.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_disable_stmt_cache : unit -> int

  (** Stub symbol ping for ocaml_orm_session_enable_identity_map.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_session_enable_identity_map : unit -> int

  (** Stub symbol ping for ocaml_orm_session_sync.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_session_sync : unit -> int

  (** Stub symbol ping for ocaml_orm_set_timezone.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_set_timezone : unit -> int

  (** Stub symbol ping for ocaml_orm_get_timezone.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_get_timezone : unit -> int

  (** Stub symbol ping for ocaml_orm_set_slow_query_ms.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_set_slow_query_ms : unit -> int

  (** Stub symbol ping for ocaml_orm_pool_create.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_pool_create : unit -> int

  (** Stub symbol ping for ocaml_orm_pool_acquire.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_pool_acquire : unit -> int

  (** Stub symbol ping for ocaml_orm_pool_release.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_pool_release : unit -> int

  (** Stub symbol ping for ocaml_orm_pool_telemetry.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_pool_telemetry : unit -> int

  (** Stub symbol ping for ocaml_orm_pool_destroy.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_pool_destroy : unit -> int

  (** Stub symbol ping for ocaml_orm_tx_begin.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_tx_begin : unit -> int

  (** Stub symbol ping for ocaml_orm_tx_commit.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_tx_commit : unit -> int

  (** Stub symbol ping for ocaml_orm_tx_rollback.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_tx_rollback : unit -> int

  (** Stub symbol ping for ocaml_orm_tx_savepoint.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_tx_savepoint : unit -> int

  (** Stub symbol ping for ocaml_orm_tx_release_savepoint.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_tx_release_savepoint : unit -> int

  (** Stub symbol ping for ocaml_orm_tx_rollback_to_savepoint.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_tx_rollback_to_savepoint : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_prepare.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_prepare : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_prepare_cached.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_prepare_cached : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_step.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_step : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_reset.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_reset : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_finalize.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_finalize : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_bind_null.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_bind_null : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_bind_bool.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_bind_bool : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_bind_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_bind_i32 : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_bind_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_bind_i64 : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_bind_f64.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_bind_f64 : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_bind_text.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_bind_text : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_bind_blob.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_bind_blob : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_bind_bigblob.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_bind_bigblob : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_bind_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_bind_decimal : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_col_count.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_col_count : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_col_name.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_col_name : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_col_is_null.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_col_is_null : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_col_bool.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_col_bool : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_col_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_col_i32 : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_col_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_col_i64 : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_col_f64.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_col_f64 : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_col_text.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_col_text : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_col_blob.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_col_blob : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_col_bigblob_into.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_col_bigblob_into : unit -> int

  (** Stub symbol ping for ocaml_orm_stmt_col_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_stmt_col_decimal : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_new.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_new : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_add_col.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_add_col : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_set_version_col.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_set_version_col : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_add_relation.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_add_relation : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_seal.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_seal : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_free.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_free : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_new.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_new : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_count.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_count : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_free.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_free : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_set_null.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_set_null : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_set_bool.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_set_bool : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_set_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_set_i32 : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_set_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_set_i64 : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_set_f64.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_set_f64 : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_set_text.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_set_text : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_set_blob.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_set_blob : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_set_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_set_decimal : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_is_null.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_is_null : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_get_bool.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_get_bool : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_get_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_get_i32 : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_get_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_get_i64 : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_get_f64.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_get_f64 : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_get_text.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_get_text : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_get_blob.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_get_blob : unit -> int

  (** Stub symbol ping for ocaml_orm_row_buf_get_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_row_buf_get_decimal : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_emit_create_table_sql.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_emit_create_table_sql : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_create_table.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_create_table : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_validate.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_validate : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_insert.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_insert : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_insert_batch.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_insert_batch : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_save.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_save : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_upsert.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_upsert : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_upsert_batch.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_upsert_batch : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_find_by_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_find_by_i32 : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_find_by_str.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_find_by_str : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_find_by_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_find_by_decimal : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_find_by_composite.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_find_by_composite : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_find_for_update_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_find_for_update_i32 : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_find_for_update_str.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_find_for_update_str : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_exists_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_exists_i32 : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_exists_str.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_exists_str : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_find_all.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_find_all : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_iter_open.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_iter_open : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_iter_next.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_iter_next : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_iter_close.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_iter_close : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_update.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_update : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_update_partial.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_update_partial : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_update_optimistic.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_update_optimistic : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_update_batch.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_update_batch : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_update_by_composite.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_update_by_composite : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_delete_by_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_delete_by_i32 : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_delete_by_str.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_delete_by_str : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_delete_by_composite.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_delete_by_composite : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_delete_batch.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_delete_batch : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_delete_all.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_delete_all : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_find_with_relation_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_find_with_relation_i32 : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_lazy_load_paginated.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_lazy_load_paginated : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_to_json.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_to_json : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_from_json.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_from_json : unit -> int

  (** Stub symbol ping for ocaml_orm_query_abstract.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_query_abstract : unit -> int

  (** Stub symbol ping for ocaml_orm_rs_row_count.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_rs_row_count : unit -> int

  (** Stub symbol ping for ocaml_orm_rs_col_count.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_rs_col_count : unit -> int

  (** Stub symbol ping for ocaml_orm_rs_col_name.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_rs_col_name : unit -> int

  (** Stub symbol ping for ocaml_orm_rs_col_type.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_rs_col_type : unit -> int

  (** Stub symbol ping for ocaml_orm_rs_is_null.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_rs_is_null : unit -> int

  (** Stub symbol ping for ocaml_orm_rs_get_bool.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_rs_get_bool : unit -> int

  (** Stub symbol ping for ocaml_orm_rs_get_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_rs_get_i32 : unit -> int

  (** Stub symbol ping for ocaml_orm_rs_get_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_rs_get_i64 : unit -> int

  (** Stub symbol ping for ocaml_orm_rs_get_f64.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_rs_get_f64 : unit -> int

  (** Stub symbol ping for ocaml_orm_rs_get_text.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_rs_get_text : unit -> int

  (** Stub symbol ping for ocaml_orm_rs_get_blob.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_rs_get_blob : unit -> int

  (** Stub symbol ping for ocaml_orm_rs_get_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_rs_get_decimal : unit -> int

  (** Stub symbol ping for ocaml_orm_rs_to_json.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_rs_to_json : unit -> int

  (** Stub symbol ping for ocaml_orm_rs_from_json.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_rs_from_json : unit -> int

  (** Stub symbol ping for ocaml_orm_rs_free.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_rs_free : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_new_select.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_new_select : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_new_insert.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_new_insert : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_new_update.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_new_update : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_new_delete.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_new_delete : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_new_upsert.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_new_upsert : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_set_distinct.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_set_distinct : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_add_column.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_add_column : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_add_func_col.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_add_func_col : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_add_cast_col.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_add_cast_col : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_add_window_col.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_add_window_col : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_where_cmp.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_where_cmp : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_where_cmp_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_where_cmp_decimal : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_where_between_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_where_between_i64 : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_where_is_null.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_where_is_null : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_where_in_csv.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_where_in_csv : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_where_exists.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_where_exists : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_where_raw.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_where_raw : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_add_join.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_add_join : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_add_group_by.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_add_group_by : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_set_having.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_set_having : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_add_order_by.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_add_order_by : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_set_limit_offset.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_set_limit_offset : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_add_cte.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_add_cte : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_add_union.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_add_union : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_assign.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_assign : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_assign_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_assign_decimal : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_set_for_update.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_set_for_update : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_set_db2_isolation.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_set_db2_isolation : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_add_returning.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_add_returning : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_to_sql.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_to_sql : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_exec.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_exec : unit -> int

  (** Stub symbol ping for ocaml_orm_ast_free.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ast_free : unit -> int

  (** Stub symbol ping for ocaml_orm_dec_from_str.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_dec_from_str : unit -> int

  (** Stub symbol ping for ocaml_orm_dec_to_str.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_dec_to_str : unit -> int

  (** Stub symbol ping for ocaml_orm_dec_from_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_dec_from_i64 : unit -> int

  (** Stub symbol ping for ocaml_orm_dec_to_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_dec_to_i64 : unit -> int

  (** Stub symbol ping for ocaml_orm_dec_add.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_dec_add : unit -> int

  (** Stub symbol ping for ocaml_orm_dec_sub.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_dec_sub : unit -> int

  (** Stub symbol ping for ocaml_orm_dec_mul.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_dec_mul : unit -> int

  (** Stub symbol ping for ocaml_orm_dec_div.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_dec_div : unit -> int

  (** Stub symbol ping for ocaml_orm_dec_cmp.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_dec_cmp : unit -> int

  (** Stub symbol ping for ocaml_orm_dec_rescale.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_dec_rescale : unit -> int

  (** Stub symbol ping for ocaml_orm_dec_to_comp3.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_dec_to_comp3 : unit -> int

  (** Stub symbol ping for ocaml_orm_dec_from_comp3.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_dec_from_comp3 : unit -> int

  (** Stub symbol ping for ocaml_orm_dec_to_zoned.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_dec_to_zoned : unit -> int

  (** Stub symbol ping for ocaml_orm_dec_from_zoned.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_dec_from_zoned : unit -> int

  (** Stub symbol ping for ocaml_orm_i64_to_comp.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_i64_to_comp : unit -> int

  (** Stub symbol ping for ocaml_orm_i64_from_comp.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_i64_from_comp : unit -> int

  (** Stub symbol ping for ocaml_orm_ebcdic_to_utf8.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_ebcdic_to_utf8 : unit -> int

  (** Stub symbol ping for ocaml_orm_utf8_to_ebcdic.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_utf8_to_ebcdic : unit -> int

  (** Stub symbol ping for ocaml_orm_format_alpha.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_format_alpha : unit -> int

  (** Stub symbol ping for ocaml_orm_extract_alpha.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_extract_alpha : unit -> int

  (** Stub symbol ping for ocaml_orm_utf8_to_utf16.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_utf8_to_utf16 : unit -> int

  (** Stub symbol ping for ocaml_orm_utf16_to_utf8.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_utf16_to_utf8 : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_parse_file.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_parse_file : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_parse_str.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_parse_str : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_get_info.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_get_info : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_get_field_info.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_get_field_info : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_emit_ddl.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_emit_ddl : unit -> int

  (** Stub symbol ping for ocaml_orm_sql_to_cpy.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_sql_to_cpy : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_validate_88.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_validate_88 : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_pack_wire.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_pack_wire : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_unpack_wire.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_unpack_wire : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_crud_create_table.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_crud_create_table : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_crud_insert.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_crud_insert : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_crud_upsert.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_crud_upsert : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_crud_find_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_crud_find_i32 : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_crud_find_str.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_crud_find_str : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_crud_update.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_crud_update : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_crud_delete_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_crud_delete_i32 : unit -> int

  (** Stub symbol ping for ocaml_orm_cpy_free.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_cpy_free : unit -> int

  (** Stub symbol ping for ocaml_orm_mig_init.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_mig_init : unit -> int

  (** Stub symbol ping for ocaml_orm_mig_up.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_mig_up : unit -> int

  (** Stub symbol ping for ocaml_orm_mig_down.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_mig_down : unit -> int

  (** Stub symbol ping for ocaml_orm_mig_verify.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_mig_verify : unit -> int

  (** Stub symbol ping for ocaml_orm_mig_version.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_mig_version : unit -> int

  (** Stub symbol ping for ocaml_orm_mig_free.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_mig_free : unit -> int

  (** Stub symbol ping for ocaml_orm_inspect_table.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_inspect_table : unit -> int

  (** Stub symbol ping for ocaml_orm_sql_parse_ddl_json.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_sql_parse_ddl_json : unit -> int

  (** Stub symbol ping for ocaml_orm_schema_diff_sql.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_schema_diff_sql : unit -> int

  (** Stub symbol ping for ocaml_orm_emit_create_index_sql.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_emit_create_index_sql : unit -> int

  (** Stub symbol ping for ocaml_orm_emit_drop_index_sql.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_emit_drop_index_sql : unit -> int

  (** Stub symbol ping for ocaml_orm_shard_create.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_shard_create : unit -> int

  (** Stub symbol ping for ocaml_orm_shard_add_node.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_shard_add_node : unit -> int

  (** Stub symbol ping for ocaml_orm_shard_route_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_shard_route_i64 : unit -> int

  (** Stub symbol ping for ocaml_orm_shard_route_str.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_shard_route_str : unit -> int

  (** Stub symbol ping for ocaml_orm_shard_scatter_gather_sql.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_shard_scatter_gather_sql : unit -> int

  (** Stub symbol ping for ocaml_orm_shard_free.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_shard_free : unit -> int

  (** Stub symbol ping for ocaml_orm_uuid_v4.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_uuid_v4 : unit -> int

  (** Stub symbol ping for ocaml_orm_odbc_get_sqlstate.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_odbc_get_sqlstate : unit -> int

  (** Stub symbol ping for ocaml_orm_odbc_set_isolation.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_odbc_set_isolation : unit -> int

  (** Stub symbol ping for ocaml_orm_db2_set_client_info.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_db2_set_client_info : unit -> int

  (** Stub symbol ping for ocaml_orm_db2_set_schema.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_db2_set_schema : unit -> int

  (** Stub symbol ping for ocaml_orm_db2_set_isolation.
      @param () Unit argument.
      @return Zero status integer. *)
  val stub_ping_ocaml_orm_db2_set_isolation : unit -> int
end


(** Converts a generated Ctypes {!Ocaml_orm_error.t} code into {!Ocaml_orm.Error.t}.
    @param err Generated Ctypes error enum variant.
    @return Unified {!Ocaml_orm.Error.t} value. *)
val to_orm_error : Ocaml_orm_error.t -> Ocaml_orm.Error.t

(** Maps a Ctypes FFI [result] into a unified [Ocaml_orm.Error.t] [result].
    @param res Result returned by any [Ocaml_orm_ctypes] FFI function.
    @return Equivalent result carrying {!Ocaml_orm.Error.t} on failure. *)
val lift_result : ('a, Ocaml_orm_error.t) result -> ('a, Ocaml_orm.Error.t) result
