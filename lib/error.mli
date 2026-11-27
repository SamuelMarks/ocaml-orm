(** Unified strongly-typed algebraic error model for [ocaml-orm].

    Every fallible operation across the entire SDK, optional [ctypes] backend,
    and CLI returns [('a, Error.t) result] with zero uncaught exceptions. *)

(** Exhaustive error category discriminator covering all 32 [c-orm] status
    codes, FFI handle lifecycle guards, and SDK/CLI validation categories. *)
type code =
  | Memory  (** Out-of-memory allocation failure ([OCAML_ORM_ERROR_MEMORY]). *)
  | Connection  (** Database connection failure ([OCAML_ORM_ERROR_CONNECTION]). *)
  | Sql  (** SQL execution or syntax error ([OCAML_ORM_ERROR_SQL]). *)
  | Bind  (** Parameter binding error ([OCAML_ORM_ERROR_BIND]). *)
  | Step  (** Cursor or statement step error ([OCAML_ORM_ERROR_STEP]). *)
  | Type_mismatch  (** Column or parameter type mismatch ([OCAML_ORM_ERROR_TYPE_MISMATCH]). *)
  | Not_found  (** Target row or resource not found ([OCAML_ORM_ERROR_NOT_FOUND]). *)
  | Not_implemented  (** Feature unsupported by driver ([OCAML_ORM_ERROR_NOT_IMPLEMENTED]). *)
  | Unknown  (** Unclassified internal error ([OCAML_ORM_ERROR_UNKNOWN]). *)
  | Expired  (** Record TTL has expired ([OCAML_ORM_ERROR_EXPIRED]). *)
  | Validation  (** Argument or model validation error ([OCAML_ORM_ERROR_VALIDATION]). *)
  | Recursion  (** Recursion limit exceeded ([OCAML_ORM_ERROR_RECURSION]). *)
  | Read_only  (** Mutation attempted on read-only view ([OCAML_ORM_ERROR_READ_ONLY]). *)
  | Null_pointer  (** Unexpected NULL pointer argument ([OCAML_ORM_ERROR_NULL_POINTER]). *)
  | Io  (** Filesystem or stream I/O failure ([OCAML_ORM_ERROR_IO]). *)
  | Parse  (** SQL, JSON, or format parse error ([OCAML_ORM_ERROR_PARSE]). *)
  | Overflow  (** Numeric or buffer capacity overflow ([OCAML_ORM_ERROR_OVERFLOW]). *)
  | Cycle  (** Cyclic schema or relation graph ([OCAML_ORM_ERROR_CYCLE]). *)
  | Busy  (** Lock contention or busy timeout ([OCAML_ORM_ERROR_BUSY]). *)
  | Crypto  (** Field encryption or CSPRNG failure ([OCAML_ORM_ERROR_CRYPTO]). *)
  | Constraint  (** Unique, FK, or check constraint violation ([OCAML_ORM_ERROR_CONSTRAINT]). *)
  | Driver_load  (** Dynamic client driver failed to load ([OCAML_ORM_ERROR_DRIVER_LOAD]). *)
  | Odbc_diag  (** ODBC or Db2 CLI diagnostic failure ([OCAML_ORM_ERROR_ODBC_DIAG]). *)
  | Timeout  (** Pool or query execution timeout ([OCAML_ORM_ERROR_TIMEOUT]). *)
  | Deadlock  (** Transaction deadlock or serialization failure ([OCAML_ORM_ERROR_DEADLOCK]). *)
  | Truncation  (** Disallowed string or numeric truncation ([OCAML_ORM_ERROR_TRUNCATION]). *)
  | Decimal_syntax  (** Invalid decimal string or BCD nybble ([OCAML_ORM_ERROR_DECIMAL_SYNTAX]). *)
  | Decimal_overflow  (** Decimal precision exceeded or div-by-zero ([OCAML_ORM_ERROR_DECIMAL_OVERFLOW]). *)
  | Decimal_inexact  (** Non-zero digits lost in exact rounding ([OCAML_ORM_ERROR_DECIMAL_INEXACT]). *)
  | Codepage  (** Invalid UTF-8/UTF-16/EBCDIC sequence ([OCAML_ORM_ERROR_CODEPAGE]). *)
  | Copybook_syntax  (** COBOL Copybook (.cpy) syntax error ([OCAML_ORM_ERROR_COPYBOOK_SYNTAX]). *)
  | Closed_handle  (** Operation on already-closed handle ([OCAML_ORM_ERROR_CLOSED_HANDLE]). *)
  | Invalid_handle  (** Null or unsealed handle passed ([OCAML_ORM_ERROR_INVALID_HANDLE]). *)
  | Buffer_too_small  (** Caller output buffer too small ([OCAML_ORM_ERROR_BUFFER_TOO_SMALL]). *)
  | Schema_mismatch  (** Row buffer/schema mismatch ([OCAML_ORM_ERROR_SCHEMA_MISMATCH]). *)
  | Out_of_range  (** Column, row, or shard index out of range ([OCAML_ORM_ERROR_OUT_OF_RANGE]). *)
  | Sql_parse  (** High-level SQL DDL codegen parse failure. *)
  | Cli_usage  (** Invalid CLI flag or subcommand invocation. *)
  | Unhandled_effect  (** Ambient OCaml 5.5 effect performed outside handler. *)
  | Io_failure  (** High-level CLI or SDK file/stream I/O failure. *)

(** Structured immutable error record returned by all [ocaml-orm] APIs. *)
type t = {
  code : code;  (** Typed algebraic error category. *)
  message : string;  (** Human-readable diagnostic message. *)
  sqlstate : string option;  (** Optional 5-character ANSI SQLSTATE code. *)
  trace : string option;  (** Optional C/driver contextual trace stack. *)
}

(** Constructs an {!Error.t} value with optional SQLSTATE and trace metadata.
    @param sqlstate Optional 5-character ANSI SQLSTATE string.
    @param trace Optional contextual error trace string.
    @param code Algebraic error category.
    @param message Human-readable diagnostic description.
    @return Constructed {!t} record. *)
val make :
  ?sqlstate:string -> ?trace:string -> code -> string -> t

(** Translates a raw C [ocaml_orm_error_t] integer code into {!type-code}.
    @param rc Raw C integer status code (`>= 1`).
    @return Corresponding {!type-code} variant. *)
val code_of_c : int -> code

(** Translates an {!type-code} into its corresponding C integer status code.
    @param c Algebraic error category.
    @return Integer C error status code (`1..40`). *)
val code_to_c : code -> int

(** Translates a raw C integer status code into a populated {!t}, querying the
    C facade's static description table.
    @param context Optional prefix context string.
    @param sqlstate Optional 5-character ANSI SQLSTATE string.
    @param trace Optional contextual trace string.
    @param rc Raw C integer status code.
    @return Populated {!t} record. *)
val of_c_code :
  ?context:string -> ?sqlstate:string -> ?trace:string -> int -> t

(** Converts a raw [(..., int) result] from [Raw_ffi] into [('a, t) result].
    @param context Optional operation context label.
    @param res Raw FFI result carrying integer C error code on [Error].
    @return Lifted SDK result. *)
val lift_raw : ?context:string -> ('a, int) result -> ('a, t) result

(** Renders a short canonical identifier for {!type-code}.
    @param c Error category.
    @return Snake-case category string (e.g. ["not_found"]). *)
val code_to_string : code -> string

(** Formats a complete human-readable diagnostic string for {!t}.
    @param err Error value to format.
    @return Formatted diagnostic string including SQLSTATE/trace when present. *)
val to_string : t -> string

(** Pretty-printer for {!t} compatible with [Format].
    @param fmt Destination formatter.
    @param err Error value to print.
    @return Unit after printing. *)
val pp : Format.formatter -> t -> unit

(** Total structural equality over {!type-code}.
    @param a Left error code.
    @param b Right error code.
    @return [true] when [a] and [b] are identical variants. *)
val equal_code : code -> code -> bool

(** Total structural equality over {!t}.
    @param a Left error record.
    @param b Right error record.
    @return [true] when all fields match. *)
val equal : t -> t -> bool

(** Checks whether [err] represents a missing row or resource ({!Not_found}).
    @param err Error record to inspect.
    @return [true] if [err.code = Not_found]. *)
val is_not_found : t -> bool

(** Checks whether [err] represents a constraint violation ({!Constraint}).
    @param err Error record to inspect.
    @return [true] if [err.code = Constraint]. *)
val is_constraint : t -> bool

(** Checks whether [err] represents a pool or query timeout ({!Timeout}).
    @param err Error record to inspect.
    @return [true] if [err.code = Timeout]. *)
val is_timeout : t -> bool

(** Checks whether [err] is transient and safe for automatic retry
    ({!Busy}, {!Timeout}, or {!Deadlock}).
    @param err Error record to inspect.
    @return [true] when transient/retryable. *)
val is_retryable : t -> bool
