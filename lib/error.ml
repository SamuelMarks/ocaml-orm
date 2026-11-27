(** Unified strongly-typed algebraic error model for [ocaml-orm]. *)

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
let make ?sqlstate ?trace (code : code) (message : string) : t =
  { code; message; sqlstate; trace }

(** Translates a raw C [ocaml_orm_error_t] integer code into {!code}.
    @param rc Raw C integer status code (`>= 1`).
    @return Corresponding {!code} variant. *)
let code_of_c (rc : int) : code =
  match rc with
  | 1 -> Memory
  | 2 -> Connection
  | 3 -> Sql
  | 4 -> Bind
  | 5 -> Step
  | 6 -> Type_mismatch
  | 7 -> Not_found
  | 8 -> Not_implemented
  | 10 -> Expired
  | 11 -> Validation
  | 12 -> Recursion
  | 13 -> Read_only
  | 14 -> Null_pointer
  | 15 -> Io
  | 16 -> Parse
  | 17 -> Overflow
  | 18 -> Cycle
  | 19 -> Busy
  | 20 -> Crypto
  | 21 -> Constraint
  | 22 -> Driver_load
  | 23 -> Odbc_diag
  | 24 -> Timeout
  | 25 -> Deadlock
  | 26 -> Truncation
  | 27 -> Decimal_syntax
  | 28 -> Decimal_overflow
  | 29 -> Decimal_inexact
  | 30 -> Codepage
  | 31 -> Copybook_syntax
  | 32 -> Closed_handle
  | 33 -> Invalid_handle
  | 34 -> Buffer_too_small
  | 35 -> Schema_mismatch
  | 36 -> Out_of_range
  | 37 -> Sql_parse
  | 38 -> Cli_usage
  | 39 -> Unhandled_effect
  | 40 -> Io_failure
  | _ -> Unknown

(** Translates an {!Error.code} into its corresponding C integer status code.
    @param c Algebraic error category.
    @return Integer C error status code (`1..39`). *)
let code_to_c (c : code) : int =
  match c with
  | Memory -> 1
  | Connection -> 2
  | Sql -> 3
  | Bind -> 4
  | Step -> 5
  | Type_mismatch -> 6
  | Not_found -> 7
  | Not_implemented -> 8
  | Unknown -> 9
  | Expired -> 10
  | Validation -> 11
  | Recursion -> 12
  | Read_only -> 13
  | Null_pointer -> 14
  | Io -> 15
  | Parse -> 16
  | Overflow -> 17
  | Cycle -> 18
  | Busy -> 19
  | Crypto -> 20
  | Constraint -> 21
  | Driver_load -> 22
  | Odbc_diag -> 23
  | Timeout -> 24
  | Deadlock -> 25
  | Truncation -> 26
  | Decimal_syntax -> 27
  | Decimal_overflow -> 28
  | Decimal_inexact -> 29
  | Codepage -> 30
  | Copybook_syntax -> 31
  | Closed_handle -> 32
  | Invalid_handle -> 33
  | Buffer_too_small -> 34
  | Schema_mismatch -> 35
  | Out_of_range -> 36
  | Sql_parse -> 37
  | Cli_usage -> 38
  | Unhandled_effect -> 39
  | Io_failure -> 40

(** Renders a short canonical identifier for {!code}.
    @param c Error category.
    @return Snake-case category string (e.g. ["not_found"]). *)
let code_to_string (c : code) : string =
  match c with
  | Memory -> "memory"
  | Connection -> "connection"
  | Sql -> "sql"
  | Bind -> "bind"
  | Step -> "step"
  | Type_mismatch -> "type_mismatch"
  | Not_found -> "not_found"
  | Not_implemented -> "not_implemented"
  | Unknown -> "unknown"
  | Expired -> "expired"
  | Validation -> "validation"
  | Recursion -> "recursion"
  | Read_only -> "read_only"
  | Null_pointer -> "null_pointer"
  | Io -> "io"
  | Parse -> "parse"
  | Overflow -> "overflow"
  | Cycle -> "cycle"
  | Busy -> "busy"
  | Crypto -> "crypto"
  | Constraint -> "constraint"
  | Driver_load -> "driver_load"
  | Odbc_diag -> "odbc_diag"
  | Timeout -> "timeout"
  | Deadlock -> "deadlock"
  | Truncation -> "truncation"
  | Decimal_syntax -> "decimal_syntax"
  | Decimal_overflow -> "decimal_overflow"
  | Decimal_inexact -> "decimal_inexact"
  | Codepage -> "codepage"
  | Copybook_syntax -> "copybook_syntax"
  | Closed_handle -> "closed_handle"
  | Invalid_handle -> "invalid_handle"
  | Buffer_too_small -> "buffer_too_small"
  | Schema_mismatch -> "schema_mismatch"
  | Out_of_range -> "out_of_range"
  | Sql_parse -> "sql_parse"
  | Cli_usage -> "cli_usage"
  | Unhandled_effect -> "unhandled_effect"
  | Io_failure -> "io_failure"

(** Translates a raw C integer status code into a populated {!t}, querying the
    C facade's static description table.
    @param context Optional prefix context string.
    @param sqlstate Optional 5-character ANSI SQLSTATE string.
    @param trace Optional contextual trace string.
    @param rc Raw C integer status code.
    @return Populated {!t} record. *)
let of_c_code ?context ?sqlstate ?trace (rc : int) : t =
  let code = code_of_c rc in
  let base_msg =
    Result.value ~default:(code_to_string code)
      (Raw_ffi.ocaml_orm_error_to_string rc)
  in
  let message =
    match context with
    | None -> base_msg
    | Some ctx -> ctx ^ ": " ^ base_msg
  in
  { code; message; sqlstate; trace }

(** Converts a raw [(..., int) result] from [Raw_ffi] into [('a, t) result].
    @param context Optional operation context label.
    @param res Raw FFI result carrying integer C error code on [Error].
    @return Lifted SDK result. *)
let lift_raw ?context (res : ('a, int) result) : ('a, t) result =
  match res with
  | Ok v -> Ok v
  | Error rc -> Error (of_c_code ?context rc)

(** Formats a complete human-readable diagnostic string for {!t}.
    @param err Error value to format.
    @return Formatted diagnostic string including SQLSTATE/trace when present. *)
let to_string (err : t) : string =
  let state_part =
    match err.sqlstate with
    | None -> ""
    | Some st -> " [SQLSTATE " ^ st ^ "]"
  in
  let trace_part =
    match err.trace with
    | None -> ""
    | Some tr -> if String.equal tr "" then "" else " (trace: " ^ tr ^ ")"
  in
  "[" ^ code_to_string err.code ^ "]" ^ state_part ^ " " ^ err.message
  ^ trace_part

(** Pretty-printer for {!t} compatible with [Format].
    @param fmt Destination formatter.
    @param err Error value to print.
    @return Unit after printing. *)
let pp (fmt : Format.formatter) (err : t) : unit =
  Format.pp_print_string fmt (to_string err)

(** Total structural equality over {!code}.
    @param a Left error code.
    @param b Right error code.
    @return [true] when [a] and [b] are identical variants. *)
let equal_code (a : code) (b : code) : bool = Int.equal (code_to_c a) (code_to_c b)

(** Total structural equality over {!t}.
    @param a Left error record.
    @param b Right error record.
    @return [true] when all fields match. *)
let equal (a : t) (b : t) : bool =
  if not (equal_code a.code b.code) then false
  else if not (String.equal a.message b.message) then false
  else if not (Option.equal String.equal a.sqlstate b.sqlstate) then false
  else Option.equal String.equal a.trace b.trace

(** Checks whether [err] represents a missing row or resource ({!Not_found}).
    @param err Error record to inspect.
    @return [true] if [err.code = Not_found]. *)
let is_not_found (err : t) : bool = equal_code err.code Not_found

(** Checks whether [err] represents a constraint violation ({!Constraint}).
    @param err Error record to inspect.
    @return [true] if [err.code = Constraint]. *)
let is_constraint (err : t) : bool = equal_code err.code Constraint

(** Checks whether [err] represents a pool or query timeout ({!Timeout}).
    @param err Error record to inspect.
    @return [true] if [err.code = Timeout]. *)
let is_timeout (err : t) : bool = equal_code err.code Timeout

(** Checks whether [err] is transient and safe for automatic retry
    ({!Busy}, {!Timeout}, or {!Deadlock}).
    @param err Error record to inspect.
    @return [true] when transient/retryable. *)
let is_retryable (err : t) : bool =
  match err.code with
  | Busy | Timeout | Deadlock -> true
  | _ -> false
