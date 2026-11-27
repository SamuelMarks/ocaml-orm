(** Auto-generated OCaml Ctypes bindings for ocaml_orm_c. *)

open! Ctypes
open! Foreign

(** Opens the shared foreign library handle.
    @param () Unit trigger.
    @return Loaded dynamic library handle. *)
let _open_lib () =
  let env_path k =
    match Sys.getenv_opt k with
    | Some p when String.length p > 0 -> [ p ]
    | _ -> []
  in
  let candidates =
    env_path "OCAML_ORM_C_LIB_PATH" @ env_path "OCAML_ORM_LIB_PATH" @ [
      "libocaml_orm_c.so";
      "libocaml_orm_c.dylib";
      "ocaml_orm_c.dll";
      "libocaml_orm_c.dll";
    ]
  in
  let rec try_load = function
    | [] -> Dl.dlopen ?filename:None ~flags:[Dl.RTLD_NOW; Dl.RTLD_GLOBAL]
    | filename :: rest ->
        (try Dl.dlopen ~filename ~flags:[Dl.RTLD_NOW]
         with Dl.DL_error _ -> try_load rest)
  in
  try_load candidates

(** Cached foreign library handle. *)
let _lib = _open_lib ()

(** Built-in FFI error struct tag. *)
type cdd_ffi_error_t

(** Ctypes descriptor for cdd_ffi_error_t. *)
let cdd_ffi_error_t : cdd_ffi_error_t structure typ = structure "cdd_ffi_error_t"

(** Error status code field. *)
let cdd_ffi_error_t_code = field cdd_ffi_error_t "code" int

(** Optional error message field. *)
let cdd_ffi_error_t_message = field cdd_ffi_error_t "message" string_opt

(** Seals the cdd_ffi_error_t struct layout. *)
let () = seal cdd_ffi_error_t

(** Foreign C declaration. *)
module Ocaml_orm_error = struct
  (** Enumerator constant. *)
  let ocaml_orm_ok = 0

  (** Enumerator constant. *)
  let ocaml_orm_error_memory = 1

  (** Enumerator constant. *)
  let ocaml_orm_error_connection = 2

  (** Enumerator constant. *)
  let ocaml_orm_error_sql = 3

  (** Enumerator constant. *)
  let ocaml_orm_error_bind = 4

  (** Enumerator constant. *)
  let ocaml_orm_error_step = 5

  (** Enumerator constant. *)
  let ocaml_orm_error_type_mismatch = 6

  (** Enumerator constant. *)
  let ocaml_orm_error_not_found = 7

  (** Enumerator constant. *)
  let ocaml_orm_error_not_implemented = 8

  (** Enumerator constant. *)
  let ocaml_orm_error_unknown = 9

  (** Enumerator constant. *)
  let ocaml_orm_error_expired = 10

  (** Enumerator constant. *)
  let ocaml_orm_error_validation = 11

  (** Enumerator constant. *)
  let ocaml_orm_error_recursion = 12

  (** Enumerator constant. *)
  let ocaml_orm_error_read_only = 13

  (** Enumerator constant. *)
  let ocaml_orm_error_null_pointer = 14

  (** Enumerator constant. *)
  let ocaml_orm_error_io = 15

  (** Enumerator constant. *)
  let ocaml_orm_error_parse = 16

  (** Enumerator constant. *)
  let ocaml_orm_error_overflow = 17

  (** Enumerator constant. *)
  let ocaml_orm_error_cycle = 18

  (** Enumerator constant. *)
  let ocaml_orm_error_busy = 19

  (** Enumerator constant. *)
  let ocaml_orm_error_crypto = 20

  (** Enumerator constant. *)
  let ocaml_orm_error_constraint = 21

  (** Enumerator constant. *)
  let ocaml_orm_error_driver_load = 22

  (** Enumerator constant. *)
  let ocaml_orm_error_odbc_diag = 23

  (** Enumerator constant. *)
  let ocaml_orm_error_timeout = 24

  (** Enumerator constant. *)
  let ocaml_orm_error_deadlock = 25

  (** Enumerator constant. *)
  let ocaml_orm_error_truncation = 26

  (** Enumerator constant. *)
  let ocaml_orm_error_decimal_syntax = 27

  (** Enumerator constant. *)
  let ocaml_orm_error_decimal_overflow = 28

  (** Enumerator constant. *)
  let ocaml_orm_error_decimal_inexact = 29

  (** Enumerator constant. *)
  let ocaml_orm_error_codepage = 30

  (** Enumerator constant. *)
  let ocaml_orm_error_copybook_syntax = 31

  (** Enumerator constant. *)
  let ocaml_orm_error_closed_handle = 32

  (** Enumerator constant. *)
  let ocaml_orm_error_invalid_handle = 33

  (** Enumerator constant. *)
  let ocaml_orm_error_buffer_too_small = 34

  (** Enumerator constant. *)
  let ocaml_orm_error_schema_mismatch = 35

  (** Enumerator constant. *)
  let ocaml_orm_error_out_of_range = 36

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
  let of_int v =
    if v = ocaml_orm_ok then `OCAML_ORM_OK
    else if v = ocaml_orm_error_memory then `OCAML_ORM_ERROR_MEMORY
    else if v = ocaml_orm_error_connection then `OCAML_ORM_ERROR_CONNECTION
    else if v = ocaml_orm_error_sql then `OCAML_ORM_ERROR_SQL
    else if v = ocaml_orm_error_bind then `OCAML_ORM_ERROR_BIND
    else if v = ocaml_orm_error_step then `OCAML_ORM_ERROR_STEP
    else if v = ocaml_orm_error_type_mismatch then `OCAML_ORM_ERROR_TYPE_MISMATCH
    else if v = ocaml_orm_error_not_found then `OCAML_ORM_ERROR_NOT_FOUND
    else if v = ocaml_orm_error_not_implemented then `OCAML_ORM_ERROR_NOT_IMPLEMENTED
    else if v = ocaml_orm_error_unknown then `OCAML_ORM_ERROR_UNKNOWN
    else if v = ocaml_orm_error_expired then `OCAML_ORM_ERROR_EXPIRED
    else if v = ocaml_orm_error_validation then `OCAML_ORM_ERROR_VALIDATION
    else if v = ocaml_orm_error_recursion then `OCAML_ORM_ERROR_RECURSION
    else if v = ocaml_orm_error_read_only then `OCAML_ORM_ERROR_READ_ONLY
    else if v = ocaml_orm_error_null_pointer then `OCAML_ORM_ERROR_NULL_POINTER
    else if v = ocaml_orm_error_io then `OCAML_ORM_ERROR_IO
    else if v = ocaml_orm_error_parse then `OCAML_ORM_ERROR_PARSE
    else if v = ocaml_orm_error_overflow then `OCAML_ORM_ERROR_OVERFLOW
    else if v = ocaml_orm_error_cycle then `OCAML_ORM_ERROR_CYCLE
    else if v = ocaml_orm_error_busy then `OCAML_ORM_ERROR_BUSY
    else if v = ocaml_orm_error_crypto then `OCAML_ORM_ERROR_CRYPTO
    else if v = ocaml_orm_error_constraint then `OCAML_ORM_ERROR_CONSTRAINT
    else if v = ocaml_orm_error_driver_load then `OCAML_ORM_ERROR_DRIVER_LOAD
    else if v = ocaml_orm_error_odbc_diag then `OCAML_ORM_ERROR_ODBC_DIAG
    else if v = ocaml_orm_error_timeout then `OCAML_ORM_ERROR_TIMEOUT
    else if v = ocaml_orm_error_deadlock then `OCAML_ORM_ERROR_DEADLOCK
    else if v = ocaml_orm_error_truncation then `OCAML_ORM_ERROR_TRUNCATION
    else if v = ocaml_orm_error_decimal_syntax then `OCAML_ORM_ERROR_DECIMAL_SYNTAX
    else if v = ocaml_orm_error_decimal_overflow then `OCAML_ORM_ERROR_DECIMAL_OVERFLOW
    else if v = ocaml_orm_error_decimal_inexact then `OCAML_ORM_ERROR_DECIMAL_INEXACT
    else if v = ocaml_orm_error_codepage then `OCAML_ORM_ERROR_CODEPAGE
    else if v = ocaml_orm_error_copybook_syntax then `OCAML_ORM_ERROR_COPYBOOK_SYNTAX
    else if v = ocaml_orm_error_closed_handle then `OCAML_ORM_ERROR_CLOSED_HANDLE
    else if v = ocaml_orm_error_invalid_handle then `OCAML_ORM_ERROR_INVALID_HANDLE
    else if v = ocaml_orm_error_buffer_too_small then `OCAML_ORM_ERROR_BUFFER_TOO_SMALL
    else if v = ocaml_orm_error_schema_mismatch then `OCAML_ORM_ERROR_SCHEMA_MISMATCH
    else if v = ocaml_orm_error_out_of_range then `OCAML_ORM_ERROR_OUT_OF_RANGE
    else `Unknown v

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  let to_int x =
    match x with
    | `OCAML_ORM_OK -> ocaml_orm_ok
    | `OCAML_ORM_ERROR_MEMORY -> ocaml_orm_error_memory
    | `OCAML_ORM_ERROR_CONNECTION -> ocaml_orm_error_connection
    | `OCAML_ORM_ERROR_SQL -> ocaml_orm_error_sql
    | `OCAML_ORM_ERROR_BIND -> ocaml_orm_error_bind
    | `OCAML_ORM_ERROR_STEP -> ocaml_orm_error_step
    | `OCAML_ORM_ERROR_TYPE_MISMATCH -> ocaml_orm_error_type_mismatch
    | `OCAML_ORM_ERROR_NOT_FOUND -> ocaml_orm_error_not_found
    | `OCAML_ORM_ERROR_NOT_IMPLEMENTED -> ocaml_orm_error_not_implemented
    | `OCAML_ORM_ERROR_UNKNOWN -> ocaml_orm_error_unknown
    | `OCAML_ORM_ERROR_EXPIRED -> ocaml_orm_error_expired
    | `OCAML_ORM_ERROR_VALIDATION -> ocaml_orm_error_validation
    | `OCAML_ORM_ERROR_RECURSION -> ocaml_orm_error_recursion
    | `OCAML_ORM_ERROR_READ_ONLY -> ocaml_orm_error_read_only
    | `OCAML_ORM_ERROR_NULL_POINTER -> ocaml_orm_error_null_pointer
    | `OCAML_ORM_ERROR_IO -> ocaml_orm_error_io
    | `OCAML_ORM_ERROR_PARSE -> ocaml_orm_error_parse
    | `OCAML_ORM_ERROR_OVERFLOW -> ocaml_orm_error_overflow
    | `OCAML_ORM_ERROR_CYCLE -> ocaml_orm_error_cycle
    | `OCAML_ORM_ERROR_BUSY -> ocaml_orm_error_busy
    | `OCAML_ORM_ERROR_CRYPTO -> ocaml_orm_error_crypto
    | `OCAML_ORM_ERROR_CONSTRAINT -> ocaml_orm_error_constraint
    | `OCAML_ORM_ERROR_DRIVER_LOAD -> ocaml_orm_error_driver_load
    | `OCAML_ORM_ERROR_ODBC_DIAG -> ocaml_orm_error_odbc_diag
    | `OCAML_ORM_ERROR_TIMEOUT -> ocaml_orm_error_timeout
    | `OCAML_ORM_ERROR_DEADLOCK -> ocaml_orm_error_deadlock
    | `OCAML_ORM_ERROR_TRUNCATION -> ocaml_orm_error_truncation
    | `OCAML_ORM_ERROR_DECIMAL_SYNTAX -> ocaml_orm_error_decimal_syntax
    | `OCAML_ORM_ERROR_DECIMAL_OVERFLOW -> ocaml_orm_error_decimal_overflow
    | `OCAML_ORM_ERROR_DECIMAL_INEXACT -> ocaml_orm_error_decimal_inexact
    | `OCAML_ORM_ERROR_CODEPAGE -> ocaml_orm_error_codepage
    | `OCAML_ORM_ERROR_COPYBOOK_SYNTAX -> ocaml_orm_error_copybook_syntax
    | `OCAML_ORM_ERROR_CLOSED_HANDLE -> ocaml_orm_error_closed_handle
    | `OCAML_ORM_ERROR_INVALID_HANDLE -> ocaml_orm_error_invalid_handle
    | `OCAML_ORM_ERROR_BUFFER_TOO_SMALL -> ocaml_orm_error_buffer_too_small
    | `OCAML_ORM_ERROR_SCHEMA_MISMATCH -> ocaml_orm_error_schema_mismatch
    | `OCAML_ORM_ERROR_OUT_OF_RANGE -> ocaml_orm_error_out_of_range
    | `Unknown v -> v

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  let to_result code ok_val =
    if to_int code <> 0 then Error code else Ok ok_val

  (** Ctypes view for enum values. *)
  let t_view : t typ = view ~read:of_int ~write:to_int int
end

(** Foreign C declaration. *)
type ocaml_orm_error = Ocaml_orm_error.t

(** Ctypes view for ocaml_orm_error. *)
let ocaml_orm_error : ocaml_orm_error typ = Ocaml_orm_error.t_view

(** Foreign C declaration. *)
type ocaml_orm_error_t = ocaml_orm_error

(** Ctypes descriptor for ocaml_orm_error_t. *)
let ocaml_orm_error_t : ocaml_orm_error_t typ = ocaml_orm_error

(** Raw Ctypes foreign binding for ocaml_orm_error_to_string. *)
let _raw_ocaml_orm_error_to_string = foreign ~from:_lib "ocaml_orm_error_to_string" (ocaml_orm_error_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Resolves an `ocaml_orm_error_t` status code to a static human-readable   string.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_error_to_string _arg_0 =
  let _out_1 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_error_to_string _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_error_from_c_orm. *)
let _raw_ocaml_orm_error_from_c_orm = foreign ~from:_lib "ocaml_orm_error_from_c_orm" (int32_t @-> (ptr ocaml_orm_error_t) @-> returning ocaml_orm_error_t)

(**  Translates a raw `c-orm` integer status code into `ocaml_orm_error_t`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_error_from_c_orm _arg_0 =
  let _out_1 = Ctypes.allocate ocaml_orm_error_t (Ocaml_orm_error.of_int 0) in
  let _ret = _raw_ocaml_orm_error_from_c_orm _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Foreign C declaration. *)
let ocaml_orm_no_discard = 0

(** Raw Ctypes foreign binding for ocaml_orm_test_set_fail_alloc_at. *)
let _raw_ocaml_orm_test_set_fail_alloc_at = foreign ~from:_lib "ocaml_orm_test_set_fail_alloc_at" (int32_t @-> returning ocaml_orm_error_t)

(**  Schedules a deterministic allocation failure on the `step`-th future   allocation (`<= 0` disables fault injection).
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_test_set_fail_alloc_at _arg_0 =
  let _ret = _raw_ocaml_orm_test_set_fail_alloc_at _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_test_reset_alloc. *)
let _raw_ocaml_orm_test_reset_alloc = foreign ~from:_lib "ocaml_orm_test_reset_alloc" ((ptr int64_t) @-> returning ocaml_orm_error_t)

(**  Resets custom fault-injection allocators and returns active live   allocation count.
    @param () Unit argument.
    @return Wrapped call result. *)
let ocaml_orm_test_reset_alloc () =
  let _out_0 = Ctypes.allocate int64_t 0L in
  let _ret = _raw_ocaml_orm_test_reset_alloc _out_0 in
  Ocaml_orm_error.to_result _ret (!@ _out_0)

(** Raw Ctypes foreign binding for ocaml_orm_version. *)
let _raw_ocaml_orm_version = foreign ~from:_lib "ocaml_orm_version" ((ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Queries the static semantic version string of `ocaml-orm`.
    @param () Unit argument.
    @return Wrapped call result. *)
let ocaml_orm_version () =
  let _out_0 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_version _out_0 in
  Ocaml_orm_error.to_result _ret (!@ _out_0)

(**  Opaque database connection handle. *)
type ocaml_orm_db

(** Ctypes structure descriptor for ocaml_orm_db. *)
let ocaml_orm_db : ocaml_orm_db structure typ = structure "ocaml_orm_db"

(**  Typedef for opaque database connection handle. *)
type ocaml_orm_db_t = ocaml_orm_db structure

(** Ctypes descriptor for ocaml_orm_db_t. *)
let ocaml_orm_db_t : ocaml_orm_db_t typ = ocaml_orm_db

(** Raw Ctypes foreign binding for ocaml_orm_connect. *)
let _raw_ocaml_orm_connect = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_connect" (string @-> (ptr (ptr ocaml_orm_db_t)) @-> returning ocaml_orm_error_t)

(**  Connects to any `c-orm` backend (`sqlite://`, `memory://`,   `postgres://`, `mysql://`, `odbc://`, `db2://`).
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_connect _arg_0 =
  let _out_1 = Ctypes.allocate (ptr ocaml_orm_db_t) (from_voidp ocaml_orm_db_t null) in
  let _ret = _raw_ocaml_orm_connect _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_disconnect. *)
let _raw_ocaml_orm_disconnect = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_disconnect" ((ptr ocaml_orm_db_t) @-> returning ocaml_orm_error_t)

(**  Closes a database connection handle idempotently.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_disconnect _arg_0 =
  let _ret = _raw_ocaml_orm_disconnect _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_db_is_open. *)
let _raw_ocaml_orm_db_is_open = foreign ~from:_lib "ocaml_orm_db_is_open" ((ptr ocaml_orm_db_t) @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Checks whether a database handle is open and active.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_db_is_open _arg_0 =
  let _out_1 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_db_is_open _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_exec_raw. *)
let _raw_ocaml_orm_exec_raw = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_exec_raw" ((ptr ocaml_orm_db_t) @-> string @-> returning ocaml_orm_error_t)

(**  Executes one or more raw SQL statements returning no result rows.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_exec_raw _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_exec_raw _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_last_insert_rowid. *)
let _raw_ocaml_orm_last_insert_rowid = foreign ~from:_lib "ocaml_orm_last_insert_rowid" ((ptr ocaml_orm_db_t) @-> (ptr int64_t) @-> returning ocaml_orm_error_t)

(**  Retrieves the last auto-generated row identifier on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_last_insert_rowid _arg_0 =
  let _out_1 = Ctypes.allocate int64_t 0L in
  let _ret = _raw_ocaml_orm_last_insert_rowid _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_escape_string. *)
let _raw_ocaml_orm_escape_string = foreign ~from:_lib "ocaml_orm_escape_string" ((ptr ocaml_orm_db_t) @-> string @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Escapes a string literal according to the active driver's quoting   rules.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_escape_string _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_escape_string _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_last_error. *)
let _raw_ocaml_orm_last_error = foreign ~from:_lib "ocaml_orm_last_error" ((ptr ocaml_orm_db_t) @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Retrieves the most recent driver diagnostic message on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_last_error _arg_0 =
  let _out_1 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_last_error _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_last_trace. *)
let _raw_ocaml_orm_last_trace = foreign ~from:_lib "ocaml_orm_last_trace" ((ptr ocaml_orm_db_t) @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Retrieves the contextual error trace stack on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_last_trace _arg_0 =
  let _out_1 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_last_trace _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_enable_stmt_cache. *)
let _raw_ocaml_orm_enable_stmt_cache = foreign ~from:_lib "ocaml_orm_enable_stmt_cache" ((ptr ocaml_orm_db_t) @-> size_t @-> returning ocaml_orm_error_t)

(**  Enables prepared-statement LRU caching on `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_enable_stmt_cache _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_enable_stmt_cache _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_disable_stmt_cache. *)
let _raw_ocaml_orm_disable_stmt_cache = foreign ~from:_lib "ocaml_orm_disable_stmt_cache" ((ptr ocaml_orm_db_t) @-> returning ocaml_orm_error_t)

(**  Disables prepared-statement caching and evicts cached statements.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_disable_stmt_cache _arg_0 =
  let _ret = _raw_ocaml_orm_disable_stmt_cache _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_session_enable_identity_map. *)
let _raw_ocaml_orm_session_enable_identity_map = foreign ~from:_lib "ocaml_orm_session_enable_identity_map" ((ptr ocaml_orm_db_t) @-> returning ocaml_orm_error_t)

(**  Initializes and attaches a session-level identity map on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_session_enable_identity_map _arg_0 =
  let _ret = _raw_ocaml_orm_session_enable_identity_map _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_session_sync. *)
let _raw_ocaml_orm_session_sync = foreign ~from:_lib "ocaml_orm_session_sync" ((ptr ocaml_orm_db_t) @-> returning ocaml_orm_error_t)

(**  Clears and resets any attached session identity map on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_session_sync _arg_0 =
  let _ret = _raw_ocaml_orm_session_sync _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_set_timezone. *)
let _raw_ocaml_orm_set_timezone = foreign ~from:_lib "ocaml_orm_set_timezone" ((ptr ocaml_orm_db_t) @-> int32_t @-> string @-> returning ocaml_orm_error_t)

(**  Configures session UTC offset in minutes and optional IANA zone name.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_set_timezone _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_set_timezone _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_get_timezone. *)
let _raw_ocaml_orm_get_timezone = foreign ~from:_lib "ocaml_orm_get_timezone" ((ptr ocaml_orm_db_t) @-> (ptr int32_t) @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Queries the configured session UTC offset and IANA zone name.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_get_timezone _arg_0 =
  let _out_1 = Ctypes.allocate int32_t 0l in
  let _out_2 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_get_timezone _arg_0 _out_1 _out_2 in
  Ocaml_orm_error.to_result _ret ((!@ _out_1), (!@ _out_2))

(** Raw Ctypes foreign binding for ocaml_orm_set_slow_query_ms. *)
let _raw_ocaml_orm_set_slow_query_ms = foreign ~from:_lib "ocaml_orm_set_slow_query_ms" ((ptr ocaml_orm_db_t) @-> int32_t @-> returning ocaml_orm_error_t)

(**  Sets the slow-query logging threshold in milliseconds (`0` disables).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_set_slow_query_ms _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_set_slow_query_ms _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(**  Opaque thread- and Domain-safe connection pool handle. *)
type ocaml_orm_pool

(** Ctypes structure descriptor for ocaml_orm_pool. *)
let ocaml_orm_pool : ocaml_orm_pool structure typ = structure "ocaml_orm_pool"

(**  Typedef for opaque connection pool handle. *)
type ocaml_orm_pool_t = ocaml_orm_pool structure

(** Ctypes descriptor for ocaml_orm_pool_t. *)
let ocaml_orm_pool_t : ocaml_orm_pool_t typ = ocaml_orm_pool

(** Raw Ctypes foreign binding for ocaml_orm_pool_create. *)
let _raw_ocaml_orm_pool_create = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_pool_create" (string @-> int32_t @-> int32_t @-> int32_t @-> (ptr (ptr ocaml_orm_pool_t)) @-> returning ocaml_orm_error_t)

(**  Initializes a thread- and OCaml 5 `Domain`-safe connection pool.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_pool_create _arg_0 _arg_1 _arg_2 _arg_3 =
  let _out_4 = Ctypes.allocate (ptr ocaml_orm_pool_t) (from_voidp ocaml_orm_pool_t null) in
  let _ret = _raw_ocaml_orm_pool_create _arg_0 _arg_1 _arg_2 _arg_3 _out_4 in
  Ocaml_orm_error.to_result _ret (!@ _out_4)

(** Raw Ctypes foreign binding for ocaml_orm_pool_acquire. *)
let _raw_ocaml_orm_pool_acquire = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_pool_acquire" ((ptr ocaml_orm_pool_t) @-> (ptr (ptr ocaml_orm_db_t)) @-> returning ocaml_orm_error_t)

(**  Acquires an exclusive connection handle from `pool`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_pool_acquire _arg_0 =
  let _out_1 = Ctypes.allocate (ptr ocaml_orm_db_t) (from_voidp ocaml_orm_db_t null) in
  let _ret = _raw_ocaml_orm_pool_acquire _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_pool_release. *)
let _raw_ocaml_orm_pool_release = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_pool_release" ((ptr ocaml_orm_pool_t) @-> (ptr ocaml_orm_db_t) @-> returning ocaml_orm_error_t)

(**  Returns a previously acquired connection handle back to `pool`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_pool_release _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_pool_release _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Foreign C declaration. *)
type ocaml_orm_pool_stats

(** Ctypes structure descriptor for ocaml_orm_pool_stats. *)
let ocaml_orm_pool_stats : ocaml_orm_pool_stats structure typ = structure "ocaml_orm_pool_stats"

(**  Currently checked-out connections *)
let ocaml_orm_pool_stats_active_conns = field ocaml_orm_pool_stats "active_conns" uint32_t

(**  Currently idle pooled connections *)
let ocaml_orm_pool_stats_idle_conns = field ocaml_orm_pool_stats "idle_conns" uint32_t

(**  Configured maximum connection capacity *)
let ocaml_orm_pool_stats_max_conns = field ocaml_orm_pool_stats "max_conns" uint32_t

(**  Observed wait time in milliseconds *)
let ocaml_orm_pool_stats_total_wait_ms = field ocaml_orm_pool_stats "total_wait_ms" int64_t

(**  Total slow queries logged *)
let ocaml_orm_pool_stats_slow_query_count = field ocaml_orm_pool_stats "slow_query_count" int64_t

(** Seals the ocaml_orm_pool_stats layout. *)
let () = seal ocaml_orm_pool_stats

(**  Typedef for POD connection pool telemetry stats. *)
type ocaml_orm_pool_stats_t = ocaml_orm_pool_stats structure

(** Ctypes descriptor for ocaml_orm_pool_stats_t. *)
let ocaml_orm_pool_stats_t : ocaml_orm_pool_stats_t typ = ocaml_orm_pool_stats

(** Raw Ctypes foreign binding for ocaml_orm_pool_telemetry. *)
let _raw_ocaml_orm_pool_telemetry = foreign ~from:_lib "ocaml_orm_pool_telemetry" ((ptr ocaml_orm_pool_t) @-> (ptr ocaml_orm_pool_stats_t) @-> returning ocaml_orm_error_t)

(**  Captures live pool telemetry statistics.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_pool_telemetry _arg_0 =
  let _out_1 = Ctypes.allocate ocaml_orm_pool_stats_t (make ocaml_orm_pool_stats) in
  let _ret = _raw_ocaml_orm_pool_telemetry _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_pool_destroy. *)
let _raw_ocaml_orm_pool_destroy = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_pool_destroy" ((ptr ocaml_orm_pool_t) @-> returning ocaml_orm_error_t)

(**  Destroys a connection pool and closes all idle connections.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_pool_destroy _arg_0 =
  let _ret = _raw_ocaml_orm_pool_destroy _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_tx_begin. *)
let _raw_ocaml_orm_tx_begin = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_tx_begin" ((ptr ocaml_orm_db_t) @-> returning ocaml_orm_error_t)

(**  Begins a database transaction on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_tx_begin _arg_0 =
  let _ret = _raw_ocaml_orm_tx_begin _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_tx_commit. *)
let _raw_ocaml_orm_tx_commit = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_tx_commit" ((ptr ocaml_orm_db_t) @-> returning ocaml_orm_error_t)

(**  Commits the active database transaction on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_tx_commit _arg_0 =
  let _ret = _raw_ocaml_orm_tx_commit _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_tx_rollback. *)
let _raw_ocaml_orm_tx_rollback = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_tx_rollback" ((ptr ocaml_orm_db_t) @-> returning ocaml_orm_error_t)

(**  Rolls back the active database transaction on `db`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_tx_rollback _arg_0 =
  let _ret = _raw_ocaml_orm_tx_rollback _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_tx_savepoint. *)
let _raw_ocaml_orm_tx_savepoint = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_tx_savepoint" ((ptr ocaml_orm_db_t) @-> string @-> returning ocaml_orm_error_t)

(**  Creates a named savepoint within an active transaction.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_tx_savepoint _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_tx_savepoint _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_tx_release_savepoint. *)
let _raw_ocaml_orm_tx_release_savepoint = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_tx_release_savepoint" ((ptr ocaml_orm_db_t) @-> string @-> returning ocaml_orm_error_t)

(**  Releases a named savepoint within an active transaction.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_tx_release_savepoint _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_tx_release_savepoint _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_tx_rollback_to_savepoint. *)
let _raw_ocaml_orm_tx_rollback_to_savepoint = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_tx_rollback_to_savepoint" ((ptr ocaml_orm_db_t) @-> string @-> returning ocaml_orm_error_t)

(**  Rolls back to a named savepoint within an active transaction.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_tx_rollback_to_savepoint _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_tx_rollback_to_savepoint _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(**  Opaque prepared or cached SQL statement handle. *)
type ocaml_orm_stmt

(** Ctypes structure descriptor for ocaml_orm_stmt. *)
let ocaml_orm_stmt : ocaml_orm_stmt structure typ = structure "ocaml_orm_stmt"

(**  Typedef for opaque SQL statement handle. *)
type ocaml_orm_stmt_t = ocaml_orm_stmt structure

(** Ctypes descriptor for ocaml_orm_stmt_t. *)
let ocaml_orm_stmt_t : ocaml_orm_stmt_t typ = ocaml_orm_stmt

(** Raw Ctypes foreign binding for ocaml_orm_stmt_prepare. *)
let _raw_ocaml_orm_stmt_prepare = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_stmt_prepare" ((ptr ocaml_orm_db_t) @-> string @-> (ptr (ptr ocaml_orm_stmt_t)) @-> returning ocaml_orm_error_t)

(**  Prepares a parameterized SQL statement on `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_prepare _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr ocaml_orm_stmt_t) (from_voidp ocaml_orm_stmt_t null) in
  let _ret = _raw_ocaml_orm_stmt_prepare _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_stmt_prepare_cached. *)
let _raw_ocaml_orm_stmt_prepare_cached = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_stmt_prepare_cached" ((ptr ocaml_orm_db_t) @-> string @-> (ptr (ptr ocaml_orm_stmt_t)) @-> returning ocaml_orm_error_t)

(**  Prepares a SQL statement pulling from `db`'s LRU statement cache when   enabled.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_prepare_cached _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr ocaml_orm_stmt_t) (from_voidp ocaml_orm_stmt_t null) in
  let _ret = _raw_ocaml_orm_stmt_prepare_cached _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_stmt_step. *)
let _raw_ocaml_orm_stmt_step = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_stmt_step" ((ptr ocaml_orm_stmt_t) @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Advances `stmt` by one row.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_step _arg_0 =
  let _out_1 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_stmt_step _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_stmt_reset. *)
let _raw_ocaml_orm_stmt_reset = foreign ~from:_lib "ocaml_orm_stmt_reset" ((ptr ocaml_orm_stmt_t) @-> returning ocaml_orm_error_t)

(**  Resets `stmt` for re-binding and re-execution.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_reset _arg_0 =
  let _ret = _raw_ocaml_orm_stmt_reset _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_stmt_finalize. *)
let _raw_ocaml_orm_stmt_finalize = foreign ~from:_lib "ocaml_orm_stmt_finalize" ((ptr ocaml_orm_stmt_t) @-> returning ocaml_orm_error_t)

(**  Finalizes (or returns to LRU cache) a prepared statement handle.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_finalize _arg_0 =
  let _ret = _raw_ocaml_orm_stmt_finalize _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_stmt_bind_null. *)
let _raw_ocaml_orm_stmt_bind_null = foreign ~from:_lib "ocaml_orm_stmt_bind_null" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> returning ocaml_orm_error_t)

(**  Binds SQL `NULL` at 1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_bind_null _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_stmt_bind_null _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_stmt_bind_bool. *)
let _raw_ocaml_orm_stmt_bind_bool = foreign ~from:_lib "ocaml_orm_stmt_bind_bool" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> int32_t @-> returning ocaml_orm_error_t)

(**  Binds a boolean value at 1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_bind_bool _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_stmt_bind_bool _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_stmt_bind_i32. *)
let _raw_ocaml_orm_stmt_bind_i32 = foreign ~from:_lib "ocaml_orm_stmt_bind_i32" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> int32_t @-> returning ocaml_orm_error_t)

(**  Binds a 32-bit signed integer at 1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_bind_i32 _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_stmt_bind_i32 _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_stmt_bind_i64. *)
let _raw_ocaml_orm_stmt_bind_i64 = foreign ~from:_lib "ocaml_orm_stmt_bind_i64" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> int64_t @-> returning ocaml_orm_error_t)

(**  Binds a 64-bit signed integer at 1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_bind_i64 _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_stmt_bind_i64 _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_stmt_bind_f64. *)
let _raw_ocaml_orm_stmt_bind_f64 = foreign ~from:_lib "ocaml_orm_stmt_bind_f64" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> double @-> returning ocaml_orm_error_t)

(**  Binds an IEEE-754 double at 1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_bind_f64 _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_stmt_bind_f64 _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_stmt_bind_text. *)
let _raw_ocaml_orm_stmt_bind_text = foreign ~from:_lib "ocaml_orm_stmt_bind_text" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> string @-> size_t @-> returning ocaml_orm_error_t)

(**  Binds a UTF-8 string slice of explicit `len` bytes at 1-based `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_bind_text _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_stmt_bind_text _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_stmt_bind_blob. *)
let _raw_ocaml_orm_stmt_bind_blob = foreign ~from:_lib "ocaml_orm_stmt_bind_blob" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> string @-> size_t @-> returning ocaml_orm_error_t)

(**  Binds a binary byte buffer at 1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_bind_blob _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_stmt_bind_blob _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(**  Marker byte alias mapped to zero-copy OCaml `Bigarray.Array1`. *)
type ocaml_orm_bigbytes_t = Unsigned.uint8

(** Ctypes descriptor for ocaml_orm_bigbytes_t. *)
let ocaml_orm_bigbytes_t : ocaml_orm_bigbytes_t typ = uint8_t

(** Raw Ctypes foreign binding for ocaml_orm_stmt_bind_bigblob. *)
let _raw_ocaml_orm_stmt_bind_bigblob = foreign ~from:_lib "ocaml_orm_stmt_bind_bigblob" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> (ptr ocaml_orm_bigbytes_t) @-> size_t @-> returning ocaml_orm_error_t)

(**  Binds an out-of-heap OCaml `Bigarray` byte buffer with zero copying at   1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_bind_bigblob _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_stmt_bind_bigblob _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Foreign C declaration. *)
type ocaml_orm_decimal_pod

(** Ctypes structure descriptor for ocaml_orm_decimal_pod. *)
let ocaml_orm_decimal_pod : ocaml_orm_decimal_pod structure typ = structure "ocaml_orm_decimal_pod"

(**  Little-endian 128-bit unsigned unscaled mantissa *)
let ocaml_orm_decimal_pod_limbs = field ocaml_orm_decimal_pod "limbs" (Ctypes.array 4 uint32_t)

(**  Fractional base-10 digits after radix point (0..38) *)
let ocaml_orm_decimal_pod_scale = field ocaml_orm_decimal_pod "scale" int32_t

(**  0 for non-negative, 1 for negative *)
let ocaml_orm_decimal_pod_sign = field ocaml_orm_decimal_pod "sign" int32_t

(**  Non-zero if NaN sentinel (rejected by SQL/COBOL) *)
let ocaml_orm_decimal_pod_is_nan = field ocaml_orm_decimal_pod "is_nan" int32_t

(** Seals the ocaml_orm_decimal_pod layout. *)
let () = seal ocaml_orm_decimal_pod

(**  Typedef for POD 38-digit decimal value. *)
type ocaml_orm_decimal_pod_t = ocaml_orm_decimal_pod structure

(** Ctypes descriptor for ocaml_orm_decimal_pod_t. *)
let ocaml_orm_decimal_pod_t : ocaml_orm_decimal_pod_t typ = ocaml_orm_decimal_pod

(** Raw Ctypes foreign binding for ocaml_orm_stmt_bind_decimal. *)
let _raw_ocaml_orm_stmt_bind_decimal = foreign ~from:_lib "ocaml_orm_stmt_bind_decimal" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Binds an exact 38-digit decimal value at 1-based parameter `idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_bind_decimal _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_stmt_bind_decimal _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_stmt_col_count. *)
let _raw_ocaml_orm_stmt_col_count = foreign ~from:_lib "ocaml_orm_stmt_col_count" ((ptr ocaml_orm_stmt_t) @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Queries the number of result columns on `stmt`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_col_count _arg_0 =
  let _out_1 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_stmt_col_count _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_stmt_col_name. *)
let _raw_ocaml_orm_stmt_col_name = foreign ~from:_lib "ocaml_orm_stmt_col_name" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Queries the 0-based result column name on `stmt`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_col_name _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_stmt_col_name _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_stmt_col_is_null. *)
let _raw_ocaml_orm_stmt_col_is_null = foreign ~from:_lib "ocaml_orm_stmt_col_is_null" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Checks whether 0-based result column `col_idx` is SQL `NULL`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_col_is_null _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_stmt_col_is_null _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_stmt_col_bool. *)
let _raw_ocaml_orm_stmt_col_bool = foreign ~from:_lib "ocaml_orm_stmt_col_bool" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Reads a boolean value from 0-based column `col_idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_col_bool _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_stmt_col_bool _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_stmt_col_i32. *)
let _raw_ocaml_orm_stmt_col_i32 = foreign ~from:_lib "ocaml_orm_stmt_col_i32" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Reads a 32-bit signed integer from 0-based column `col_idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_col_i32 _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_stmt_col_i32 _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_stmt_col_i64. *)
let _raw_ocaml_orm_stmt_col_i64 = foreign ~from:_lib "ocaml_orm_stmt_col_i64" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> (ptr int64_t) @-> returning ocaml_orm_error_t)

(**  Reads a 64-bit signed integer from 0-based column `col_idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_col_i64 _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate int64_t 0L in
  let _ret = _raw_ocaml_orm_stmt_col_i64 _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_stmt_col_f64. *)
let _raw_ocaml_orm_stmt_col_f64 = foreign ~from:_lib "ocaml_orm_stmt_col_f64" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> (ptr double) @-> returning ocaml_orm_error_t)

(**  Reads an IEEE-754 double from 0-based column `col_idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_col_f64 _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate double 0.0 in
  let _ret = _raw_ocaml_orm_stmt_col_f64 _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_stmt_col_text. *)
let _raw_ocaml_orm_stmt_col_text = foreign ~from:_lib "ocaml_orm_stmt_col_text" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Reads a UTF-8 text column at 0-based `col_idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_col_text _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_stmt_col_text _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_stmt_col_blob. *)
let _raw_ocaml_orm_stmt_col_blob = foreign ~from:_lib "ocaml_orm_stmt_col_blob" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> (ptr (ptr uint8_t)) @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Reads a binary BLOB column at 0-based `col_idx` into a heap byte   buffer.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_col_blob _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr uint8_t) (from_voidp uint8_t null) in
  let _out_3 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_stmt_col_blob _arg_0 _arg_1 _out_2 _out_3 in
  Ocaml_orm_error.to_result _ret ((!@ _out_2), (!@ _out_3))

(** Raw Ctypes foreign binding for ocaml_orm_stmt_col_bigblob_into. *)
let _raw_ocaml_orm_stmt_col_bigblob_into = foreign ~from:_lib "ocaml_orm_stmt_col_bigblob_into" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> (ptr ocaml_orm_bigbytes_t) @-> size_t @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Queries the byte length of a BLOB column at 0-based `col_idx` and   copies it directly into a caller-allocated `Bigarray` buffer when `cap`   suffices.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_col_bigblob_into _arg_0 _arg_1 _arg_2 _arg_3 =
  let _out_4 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_stmt_col_bigblob_into _arg_0 _arg_1 _arg_2 _arg_3 _out_4 in
  Ocaml_orm_error.to_result _ret (!@ _out_4)

(** Raw Ctypes foreign binding for ocaml_orm_stmt_col_decimal. *)
let _raw_ocaml_orm_stmt_col_decimal = foreign ~from:_lib "ocaml_orm_stmt_col_decimal" ((ptr ocaml_orm_stmt_t) @-> int32_t @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Reads an exact 38-digit decimal from 0-based column `col_idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_stmt_col_decimal _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate ocaml_orm_decimal_pod_t (make ocaml_orm_decimal_pod) in
  let _ret = _raw_ocaml_orm_stmt_col_decimal _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(**  Opaque dynamic ORM table and relation metadata handle. *)
type ocaml_orm_schema

(** Ctypes structure descriptor for ocaml_orm_schema. *)
let ocaml_orm_schema : ocaml_orm_schema structure typ = structure "ocaml_orm_schema"

(**  Typedef for opaque ORM schema handle. *)
type ocaml_orm_schema_t = ocaml_orm_schema structure

(** Ctypes descriptor for ocaml_orm_schema_t. *)
let ocaml_orm_schema_t : ocaml_orm_schema_t typ = ocaml_orm_schema

(** Raw Ctypes foreign binding for ocaml_orm_schema_new. *)
let _raw_ocaml_orm_schema_new = foreign ~from:_lib "ocaml_orm_schema_new" (string @-> (ptr (ptr ocaml_orm_schema_t)) @-> returning ocaml_orm_error_t)

(**  Allocates a mutable ORM table schema builder for `table_name`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_new _arg_0 =
  let _out_1 = Ctypes.allocate (ptr ocaml_orm_schema_t) (from_voidp ocaml_orm_schema_t null) in
  let _ret = _raw_ocaml_orm_schema_new _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Foreign C declaration. *)
module Ocaml_orm_col_type = struct
  (** Enumerator constant. *)
  let ocaml_orm_col_null = 0

  (** Enumerator constant. *)
  let ocaml_orm_col_bool = 1

  (** Enumerator constant. *)
  let ocaml_orm_col_int32 = 2

  (** Enumerator constant. *)
  let ocaml_orm_col_int64 = 3

  (** Enumerator constant. *)
  let ocaml_orm_col_float64 = 4

  (** Enumerator constant. *)
  let ocaml_orm_col_text = 5

  (** Enumerator constant. *)
  let ocaml_orm_col_blob = 6

  (** Enumerator constant. *)
  let ocaml_orm_col_decimal = 7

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
  let of_int v =
    if v = ocaml_orm_col_null then `OCAML_ORM_COL_NULL
    else if v = ocaml_orm_col_bool then `OCAML_ORM_COL_BOOL
    else if v = ocaml_orm_col_int32 then `OCAML_ORM_COL_INT32
    else if v = ocaml_orm_col_int64 then `OCAML_ORM_COL_INT64
    else if v = ocaml_orm_col_float64 then `OCAML_ORM_COL_FLOAT64
    else if v = ocaml_orm_col_text then `OCAML_ORM_COL_TEXT
    else if v = ocaml_orm_col_blob then `OCAML_ORM_COL_BLOB
    else if v = ocaml_orm_col_decimal then `OCAML_ORM_COL_DECIMAL
    else `Unknown v

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  let to_int x =
    match x with
    | `OCAML_ORM_COL_NULL -> ocaml_orm_col_null
    | `OCAML_ORM_COL_BOOL -> ocaml_orm_col_bool
    | `OCAML_ORM_COL_INT32 -> ocaml_orm_col_int32
    | `OCAML_ORM_COL_INT64 -> ocaml_orm_col_int64
    | `OCAML_ORM_COL_FLOAT64 -> ocaml_orm_col_float64
    | `OCAML_ORM_COL_TEXT -> ocaml_orm_col_text
    | `OCAML_ORM_COL_BLOB -> ocaml_orm_col_blob
    | `OCAML_ORM_COL_DECIMAL -> ocaml_orm_col_decimal
    | `Unknown v -> v

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  let to_result code ok_val =
    if to_int code <> 0 then Error code else Ok ok_val

  (** Ctypes view for enum values. *)
  let t_view : t typ = view ~read:of_int ~write:to_int int
end

(** Foreign C declaration. *)
type ocaml_orm_col_type = Ocaml_orm_col_type.t

(** Ctypes view for ocaml_orm_col_type. *)
let ocaml_orm_col_type : ocaml_orm_col_type typ = Ocaml_orm_col_type.t_view

(** Foreign C declaration. *)
type ocaml_orm_col_type_t = ocaml_orm_col_type

(** Ctypes descriptor for ocaml_orm_col_type_t. *)
let ocaml_orm_col_type_t : ocaml_orm_col_type_t typ = ocaml_orm_col_type

(** Raw Ctypes foreign binding for ocaml_orm_schema_add_col. *)
let _raw_ocaml_orm_schema_add_col = foreign ~from:_lib "ocaml_orm_schema_add_col" ((ptr ocaml_orm_schema_t) @-> string @-> ocaml_orm_col_type_t @-> int32_t @-> int32_t @-> int32_t @-> int32_t @-> int32_t @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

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
let ocaml_orm_schema_add_col _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 _arg_6 _arg_7 =
  let _out_8 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_schema_add_col _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 _arg_6 _arg_7 _out_8 in
  Ocaml_orm_error.to_result _ret (!@ _out_8)

(** Raw Ctypes foreign binding for ocaml_orm_schema_set_version_col. *)
let _raw_ocaml_orm_schema_set_version_col = foreign ~from:_lib "ocaml_orm_schema_set_version_col" ((ptr ocaml_orm_schema_t) @-> int32_t @-> returning ocaml_orm_error_t)

(**  Designates `col_idx` as the optimistic concurrency version column.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_set_version_col _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_schema_set_version_col _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Foreign C declaration. *)
module Ocaml_orm_rel_kind = struct
  (** Enumerator constant. *)
  let ocaml_orm_rel_one_to_one = 0

  (** Enumerator constant. *)
  let ocaml_orm_rel_belongs_to = 1

  (** Enumerator constant. *)
  let ocaml_orm_rel_one_to_many = 2

  (** Enumerator constant. *)
  let ocaml_orm_rel_many_to_many = 3

  (** Enumerator constant. *)
  let ocaml_orm_rel_has_many_through = 4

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
  let of_int v =
    if v = ocaml_orm_rel_one_to_one then `OCAML_ORM_REL_ONE_TO_ONE
    else if v = ocaml_orm_rel_belongs_to then `OCAML_ORM_REL_BELONGS_TO
    else if v = ocaml_orm_rel_one_to_many then `OCAML_ORM_REL_ONE_TO_MANY
    else if v = ocaml_orm_rel_many_to_many then `OCAML_ORM_REL_MANY_TO_MANY
    else if v = ocaml_orm_rel_has_many_through then `OCAML_ORM_REL_HAS_MANY_THROUGH
    else `Unknown v

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  let to_int x =
    match x with
    | `OCAML_ORM_REL_ONE_TO_ONE -> ocaml_orm_rel_one_to_one
    | `OCAML_ORM_REL_BELONGS_TO -> ocaml_orm_rel_belongs_to
    | `OCAML_ORM_REL_ONE_TO_MANY -> ocaml_orm_rel_one_to_many
    | `OCAML_ORM_REL_MANY_TO_MANY -> ocaml_orm_rel_many_to_many
    | `OCAML_ORM_REL_HAS_MANY_THROUGH -> ocaml_orm_rel_has_many_through
    | `Unknown v -> v

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  let to_result code ok_val =
    if to_int code <> 0 then Error code else Ok ok_val

  (** Ctypes view for enum values. *)
  let t_view : t typ = view ~read:of_int ~write:to_int int
end

(** Foreign C declaration. *)
type ocaml_orm_rel_kind = Ocaml_orm_rel_kind.t

(** Ctypes view for ocaml_orm_rel_kind. *)
let ocaml_orm_rel_kind : ocaml_orm_rel_kind typ = Ocaml_orm_rel_kind.t_view

(** Foreign C declaration. *)
type ocaml_orm_rel_kind_t = ocaml_orm_rel_kind

(** Ctypes descriptor for ocaml_orm_rel_kind_t. *)
let ocaml_orm_rel_kind_t : ocaml_orm_rel_kind_t typ = ocaml_orm_rel_kind

(** Raw Ctypes foreign binding for ocaml_orm_schema_add_relation. *)
let _raw_ocaml_orm_schema_add_relation = foreign ~from:_lib "ocaml_orm_schema_add_relation" ((ptr ocaml_orm_schema_t) @-> string @-> ocaml_orm_rel_kind_t @-> (ptr ocaml_orm_schema_t) @-> string @-> string @-> string @-> string @-> string @-> returning ocaml_orm_error_t)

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
let ocaml_orm_schema_add_relation _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 _arg_6 _arg_7 _arg_8 =
  let _ret = _raw_ocaml_orm_schema_add_relation _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 _arg_6 _arg_7 _arg_8 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_seal. *)
let _raw_ocaml_orm_schema_seal = foreign ~from:_lib "ocaml_orm_schema_seal" ((ptr ocaml_orm_schema_t) @-> returning ocaml_orm_error_t)

(**  Seals `schema`, computing aligned C struct offsets and query   templates.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_seal _arg_0 =
  let _ret = _raw_ocaml_orm_schema_seal _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_free. *)
let _raw_ocaml_orm_schema_free = foreign ~from:_lib "ocaml_orm_schema_free" ((ptr ocaml_orm_schema_t) @-> returning ocaml_orm_error_t)

(**  Frees a schema handle and all owned metadata strings/templates.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_free _arg_0 =
  let _ret = _raw_ocaml_orm_schema_free _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(**  Opaque contiguous row buffer handle for single and batch CRUD. *)
type ocaml_orm_row_buf

(** Ctypes structure descriptor for ocaml_orm_row_buf. *)
let ocaml_orm_row_buf : ocaml_orm_row_buf structure typ = structure "ocaml_orm_row_buf"

(**  Typedef for opaque row buffer handle. *)
type ocaml_orm_row_buf_t = ocaml_orm_row_buf structure

(** Ctypes descriptor for ocaml_orm_row_buf_t. *)
let ocaml_orm_row_buf_t : ocaml_orm_row_buf_t typ = ocaml_orm_row_buf

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_new. *)
let _raw_ocaml_orm_row_buf_new = foreign ~from:_lib "ocaml_orm_row_buf_new" ((ptr ocaml_orm_schema_t) @-> size_t @-> (ptr (ptr ocaml_orm_row_buf_t)) @-> returning ocaml_orm_error_t)

(**  Allocates a contiguous `c-orm` row buffer for `row_count` records of   sealed `schema`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_new _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr ocaml_orm_row_buf_t) (from_voidp ocaml_orm_row_buf_t null) in
  let _ret = _raw_ocaml_orm_row_buf_new _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_count. *)
let _raw_ocaml_orm_row_buf_count = foreign ~from:_lib "ocaml_orm_row_buf_count" ((ptr ocaml_orm_row_buf_t) @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Queries the active row count stored inside `buf`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_count _arg_0 =
  let _out_1 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_row_buf_count _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_free. *)
let _raw_ocaml_orm_row_buf_free = foreign ~from:_lib "ocaml_orm_row_buf_free" ((ptr ocaml_orm_row_buf_t) @-> returning ocaml_orm_error_t)

(**  Frees a row buffer and all nested column/relation heap allocations.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_free _arg_0 =
  let _ret = _raw_ocaml_orm_row_buf_free _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_set_null. *)
let _raw_ocaml_orm_row_buf_set_null = foreign ~from:_lib "ocaml_orm_row_buf_set_null" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> returning ocaml_orm_error_t)

(**  Marks `(row_idx, col_idx)` as SQL `NULL` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_set_null _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_row_buf_set_null _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_set_bool. *)
let _raw_ocaml_orm_row_buf_set_bool = foreign ~from:_lib "ocaml_orm_row_buf_set_bool" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> int32_t @-> returning ocaml_orm_error_t)

(**  Sets boolean column `col_idx` on `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_set_bool _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_row_buf_set_bool _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_set_i32. *)
let _raw_ocaml_orm_row_buf_set_i32 = foreign ~from:_lib "ocaml_orm_row_buf_set_i32" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> int32_t @-> returning ocaml_orm_error_t)

(**  Sets 32-bit integer column `col_idx` on `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_set_i32 _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_row_buf_set_i32 _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_set_i64. *)
let _raw_ocaml_orm_row_buf_set_i64 = foreign ~from:_lib "ocaml_orm_row_buf_set_i64" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> int64_t @-> returning ocaml_orm_error_t)

(**  Sets 64-bit integer column `col_idx` on `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_set_i64 _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_row_buf_set_i64 _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_set_f64. *)
let _raw_ocaml_orm_row_buf_set_f64 = foreign ~from:_lib "ocaml_orm_row_buf_set_f64" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> double @-> returning ocaml_orm_error_t)

(**  Sets double-precision column `col_idx` on `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_set_f64 _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_row_buf_set_f64 _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_set_text. *)
let _raw_ocaml_orm_row_buf_set_text = foreign ~from:_lib "ocaml_orm_row_buf_set_text" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> string @-> returning ocaml_orm_error_t)

(**  Sets UTF-8 text column `col_idx` on `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_set_text _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_row_buf_set_text _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_set_blob. *)
let _raw_ocaml_orm_row_buf_set_blob = foreign ~from:_lib "ocaml_orm_row_buf_set_blob" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> string @-> size_t @-> returning ocaml_orm_error_t)

(**  Sets binary BLOB column `col_idx` on `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_set_blob _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 =
  let _ret = _raw_ocaml_orm_row_buf_set_blob _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_set_decimal. *)
let _raw_ocaml_orm_row_buf_set_decimal = foreign ~from:_lib "ocaml_orm_row_buf_set_decimal" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Sets exact 38-digit decimal column `col_idx` on `row_idx` inside   `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_set_decimal _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_row_buf_set_decimal _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_is_null. *)
let _raw_ocaml_orm_row_buf_is_null = foreign ~from:_lib "ocaml_orm_row_buf_is_null" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Checks whether `(row_idx, col_idx)` is SQL `NULL` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_is_null _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_row_buf_is_null _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_get_bool. *)
let _raw_ocaml_orm_row_buf_get_bool = foreign ~from:_lib "ocaml_orm_row_buf_get_bool" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Reads boolean column `col_idx` from `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_get_bool _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_row_buf_get_bool _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_get_i32. *)
let _raw_ocaml_orm_row_buf_get_i32 = foreign ~from:_lib "ocaml_orm_row_buf_get_i32" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Reads 32-bit integer column `col_idx` from `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_get_i32 _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_row_buf_get_i32 _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_get_i64. *)
let _raw_ocaml_orm_row_buf_get_i64 = foreign ~from:_lib "ocaml_orm_row_buf_get_i64" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> (ptr int64_t) @-> returning ocaml_orm_error_t)

(**  Reads 64-bit integer column `col_idx` from `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_get_i64 _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate int64_t 0L in
  let _ret = _raw_ocaml_orm_row_buf_get_i64 _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_get_f64. *)
let _raw_ocaml_orm_row_buf_get_f64 = foreign ~from:_lib "ocaml_orm_row_buf_get_f64" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> (ptr double) @-> returning ocaml_orm_error_t)

(**  Reads double-precision column `col_idx` from `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_get_f64 _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate double 0.0 in
  let _ret = _raw_ocaml_orm_row_buf_get_f64 _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_get_text. *)
let _raw_ocaml_orm_row_buf_get_text = foreign ~from:_lib "ocaml_orm_row_buf_get_text" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Reads UTF-8 text column `col_idx` from `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_get_text _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_row_buf_get_text _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_get_blob. *)
let _raw_ocaml_orm_row_buf_get_blob = foreign ~from:_lib "ocaml_orm_row_buf_get_blob" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> (ptr (ptr uint8_t)) @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Reads binary BLOB column `col_idx` from `row_idx` inside `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_get_blob _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr uint8_t) (from_voidp uint8_t null) in
  let _out_4 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_row_buf_get_blob _arg_0 _arg_1 _arg_2 _out_3 _out_4 in
  Ocaml_orm_error.to_result _ret ((!@ _out_3), (!@ _out_4))

(** Raw Ctypes foreign binding for ocaml_orm_row_buf_get_decimal. *)
let _raw_ocaml_orm_row_buf_get_decimal = foreign ~from:_lib "ocaml_orm_row_buf_get_decimal" ((ptr ocaml_orm_row_buf_t) @-> size_t @-> int32_t @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Reads exact 38-digit decimal column `col_idx` from `row_idx` inside   `buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_row_buf_get_decimal _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate ocaml_orm_decimal_pod_t (make ocaml_orm_decimal_pod) in
  let _ret = _raw_ocaml_orm_row_buf_get_decimal _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Foreign C declaration. *)
module Ocaml_orm_dialect = struct
  (** Enumerator constant. *)
  let ocaml_orm_dialect_sqlite = 0

  (** Enumerator constant. *)
  let ocaml_orm_dialect_postgres = 1

  (** Enumerator constant. *)
  let ocaml_orm_dialect_mysql = 2

  (** Enumerator constant. *)
  let ocaml_orm_dialect_db2 = 3

  (** Enumerator constant. *)
  let ocaml_orm_dialect_odbc = 4

  (** Enumerator constant. *)
  let ocaml_orm_dialect_memory = 5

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
  let of_int v =
    if v = ocaml_orm_dialect_sqlite then `OCAML_ORM_DIALECT_SQLITE
    else if v = ocaml_orm_dialect_postgres then `OCAML_ORM_DIALECT_POSTGRES
    else if v = ocaml_orm_dialect_mysql then `OCAML_ORM_DIALECT_MYSQL
    else if v = ocaml_orm_dialect_db2 then `OCAML_ORM_DIALECT_DB2
    else if v = ocaml_orm_dialect_odbc then `OCAML_ORM_DIALECT_ODBC
    else if v = ocaml_orm_dialect_memory then `OCAML_ORM_DIALECT_MEMORY
    else `Unknown v

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  let to_int x =
    match x with
    | `OCAML_ORM_DIALECT_SQLITE -> ocaml_orm_dialect_sqlite
    | `OCAML_ORM_DIALECT_POSTGRES -> ocaml_orm_dialect_postgres
    | `OCAML_ORM_DIALECT_MYSQL -> ocaml_orm_dialect_mysql
    | `OCAML_ORM_DIALECT_DB2 -> ocaml_orm_dialect_db2
    | `OCAML_ORM_DIALECT_ODBC -> ocaml_orm_dialect_odbc
    | `OCAML_ORM_DIALECT_MEMORY -> ocaml_orm_dialect_memory
    | `Unknown v -> v

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  let to_result code ok_val =
    if to_int code <> 0 then Error code else Ok ok_val

  (** Ctypes view for enum values. *)
  let t_view : t typ = view ~read:of_int ~write:to_int int
end

(** Foreign C declaration. *)
type ocaml_orm_dialect = Ocaml_orm_dialect.t

(** Ctypes view for ocaml_orm_dialect. *)
let ocaml_orm_dialect : ocaml_orm_dialect typ = Ocaml_orm_dialect.t_view

(** Foreign C declaration. *)
type ocaml_orm_dialect_t = ocaml_orm_dialect

(** Ctypes descriptor for ocaml_orm_dialect_t. *)
let ocaml_orm_dialect_t : ocaml_orm_dialect_t typ = ocaml_orm_dialect

(** Raw Ctypes foreign binding for ocaml_orm_schema_emit_create_table_sql. *)
let _raw_ocaml_orm_schema_emit_create_table_sql = foreign ~from:_lib "ocaml_orm_schema_emit_create_table_sql" ((ptr ocaml_orm_schema_t) @-> ocaml_orm_dialect_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Emits dialect-specific `CREATE TABLE` DDL SQL for `schema`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_emit_create_table_sql _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_schema_emit_create_table_sql _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_schema_create_table. *)
let _raw_ocaml_orm_schema_create_table = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_create_table" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> ocaml_orm_dialect_t @-> returning ocaml_orm_error_t)

(**  Creates the table described by `schema` on `db` (`IF NOT EXISTS` when   supported).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_create_table _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_schema_create_table _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_validate. *)
let _raw_ocaml_orm_schema_validate = foreign ~from:_lib "ocaml_orm_schema_validate" ((ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> returning ocaml_orm_error_t)

(**  Validates row `0` in `row_buf` against `schema` NOT NULL and precision   rules.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_validate _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_schema_validate _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_insert. *)
let _raw_ocaml_orm_schema_insert = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_insert" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> returning ocaml_orm_error_t)

(**  Inserts row `0` of `row_buf` into `db` via `c_orm_insert`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_insert _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_schema_insert _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_insert_batch. *)
let _raw_ocaml_orm_schema_insert_batch = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_insert_batch" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> size_t @-> returning ocaml_orm_error_t)

(**  Inserts all rows of `batch_buf` in bulk via `c_orm_insert_batch`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_insert_batch _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_schema_insert_batch _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_save. *)
let _raw_ocaml_orm_schema_save = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_save" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> returning ocaml_orm_error_t)

(**  Saves row `0` of `row_buf` via `c_orm_save`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_save _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_schema_save _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_upsert. *)
let _raw_ocaml_orm_schema_upsert = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_upsert" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> returning ocaml_orm_error_t)

(**  Upserts row `0` of `row_buf` via `c_orm_upsert`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_upsert _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_schema_upsert _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_upsert_batch. *)
let _raw_ocaml_orm_schema_upsert_batch = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_upsert_batch" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> size_t @-> returning ocaml_orm_error_t)

(**  Upserts all rows of `batch_buf` in bulk via `c_orm_upsert_batch`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_upsert_batch _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_schema_upsert_batch _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_find_by_i32. *)
let _raw_ocaml_orm_schema_find_by_i32 = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_find_by_i32" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> int32_t @-> (ptr (ptr ocaml_orm_row_buf_t)) @-> returning ocaml_orm_error_t)

(**  Fetches a single record by 32-bit integer primary key.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_find_by_i32 _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr ocaml_orm_row_buf_t) (from_voidp ocaml_orm_row_buf_t null) in
  let _ret = _raw_ocaml_orm_schema_find_by_i32 _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_schema_find_by_str. *)
let _raw_ocaml_orm_schema_find_by_str = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_find_by_str" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> string @-> (ptr (ptr ocaml_orm_row_buf_t)) @-> returning ocaml_orm_error_t)

(**  Fetches a single record by UTF-8 string primary key.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_find_by_str _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr ocaml_orm_row_buf_t) (from_voidp ocaml_orm_row_buf_t null) in
  let _ret = _raw_ocaml_orm_schema_find_by_str _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_schema_find_by_decimal. *)
let _raw_ocaml_orm_schema_find_by_decimal = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_find_by_decimal" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_decimal_pod_t) @-> (ptr (ptr ocaml_orm_row_buf_t)) @-> returning ocaml_orm_error_t)

(**  Fetches a single record by exact 38-digit decimal primary key.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_find_by_decimal _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr ocaml_orm_row_buf_t) (from_voidp ocaml_orm_row_buf_t null) in
  let _ret = _raw_ocaml_orm_schema_find_by_decimal _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_schema_find_by_composite. *)
let _raw_ocaml_orm_schema_find_by_composite = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_find_by_composite" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> (ptr (ptr ocaml_orm_row_buf_t)) @-> returning ocaml_orm_error_t)

(**  Fetches a single record matching all PK columns set on row `0` of   `key_buf` via `c_orm_find_by_composite_key`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_find_by_composite _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr ocaml_orm_row_buf_t) (from_voidp ocaml_orm_row_buf_t null) in
  let _ret = _raw_ocaml_orm_schema_find_by_composite _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_schema_find_for_update_i32. *)
let _raw_ocaml_orm_schema_find_for_update_i32 = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_find_for_update_i32" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> int32_t @-> (ptr (ptr ocaml_orm_row_buf_t)) @-> returning ocaml_orm_error_t)

(**  Fetches and locks (`FOR UPDATE`) a record by 32-bit integer PK.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_find_for_update_i32 _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr ocaml_orm_row_buf_t) (from_voidp ocaml_orm_row_buf_t null) in
  let _ret = _raw_ocaml_orm_schema_find_for_update_i32 _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_schema_find_for_update_str. *)
let _raw_ocaml_orm_schema_find_for_update_str = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_find_for_update_str" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> string @-> (ptr (ptr ocaml_orm_row_buf_t)) @-> returning ocaml_orm_error_t)

(**  Fetches and locks (`FOR UPDATE`) a record by string PK.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_find_for_update_str _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr ocaml_orm_row_buf_t) (from_voidp ocaml_orm_row_buf_t null) in
  let _ret = _raw_ocaml_orm_schema_find_for_update_str _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_schema_exists_i32. *)
let _raw_ocaml_orm_schema_exists_i32 = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_exists_i32" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> int32_t @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Checks whether a record with 32-bit integer `pk` exists.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_exists_i32 _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_schema_exists_i32 _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_schema_exists_str. *)
let _raw_ocaml_orm_schema_exists_str = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_exists_str" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> string @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Checks whether a record with string `pk` exists.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_exists_str _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_schema_exists_str _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_schema_find_all. *)
let _raw_ocaml_orm_schema_find_all = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_find_all" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr (ptr ocaml_orm_row_buf_t)) @-> returning ocaml_orm_error_t)

(**  Fetches all records of `schema` into a multi-row buffer.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_find_all _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr ocaml_orm_row_buf_t) (from_voidp ocaml_orm_row_buf_t null) in
  let _ret = _raw_ocaml_orm_schema_find_all _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(**  Opaque streaming chunked batch iterator handle. *)
type ocaml_orm_iter

(** Ctypes structure descriptor for ocaml_orm_iter. *)
let ocaml_orm_iter : ocaml_orm_iter structure typ = structure "ocaml_orm_iter"

(**  Typedef for opaque batch iterator handle. *)
type ocaml_orm_iter_t = ocaml_orm_iter structure

(** Ctypes descriptor for ocaml_orm_iter_t. *)
let ocaml_orm_iter_t : ocaml_orm_iter_t typ = ocaml_orm_iter

(** Raw Ctypes foreign binding for ocaml_orm_schema_iter_open. *)
let _raw_ocaml_orm_schema_iter_open = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_iter_open" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> string @-> size_t @-> (ptr (ptr ocaml_orm_iter_t)) @-> returning ocaml_orm_error_t)

(**  Opens a streaming chunked batch iterator (`c_orm_find_batch_init`) for   `schema`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_iter_open _arg_0 _arg_1 _arg_2 _arg_3 =
  let _out_4 = Ctypes.allocate (ptr ocaml_orm_iter_t) (from_voidp ocaml_orm_iter_t null) in
  let _ret = _raw_ocaml_orm_schema_iter_open _arg_0 _arg_1 _arg_2 _arg_3 _out_4 in
  Ocaml_orm_error.to_result _ret (!@ _out_4)

(** Raw Ctypes foreign binding for ocaml_orm_schema_iter_next. *)
let _raw_ocaml_orm_schema_iter_next = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_iter_next" ((ptr ocaml_orm_iter_t) @-> (ptr (ptr ocaml_orm_row_buf_t)) @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Fetches the next chunk of rows from `iter`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_iter_next _arg_0 =
  let _out_1 = Ctypes.allocate (ptr ocaml_orm_row_buf_t) (from_voidp ocaml_orm_row_buf_t null) in
  let _out_2 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_schema_iter_next _arg_0 _out_1 _out_2 in
  Ocaml_orm_error.to_result _ret ((!@ _out_1), (!@ _out_2))

(** Raw Ctypes foreign binding for ocaml_orm_schema_iter_close. *)
let _raw_ocaml_orm_schema_iter_close = foreign ~from:_lib "ocaml_orm_schema_iter_close" ((ptr ocaml_orm_iter_t) @-> returning ocaml_orm_error_t)

(**  Closes and releases a streaming batch iterator handle.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_iter_close _arg_0 =
  let _ret = _raw_ocaml_orm_schema_iter_close _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_update. *)
let _raw_ocaml_orm_schema_update = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_update" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> returning ocaml_orm_error_t)

(**  Updates row `0` of `row_buf` by primary key via `c_orm_update`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_update _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_schema_update _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_update_partial. *)
let _raw_ocaml_orm_schema_update_partial = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_update_partial" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> string @-> returning ocaml_orm_error_t)

(**  Partially updates only the comma-separated `cols_csv` columns of row   `0` via `c_orm_update_partial`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_update_partial _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_schema_update_partial _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_update_optimistic. *)
let _raw_ocaml_orm_schema_update_optimistic = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_update_optimistic" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> returning ocaml_orm_error_t)

(**  Updates row `0` of `row_buf` using optimistic version-column checking   via `c_orm_update_optimistic`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_update_optimistic _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_schema_update_optimistic _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_update_batch. *)
let _raw_ocaml_orm_schema_update_batch = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_update_batch" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> size_t @-> returning ocaml_orm_error_t)

(**  Updates all rows in `batch_buf` in bulk via `c_orm_update_batch`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_update_batch _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_schema_update_batch _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_update_by_composite. *)
let _raw_ocaml_orm_schema_update_by_composite = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_update_by_composite" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> returning ocaml_orm_error_t)

(**  Updates a record by composite primary key via   `c_orm_update_by_composite_key`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_update_by_composite _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_schema_update_by_composite _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_delete_by_i32. *)
let _raw_ocaml_orm_schema_delete_by_i32 = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_delete_by_i32" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> int32_t @-> returning ocaml_orm_error_t)

(**  Deletes a record by 32-bit integer primary key.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_delete_by_i32 _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_schema_delete_by_i32 _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_delete_by_str. *)
let _raw_ocaml_orm_schema_delete_by_str = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_delete_by_str" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> string @-> returning ocaml_orm_error_t)

(**  Deletes a record by string primary key.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_delete_by_str _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_schema_delete_by_str _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_delete_by_composite. *)
let _raw_ocaml_orm_schema_delete_by_composite = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_delete_by_composite" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> returning ocaml_orm_error_t)

(**  Deletes a record matching composite PK columns on row `0` of   `key_buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_delete_by_composite _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_schema_delete_by_composite _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_delete_batch. *)
let _raw_ocaml_orm_schema_delete_batch = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_delete_batch" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> size_t @-> returning ocaml_orm_error_t)

(**  Deletes all records matching PKs in `batch_buf` via   `c_orm_delete_batch`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_delete_batch _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_schema_delete_batch _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_delete_all. *)
let _raw_ocaml_orm_schema_delete_all = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_delete_all" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> returning ocaml_orm_error_t)

(**  Deletes all rows from `schema`'s table via `c_orm_delete_all`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_delete_all _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_schema_delete_all _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_schema_find_with_relation_i32. *)
let _raw_ocaml_orm_schema_find_with_relation_i32 = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_find_with_relation_i32" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> int32_t @-> string @-> (ptr (ptr ocaml_orm_row_buf_t)) @-> (ptr (ptr ocaml_orm_row_buf_t)) @-> returning ocaml_orm_error_t)

(**  Fetches parent record `pk` and eagerly loads `rel_name` children into   `out_children_buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_find_with_relation_i32 _arg_0 _arg_1 _arg_2 _arg_3 =
  let _out_4 = Ctypes.allocate (ptr ocaml_orm_row_buf_t) (from_voidp ocaml_orm_row_buf_t null) in
  let _out_5 = Ctypes.allocate (ptr ocaml_orm_row_buf_t) (from_voidp ocaml_orm_row_buf_t null) in
  let _ret = _raw_ocaml_orm_schema_find_with_relation_i32 _arg_0 _arg_1 _arg_2 _arg_3 _out_4 _out_5 in
  Ocaml_orm_error.to_result _ret ((!@ _out_4), (!@ _out_5))

(** Raw Ctypes foreign binding for ocaml_orm_schema_lazy_load_paginated. *)
let _raw_ocaml_orm_schema_lazy_load_paginated = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_schema_lazy_load_paginated" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> string @-> size_t @-> size_t @-> (ptr (ptr ocaml_orm_row_buf_t)) @-> returning ocaml_orm_error_t)

(**  Lazily loads a paginated slice of `rel_name` related rows for parent   row `0` in `parent_buf`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_lazy_load_paginated _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 =
  let _out_6 = Ctypes.allocate (ptr ocaml_orm_row_buf_t) (from_voidp ocaml_orm_row_buf_t null) in
  let _ret = _raw_ocaml_orm_schema_lazy_load_paginated _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 _out_6 in
  Ocaml_orm_error.to_result _ret (!@ _out_6)

(** Raw Ctypes foreign binding for ocaml_orm_schema_to_json. *)
let _raw_ocaml_orm_schema_to_json = foreign ~from:_lib "ocaml_orm_schema_to_json" ((ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_row_buf_t) @-> size_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Serializes row `row_idx` of `row_buf` to JSON via `c_orm_to_json`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_to_json _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_schema_to_json _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_schema_from_json. *)
let _raw_ocaml_orm_schema_from_json = foreign ~from:_lib "ocaml_orm_schema_from_json" ((ptr ocaml_orm_schema_t) @-> string @-> (ptr (ptr ocaml_orm_row_buf_t)) @-> returning ocaml_orm_error_t)

(**  Deserializes a JSON object string into a 1-row buffer via   `c_orm_from_json`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_from_json _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr ocaml_orm_row_buf_t) (from_voidp ocaml_orm_row_buf_t null) in
  let _ret = _raw_ocaml_orm_schema_from_json _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(**  Opaque dynamic schema-less result-set handle. *)
type ocaml_orm_rs

(** Ctypes structure descriptor for ocaml_orm_rs. *)
let ocaml_orm_rs : ocaml_orm_rs structure typ = structure "ocaml_orm_rs"

(**  Typedef for opaque dynamic result-set handle. *)
type ocaml_orm_rs_t = ocaml_orm_rs structure

(** Ctypes descriptor for ocaml_orm_rs_t. *)
let ocaml_orm_rs_t : ocaml_orm_rs_t typ = ocaml_orm_rs

(** Raw Ctypes foreign binding for ocaml_orm_query_abstract. *)
let _raw_ocaml_orm_query_abstract = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_query_abstract" ((ptr ocaml_orm_db_t) @-> string @-> (ptr (ptr ocaml_orm_rs_t)) @-> returning ocaml_orm_error_t)

(**  Executes an arbitrary SQL SELECT query into a dynamic schema-less   result set (`c_orm_find_all_abstract`).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_query_abstract _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr ocaml_orm_rs_t) (from_voidp ocaml_orm_rs_t null) in
  let _ret = _raw_ocaml_orm_query_abstract _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_rs_row_count. *)
let _raw_ocaml_orm_rs_row_count = foreign ~from:_lib "ocaml_orm_rs_row_count" ((ptr ocaml_orm_rs_t) @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Queries the number of rows in dynamic result set `rs`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_rs_row_count _arg_0 =
  let _out_1 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_rs_row_count _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_rs_col_count. *)
let _raw_ocaml_orm_rs_col_count = foreign ~from:_lib "ocaml_orm_rs_col_count" ((ptr ocaml_orm_rs_t) @-> size_t @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Queries the number of columns on row `row_idx` (or `0` when non-empty)   in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_rs_col_count _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_rs_col_count _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_rs_col_name. *)
let _raw_ocaml_orm_rs_col_name = foreign ~from:_lib "ocaml_orm_rs_col_name" ((ptr ocaml_orm_rs_t) @-> size_t @-> size_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Queries the column name at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_rs_col_name _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_rs_col_name _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_rs_col_type. *)
let _raw_ocaml_orm_rs_col_type = foreign ~from:_lib "ocaml_orm_rs_col_type" ((ptr ocaml_orm_rs_t) @-> size_t @-> size_t @-> (ptr ocaml_orm_col_type_t) @-> returning ocaml_orm_error_t)

(**  Queries the variant column type at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_rs_col_type _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate ocaml_orm_col_type_t (Ocaml_orm_col_type.of_int 0) in
  let _ret = _raw_ocaml_orm_rs_col_type _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_rs_is_null. *)
let _raw_ocaml_orm_rs_is_null = foreign ~from:_lib "ocaml_orm_rs_is_null" ((ptr ocaml_orm_rs_t) @-> size_t @-> size_t @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Checks whether `(row_idx, col_idx)` is `NULL` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_rs_is_null _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_rs_is_null _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_rs_get_bool. *)
let _raw_ocaml_orm_rs_get_bool = foreign ~from:_lib "ocaml_orm_rs_get_bool" ((ptr ocaml_orm_rs_t) @-> size_t @-> size_t @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Reads boolean value at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_rs_get_bool _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_rs_get_bool _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_rs_get_i32. *)
let _raw_ocaml_orm_rs_get_i32 = foreign ~from:_lib "ocaml_orm_rs_get_i32" ((ptr ocaml_orm_rs_t) @-> size_t @-> size_t @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Reads 32-bit integer value at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_rs_get_i32 _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_rs_get_i32 _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_rs_get_i64. *)
let _raw_ocaml_orm_rs_get_i64 = foreign ~from:_lib "ocaml_orm_rs_get_i64" ((ptr ocaml_orm_rs_t) @-> size_t @-> size_t @-> (ptr int64_t) @-> returning ocaml_orm_error_t)

(**  Reads 64-bit integer value at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_rs_get_i64 _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate int64_t 0L in
  let _ret = _raw_ocaml_orm_rs_get_i64 _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_rs_get_f64. *)
let _raw_ocaml_orm_rs_get_f64 = foreign ~from:_lib "ocaml_orm_rs_get_f64" ((ptr ocaml_orm_rs_t) @-> size_t @-> size_t @-> (ptr double) @-> returning ocaml_orm_error_t)

(**  Reads double value at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_rs_get_f64 _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate double 0.0 in
  let _ret = _raw_ocaml_orm_rs_get_f64 _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_rs_get_text. *)
let _raw_ocaml_orm_rs_get_text = foreign ~from:_lib "ocaml_orm_rs_get_text" ((ptr ocaml_orm_rs_t) @-> size_t @-> size_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Reads UTF-8 string value at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_rs_get_text _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_rs_get_text _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_rs_get_blob. *)
let _raw_ocaml_orm_rs_get_blob = foreign ~from:_lib "ocaml_orm_rs_get_blob" ((ptr ocaml_orm_rs_t) @-> size_t @-> size_t @-> (ptr (ptr uint8_t)) @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Reads binary BLOB value at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_rs_get_blob _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr uint8_t) (from_voidp uint8_t null) in
  let _out_4 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_rs_get_blob _arg_0 _arg_1 _arg_2 _out_3 _out_4 in
  Ocaml_orm_error.to_result _ret ((!@ _out_3), (!@ _out_4))

(** Raw Ctypes foreign binding for ocaml_orm_rs_get_decimal. *)
let _raw_ocaml_orm_rs_get_decimal = foreign ~from:_lib "ocaml_orm_rs_get_decimal" ((ptr ocaml_orm_rs_t) @-> size_t @-> size_t @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Reads exact 38-digit decimal value at `(row_idx, col_idx)` in `rs`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_rs_get_decimal _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate ocaml_orm_decimal_pod_t (make ocaml_orm_decimal_pod) in
  let _ret = _raw_ocaml_orm_rs_get_decimal _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_rs_to_json. *)
let _raw_ocaml_orm_rs_to_json = foreign ~from:_lib "ocaml_orm_rs_to_json" ((ptr ocaml_orm_rs_t) @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Serializes dynamic result set `rs` to a JSON array string.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_rs_to_json _arg_0 =
  let _out_1 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_rs_to_json _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_rs_from_json. *)
let _raw_ocaml_orm_rs_from_json = foreign ~from:_lib "ocaml_orm_rs_from_json" (string @-> (ptr (ptr ocaml_orm_rs_t)) @-> returning ocaml_orm_error_t)

(**  Deserializes a JSON object or single-row payload into a 1-row dynamic   result set.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_rs_from_json _arg_0 =
  let _out_1 = Ctypes.allocate (ptr ocaml_orm_rs_t) (from_voidp ocaml_orm_rs_t null) in
  let _ret = _raw_ocaml_orm_rs_from_json _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_rs_free. *)
let _raw_ocaml_orm_rs_free = foreign ~from:_lib "ocaml_orm_rs_free" ((ptr ocaml_orm_rs_t) @-> returning ocaml_orm_error_t)

(**  Frees a dynamic result-set handle.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_rs_free _arg_0 =
  let _ret = _raw_ocaml_orm_rs_free _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(**  Opaque arena-backed fluent SQL AST query handle. *)
type ocaml_orm_ast

(** Ctypes structure descriptor for ocaml_orm_ast. *)
let ocaml_orm_ast : ocaml_orm_ast structure typ = structure "ocaml_orm_ast"

(**  Typedef for opaque SQL AST handle. *)
type ocaml_orm_ast_t = ocaml_orm_ast structure

(** Ctypes descriptor for ocaml_orm_ast_t. *)
let ocaml_orm_ast_t : ocaml_orm_ast_t typ = ocaml_orm_ast

(** Raw Ctypes foreign binding for ocaml_orm_ast_new_select. *)
let _raw_ocaml_orm_ast_new_select = foreign ~from:_lib "ocaml_orm_ast_new_select" (string @-> string @-> (ptr (ptr ocaml_orm_ast_t)) @-> returning ocaml_orm_error_t)

(**  Creates a new `SELECT` AST query builder for `table_name`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_new_select _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr ocaml_orm_ast_t) (from_voidp ocaml_orm_ast_t null) in
  let _ret = _raw_ocaml_orm_ast_new_select _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_ast_new_insert. *)
let _raw_ocaml_orm_ast_new_insert = foreign ~from:_lib "ocaml_orm_ast_new_insert" (string @-> (ptr (ptr ocaml_orm_ast_t)) @-> returning ocaml_orm_error_t)

(**  Creates a new `INSERT INTO` AST query builder for `table_name`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_new_insert _arg_0 =
  let _out_1 = Ctypes.allocate (ptr ocaml_orm_ast_t) (from_voidp ocaml_orm_ast_t null) in
  let _ret = _raw_ocaml_orm_ast_new_insert _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_ast_new_update. *)
let _raw_ocaml_orm_ast_new_update = foreign ~from:_lib "ocaml_orm_ast_new_update" (string @-> (ptr (ptr ocaml_orm_ast_t)) @-> returning ocaml_orm_error_t)

(**  Creates a new `UPDATE` AST query builder for `table_name`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_new_update _arg_0 =
  let _out_1 = Ctypes.allocate (ptr ocaml_orm_ast_t) (from_voidp ocaml_orm_ast_t null) in
  let _ret = _raw_ocaml_orm_ast_new_update _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_ast_new_delete. *)
let _raw_ocaml_orm_ast_new_delete = foreign ~from:_lib "ocaml_orm_ast_new_delete" (string @-> (ptr (ptr ocaml_orm_ast_t)) @-> returning ocaml_orm_error_t)

(**  Creates a new `DELETE FROM` AST query builder for `table_name`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_new_delete _arg_0 =
  let _out_1 = Ctypes.allocate (ptr ocaml_orm_ast_t) (from_voidp ocaml_orm_ast_t null) in
  let _ret = _raw_ocaml_orm_ast_new_delete _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_ast_new_upsert. *)
let _raw_ocaml_orm_ast_new_upsert = foreign ~from:_lib "ocaml_orm_ast_new_upsert" ((ptr ocaml_orm_schema_t) @-> (ptr (ptr ocaml_orm_ast_t)) @-> returning ocaml_orm_error_t)

(**  Creates an upsert (`ON CONFLICT` / `ON DUPLICATE KEY` / `MERGE INTO`)   AST builder for sealed `schema`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_new_upsert _arg_0 =
  let _out_1 = Ctypes.allocate (ptr ocaml_orm_ast_t) (from_voidp ocaml_orm_ast_t null) in
  let _ret = _raw_ocaml_orm_ast_new_upsert _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_ast_set_distinct. *)
let _raw_ocaml_orm_ast_set_distinct = foreign ~from:_lib "ocaml_orm_ast_set_distinct" ((ptr ocaml_orm_ast_t) @-> returning ocaml_orm_error_t)

(**  Enables `SELECT DISTINCT` on `ast`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_set_distinct _arg_0 =
  let _ret = _raw_ocaml_orm_ast_set_distinct _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_add_column. *)
let _raw_ocaml_orm_ast_add_column = foreign ~from:_lib "ocaml_orm_ast_add_column" ((ptr ocaml_orm_ast_t) @-> string @-> returning ocaml_orm_error_t)

(**  Sets or appends projection column(s) on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_add_column _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_ast_add_column _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_add_func_col. *)
let _raw_ocaml_orm_ast_add_func_col = foreign ~from:_lib "ocaml_orm_ast_add_func_col" ((ptr ocaml_orm_ast_t) @-> string @-> string @-> string @-> returning ocaml_orm_error_t)

(**  Appends an aggregate or scalar SQL function projection `FUNC(arg) AS   alias`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_add_func_col _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_ast_add_func_col _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_add_cast_col. *)
let _raw_ocaml_orm_ast_add_cast_col = foreign ~from:_lib "ocaml_orm_ast_add_cast_col" ((ptr ocaml_orm_ast_t) @-> string @-> string @-> string @-> returning ocaml_orm_error_t)

(**  Appends a `CAST(col AS target_type)` projection column on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_add_cast_col _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_ast_add_cast_col _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_add_window_col. *)
let _raw_ocaml_orm_ast_add_window_col = foreign ~from:_lib "ocaml_orm_ast_add_window_col" ((ptr ocaml_orm_ast_t) @-> string @-> string @-> string @-> string @-> returning ocaml_orm_error_t)

(**  Appends a window function `FUNC OVER (PARTITION BY ... ORDER BY ...)`   projection column on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_add_window_col _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 =
  let _ret = _raw_ocaml_orm_ast_add_window_col _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_where_cmp. *)
let _raw_ocaml_orm_ast_where_cmp = foreign ~from:_lib "ocaml_orm_ast_where_cmp" ((ptr ocaml_orm_ast_t) @-> int32_t @-> string @-> string @-> string @-> int32_t @-> returning ocaml_orm_error_t)

(**  Adds a comparison predicate (`=`, `!=`, `<`, `<=`, `>`, `>=`, `LIKE`)   with a string or unquoted literal operand, combined via `AND` (`is_or == 0`)   or `OR` (`is_or != 0`).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_where_cmp _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 =
  let _ret = _raw_ocaml_orm_ast_where_cmp _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_where_cmp_decimal. *)
let _raw_ocaml_orm_ast_where_cmp_decimal = foreign ~from:_lib "ocaml_orm_ast_where_cmp_decimal" ((ptr ocaml_orm_ast_t) @-> int32_t @-> string @-> string @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Adds an exact decimal comparison predicate on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_where_cmp_decimal _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 =
  let _ret = _raw_ocaml_orm_ast_where_cmp_decimal _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_where_between_i64. *)
let _raw_ocaml_orm_ast_where_between_i64 = foreign ~from:_lib "ocaml_orm_ast_where_between_i64" ((ptr ocaml_orm_ast_t) @-> int32_t @-> string @-> int64_t @-> int64_t @-> returning ocaml_orm_error_t)

(**  Adds a `col BETWEEN low AND high` 64-bit integer predicate on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_where_between_i64 _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 =
  let _ret = _raw_ocaml_orm_ast_where_between_i64 _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_where_is_null. *)
let _raw_ocaml_orm_ast_where_is_null = foreign ~from:_lib "ocaml_orm_ast_where_is_null" ((ptr ocaml_orm_ast_t) @-> int32_t @-> string @-> int32_t @-> returning ocaml_orm_error_t)

(**  Adds `col IS \[NOT\] NULL` predicate on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_where_is_null _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_ast_where_is_null _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_where_in_csv. *)
let _raw_ocaml_orm_ast_where_in_csv = foreign ~from:_lib "ocaml_orm_ast_where_in_csv" ((ptr ocaml_orm_ast_t) @-> int32_t @-> string @-> string @-> returning ocaml_orm_error_t)

(**  Adds `col IN (...)` predicate from a comma-separated list on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_where_in_csv _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_ast_where_in_csv _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_where_exists. *)
let _raw_ocaml_orm_ast_where_exists = foreign ~from:_lib "ocaml_orm_ast_where_exists" ((ptr ocaml_orm_ast_t) @-> int32_t @-> (ptr ocaml_orm_ast_t) @-> int32_t @-> returning ocaml_orm_error_t)

(**  Adds `\[NOT\] EXISTS (subquery)` predicate on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_where_exists _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_ast_where_exists _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_where_raw. *)
let _raw_ocaml_orm_ast_where_raw = foreign ~from:_lib "ocaml_orm_ast_where_raw" ((ptr ocaml_orm_ast_t) @-> int32_t @-> string @-> returning ocaml_orm_error_t)

(**  Adds a raw SQL `WHERE` predicate expression on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_where_raw _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_ast_where_raw _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_add_join. *)
let _raw_ocaml_orm_ast_add_join = foreign ~from:_lib "ocaml_orm_ast_add_join" ((ptr ocaml_orm_ast_t) @-> string @-> string @-> string @-> string @-> returning ocaml_orm_error_t)

(**  Appends a `JOIN` clause (`INNER`, `LEFT`, `RIGHT`) on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_add_join _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 =
  let _ret = _raw_ocaml_orm_ast_add_join _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_add_group_by. *)
let _raw_ocaml_orm_ast_add_group_by = foreign ~from:_lib "ocaml_orm_ast_add_group_by" ((ptr ocaml_orm_ast_t) @-> string @-> returning ocaml_orm_error_t)

(**  Sets the `GROUP BY` column list on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_add_group_by _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_ast_add_group_by _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_set_having. *)
let _raw_ocaml_orm_ast_set_having = foreign ~from:_lib "ocaml_orm_ast_set_having" ((ptr ocaml_orm_ast_t) @-> string @-> returning ocaml_orm_error_t)

(**  Sets the `HAVING` predicate expression on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_set_having _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_ast_set_having _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_add_order_by. *)
let _raw_ocaml_orm_ast_add_order_by = foreign ~from:_lib "ocaml_orm_ast_add_order_by" ((ptr ocaml_orm_ast_t) @-> string @-> int32_t @-> returning ocaml_orm_error_t)

(**  Appends an `ORDER BY column \[ASC|DESC\]` clause on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_add_order_by _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_ast_add_order_by _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_set_limit_offset. *)
let _raw_ocaml_orm_ast_set_limit_offset = foreign ~from:_lib "ocaml_orm_ast_set_limit_offset" ((ptr ocaml_orm_ast_t) @-> int64_t @-> int64_t @-> returning ocaml_orm_error_t)

(**  Sets `LIMIT` and/or `OFFSET` (`< 0` leaves unset) on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_set_limit_offset _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_ast_set_limit_offset _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_add_cte. *)
let _raw_ocaml_orm_ast_add_cte = foreign ~from:_lib "ocaml_orm_ast_add_cte" ((ptr ocaml_orm_ast_t) @-> string @-> (ptr ocaml_orm_ast_t) @-> returning ocaml_orm_error_t)

(**  Prepends a `WITH alias AS (cte_query)` Common Table Expression on   `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_add_cte _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_ast_add_cte _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_add_union. *)
let _raw_ocaml_orm_ast_add_union = foreign ~from:_lib "ocaml_orm_ast_add_union" ((ptr ocaml_orm_ast_t) @-> (ptr ocaml_orm_ast_t) @-> int32_t @-> returning ocaml_orm_error_t)

(**  Appends a `UNION` or `UNION ALL` branch query on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_add_union _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_ast_add_union _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_assign. *)
let _raw_ocaml_orm_ast_assign = foreign ~from:_lib "ocaml_orm_ast_assign" ((ptr ocaml_orm_ast_t) @-> string @-> string @-> int32_t @-> returning ocaml_orm_error_t)

(**  Appends a column assignment (`INSERT` / `UPDATE`) on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_assign _arg_0 _arg_1 _arg_2 _arg_3 =
  let _ret = _raw_ocaml_orm_ast_assign _arg_0 _arg_1 _arg_2 _arg_3 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_assign_decimal. *)
let _raw_ocaml_orm_ast_assign_decimal = foreign ~from:_lib "ocaml_orm_ast_assign_decimal" ((ptr ocaml_orm_ast_t) @-> string @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Appends an exact decimal column assignment (`INSERT` / `UPDATE`) on   `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_assign_decimal _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_ast_assign_decimal _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_set_for_update. *)
let _raw_ocaml_orm_ast_set_for_update = foreign ~from:_lib "ocaml_orm_ast_set_for_update" ((ptr ocaml_orm_ast_t) @-> int32_t @-> returning ocaml_orm_error_t)

(**  Enables row-level locking (`FOR UPDATE` / `FOR FETCH ONLY`) on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_set_for_update _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_ast_set_for_update _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Foreign C declaration. *)
module Ocaml_orm_isolation = struct
  (** Enumerator constant. *)
  let ocaml_orm_isolation_ur = 0

  (** Enumerator constant. *)
  let ocaml_orm_isolation_cs = 1

  (** Enumerator constant. *)
  let ocaml_orm_isolation_rs = 2

  (** Enumerator constant. *)
  let ocaml_orm_isolation_rr = 3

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
  let of_int v =
    if v = ocaml_orm_isolation_ur then `OCAML_ORM_ISOLATION_UR
    else if v = ocaml_orm_isolation_cs then `OCAML_ORM_ISOLATION_CS
    else if v = ocaml_orm_isolation_rs then `OCAML_ORM_ISOLATION_RS
    else if v = ocaml_orm_isolation_rr then `OCAML_ORM_ISOLATION_RR
    else `Unknown v

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  let to_int x =
    match x with
    | `OCAML_ORM_ISOLATION_UR -> ocaml_orm_isolation_ur
    | `OCAML_ORM_ISOLATION_CS -> ocaml_orm_isolation_cs
    | `OCAML_ORM_ISOLATION_RS -> ocaml_orm_isolation_rs
    | `OCAML_ORM_ISOLATION_RR -> ocaml_orm_isolation_rr
    | `Unknown v -> v

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  let to_result code ok_val =
    if to_int code <> 0 then Error code else Ok ok_val

  (** Ctypes view for enum values. *)
  let t_view : t typ = view ~read:of_int ~write:to_int int
end

(** Foreign C declaration. *)
type ocaml_orm_isolation = Ocaml_orm_isolation.t

(** Ctypes view for ocaml_orm_isolation. *)
let ocaml_orm_isolation : ocaml_orm_isolation typ = Ocaml_orm_isolation.t_view

(** Foreign C declaration. *)
type ocaml_orm_isolation_t = ocaml_orm_isolation

(** Ctypes descriptor for ocaml_orm_isolation_t. *)
let ocaml_orm_isolation_t : ocaml_orm_isolation_t typ = ocaml_orm_isolation

(** Raw Ctypes foreign binding for ocaml_orm_ast_set_db2_isolation. *)
let _raw_ocaml_orm_ast_set_db2_isolation = foreign ~from:_lib "ocaml_orm_ast_set_db2_isolation" ((ptr ocaml_orm_ast_t) @-> ocaml_orm_isolation_t @-> returning ocaml_orm_error_t)

(**  Sets an IBM Db2 query-level isolation clause (`WITH   UR`/`CS`/`RS`/`RR`) on `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_set_db2_isolation _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_ast_set_db2_isolation _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_add_returning. *)
let _raw_ocaml_orm_ast_add_returning = foreign ~from:_lib "ocaml_orm_ast_add_returning" ((ptr ocaml_orm_ast_t) @-> string @-> returning ocaml_orm_error_t)

(**  Appends a `RETURNING` (or Db2 `SELECT ... FROM FINAL TABLE`) clause on   `ast`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_add_returning _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_ast_add_returning _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_ast_to_sql. *)
let _raw_ocaml_orm_ast_to_sql = foreign ~from:_lib "ocaml_orm_ast_to_sql" ((ptr ocaml_orm_ast_t) @-> ocaml_orm_dialect_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Renders `ast` into a dialect-specific SQL string (inlining bound   literals safely or emitting dialect SQL).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_to_sql _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_ast_to_sql _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_ast_exec. *)
let _raw_ocaml_orm_ast_exec = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_ast_exec" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_ast_t) @-> (ptr (ptr ocaml_orm_rs_t)) @-> returning ocaml_orm_error_t)

(**  Executes `ast` against `db` and returns any produced rows as a dynamic   result set.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_exec _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr ocaml_orm_rs_t) (from_voidp ocaml_orm_rs_t null) in
  let _ret = _raw_ocaml_orm_ast_exec _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_ast_free. *)
let _raw_ocaml_orm_ast_free = foreign ~from:_lib "ocaml_orm_ast_free" ((ptr ocaml_orm_ast_t) @-> returning ocaml_orm_error_t)

(**  Releases an AST query handle and its arena memory.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ast_free _arg_0 =
  let _ret = _raw_ocaml_orm_ast_free _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_dec_from_str. *)
let _raw_ocaml_orm_dec_from_str = foreign ~from:_lib "ocaml_orm_dec_from_str" (string @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Parses an ASCII base-10 or scientific string into a 38-digit POD   decimal.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_dec_from_str _arg_0 =
  let _out_1 = Ctypes.allocate ocaml_orm_decimal_pod_t (make ocaml_orm_decimal_pod) in
  let _ret = _raw_ocaml_orm_dec_from_str _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_dec_to_str. *)
let _raw_ocaml_orm_dec_to_str = foreign ~from:_lib "ocaml_orm_dec_to_str" ((ptr ocaml_orm_decimal_pod_t) @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Formats a POD decimal into its canonical base-10 string.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_dec_to_str _arg_0 =
  let _out_1 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_dec_to_str _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_dec_from_i64. *)
let _raw_ocaml_orm_dec_from_i64 = foreign ~from:_lib "ocaml_orm_dec_from_i64" (int64_t @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Converts a signed 64-bit integer into a scale-0 POD decimal.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_dec_from_i64 _arg_0 =
  let _out_1 = Ctypes.allocate ocaml_orm_decimal_pod_t (make ocaml_orm_decimal_pod) in
  let _ret = _raw_ocaml_orm_dec_from_i64 _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Foreign C declaration. *)
module Ocaml_orm_round_mode = struct
  (** Enumerator constant. *)
  let ocaml_orm_round_truncate = 0

  (** Enumerator constant. *)
  let ocaml_orm_round_half_up = 1

  (** Enumerator constant. *)
  let ocaml_orm_round_half_even = 2

  (** Enumerator constant. *)
  let ocaml_orm_round_error_if_inexact = 3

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
  let of_int v =
    if v = ocaml_orm_round_truncate then `OCAML_ORM_ROUND_TRUNCATE
    else if v = ocaml_orm_round_half_up then `OCAML_ORM_ROUND_HALF_UP
    else if v = ocaml_orm_round_half_even then `OCAML_ORM_ROUND_HALF_EVEN
    else if v = ocaml_orm_round_error_if_inexact then `OCAML_ORM_ROUND_ERROR_IF_INEXACT
    else `Unknown v

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  let to_int x =
    match x with
    | `OCAML_ORM_ROUND_TRUNCATE -> ocaml_orm_round_truncate
    | `OCAML_ORM_ROUND_HALF_UP -> ocaml_orm_round_half_up
    | `OCAML_ORM_ROUND_HALF_EVEN -> ocaml_orm_round_half_even
    | `OCAML_ORM_ROUND_ERROR_IF_INEXACT -> ocaml_orm_round_error_if_inexact
    | `Unknown v -> v

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  let to_result code ok_val =
    if to_int code <> 0 then Error code else Ok ok_val

  (** Ctypes view for enum values. *)
  let t_view : t typ = view ~read:of_int ~write:to_int int
end

(** Foreign C declaration. *)
type ocaml_orm_round_mode = Ocaml_orm_round_mode.t

(** Ctypes view for ocaml_orm_round_mode. *)
let ocaml_orm_round_mode : ocaml_orm_round_mode typ = Ocaml_orm_round_mode.t_view

(** Foreign C declaration. *)
type ocaml_orm_round_mode_t = ocaml_orm_round_mode

(** Ctypes descriptor for ocaml_orm_round_mode_t. *)
let ocaml_orm_round_mode_t : ocaml_orm_round_mode_t typ = ocaml_orm_round_mode

(** Raw Ctypes foreign binding for ocaml_orm_dec_to_i64. *)
let _raw_ocaml_orm_dec_to_i64 = foreign ~from:_lib "ocaml_orm_dec_to_i64" ((ptr ocaml_orm_decimal_pod_t) @-> ocaml_orm_round_mode_t @-> (ptr int64_t) @-> returning ocaml_orm_error_t)

(**  Converts a POD decimal to a signed 64-bit integer under `mode`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_dec_to_i64 _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate int64_t 0L in
  let _ret = _raw_ocaml_orm_dec_to_i64 _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_dec_add. *)
let _raw_ocaml_orm_dec_add = foreign ~from:_lib "ocaml_orm_dec_add" ((ptr ocaml_orm_decimal_pod_t) @-> (ptr ocaml_orm_decimal_pod_t) @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Computes exact fixed-point sum `a + b`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_dec_add _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate ocaml_orm_decimal_pod_t (make ocaml_orm_decimal_pod) in
  let _ret = _raw_ocaml_orm_dec_add _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_dec_sub. *)
let _raw_ocaml_orm_dec_sub = foreign ~from:_lib "ocaml_orm_dec_sub" ((ptr ocaml_orm_decimal_pod_t) @-> (ptr ocaml_orm_decimal_pod_t) @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Computes exact fixed-point difference `a - b`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_dec_sub _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate ocaml_orm_decimal_pod_t (make ocaml_orm_decimal_pod) in
  let _ret = _raw_ocaml_orm_dec_sub _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_dec_mul. *)
let _raw_ocaml_orm_dec_mul = foreign ~from:_lib "ocaml_orm_dec_mul" ((ptr ocaml_orm_decimal_pod_t) @-> (ptr ocaml_orm_decimal_pod_t) @-> int32_t @-> ocaml_orm_round_mode_t @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Computes fixed-point product `a  b` bounded to `max_scale`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_dec_mul _arg_0 _arg_1 _arg_2 _arg_3 =
  let _out_4 = Ctypes.allocate ocaml_orm_decimal_pod_t (make ocaml_orm_decimal_pod) in
  let _ret = _raw_ocaml_orm_dec_mul _arg_0 _arg_1 _arg_2 _arg_3 _out_4 in
  Ocaml_orm_error.to_result _ret (!@ _out_4)

(** Raw Ctypes foreign binding for ocaml_orm_dec_div. *)
let _raw_ocaml_orm_dec_div = foreign ~from:_lib "ocaml_orm_dec_div" ((ptr ocaml_orm_decimal_pod_t) @-> (ptr ocaml_orm_decimal_pod_t) @-> int32_t @-> ocaml_orm_round_mode_t @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Computes fixed-point quotient `a / b` rounded to `result_scale`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_dec_div _arg_0 _arg_1 _arg_2 _arg_3 =
  let _out_4 = Ctypes.allocate ocaml_orm_decimal_pod_t (make ocaml_orm_decimal_pod) in
  let _ret = _raw_ocaml_orm_dec_div _arg_0 _arg_1 _arg_2 _arg_3 _out_4 in
  Ocaml_orm_error.to_result _ret (!@ _out_4)

(** Raw Ctypes foreign binding for ocaml_orm_dec_cmp. *)
let _raw_ocaml_orm_dec_cmp = foreign ~from:_lib "ocaml_orm_dec_cmp" ((ptr ocaml_orm_decimal_pod_t) @-> (ptr ocaml_orm_decimal_pod_t) @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Numerically compares two POD decimals (`-1`, `0`, or `1`).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_dec_cmp _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_dec_cmp _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_dec_rescale. *)
let _raw_ocaml_orm_dec_rescale = foreign ~from:_lib "ocaml_orm_dec_rescale" ((ptr ocaml_orm_decimal_pod_t) @-> int32_t @-> int32_t @-> ocaml_orm_round_mode_t @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Rescales `dec` to `(precision, scale)` using `mode`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_dec_rescale _arg_0 _arg_1 _arg_2 _arg_3 =
  let _out_4 = Ctypes.allocate ocaml_orm_decimal_pod_t (make ocaml_orm_decimal_pod) in
  let _ret = _raw_ocaml_orm_dec_rescale _arg_0 _arg_1 _arg_2 _arg_3 _out_4 in
  Ocaml_orm_error.to_result _ret (!@ _out_4)

(** Raw Ctypes foreign binding for ocaml_orm_dec_to_comp3. *)
let _raw_ocaml_orm_dec_to_comp3 = foreign ~from:_lib "ocaml_orm_dec_to_comp3" ((ptr ocaml_orm_decimal_pod_t) @-> int32_t @-> int32_t @-> int32_t @-> (ptr (ptr uint8_t)) @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Packs a POD decimal into COBOL `COMP-3` (`PACKED-DECIMAL`) bytes.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_dec_to_comp3 _arg_0 _arg_1 _arg_2 _arg_3 =
  let _out_4 = Ctypes.allocate (ptr uint8_t) (from_voidp uint8_t null) in
  let _out_5 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_dec_to_comp3 _arg_0 _arg_1 _arg_2 _arg_3 _out_4 _out_5 in
  Ocaml_orm_error.to_result _ret ((!@ _out_4), (!@ _out_5))

(** Raw Ctypes foreign binding for ocaml_orm_dec_from_comp3. *)
let _raw_ocaml_orm_dec_from_comp3 = foreign ~from:_lib "ocaml_orm_dec_from_comp3" (string @-> size_t @-> int32_t @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Unpacks COBOL `COMP-3` (`PACKED-DECIMAL`) bytes into a POD decimal.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_dec_from_comp3 _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate ocaml_orm_decimal_pod_t (make ocaml_orm_decimal_pod) in
  let _ret = _raw_ocaml_orm_dec_from_comp3 _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_dec_to_zoned. *)
let _raw_ocaml_orm_dec_to_zoned = foreign ~from:_lib "ocaml_orm_dec_to_zoned" ((ptr ocaml_orm_decimal_pod_t) @-> int32_t @-> int32_t @-> int32_t @-> int32_t @-> int32_t @-> int32_t @-> (ptr (ptr uint8_t)) @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Packs a POD decimal into COBOL Zoned Decimal (`USAGE DISPLAY`) bytes.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @param _arg_6 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_dec_to_zoned _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 _arg_6 =
  let _out_7 = Ctypes.allocate (ptr uint8_t) (from_voidp uint8_t null) in
  let _out_8 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_dec_to_zoned _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 _arg_6 _out_7 _out_8 in
  Ocaml_orm_error.to_result _ret ((!@ _out_7), (!@ _out_8))

(** Raw Ctypes foreign binding for ocaml_orm_dec_from_zoned. *)
let _raw_ocaml_orm_dec_from_zoned = foreign ~from:_lib "ocaml_orm_dec_from_zoned" (string @-> size_t @-> int32_t @-> int32_t @-> int32_t @-> int32_t @-> int32_t @-> (ptr ocaml_orm_decimal_pod_t) @-> returning ocaml_orm_error_t)

(**  Unpacks COBOL Zoned Decimal (`USAGE DISPLAY`) bytes into a POD   decimal.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @param _arg_6 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_dec_from_zoned _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 _arg_6 =
  let _out_7 = Ctypes.allocate ocaml_orm_decimal_pod_t (make ocaml_orm_decimal_pod) in
  let _ret = _raw_ocaml_orm_dec_from_zoned _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 _arg_6 _out_7 in
  Ocaml_orm_error.to_result _ret (!@ _out_7)

(** Raw Ctypes foreign binding for ocaml_orm_i64_to_comp. *)
let _raw_ocaml_orm_i64_to_comp = foreign ~from:_lib "ocaml_orm_i64_to_comp" (int64_t @-> size_t @-> int32_t @-> (ptr (ptr uint8_t)) @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Encodes a 64-bit integer into a 2-, 4-, or 8-byte COBOL `COMP` /   `COMP-5` buffer.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_i64_to_comp _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr uint8_t) (from_voidp uint8_t null) in
  let _out_4 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_i64_to_comp _arg_0 _arg_1 _arg_2 _out_3 _out_4 in
  Ocaml_orm_error.to_result _ret ((!@ _out_3), (!@ _out_4))

(** Raw Ctypes foreign binding for ocaml_orm_i64_from_comp. *)
let _raw_ocaml_orm_i64_from_comp = foreign ~from:_lib "ocaml_orm_i64_from_comp" (string @-> size_t @-> int32_t @-> int32_t @-> (ptr int64_t) @-> returning ocaml_orm_error_t)

(**  Decodes a 2-, 4-, or 8-byte COBOL `COMP` / `COMP-5` buffer into   `int64_t`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_i64_from_comp _arg_0 _arg_1 _arg_2 _arg_3 =
  let _out_4 = Ctypes.allocate int64_t 0L in
  let _ret = _raw_ocaml_orm_i64_from_comp _arg_0 _arg_1 _arg_2 _arg_3 _out_4 in
  Ocaml_orm_error.to_result _ret (!@ _out_4)

(** Foreign C declaration. *)
module Ocaml_orm_codepage = struct
  (** Enumerator constant. *)
  let ocaml_orm_cp_utf8 = 0

  (** Enumerator constant. *)
  let ocaml_orm_cp_ascii = 1

  (** Enumerator constant. *)
  let ocaml_orm_cp_ibm037 = 2

  (** Enumerator constant. *)
  let ocaml_orm_cp_ibm1047 = 3

  (** Enumerator constant. *)
  let ocaml_orm_cp_ibm500 = 4

  (** Enumerator constant. *)
  let ocaml_orm_cp_ibm1140 = 5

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
  let of_int v =
    if v = ocaml_orm_cp_utf8 then `OCAML_ORM_CP_UTF8
    else if v = ocaml_orm_cp_ascii then `OCAML_ORM_CP_ASCII
    else if v = ocaml_orm_cp_ibm037 then `OCAML_ORM_CP_IBM037
    else if v = ocaml_orm_cp_ibm1047 then `OCAML_ORM_CP_IBM1047
    else if v = ocaml_orm_cp_ibm500 then `OCAML_ORM_CP_IBM500
    else if v = ocaml_orm_cp_ibm1140 then `OCAML_ORM_CP_IBM1140
    else `Unknown v

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  let to_int x =
    match x with
    | `OCAML_ORM_CP_UTF8 -> ocaml_orm_cp_utf8
    | `OCAML_ORM_CP_ASCII -> ocaml_orm_cp_ascii
    | `OCAML_ORM_CP_IBM037 -> ocaml_orm_cp_ibm037
    | `OCAML_ORM_CP_IBM1047 -> ocaml_orm_cp_ibm1047
    | `OCAML_ORM_CP_IBM500 -> ocaml_orm_cp_ibm500
    | `OCAML_ORM_CP_IBM1140 -> ocaml_orm_cp_ibm1140
    | `Unknown v -> v

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  let to_result code ok_val =
    if to_int code <> 0 then Error code else Ok ok_val

  (** Ctypes view for enum values. *)
  let t_view : t typ = view ~read:of_int ~write:to_int int
end

(** Foreign C declaration. *)
type ocaml_orm_codepage = Ocaml_orm_codepage.t

(** Ctypes view for ocaml_orm_codepage. *)
let ocaml_orm_codepage : ocaml_orm_codepage typ = Ocaml_orm_codepage.t_view

(** Foreign C declaration. *)
type ocaml_orm_codepage_t = ocaml_orm_codepage

(** Ctypes descriptor for ocaml_orm_codepage_t. *)
let ocaml_orm_codepage_t : ocaml_orm_codepage_t typ = ocaml_orm_codepage

(** Raw Ctypes foreign binding for ocaml_orm_ebcdic_to_utf8. *)
let _raw_ocaml_orm_ebcdic_to_utf8 = foreign ~from:_lib "ocaml_orm_ebcdic_to_utf8" (ocaml_orm_codepage_t @-> string @-> size_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Transcodes single-byte EBCDIC/ASCII bytes into a NUL-terminated UTF-8   string.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_ebcdic_to_utf8 _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_ebcdic_to_utf8 _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_utf8_to_ebcdic. *)
let _raw_ocaml_orm_utf8_to_ebcdic = foreign ~from:_lib "ocaml_orm_utf8_to_ebcdic" (ocaml_orm_codepage_t @-> string @-> size_t @-> (ptr (ptr uint8_t)) @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Transcodes a UTF-8 string into single-byte EBCDIC/ASCII bytes.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_utf8_to_ebcdic _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr uint8_t) (from_voidp uint8_t null) in
  let _out_4 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_utf8_to_ebcdic _arg_0 _arg_1 _arg_2 _out_3 _out_4 in
  Ocaml_orm_error.to_result _ret ((!@ _out_3), (!@ _out_4))

(** Raw Ctypes foreign binding for ocaml_orm_format_alpha. *)
let _raw_ocaml_orm_format_alpha = foreign ~from:_lib "ocaml_orm_format_alpha" (string @-> size_t @-> ocaml_orm_codepage_t @-> int32_t @-> int32_t @-> (ptr (ptr uint8_t)) @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Formats a UTF-8 string into a fixed-width space-padded COBOL `PIC X`   byte field (`0x40` pad in EBCDIC, `0x20` in ASCII/UTF-8).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_format_alpha _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 =
  let _out_5 = Ctypes.allocate (ptr uint8_t) (from_voidp uint8_t null) in
  let _out_6 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_format_alpha _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _out_5 _out_6 in
  Ocaml_orm_error.to_result _ret ((!@ _out_5), (!@ _out_6))

(** Raw Ctypes foreign binding for ocaml_orm_extract_alpha. *)
let _raw_ocaml_orm_extract_alpha = foreign ~from:_lib "ocaml_orm_extract_alpha" (string @-> size_t @-> ocaml_orm_codepage_t @-> int32_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Extracts a fixed-width COBOL `PIC X` byte field into a UTF-8 string.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_extract_alpha _arg_0 _arg_1 _arg_2 _arg_3 =
  let _out_4 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_extract_alpha _arg_0 _arg_1 _arg_2 _arg_3 _out_4 in
  Ocaml_orm_error.to_result _ret (!@ _out_4)

(** Raw Ctypes foreign binding for ocaml_orm_utf8_to_utf16. *)
let _raw_ocaml_orm_utf8_to_utf16 = foreign ~from:_lib "ocaml_orm_utf8_to_utf16" (string @-> size_t @-> int32_t @-> (ptr (ptr uint8_t)) @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Encodes UTF-8 text into UTF-16LE or UTF-16BE (`GRAPHIC` CCSID 1200)   bytes.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_utf8_to_utf16 _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr uint8_t) (from_voidp uint8_t null) in
  let _out_4 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_utf8_to_utf16 _arg_0 _arg_1 _arg_2 _out_3 _out_4 in
  Ocaml_orm_error.to_result _ret ((!@ _out_3), (!@ _out_4))

(** Raw Ctypes foreign binding for ocaml_orm_utf16_to_utf8. *)
let _raw_ocaml_orm_utf16_to_utf8 = foreign ~from:_lib "ocaml_orm_utf16_to_utf8" (string @-> size_t @-> int32_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Decodes UTF-16LE or UTF-16BE (`GRAPHIC` CCSID 1200) bytes into UTF-8.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_utf16_to_utf8 _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_utf16_to_utf8 _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Foreign C declaration. *)
module Ocaml_orm_cpy_format = struct
  (** Enumerator constant. *)
  let ocaml_orm_cpy_auto = 0

  (** Enumerator constant. *)
  let ocaml_orm_cpy_fixed = 1

  (** Enumerator constant. *)
  let ocaml_orm_cpy_free = 2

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
  let of_int v =
    if v = ocaml_orm_cpy_auto then `OCAML_ORM_CPY_AUTO
    else if v = ocaml_orm_cpy_fixed then `OCAML_ORM_CPY_FIXED
    else if v = ocaml_orm_cpy_free then `OCAML_ORM_CPY_FREE
    else `Unknown v

  (** Converts variant tag to integer code.
      @param x Variant tag.
      @return Encoded integer code. *)
  let to_int x =
    match x with
    | `OCAML_ORM_CPY_AUTO -> ocaml_orm_cpy_auto
    | `OCAML_ORM_CPY_FIXED -> ocaml_orm_cpy_fixed
    | `OCAML_ORM_CPY_FREE -> ocaml_orm_cpy_free
    | `Unknown v -> v

  (** Folds an enum return status and output value into a [result].
      @param code Returned enum status ([0] denotes success).
      @param ok_val Output value when [code] is [0].
      @return [Ok ok_val] when [to_int code = 0], otherwise [Error code]. *)
  let to_result code ok_val =
    if to_int code <> 0 then Error code else Ok ok_val

  (** Ctypes view for enum values. *)
  let t_view : t typ = view ~read:of_int ~write:to_int int
end

(** Foreign C declaration. *)
type ocaml_orm_cpy_format = Ocaml_orm_cpy_format.t

(** Ctypes view for ocaml_orm_cpy_format. *)
let ocaml_orm_cpy_format : ocaml_orm_cpy_format typ = Ocaml_orm_cpy_format.t_view

(** Foreign C declaration. *)
type ocaml_orm_cpy_format_t = ocaml_orm_cpy_format

(** Ctypes descriptor for ocaml_orm_cpy_format_t. *)
let ocaml_orm_cpy_format_t : ocaml_orm_cpy_format_t typ = ocaml_orm_cpy_format

(**  Opaque parsed COBOL Copybook (`.cpy` / `DCLGEN`) handle. *)
type ocaml_orm_copybook

(** Ctypes structure descriptor for ocaml_orm_copybook. *)
let ocaml_orm_copybook : ocaml_orm_copybook structure typ = structure "ocaml_orm_copybook"

(**  Typedef for opaque COBOL Copybook handle. *)
type ocaml_orm_copybook_t = ocaml_orm_copybook structure

(** Ctypes descriptor for ocaml_orm_copybook_t. *)
let ocaml_orm_copybook_t : ocaml_orm_copybook_t typ = ocaml_orm_copybook

(** Raw Ctypes foreign binding for ocaml_orm_cpy_parse_file. *)
let _raw_ocaml_orm_cpy_parse_file = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_cpy_parse_file" (string @-> ocaml_orm_cpy_format_t @-> (ptr (ptr ocaml_orm_copybook_t)) @-> returning ocaml_orm_error_t)

(**  Parses a COBOL Copybook (`.cpy`) file from disk.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_parse_file _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr ocaml_orm_copybook_t) (from_voidp ocaml_orm_copybook_t null) in
  let _ret = _raw_ocaml_orm_cpy_parse_file _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_cpy_parse_str. *)
let _raw_ocaml_orm_cpy_parse_str = foreign ~from:_lib "ocaml_orm_cpy_parse_str" (string @-> ocaml_orm_cpy_format_t @-> (ptr (ptr ocaml_orm_copybook_t)) @-> returning ocaml_orm_error_t)

(**  Parses a COBOL Copybook (`.cpy` / `DCLGEN`) source string.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_parse_str _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr ocaml_orm_copybook_t) (from_voidp ocaml_orm_copybook_t null) in
  let _ret = _raw_ocaml_orm_cpy_parse_str _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Foreign C declaration. *)
type ocaml_orm_cpy_info

(** Ctypes structure descriptor for ocaml_orm_cpy_info. *)
let ocaml_orm_cpy_info : ocaml_orm_cpy_info structure typ = structure "ocaml_orm_cpy_info"

(**  COBOL `01` record identifier *)
let ocaml_orm_cpy_info_record_name = field ocaml_orm_cpy_info "record_name" (Ctypes.array 128 char)

(**  Derived or `DCLGEN` SQL table identifier *)
let ocaml_orm_cpy_info_sql_table_name = field ocaml_orm_cpy_info "sql_table_name" (Ctypes.array 128 char)

(**  Total static wire byte length *)
let ocaml_orm_cpy_info_total_byte_size = field ocaml_orm_cpy_info "total_byte_size" uint32_t

(**  Number of flattened elementary leaf fields *)
let ocaml_orm_cpy_info_field_count = field ocaml_orm_cpy_info "field_count" uint32_t

(**  Non-zero if `EXEC SQL DECLARE` was present *)
let ocaml_orm_cpy_info_has_exec_sql = field ocaml_orm_cpy_info "has_exec_sql" int32_t

(** Seals the ocaml_orm_cpy_info layout. *)
let () = seal ocaml_orm_cpy_info

(**  Typedef for POD COBOL Copybook summary. *)
type ocaml_orm_cpy_info_t = ocaml_orm_cpy_info structure

(** Ctypes descriptor for ocaml_orm_cpy_info_t. *)
let ocaml_orm_cpy_info_t : ocaml_orm_cpy_info_t typ = ocaml_orm_cpy_info

(** Raw Ctypes foreign binding for ocaml_orm_cpy_get_info. *)
let _raw_ocaml_orm_cpy_get_info = foreign ~from:_lib "ocaml_orm_cpy_get_info" ((ptr ocaml_orm_copybook_t) @-> (ptr ocaml_orm_cpy_info_t) @-> returning ocaml_orm_error_t)

(**  Retrieves summary metadata for `cpy`.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_get_info _arg_0 =
  let _out_1 = Ctypes.allocate ocaml_orm_cpy_info_t (make ocaml_orm_cpy_info) in
  let _ret = _raw_ocaml_orm_cpy_get_info _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Foreign C declaration. *)
type ocaml_orm_col_info

(** Ctypes structure descriptor for ocaml_orm_col_info. *)
let ocaml_orm_col_info : ocaml_orm_col_info structure typ = structure "ocaml_orm_col_info"

(**  Normalized field or SQL column name *)
let ocaml_orm_col_info_name = field ocaml_orm_col_info "name" (Ctypes.array 128 char)

(**  Original COBOL identifier (or SQL type name) *)
let ocaml_orm_col_info_cobol_name = field ocaml_orm_col_info "cobol_name" (Ctypes.array 128 char)

(**  Mapped `ocaml_orm_col_type_t` code *)
let ocaml_orm_col_info_col_type = field ocaml_orm_col_info "col_type" int32_t

(**  COBOL `USAGE` code (`0` for plain SQL column) *)
let ocaml_orm_col_info_usage = field ocaml_orm_col_info "usage" int32_t

(**  0-based wire byte offset *)
let ocaml_orm_col_info_byte_offset = field ocaml_orm_col_info "byte_offset" int32_t

(**  Wire or display byte length *)
let ocaml_orm_col_info_byte_size = field ocaml_orm_col_info "byte_size" int32_t

(**  Total numeric digits (`1..38`, or `0`) *)
let ocaml_orm_col_info_precision = field ocaml_orm_col_info "precision" int32_t

(**  Fractional numeric digits (`0..38`) *)
let ocaml_orm_col_info_scale = field ocaml_orm_col_info "scale" int32_t

(**  Non-zero if signed numeric field *)
let ocaml_orm_col_info_is_signed = field ocaml_orm_col_info "is_signed" int32_t

(**  Non-zero if SQL `NULL` is allowed *)
let ocaml_orm_col_info_is_nullable = field ocaml_orm_col_info "is_nullable" int32_t

(**  Non-zero if primary key column *)
let ocaml_orm_col_info_is_pk = field ocaml_orm_col_info "is_pk" int32_t

(**  Attached level-`88` condition count *)
let ocaml_orm_col_info_condition_cnt = field ocaml_orm_col_info "condition_cnt" int32_t

(** Seals the ocaml_orm_col_info layout. *)
let () = seal ocaml_orm_col_info

(**  Typedef for POD column / Copybook field descriptor. *)
type ocaml_orm_col_info_t = ocaml_orm_col_info structure

(** Ctypes descriptor for ocaml_orm_col_info_t. *)
let ocaml_orm_col_info_t : ocaml_orm_col_info_t typ = ocaml_orm_col_info

(** Raw Ctypes foreign binding for ocaml_orm_cpy_get_field_info. *)
let _raw_ocaml_orm_cpy_get_field_info = foreign ~from:_lib "ocaml_orm_cpy_get_field_info" ((ptr ocaml_orm_copybook_t) @-> size_t @-> (ptr ocaml_orm_col_info_t) @-> returning ocaml_orm_error_t)

(**  Retrieves metadata for 0-based flattened elementary field `field_idx`   in `cpy`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_get_field_info _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate ocaml_orm_col_info_t (make ocaml_orm_col_info) in
  let _ret = _raw_ocaml_orm_cpy_get_field_info _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_cpy_emit_ddl. *)
let _raw_ocaml_orm_cpy_emit_ddl = foreign ~from:_lib "ocaml_orm_cpy_emit_ddl" ((ptr ocaml_orm_copybook_t) @-> ocaml_orm_dialect_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Emits dialect-specific SQL `CREATE TABLE` DDL (including level-`88`   `CHECK` constraints) from `cpy`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_emit_ddl _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_cpy_emit_ddl _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_sql_to_cpy. *)
let _raw_ocaml_orm_sql_to_cpy = foreign ~from:_lib "ocaml_orm_sql_to_cpy" (string @-> ocaml_orm_cpy_format_t @-> int32_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Generates a COBOL Copybook (`.cpy` or Db2 `DCLGEN`) from SQL `CREATE   TABLE` DDL.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_sql_to_cpy _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_sql_to_cpy _arg_0 _arg_1 _arg_2 _out_3 in
  Ocaml_orm_error.to_result _ret (!@ _out_3)

(** Raw Ctypes foreign binding for ocaml_orm_cpy_validate_88. *)
let _raw_ocaml_orm_cpy_validate_88 = foreign ~from:_lib "ocaml_orm_cpy_validate_88" ((ptr ocaml_orm_copybook_t) @-> string @-> returning ocaml_orm_error_t)

(**  Validates a JSON field-map record against all level-`88` condition   domains on `cpy`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_validate_88 _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_cpy_validate_88 _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_cpy_pack_wire. *)
let _raw_ocaml_orm_cpy_pack_wire = foreign ~from:_lib "ocaml_orm_cpy_pack_wire" ((ptr ocaml_orm_copybook_t) @-> string @-> ocaml_orm_codepage_t @-> int32_t @-> (ptr (ptr uint8_t)) @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Packs a JSON field-map record into a binary mainframe COBOL wire   buffer (`COMP-3`, `COMP`, Zoned, `EBCDIC`, `GRAPHIC`).
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_pack_wire _arg_0 _arg_1 _arg_2 _arg_3 =
  let _out_4 = Ctypes.allocate (ptr uint8_t) (from_voidp uint8_t null) in
  let _out_5 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_cpy_pack_wire _arg_0 _arg_1 _arg_2 _arg_3 _out_4 _out_5 in
  Ocaml_orm_error.to_result _ret ((!@ _out_4), (!@ _out_5))

(** Raw Ctypes foreign binding for ocaml_orm_cpy_unpack_wire. *)
let _raw_ocaml_orm_cpy_unpack_wire = foreign ~from:_lib "ocaml_orm_cpy_unpack_wire" ((ptr ocaml_orm_copybook_t) @-> string @-> size_t @-> ocaml_orm_codepage_t @-> int32_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Unpacks a binary mainframe COBOL wire buffer into a JSON field-map   object.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_unpack_wire _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 =
  let _out_5 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_cpy_unpack_wire _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _out_5 in
  Ocaml_orm_error.to_result _ret (!@ _out_5)

(** Raw Ctypes foreign binding for ocaml_orm_cpy_crud_create_table. *)
let _raw_ocaml_orm_cpy_crud_create_table = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_cpy_crud_create_table" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_copybook_t) @-> ocaml_orm_dialect_t @-> returning ocaml_orm_error_t)

(**  Creates the SQL table corresponding to `cpy` on `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_crud_create_table _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_cpy_crud_create_table _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_cpy_crud_insert. *)
let _raw_ocaml_orm_cpy_crud_insert = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_cpy_crud_insert" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_copybook_t) @-> string @-> size_t @-> ocaml_orm_codepage_t @-> int32_t @-> returning ocaml_orm_error_t)

(**  Unpacks a binary COBOL wire record, validates level-`88` domains, and   inserts it into `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_crud_insert _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 =
  let _ret = _raw_ocaml_orm_cpy_crud_insert _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_cpy_crud_upsert. *)
let _raw_ocaml_orm_cpy_crud_upsert = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_cpy_crud_upsert" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_copybook_t) @-> string @-> size_t @-> ocaml_orm_codepage_t @-> int32_t @-> returning ocaml_orm_error_t)

(**  Unpacks a binary COBOL wire record and upserts it into `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_crud_upsert _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 =
  let _ret = _raw_ocaml_orm_cpy_crud_upsert _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_cpy_crud_find_i32. *)
let _raw_ocaml_orm_cpy_crud_find_i32 = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_cpy_crud_find_i32" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_copybook_t) @-> int32_t @-> ocaml_orm_codepage_t @-> int32_t @-> (ptr (ptr uint8_t)) @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Fetches a SQL row by 32-bit integer PK and packs it directly into a   binary COBOL wire record.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_crud_find_i32 _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 =
  let _out_5 = Ctypes.allocate (ptr uint8_t) (from_voidp uint8_t null) in
  let _out_6 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_cpy_crud_find_i32 _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _out_5 _out_6 in
  Ocaml_orm_error.to_result _ret ((!@ _out_5), (!@ _out_6))

(** Raw Ctypes foreign binding for ocaml_orm_cpy_crud_find_str. *)
let _raw_ocaml_orm_cpy_crud_find_str = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_cpy_crud_find_str" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_copybook_t) @-> string @-> ocaml_orm_codepage_t @-> int32_t @-> (ptr (ptr uint8_t)) @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Fetches a SQL row by string PK and packs it directly into a binary   COBOL wire record.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_crud_find_str _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 =
  let _out_5 = Ctypes.allocate (ptr uint8_t) (from_voidp uint8_t null) in
  let _out_6 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_cpy_crud_find_str _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _out_5 _out_6 in
  Ocaml_orm_error.to_result _ret ((!@ _out_5), (!@ _out_6))

(** Raw Ctypes foreign binding for ocaml_orm_cpy_crud_update. *)
let _raw_ocaml_orm_cpy_crud_update = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_cpy_crud_update" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_copybook_t) @-> string @-> size_t @-> ocaml_orm_codepage_t @-> int32_t @-> returning ocaml_orm_error_t)

(**  Unpacks a binary COBOL wire record and updates the matching SQL row on   `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @param _arg_5 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_crud_update _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 =
  let _ret = _raw_ocaml_orm_cpy_crud_update _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 _arg_5 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_cpy_crud_delete_i32. *)
let _raw_ocaml_orm_cpy_crud_delete_i32 = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_cpy_crud_delete_i32" ((ptr ocaml_orm_db_t) @-> (ptr ocaml_orm_copybook_t) @-> int32_t @-> returning ocaml_orm_error_t)

(**  Deletes a SQL row by 32-bit integer PK using `cpy`'s table metadata.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_crud_delete_i32 _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_cpy_crud_delete_i32 _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_cpy_free. *)
let _raw_ocaml_orm_cpy_free = foreign ~from:_lib "ocaml_orm_cpy_free" ((ptr ocaml_orm_copybook_t) @-> returning ocaml_orm_error_t)

(**  Releases a parsed COBOL Copybook handle and its synthesized metadata.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_cpy_free _arg_0 =
  let _ret = _raw_ocaml_orm_cpy_free _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(**  Opaque schema migration runner handle. *)
type ocaml_orm_migration

(** Ctypes structure descriptor for ocaml_orm_migration. *)
let ocaml_orm_migration : ocaml_orm_migration structure typ = structure "ocaml_orm_migration"

(**  Typedef for opaque migration runner handle. *)
type ocaml_orm_migration_t = ocaml_orm_migration structure

(** Ctypes descriptor for ocaml_orm_migration_t. *)
let ocaml_orm_migration_t : ocaml_orm_migration_t typ = ocaml_orm_migration

(** Raw Ctypes foreign binding for ocaml_orm_mig_init. *)
let _raw_ocaml_orm_mig_init = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_mig_init" ((ptr ocaml_orm_db_t) @-> string @-> (ptr (ptr ocaml_orm_migration_t)) @-> returning ocaml_orm_error_t)

(**  Initializes a migration runner scanning SQL migration scripts in   `dir_path` and ensuring the tracking table exists on `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_mig_init _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr ocaml_orm_migration_t) (from_voidp ocaml_orm_migration_t null) in
  let _ret = _raw_ocaml_orm_mig_init _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_mig_up. *)
let _raw_ocaml_orm_mig_up = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_mig_up" ((ptr ocaml_orm_migration_t) @-> int32_t @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Applies pending UP migrations from `mig`'s directory.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_mig_up _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_mig_up _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_mig_down. *)
let _raw_ocaml_orm_mig_down = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_mig_down" ((ptr ocaml_orm_migration_t) @-> size_t @-> int32_t @-> returning ocaml_orm_error_t)

(**  Rolls back the last `steps` applied migrations using DOWN scripts.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_mig_down _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_mig_down _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_mig_verify. *)
let _raw_ocaml_orm_mig_verify = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_mig_verify" ((ptr ocaml_orm_migration_t) @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Verifies SHA-256 checksums of all applied migrations against on-disk   files in `mig`'s directory.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_mig_verify _arg_0 =
  let _out_1 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_mig_verify _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_mig_version. *)
let _raw_ocaml_orm_mig_version = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_mig_version" ((ptr ocaml_orm_migration_t) @-> (ptr (ptr char)) @-> (ptr int32_t) @-> returning ocaml_orm_error_t)

(**  Queries the latest applied migration version string and total applied   count.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_mig_version _arg_0 =
  let _out_1 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _out_2 = Ctypes.allocate int32_t 0l in
  let _ret = _raw_ocaml_orm_mig_version _arg_0 _out_1 _out_2 in
  Ocaml_orm_error.to_result _ret ((!@ _out_1), (!@ _out_2))

(** Raw Ctypes foreign binding for ocaml_orm_mig_free. *)
let _raw_ocaml_orm_mig_free = foreign ~from:_lib "ocaml_orm_mig_free" ((ptr ocaml_orm_migration_t) @-> returning ocaml_orm_error_t)

(**  Releases a migration runner handle.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_mig_free _arg_0 =
  let _ret = _raw_ocaml_orm_mig_free _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_inspect_table. *)
let _raw_ocaml_orm_inspect_table = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_inspect_table" ((ptr ocaml_orm_db_t) @-> string @-> (ptr (ptr ocaml_orm_rs_t)) @-> returning ocaml_orm_error_t)

(**  Introspects live columns of `table_name` on `db` into a dynamic result   set.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_inspect_table _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr ocaml_orm_rs_t) (from_voidp ocaml_orm_rs_t null) in
  let _ret = _raw_ocaml_orm_inspect_table _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_sql_parse_ddl_json. *)
let _raw_ocaml_orm_sql_parse_ddl_json = foreign ~from:_lib "ocaml_orm_sql_parse_ddl_json" (string @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Parses SQL `CREATE TABLE` DDL statements using `c-orm`'s SQL parser   and returns a structured JSON array describing tables, columns, types, PKs,   nullability, precision/scale, and foreign keys (for `Codegen.sql_to_ocaml`).
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_sql_parse_ddl_json _arg_0 =
  let _out_1 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_sql_parse_ddl_json _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_schema_diff_sql. *)
let _raw_ocaml_orm_schema_diff_sql = foreign ~from:_lib "ocaml_orm_schema_diff_sql" ((ptr ocaml_orm_schema_t) @-> (ptr ocaml_orm_schema_t) @-> ocaml_orm_dialect_t @-> (ptr (ptr char)) @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Computes UP and DOWN SQL migration scripts between `old_schema` and   `new_schema` via `cdd_c_meta_diff_to_sql`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_schema_diff_sql _arg_0 _arg_1 _arg_2 =
  let _out_3 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _out_4 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_schema_diff_sql _arg_0 _arg_1 _arg_2 _out_3 _out_4 in
  Ocaml_orm_error.to_result _ret ((!@ _out_3), (!@ _out_4))

(** Raw Ctypes foreign binding for ocaml_orm_emit_create_index_sql. *)
let _raw_ocaml_orm_emit_create_index_sql = foreign ~from:_lib "ocaml_orm_emit_create_index_sql" (string @-> string @-> string @-> int32_t @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Emits a `CREATE \[UNIQUE\] INDEX` SQL statement.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_emit_create_index_sql _arg_0 _arg_1 _arg_2 _arg_3 =
  let _out_4 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_emit_create_index_sql _arg_0 _arg_1 _arg_2 _arg_3 _out_4 in
  Ocaml_orm_error.to_result _ret (!@ _out_4)

(** Raw Ctypes foreign binding for ocaml_orm_emit_drop_index_sql. *)
let _raw_ocaml_orm_emit_drop_index_sql = foreign ~from:_lib "ocaml_orm_emit_drop_index_sql" (string @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Emits a `DROP INDEX` SQL statement.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_emit_drop_index_sql _arg_0 =
  let _out_1 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_emit_drop_index_sql _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(**  Opaque hash-routed database shard manager handle. *)
type ocaml_orm_shard

(** Ctypes structure descriptor for ocaml_orm_shard. *)
let ocaml_orm_shard : ocaml_orm_shard structure typ = structure "ocaml_orm_shard"

(**  Typedef for opaque shard manager handle. *)
type ocaml_orm_shard_t = ocaml_orm_shard structure

(** Ctypes descriptor for ocaml_orm_shard_t. *)
let ocaml_orm_shard_t : ocaml_orm_shard_t typ = ocaml_orm_shard

(** Raw Ctypes foreign binding for ocaml_orm_shard_create. *)
let _raw_ocaml_orm_shard_create = foreign ~from:_lib "ocaml_orm_shard_create" (size_t @-> (ptr (ptr ocaml_orm_shard_t)) @-> returning ocaml_orm_error_t)

(**  Creates a hash-routed database shard manager with `num_shards` slots.
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_shard_create _arg_0 =
  let _out_1 = Ctypes.allocate (ptr ocaml_orm_shard_t) (from_voidp ocaml_orm_shard_t null) in
  let _ret = _raw_ocaml_orm_shard_create _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_shard_add_node. *)
let _raw_ocaml_orm_shard_add_node = foreign ~from:_lib "ocaml_orm_shard_add_node" ((ptr ocaml_orm_shard_t) @-> size_t @-> (ptr ocaml_orm_db_t) @-> returning ocaml_orm_error_t)

(**  Binds database connection `node_db` to 0-based `shard_idx`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_shard_add_node _arg_0 _arg_1 _arg_2 =
  let _ret = _raw_ocaml_orm_shard_add_node _arg_0 _arg_1 _arg_2 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_shard_route_i64. *)
let _raw_ocaml_orm_shard_route_i64 = foreign ~from:_lib "ocaml_orm_shard_route_i64" ((ptr ocaml_orm_shard_t) @-> int64_t @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Computes deterministic shard slot index for a 64-bit integer key.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_shard_route_i64 _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_shard_route_i64 _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_shard_route_str. *)
let _raw_ocaml_orm_shard_route_str = foreign ~from:_lib "ocaml_orm_shard_route_str" ((ptr ocaml_orm_shard_t) @-> string @-> (ptr size_t) @-> returning ocaml_orm_error_t)

(**  Computes deterministic shard slot index for a string routing key via   `c_orm_shard_route_hash`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_shard_route_str _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate size_t Unsigned.Size_t.zero in
  let _ret = _raw_ocaml_orm_shard_route_str _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_shard_scatter_gather_sql. *)
let _raw_ocaml_orm_shard_scatter_gather_sql = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_shard_scatter_gather_sql" ((ptr ocaml_orm_shard_t) @-> string @-> (ptr (ptr ocaml_orm_rs_t)) @-> returning ocaml_orm_error_t)

(**  Executes `sql` across all configured shards and merges all returned   rows into a single dynamic result set.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_shard_scatter_gather_sql _arg_0 _arg_1 =
  let _out_2 = Ctypes.allocate (ptr ocaml_orm_rs_t) (from_voidp ocaml_orm_rs_t null) in
  let _ret = _raw_ocaml_orm_shard_scatter_gather_sql _arg_0 _arg_1 _out_2 in
  Ocaml_orm_error.to_result _ret (!@ _out_2)

(** Raw Ctypes foreign binding for ocaml_orm_shard_free. *)
let _raw_ocaml_orm_shard_free = foreign ~from:_lib "ocaml_orm_shard_free" ((ptr ocaml_orm_shard_t) @-> returning ocaml_orm_error_t)

(**  Releases a shard manager handle (without closing caller-owned node   connections).
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_shard_free _arg_0 =
  let _ret = _raw_ocaml_orm_shard_free _arg_0 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_uuid_v4. *)
let _raw_ocaml_orm_uuid_v4 = foreign ~from:_lib "ocaml_orm_uuid_v4" ((ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Generates a cryptographically random RFC 4122 UUID v4 string.
    @param () Unit argument.
    @return Wrapped call result. *)
let ocaml_orm_uuid_v4 () =
  let _out_0 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_uuid_v4 _out_0 in
  Ocaml_orm_error.to_result _ret (!@ _out_0)

(** Raw Ctypes foreign binding for ocaml_orm_odbc_get_sqlstate. *)
let _raw_ocaml_orm_odbc_get_sqlstate = foreign ~from:_lib "ocaml_orm_odbc_get_sqlstate" ((ptr ocaml_orm_db_t) @-> (ptr (ptr char)) @-> returning ocaml_orm_error_t)

(**  Retrieves the 5-character ANSI SQLSTATE on an ODBC or Db2 connection   (`"00000"` when none or non-ODBC).
    @param _arg_0 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_odbc_get_sqlstate _arg_0 =
  let _out_1 = Ctypes.allocate (ptr char) (from_voidp char null) in
  let _ret = _raw_ocaml_orm_odbc_get_sqlstate _arg_0 _out_1 in
  Ocaml_orm_error.to_result _ret (!@ _out_1)

(** Raw Ctypes foreign binding for ocaml_orm_odbc_set_isolation. *)
let _raw_ocaml_orm_odbc_set_isolation = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_odbc_set_isolation" ((ptr ocaml_orm_db_t) @-> ocaml_orm_isolation_t @-> returning ocaml_orm_error_t)

(**  Sets the transaction isolation level on an ODBC connection.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_odbc_set_isolation _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_odbc_set_isolation _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_db2_set_client_info. *)
let _raw_ocaml_orm_db2_set_client_info = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_db2_set_client_info" ((ptr ocaml_orm_db_t) @-> string @-> string @-> string @-> string @-> returning ocaml_orm_error_t)

(**  Configures IBM Db2 Workload Manager (WLM) client registers.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @param _arg_2 Input argument.
    @param _arg_3 Input argument.
    @param _arg_4 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_db2_set_client_info _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 =
  let _ret = _raw_ocaml_orm_db2_set_client_info _arg_0 _arg_1 _arg_2 _arg_3 _arg_4 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_db2_set_schema. *)
let _raw_ocaml_orm_db2_set_schema = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_db2_set_schema" ((ptr ocaml_orm_db_t) @-> string @-> returning ocaml_orm_error_t)

(**  Sets `CURRENT SCHEMA` on an IBM Db2 connection.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_db2_set_schema _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_db2_set_schema _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Raw Ctypes foreign binding for ocaml_orm_db2_set_isolation. *)
let _raw_ocaml_orm_db2_set_isolation = foreign ~from:_lib ~release_runtime_lock:true "ocaml_orm_db2_set_isolation" ((ptr ocaml_orm_db_t) @-> ocaml_orm_isolation_t @-> returning ocaml_orm_error_t)

(**  Sets the IBM Db2 isolation level (`UR`, `CS`, `RS`, `RR`) on `db`.
    @param _arg_0 Input argument.
    @param _arg_1 Input argument.
    @return Wrapped call result. *)
let ocaml_orm_db2_set_isolation _arg_0 _arg_1 =
  let _ret = _raw_ocaml_orm_db2_set_isolation _arg_0 _arg_1 in
  Ocaml_orm_error.to_result _ret ()

(** Companion C-stub ABI verification primitives. *)
module Stubs = struct
  (** Queries compiled C-stub ABI version.
      @param () Unit argument.
      @return Stub ABI version integer. *)
  external stub_abi_version : unit -> int = "cdd_ocaml_ocaml_orm_c_abi_version"

  (** Stub symbol ping for ocaml_orm_error_to_string.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_error_to_string : unit -> int = "cdd_ocaml_stub_ocaml_orm_error_to_string"

  (** Stub symbol ping for ocaml_orm_error_from_c_orm.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_error_from_c_orm : unit -> int = "cdd_ocaml_stub_ocaml_orm_error_from_c_orm"

  (** Stub symbol ping for ocaml_orm_test_set_fail_alloc_at.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_test_set_fail_alloc_at : unit -> int = "cdd_ocaml_stub_ocaml_orm_test_set_fail_alloc_at"

  (** Stub symbol ping for ocaml_orm_test_reset_alloc.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_test_reset_alloc : unit -> int = "cdd_ocaml_stub_ocaml_orm_test_reset_alloc"

  (** Stub symbol ping for ocaml_orm_version.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_version : unit -> int = "cdd_ocaml_stub_ocaml_orm_version"

  (** Stub symbol ping for ocaml_orm_connect.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_connect : unit -> int = "cdd_ocaml_stub_ocaml_orm_connect"

  (** Stub symbol ping for ocaml_orm_disconnect.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_disconnect : unit -> int = "cdd_ocaml_stub_ocaml_orm_disconnect"

  (** Stub symbol ping for ocaml_orm_db_is_open.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_db_is_open : unit -> int = "cdd_ocaml_stub_ocaml_orm_db_is_open"

  (** Stub symbol ping for ocaml_orm_exec_raw.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_exec_raw : unit -> int = "cdd_ocaml_stub_ocaml_orm_exec_raw"

  (** Stub symbol ping for ocaml_orm_last_insert_rowid.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_last_insert_rowid : unit -> int = "cdd_ocaml_stub_ocaml_orm_last_insert_rowid"

  (** Stub symbol ping for ocaml_orm_escape_string.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_escape_string : unit -> int = "cdd_ocaml_stub_ocaml_orm_escape_string"

  (** Stub symbol ping for ocaml_orm_last_error.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_last_error : unit -> int = "cdd_ocaml_stub_ocaml_orm_last_error"

  (** Stub symbol ping for ocaml_orm_last_trace.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_last_trace : unit -> int = "cdd_ocaml_stub_ocaml_orm_last_trace"

  (** Stub symbol ping for ocaml_orm_enable_stmt_cache.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_enable_stmt_cache : unit -> int = "cdd_ocaml_stub_ocaml_orm_enable_stmt_cache"

  (** Stub symbol ping for ocaml_orm_disable_stmt_cache.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_disable_stmt_cache : unit -> int = "cdd_ocaml_stub_ocaml_orm_disable_stmt_cache"

  (** Stub symbol ping for ocaml_orm_session_enable_identity_map.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_session_enable_identity_map : unit -> int = "cdd_ocaml_stub_ocaml_orm_session_enable_identity_map"

  (** Stub symbol ping for ocaml_orm_session_sync.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_session_sync : unit -> int = "cdd_ocaml_stub_ocaml_orm_session_sync"

  (** Stub symbol ping for ocaml_orm_set_timezone.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_set_timezone : unit -> int = "cdd_ocaml_stub_ocaml_orm_set_timezone"

  (** Stub symbol ping for ocaml_orm_get_timezone.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_get_timezone : unit -> int = "cdd_ocaml_stub_ocaml_orm_get_timezone"

  (** Stub symbol ping for ocaml_orm_set_slow_query_ms.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_set_slow_query_ms : unit -> int = "cdd_ocaml_stub_ocaml_orm_set_slow_query_ms"

  (** Stub symbol ping for ocaml_orm_pool_create.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_pool_create : unit -> int = "cdd_ocaml_stub_ocaml_orm_pool_create"

  (** Stub symbol ping for ocaml_orm_pool_acquire.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_pool_acquire : unit -> int = "cdd_ocaml_stub_ocaml_orm_pool_acquire"

  (** Stub symbol ping for ocaml_orm_pool_release.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_pool_release : unit -> int = "cdd_ocaml_stub_ocaml_orm_pool_release"

  (** Stub symbol ping for ocaml_orm_pool_telemetry.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_pool_telemetry : unit -> int = "cdd_ocaml_stub_ocaml_orm_pool_telemetry"

  (** Stub symbol ping for ocaml_orm_pool_destroy.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_pool_destroy : unit -> int = "cdd_ocaml_stub_ocaml_orm_pool_destroy"

  (** Stub symbol ping for ocaml_orm_tx_begin.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_tx_begin : unit -> int = "cdd_ocaml_stub_ocaml_orm_tx_begin"

  (** Stub symbol ping for ocaml_orm_tx_commit.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_tx_commit : unit -> int = "cdd_ocaml_stub_ocaml_orm_tx_commit"

  (** Stub symbol ping for ocaml_orm_tx_rollback.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_tx_rollback : unit -> int = "cdd_ocaml_stub_ocaml_orm_tx_rollback"

  (** Stub symbol ping for ocaml_orm_tx_savepoint.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_tx_savepoint : unit -> int = "cdd_ocaml_stub_ocaml_orm_tx_savepoint"

  (** Stub symbol ping for ocaml_orm_tx_release_savepoint.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_tx_release_savepoint : unit -> int = "cdd_ocaml_stub_ocaml_orm_tx_release_savepoint"

  (** Stub symbol ping for ocaml_orm_tx_rollback_to_savepoint.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_tx_rollback_to_savepoint : unit -> int = "cdd_ocaml_stub_ocaml_orm_tx_rollback_to_savepoint"

  (** Stub symbol ping for ocaml_orm_stmt_prepare.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_prepare : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_prepare"

  (** Stub symbol ping for ocaml_orm_stmt_prepare_cached.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_prepare_cached : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_prepare_cached"

  (** Stub symbol ping for ocaml_orm_stmt_step.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_step : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_step"

  (** Stub symbol ping for ocaml_orm_stmt_reset.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_reset : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_reset"

  (** Stub symbol ping for ocaml_orm_stmt_finalize.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_finalize : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_finalize"

  (** Stub symbol ping for ocaml_orm_stmt_bind_null.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_bind_null : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_bind_null"

  (** Stub symbol ping for ocaml_orm_stmt_bind_bool.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_bind_bool : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_bind_bool"

  (** Stub symbol ping for ocaml_orm_stmt_bind_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_bind_i32 : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_bind_i32"

  (** Stub symbol ping for ocaml_orm_stmt_bind_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_bind_i64 : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_bind_i64"

  (** Stub symbol ping for ocaml_orm_stmt_bind_f64.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_bind_f64 : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_bind_f64"

  (** Stub symbol ping for ocaml_orm_stmt_bind_text.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_bind_text : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_bind_text"

  (** Stub symbol ping for ocaml_orm_stmt_bind_blob.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_bind_blob : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_bind_blob"

  (** Stub symbol ping for ocaml_orm_stmt_bind_bigblob.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_bind_bigblob : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_bind_bigblob"

  (** Stub symbol ping for ocaml_orm_stmt_bind_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_bind_decimal : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_bind_decimal"

  (** Stub symbol ping for ocaml_orm_stmt_col_count.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_col_count : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_col_count"

  (** Stub symbol ping for ocaml_orm_stmt_col_name.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_col_name : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_col_name"

  (** Stub symbol ping for ocaml_orm_stmt_col_is_null.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_col_is_null : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_col_is_null"

  (** Stub symbol ping for ocaml_orm_stmt_col_bool.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_col_bool : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_col_bool"

  (** Stub symbol ping for ocaml_orm_stmt_col_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_col_i32 : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_col_i32"

  (** Stub symbol ping for ocaml_orm_stmt_col_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_col_i64 : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_col_i64"

  (** Stub symbol ping for ocaml_orm_stmt_col_f64.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_col_f64 : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_col_f64"

  (** Stub symbol ping for ocaml_orm_stmt_col_text.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_col_text : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_col_text"

  (** Stub symbol ping for ocaml_orm_stmt_col_blob.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_col_blob : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_col_blob"

  (** Stub symbol ping for ocaml_orm_stmt_col_bigblob_into.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_col_bigblob_into : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_col_bigblob_into"

  (** Stub symbol ping for ocaml_orm_stmt_col_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_stmt_col_decimal : unit -> int = "cdd_ocaml_stub_ocaml_orm_stmt_col_decimal"

  (** Stub symbol ping for ocaml_orm_schema_new.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_new : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_new"

  (** Stub symbol ping for ocaml_orm_schema_add_col.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_add_col : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_add_col"

  (** Stub symbol ping for ocaml_orm_schema_set_version_col.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_set_version_col : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_set_version_col"

  (** Stub symbol ping for ocaml_orm_schema_add_relation.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_add_relation : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_add_relation"

  (** Stub symbol ping for ocaml_orm_schema_seal.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_seal : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_seal"

  (** Stub symbol ping for ocaml_orm_schema_free.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_free : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_free"

  (** Stub symbol ping for ocaml_orm_row_buf_new.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_new : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_new"

  (** Stub symbol ping for ocaml_orm_row_buf_count.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_count : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_count"

  (** Stub symbol ping for ocaml_orm_row_buf_free.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_free : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_free"

  (** Stub symbol ping for ocaml_orm_row_buf_set_null.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_set_null : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_set_null"

  (** Stub symbol ping for ocaml_orm_row_buf_set_bool.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_set_bool : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_set_bool"

  (** Stub symbol ping for ocaml_orm_row_buf_set_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_set_i32 : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_set_i32"

  (** Stub symbol ping for ocaml_orm_row_buf_set_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_set_i64 : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_set_i64"

  (** Stub symbol ping for ocaml_orm_row_buf_set_f64.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_set_f64 : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_set_f64"

  (** Stub symbol ping for ocaml_orm_row_buf_set_text.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_set_text : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_set_text"

  (** Stub symbol ping for ocaml_orm_row_buf_set_blob.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_set_blob : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_set_blob"

  (** Stub symbol ping for ocaml_orm_row_buf_set_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_set_decimal : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_set_decimal"

  (** Stub symbol ping for ocaml_orm_row_buf_is_null.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_is_null : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_is_null"

  (** Stub symbol ping for ocaml_orm_row_buf_get_bool.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_get_bool : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_get_bool"

  (** Stub symbol ping for ocaml_orm_row_buf_get_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_get_i32 : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_get_i32"

  (** Stub symbol ping for ocaml_orm_row_buf_get_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_get_i64 : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_get_i64"

  (** Stub symbol ping for ocaml_orm_row_buf_get_f64.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_get_f64 : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_get_f64"

  (** Stub symbol ping for ocaml_orm_row_buf_get_text.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_get_text : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_get_text"

  (** Stub symbol ping for ocaml_orm_row_buf_get_blob.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_get_blob : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_get_blob"

  (** Stub symbol ping for ocaml_orm_row_buf_get_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_row_buf_get_decimal : unit -> int = "cdd_ocaml_stub_ocaml_orm_row_buf_get_decimal"

  (** Stub symbol ping for ocaml_orm_schema_emit_create_table_sql.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_emit_create_table_sql : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_emit_create_table_sql"

  (** Stub symbol ping for ocaml_orm_schema_create_table.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_create_table : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_create_table"

  (** Stub symbol ping for ocaml_orm_schema_validate.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_validate : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_validate"

  (** Stub symbol ping for ocaml_orm_schema_insert.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_insert : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_insert"

  (** Stub symbol ping for ocaml_orm_schema_insert_batch.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_insert_batch : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_insert_batch"

  (** Stub symbol ping for ocaml_orm_schema_save.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_save : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_save"

  (** Stub symbol ping for ocaml_orm_schema_upsert.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_upsert : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_upsert"

  (** Stub symbol ping for ocaml_orm_schema_upsert_batch.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_upsert_batch : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_upsert_batch"

  (** Stub symbol ping for ocaml_orm_schema_find_by_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_find_by_i32 : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_find_by_i32"

  (** Stub symbol ping for ocaml_orm_schema_find_by_str.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_find_by_str : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_find_by_str"

  (** Stub symbol ping for ocaml_orm_schema_find_by_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_find_by_decimal : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_find_by_decimal"

  (** Stub symbol ping for ocaml_orm_schema_find_by_composite.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_find_by_composite : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_find_by_composite"

  (** Stub symbol ping for ocaml_orm_schema_find_for_update_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_find_for_update_i32 : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_find_for_update_i32"

  (** Stub symbol ping for ocaml_orm_schema_find_for_update_str.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_find_for_update_str : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_find_for_update_str"

  (** Stub symbol ping for ocaml_orm_schema_exists_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_exists_i32 : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_exists_i32"

  (** Stub symbol ping for ocaml_orm_schema_exists_str.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_exists_str : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_exists_str"

  (** Stub symbol ping for ocaml_orm_schema_find_all.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_find_all : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_find_all"

  (** Stub symbol ping for ocaml_orm_schema_iter_open.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_iter_open : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_iter_open"

  (** Stub symbol ping for ocaml_orm_schema_iter_next.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_iter_next : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_iter_next"

  (** Stub symbol ping for ocaml_orm_schema_iter_close.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_iter_close : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_iter_close"

  (** Stub symbol ping for ocaml_orm_schema_update.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_update : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_update"

  (** Stub symbol ping for ocaml_orm_schema_update_partial.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_update_partial : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_update_partial"

  (** Stub symbol ping for ocaml_orm_schema_update_optimistic.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_update_optimistic : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_update_optimistic"

  (** Stub symbol ping for ocaml_orm_schema_update_batch.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_update_batch : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_update_batch"

  (** Stub symbol ping for ocaml_orm_schema_update_by_composite.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_update_by_composite : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_update_by_composite"

  (** Stub symbol ping for ocaml_orm_schema_delete_by_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_delete_by_i32 : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_delete_by_i32"

  (** Stub symbol ping for ocaml_orm_schema_delete_by_str.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_delete_by_str : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_delete_by_str"

  (** Stub symbol ping for ocaml_orm_schema_delete_by_composite.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_delete_by_composite : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_delete_by_composite"

  (** Stub symbol ping for ocaml_orm_schema_delete_batch.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_delete_batch : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_delete_batch"

  (** Stub symbol ping for ocaml_orm_schema_delete_all.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_delete_all : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_delete_all"

  (** Stub symbol ping for ocaml_orm_schema_find_with_relation_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_find_with_relation_i32 : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_find_with_relation_i32"

  (** Stub symbol ping for ocaml_orm_schema_lazy_load_paginated.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_lazy_load_paginated : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_lazy_load_paginated"

  (** Stub symbol ping for ocaml_orm_schema_to_json.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_to_json : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_to_json"

  (** Stub symbol ping for ocaml_orm_schema_from_json.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_from_json : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_from_json"

  (** Stub symbol ping for ocaml_orm_query_abstract.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_query_abstract : unit -> int = "cdd_ocaml_stub_ocaml_orm_query_abstract"

  (** Stub symbol ping for ocaml_orm_rs_row_count.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_rs_row_count : unit -> int = "cdd_ocaml_stub_ocaml_orm_rs_row_count"

  (** Stub symbol ping for ocaml_orm_rs_col_count.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_rs_col_count : unit -> int = "cdd_ocaml_stub_ocaml_orm_rs_col_count"

  (** Stub symbol ping for ocaml_orm_rs_col_name.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_rs_col_name : unit -> int = "cdd_ocaml_stub_ocaml_orm_rs_col_name"

  (** Stub symbol ping for ocaml_orm_rs_col_type.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_rs_col_type : unit -> int = "cdd_ocaml_stub_ocaml_orm_rs_col_type"

  (** Stub symbol ping for ocaml_orm_rs_is_null.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_rs_is_null : unit -> int = "cdd_ocaml_stub_ocaml_orm_rs_is_null"

  (** Stub symbol ping for ocaml_orm_rs_get_bool.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_rs_get_bool : unit -> int = "cdd_ocaml_stub_ocaml_orm_rs_get_bool"

  (** Stub symbol ping for ocaml_orm_rs_get_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_rs_get_i32 : unit -> int = "cdd_ocaml_stub_ocaml_orm_rs_get_i32"

  (** Stub symbol ping for ocaml_orm_rs_get_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_rs_get_i64 : unit -> int = "cdd_ocaml_stub_ocaml_orm_rs_get_i64"

  (** Stub symbol ping for ocaml_orm_rs_get_f64.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_rs_get_f64 : unit -> int = "cdd_ocaml_stub_ocaml_orm_rs_get_f64"

  (** Stub symbol ping for ocaml_orm_rs_get_text.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_rs_get_text : unit -> int = "cdd_ocaml_stub_ocaml_orm_rs_get_text"

  (** Stub symbol ping for ocaml_orm_rs_get_blob.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_rs_get_blob : unit -> int = "cdd_ocaml_stub_ocaml_orm_rs_get_blob"

  (** Stub symbol ping for ocaml_orm_rs_get_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_rs_get_decimal : unit -> int = "cdd_ocaml_stub_ocaml_orm_rs_get_decimal"

  (** Stub symbol ping for ocaml_orm_rs_to_json.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_rs_to_json : unit -> int = "cdd_ocaml_stub_ocaml_orm_rs_to_json"

  (** Stub symbol ping for ocaml_orm_rs_from_json.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_rs_from_json : unit -> int = "cdd_ocaml_stub_ocaml_orm_rs_from_json"

  (** Stub symbol ping for ocaml_orm_rs_free.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_rs_free : unit -> int = "cdd_ocaml_stub_ocaml_orm_rs_free"

  (** Stub symbol ping for ocaml_orm_ast_new_select.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_new_select : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_new_select"

  (** Stub symbol ping for ocaml_orm_ast_new_insert.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_new_insert : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_new_insert"

  (** Stub symbol ping for ocaml_orm_ast_new_update.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_new_update : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_new_update"

  (** Stub symbol ping for ocaml_orm_ast_new_delete.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_new_delete : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_new_delete"

  (** Stub symbol ping for ocaml_orm_ast_new_upsert.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_new_upsert : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_new_upsert"

  (** Stub symbol ping for ocaml_orm_ast_set_distinct.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_set_distinct : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_set_distinct"

  (** Stub symbol ping for ocaml_orm_ast_add_column.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_add_column : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_add_column"

  (** Stub symbol ping for ocaml_orm_ast_add_func_col.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_add_func_col : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_add_func_col"

  (** Stub symbol ping for ocaml_orm_ast_add_cast_col.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_add_cast_col : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_add_cast_col"

  (** Stub symbol ping for ocaml_orm_ast_add_window_col.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_add_window_col : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_add_window_col"

  (** Stub symbol ping for ocaml_orm_ast_where_cmp.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_where_cmp : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_where_cmp"

  (** Stub symbol ping for ocaml_orm_ast_where_cmp_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_where_cmp_decimal : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_where_cmp_decimal"

  (** Stub symbol ping for ocaml_orm_ast_where_between_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_where_between_i64 : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_where_between_i64"

  (** Stub symbol ping for ocaml_orm_ast_where_is_null.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_where_is_null : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_where_is_null"

  (** Stub symbol ping for ocaml_orm_ast_where_in_csv.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_where_in_csv : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_where_in_csv"

  (** Stub symbol ping for ocaml_orm_ast_where_exists.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_where_exists : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_where_exists"

  (** Stub symbol ping for ocaml_orm_ast_where_raw.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_where_raw : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_where_raw"

  (** Stub symbol ping for ocaml_orm_ast_add_join.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_add_join : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_add_join"

  (** Stub symbol ping for ocaml_orm_ast_add_group_by.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_add_group_by : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_add_group_by"

  (** Stub symbol ping for ocaml_orm_ast_set_having.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_set_having : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_set_having"

  (** Stub symbol ping for ocaml_orm_ast_add_order_by.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_add_order_by : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_add_order_by"

  (** Stub symbol ping for ocaml_orm_ast_set_limit_offset.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_set_limit_offset : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_set_limit_offset"

  (** Stub symbol ping for ocaml_orm_ast_add_cte.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_add_cte : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_add_cte"

  (** Stub symbol ping for ocaml_orm_ast_add_union.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_add_union : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_add_union"

  (** Stub symbol ping for ocaml_orm_ast_assign.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_assign : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_assign"

  (** Stub symbol ping for ocaml_orm_ast_assign_decimal.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_assign_decimal : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_assign_decimal"

  (** Stub symbol ping for ocaml_orm_ast_set_for_update.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_set_for_update : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_set_for_update"

  (** Stub symbol ping for ocaml_orm_ast_set_db2_isolation.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_set_db2_isolation : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_set_db2_isolation"

  (** Stub symbol ping for ocaml_orm_ast_add_returning.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_add_returning : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_add_returning"

  (** Stub symbol ping for ocaml_orm_ast_to_sql.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_to_sql : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_to_sql"

  (** Stub symbol ping for ocaml_orm_ast_exec.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_exec : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_exec"

  (** Stub symbol ping for ocaml_orm_ast_free.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ast_free : unit -> int = "cdd_ocaml_stub_ocaml_orm_ast_free"

  (** Stub symbol ping for ocaml_orm_dec_from_str.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_dec_from_str : unit -> int = "cdd_ocaml_stub_ocaml_orm_dec_from_str"

  (** Stub symbol ping for ocaml_orm_dec_to_str.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_dec_to_str : unit -> int = "cdd_ocaml_stub_ocaml_orm_dec_to_str"

  (** Stub symbol ping for ocaml_orm_dec_from_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_dec_from_i64 : unit -> int = "cdd_ocaml_stub_ocaml_orm_dec_from_i64"

  (** Stub symbol ping for ocaml_orm_dec_to_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_dec_to_i64 : unit -> int = "cdd_ocaml_stub_ocaml_orm_dec_to_i64"

  (** Stub symbol ping for ocaml_orm_dec_add.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_dec_add : unit -> int = "cdd_ocaml_stub_ocaml_orm_dec_add"

  (** Stub symbol ping for ocaml_orm_dec_sub.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_dec_sub : unit -> int = "cdd_ocaml_stub_ocaml_orm_dec_sub"

  (** Stub symbol ping for ocaml_orm_dec_mul.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_dec_mul : unit -> int = "cdd_ocaml_stub_ocaml_orm_dec_mul"

  (** Stub symbol ping for ocaml_orm_dec_div.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_dec_div : unit -> int = "cdd_ocaml_stub_ocaml_orm_dec_div"

  (** Stub symbol ping for ocaml_orm_dec_cmp.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_dec_cmp : unit -> int = "cdd_ocaml_stub_ocaml_orm_dec_cmp"

  (** Stub symbol ping for ocaml_orm_dec_rescale.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_dec_rescale : unit -> int = "cdd_ocaml_stub_ocaml_orm_dec_rescale"

  (** Stub symbol ping for ocaml_orm_dec_to_comp3.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_dec_to_comp3 : unit -> int = "cdd_ocaml_stub_ocaml_orm_dec_to_comp3"

  (** Stub symbol ping for ocaml_orm_dec_from_comp3.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_dec_from_comp3 : unit -> int = "cdd_ocaml_stub_ocaml_orm_dec_from_comp3"

  (** Stub symbol ping for ocaml_orm_dec_to_zoned.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_dec_to_zoned : unit -> int = "cdd_ocaml_stub_ocaml_orm_dec_to_zoned"

  (** Stub symbol ping for ocaml_orm_dec_from_zoned.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_dec_from_zoned : unit -> int = "cdd_ocaml_stub_ocaml_orm_dec_from_zoned"

  (** Stub symbol ping for ocaml_orm_i64_to_comp.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_i64_to_comp : unit -> int = "cdd_ocaml_stub_ocaml_orm_i64_to_comp"

  (** Stub symbol ping for ocaml_orm_i64_from_comp.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_i64_from_comp : unit -> int = "cdd_ocaml_stub_ocaml_orm_i64_from_comp"

  (** Stub symbol ping for ocaml_orm_ebcdic_to_utf8.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_ebcdic_to_utf8 : unit -> int = "cdd_ocaml_stub_ocaml_orm_ebcdic_to_utf8"

  (** Stub symbol ping for ocaml_orm_utf8_to_ebcdic.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_utf8_to_ebcdic : unit -> int = "cdd_ocaml_stub_ocaml_orm_utf8_to_ebcdic"

  (** Stub symbol ping for ocaml_orm_format_alpha.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_format_alpha : unit -> int = "cdd_ocaml_stub_ocaml_orm_format_alpha"

  (** Stub symbol ping for ocaml_orm_extract_alpha.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_extract_alpha : unit -> int = "cdd_ocaml_stub_ocaml_orm_extract_alpha"

  (** Stub symbol ping for ocaml_orm_utf8_to_utf16.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_utf8_to_utf16 : unit -> int = "cdd_ocaml_stub_ocaml_orm_utf8_to_utf16"

  (** Stub symbol ping for ocaml_orm_utf16_to_utf8.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_utf16_to_utf8 : unit -> int = "cdd_ocaml_stub_ocaml_orm_utf16_to_utf8"

  (** Stub symbol ping for ocaml_orm_cpy_parse_file.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_parse_file : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_parse_file"

  (** Stub symbol ping for ocaml_orm_cpy_parse_str.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_parse_str : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_parse_str"

  (** Stub symbol ping for ocaml_orm_cpy_get_info.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_get_info : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_get_info"

  (** Stub symbol ping for ocaml_orm_cpy_get_field_info.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_get_field_info : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_get_field_info"

  (** Stub symbol ping for ocaml_orm_cpy_emit_ddl.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_emit_ddl : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_emit_ddl"

  (** Stub symbol ping for ocaml_orm_sql_to_cpy.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_sql_to_cpy : unit -> int = "cdd_ocaml_stub_ocaml_orm_sql_to_cpy"

  (** Stub symbol ping for ocaml_orm_cpy_validate_88.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_validate_88 : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_validate_88"

  (** Stub symbol ping for ocaml_orm_cpy_pack_wire.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_pack_wire : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_pack_wire"

  (** Stub symbol ping for ocaml_orm_cpy_unpack_wire.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_unpack_wire : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_unpack_wire"

  (** Stub symbol ping for ocaml_orm_cpy_crud_create_table.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_crud_create_table : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_crud_create_table"

  (** Stub symbol ping for ocaml_orm_cpy_crud_insert.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_crud_insert : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_crud_insert"

  (** Stub symbol ping for ocaml_orm_cpy_crud_upsert.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_crud_upsert : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_crud_upsert"

  (** Stub symbol ping for ocaml_orm_cpy_crud_find_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_crud_find_i32 : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_crud_find_i32"

  (** Stub symbol ping for ocaml_orm_cpy_crud_find_str.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_crud_find_str : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_crud_find_str"

  (** Stub symbol ping for ocaml_orm_cpy_crud_update.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_crud_update : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_crud_update"

  (** Stub symbol ping for ocaml_orm_cpy_crud_delete_i32.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_crud_delete_i32 : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_crud_delete_i32"

  (** Stub symbol ping for ocaml_orm_cpy_free.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_cpy_free : unit -> int = "cdd_ocaml_stub_ocaml_orm_cpy_free"

  (** Stub symbol ping for ocaml_orm_mig_init.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_mig_init : unit -> int = "cdd_ocaml_stub_ocaml_orm_mig_init"

  (** Stub symbol ping for ocaml_orm_mig_up.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_mig_up : unit -> int = "cdd_ocaml_stub_ocaml_orm_mig_up"

  (** Stub symbol ping for ocaml_orm_mig_down.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_mig_down : unit -> int = "cdd_ocaml_stub_ocaml_orm_mig_down"

  (** Stub symbol ping for ocaml_orm_mig_verify.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_mig_verify : unit -> int = "cdd_ocaml_stub_ocaml_orm_mig_verify"

  (** Stub symbol ping for ocaml_orm_mig_version.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_mig_version : unit -> int = "cdd_ocaml_stub_ocaml_orm_mig_version"

  (** Stub symbol ping for ocaml_orm_mig_free.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_mig_free : unit -> int = "cdd_ocaml_stub_ocaml_orm_mig_free"

  (** Stub symbol ping for ocaml_orm_inspect_table.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_inspect_table : unit -> int = "cdd_ocaml_stub_ocaml_orm_inspect_table"

  (** Stub symbol ping for ocaml_orm_sql_parse_ddl_json.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_sql_parse_ddl_json : unit -> int = "cdd_ocaml_stub_ocaml_orm_sql_parse_ddl_json"

  (** Stub symbol ping for ocaml_orm_schema_diff_sql.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_schema_diff_sql : unit -> int = "cdd_ocaml_stub_ocaml_orm_schema_diff_sql"

  (** Stub symbol ping for ocaml_orm_emit_create_index_sql.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_emit_create_index_sql : unit -> int = "cdd_ocaml_stub_ocaml_orm_emit_create_index_sql"

  (** Stub symbol ping for ocaml_orm_emit_drop_index_sql.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_emit_drop_index_sql : unit -> int = "cdd_ocaml_stub_ocaml_orm_emit_drop_index_sql"

  (** Stub symbol ping for ocaml_orm_shard_create.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_shard_create : unit -> int = "cdd_ocaml_stub_ocaml_orm_shard_create"

  (** Stub symbol ping for ocaml_orm_shard_add_node.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_shard_add_node : unit -> int = "cdd_ocaml_stub_ocaml_orm_shard_add_node"

  (** Stub symbol ping for ocaml_orm_shard_route_i64.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_shard_route_i64 : unit -> int = "cdd_ocaml_stub_ocaml_orm_shard_route_i64"

  (** Stub symbol ping for ocaml_orm_shard_route_str.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_shard_route_str : unit -> int = "cdd_ocaml_stub_ocaml_orm_shard_route_str"

  (** Stub symbol ping for ocaml_orm_shard_scatter_gather_sql.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_shard_scatter_gather_sql : unit -> int = "cdd_ocaml_stub_ocaml_orm_shard_scatter_gather_sql"

  (** Stub symbol ping for ocaml_orm_shard_free.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_shard_free : unit -> int = "cdd_ocaml_stub_ocaml_orm_shard_free"

  (** Stub symbol ping for ocaml_orm_uuid_v4.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_uuid_v4 : unit -> int = "cdd_ocaml_stub_ocaml_orm_uuid_v4"

  (** Stub symbol ping for ocaml_orm_odbc_get_sqlstate.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_odbc_get_sqlstate : unit -> int = "cdd_ocaml_stub_ocaml_orm_odbc_get_sqlstate"

  (** Stub symbol ping for ocaml_orm_odbc_set_isolation.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_odbc_set_isolation : unit -> int = "cdd_ocaml_stub_ocaml_orm_odbc_set_isolation"

  (** Stub symbol ping for ocaml_orm_db2_set_client_info.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_db2_set_client_info : unit -> int = "cdd_ocaml_stub_ocaml_orm_db2_set_client_info"

  (** Stub symbol ping for ocaml_orm_db2_set_schema.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_db2_set_schema : unit -> int = "cdd_ocaml_stub_ocaml_orm_db2_set_schema"

  (** Stub symbol ping for ocaml_orm_db2_set_isolation.
      @param () Unit argument.
      @return Zero status integer. *)
  external stub_ping_ocaml_orm_db2_set_isolation : unit -> int = "cdd_ocaml_stub_ocaml_orm_db2_set_isolation"
end


(** Converts a generated Ctypes {!Ocaml_orm_error.t} code into {!Ocaml_orm.Error.t}.
    @param err Generated Ctypes error enum variant.
    @return Unified {!Ocaml_orm.Error.t} value. *)
let to_orm_error (err : Ocaml_orm_error.t) : Ocaml_orm.Error.t =
  Ocaml_orm.Error.of_c_code (Ocaml_orm_error.to_int err)

(** Maps a Ctypes FFI [result] into a unified [Ocaml_orm.Error.t] [result].
    @param res Result returned by any [Ocaml_orm_ctypes] FFI function.
    @return Equivalent result carrying {!Ocaml_orm.Error.t} on failure. *)
let lift_result (res : ('a, Ocaml_orm_error.t) result) : ('a, Ocaml_orm.Error.t) result =
  match res with
  | Ok v -> Ok v
  | Error e -> Error (to_orm_error e)
