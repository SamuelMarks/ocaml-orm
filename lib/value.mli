(** Dynamic SQL scalar values and out-of-heap zero-copy [Bigarray] byte buffers. *)

(** Out-of-heap C-layout unsigned byte [Bigarray] safe across OCaml 5.5
    [caml_release_runtime_system ()] with zero copying. *)
type bigbytes =
  (int, Bigarray.int8_unsigned_elt, Bigarray.c_layout) Bigarray.Array1.t

(** Tagged SQL scalar value sum type covering all relational and mainframe
    column representations. *)
type t =
  | Null  (** SQL [NULL]. *)
  | Bool of bool  (** Boolean ([BOOLEAN]). *)
  | Int32 of int32  (** Signed 32-bit integer ([INTEGER]). *)
  | Int64 of int64  (** Signed 64-bit integer ([BIGINT]). *)
  | Float of float  (** IEEE-754 double ([DOUBLE PRECISION]). *)
  | Text of string  (** UTF-8 text ([VARCHAR] / [TEXT]). *)
  | Blob of bytes  (** Managed OCaml byte buffer ([BLOB] / [BYTEA]). *)
  | Bigblob of bigbytes  (** Out-of-heap zero-copy [Bigarray] byte buffer. *)
  | Decimal of Decimal.t  (** Lossless 38-digit fixed-point [DECIMAL(p, s)]. *)

(** Allocates and populates a {!bigbytes} buffer from [bytes].
    @param b Source OCaml [bytes].
    @return Newly allocated C-layout {!bigbytes}. *)
val bigbytes_of_bytes : bytes -> bigbytes

(** Copies a {!bigbytes} buffer into managed OCaml [bytes].
    @param ba Source C-layout {!bigbytes}.
    @return Copied [bytes]. *)
val bytes_of_bigbytes : bigbytes -> bytes

(** Allocates and populates a {!bigbytes} buffer from a [string].
    @param s Source string bytes.
    @return Newly allocated C-layout {!bigbytes}. *)
val bigbytes_of_string : string -> bigbytes

(** Copies a {!bigbytes} buffer into an immutable OCaml [string].
    @param ba Source C-layout {!bigbytes}.
    @return Copied [string]. *)
val string_of_bigbytes : bigbytes -> string

(** Returns a human-readable SQL type label for [v].
    @param v Tagged SQL value.
    @return Lowercase type name (e.g. ["int64"], ["decimal"]). *)
val type_name : t -> string

(** Total value equality over {!t} (treating {!Blob} and {!Bigblob} with
    identical byte sequences as equal, and using {!Decimal.equal} for decimals).
    @param a Left value.
    @param b Right value.
    @return [true] when equal. *)
val equal : t -> t -> bool

(** Pretty-prints a tagged SQL {!t} value.
    @param fmt Destination formatter.
    @param v Value to print.
    @return Unit after printing. *)
val pp : Format.formatter -> t -> unit
