(** Lossless 38-digit fixed-point decimal arithmetic and mainframe COBOL
    [COMP-3] ([PACKED-DECIMAL]), Zoned Decimal ([USAGE DISPLAY]), and [COMP]
    wire codecs. *)

(** Rounding strategies for fixed-point rescaling, multiplication, division,
    and integer conversion. *)
type rounding_mode =
  | Truncate  (** Truncate toward zero (COBOL default). *)
  | Half_up  (** Round half away from zero (COBOL [ROUNDED]). *)
  | Half_even  (** Banker's rounding (IEEE 754r / IBM Db2 [ROUND_HALF_EVEN]). *)
  | Error_if_inexact  (** Return {!Error.Decimal_inexact} if non-zero digits are lost. *)

(** Immutable 128-bit fixed-point decimal supporting 1..38 base-10 digits. *)
type t = {
  limbs : int32 * int32 * int32 * int32;  (** Little-endian 128-bit unsigned unscaled mantissa words [(w0, w1, w2, w3)]. *)
  scale : int;  (** Fractional digits after the decimal point ([0..38]). *)
  sign : int;  (** [0] for non-negative, [1] for negative. *)
  is_nan : bool;  (** [true] for NaN sentinel (rejected by SQL and COBOL). *)
}

(** Exact scale-0 decimal constant [0]. *)
val zero : t

(** Exact scale-0 decimal constant [1]. *)
val one : t

(** Converts {!t} into the low-level FFI POD struct {!Raw_ffi.ocaml_orm_decimal_pod}.
    @param dec High-level decimal value.
    @return FFI POD representation. *)
val to_pod : t -> Raw_ffi.ocaml_orm_decimal_pod

(** Converts a low-level FFI POD struct {!Raw_ffi.ocaml_orm_decimal_pod} into {!t}.
    @param pod FFI POD decimal record.
    @return High-level decimal value, or {!Error.Overflow} on malformed limbs. *)
val of_pod : Raw_ffi.ocaml_orm_decimal_pod -> (t, Error.t) result

(** Parses an ASCII decimal or scientific string into an exact 38-digit {!t}.
    @param str Base-10 string (e.g. ["-12345678901234567890.1234"]).
    @return Parsed decimal or {!Error.Decimal_syntax} / {!Error.Decimal_overflow}. *)
val of_string : string -> (t, Error.t) result

(** Formats {!t} into its canonical base-10 string representation.
    @param dec Decimal value to format.
    @return Canonical string or validation error. *)
val to_string : t -> (string, Error.t) result

(** Converts a signed OCaml [int] into an exact scale-0 {!t}.
    @param n Signed integer value.
    @return Exact scale-0 decimal. *)
val of_int : int -> (t, Error.t) result

(** Converts a signed 64-bit integer into an exact scale-0 {!t}.
    @param n Signed 64-bit integer value.
    @return Exact scale-0 decimal. *)
val of_int64 : int64 -> (t, Error.t) result

(** Converts {!t} to [int64] using [mode] (defaults to {!Truncate}).
    @param mode Rounding mode applied to fractional digits.
    @param dec Source decimal value.
    @return Rounded 64-bit integer, or overflow/inexact error. *)
val to_int64 : ?mode:rounding_mode -> t -> (int64, Error.t) result

(** Computes exact fixed-point sum [a + b].
    @param a Left addend.
    @param b Right addend.
    @return Exact sum or {!Error.Decimal_overflow}. *)
val add : t -> t -> (t, Error.t) result

(** Computes exact fixed-point difference [a - b].
    @param a Minuend.
    @param b Subtrahend.
    @return Exact difference or {!Error.Decimal_overflow}. *)
val sub : t -> t -> (t, Error.t) result

(** Computes fixed-point product [a * b] bounded to [max_scale] fractional digits.
    @param max_scale Maximum retained fractional scale ([0..38], defaults to [38]).
    @param mode Rounding mode when scale is reduced (defaults to {!Half_even}).
    @param a Multiplicand.
    @param b Multiplier.
    @return Product or overflow/inexact error. *)
val mul :
  ?max_scale:int -> ?mode:rounding_mode -> t -> t -> (t, Error.t) result

(** Computes fixed-point quotient [a / b] rounded to [scale] fractional digits.
    @param scale Target fractional scale ([0..38], defaults to [10]).
    @param mode Rounding mode applied to remainder (defaults to {!Half_even}).
    @param a Dividend.
    @param b Divisor.
    @return Quotient or div-by-zero/overflow/inexact error. *)
val div : ?scale:int -> ?mode:rounding_mode -> t -> t -> (t, Error.t) result

(** Rescales [dec] to [DECIMAL(precision, scale)] under [mode].
    @param mode Rounding mode (defaults to {!Half_up}).
    @param precision Maximum total base-10 digits ([1..38]).
    @param scale Target fractional digits ([0..precision]).
    @param dec Source decimal value.
    @return Rescaled decimal or overflow/inexact/validation error. *)
val rescale :
  ?mode:rounding_mode -> precision:int -> scale:int -> t -> (t, Error.t) result

(** Numerically compares two decimals (`-1`, `0`, or `1`, ignoring trailing
    fractional zeros such that [12.3 = 12.30]).
    @param a Left decimal.
    @param b Right decimal.
    @return Comparison sign (`< 0`, `0`, or `> 0`) or error on NaN. *)
val compare : t -> t -> (int, Error.t) result

(** Checks numeric equality of two decimals ([12.3] equals [12.30], [NaN] is
    never numerically equal).
    @param a Left decimal.
    @param b Right decimal.
    @return [true] when numerically equal and valid. *)
val equal : t -> t -> bool

(** Pretty-prints {!t} to [fmt].
    @param fmt Destination formatter.
    @param dec Decimal value.
    @return Unit after printing. *)
val pp : Format.formatter -> t -> unit

(** Packs {!t} into COBOL [COMP-3] ([PACKED-DECIMAL]) bytes.
    @param signed [true] for [PIC S9] ([0x0C]/[0x0D] sign nybble), [false] for [PIC 9] ([0x0F]).
    @param int_digits Integer digit positions before implied [V].
    @param frac_digits Fractional digit positions after implied [V].
    @param dec Source decimal value.
    @return Packed BCD byte buffer or error. *)
val to_comp3 :
  ?signed:bool -> int_digits:int -> frac_digits:int -> t -> (bytes, Error.t) result

(** Unpacks COBOL [COMP-3] ([PACKED-DECIMAL]) bytes into {!t}.
    @param frac_digits Implied fractional digits after [V].
    @param buf Raw [COMP-3] byte buffer.
    @return Unpacked decimal or {!Error.Decimal_syntax}. *)
val of_comp3 : frac_digits:int -> bytes -> (t, Error.t) result

(** Packs {!t} into COBOL Zoned Decimal ([USAGE DISPLAY]) bytes in ASCII or EBCDIC.
    @param signed [true] for [PIC S9] (default [true]).
    @param sign_leading [true] for [SIGN IS LEADING] (default [false]).
    @param sign_separate [true] for [SEPARATE CHARACTER] (default [false]).
    @param ebcdic [true] for EBCDIC zone nybbles, [false] for ASCII (default [true]).
    @param int_digits Integer digit positions before [V].
    @param frac_digits Fractional digit positions after [V].
    @param dec Source decimal value.
    @return Zoned decimal byte buffer or error. *)
val to_zoned :
  ?signed:bool ->
  ?sign_leading:bool ->
  ?sign_separate:bool ->
  ?ebcdic:bool ->
  int_digits:int ->
  frac_digits:int ->
  t ->
  (bytes, Error.t) result

(** Unpacks COBOL Zoned Decimal ([USAGE DISPLAY]) bytes into {!t}.
    @param signed [true] for [PIC S9] (default [true]).
    @param sign_leading [true] for [SIGN IS LEADING] (default [false]).
    @param sign_separate [true] for [SEPARATE CHARACTER] (default [false]).
    @param ebcdic [true] for EBCDIC zone nybbles, [false] for ASCII (default [true]).
    @param frac_digits Implied fractional digits after [V].
    @param buf Source zoned decimal bytes.
    @return Unpacked decimal or {!Error.Decimal_syntax}. *)
val of_zoned :
  ?signed:bool ->
  ?sign_leading:bool ->
  ?sign_separate:bool ->
  ?ebcdic:bool ->
  frac_digits:int ->
  bytes ->
  (t, Error.t) result

(** Encodes a 64-bit integer into a 2-, 4-, or 8-byte COBOL [COMP] (big-endian)
    or [COMP-5] (host-endian) binary buffer.
    @param big_endian [true] for mainframe [COMP], [false] for [COMP-5] (default [true]).
    @param byte_width Storage width in bytes ([2], [4], or [8]).
    @param value Signed 64-bit integer to encode.
    @return Encoded binary bytes or validation/overflow error. *)
val int64_to_comp :
  ?big_endian:bool -> byte_width:int -> int64 -> (bytes, Error.t) result

(** Decodes a 2-, 4-, or 8-byte COBOL [COMP] or [COMP-5] binary buffer into [int64].
    @param signed [true] for two's-complement signed, [false] for unsigned (default [true]).
    @param big_endian [true] for mainframe [COMP], [false] for [COMP-5] (default [true]).
    @param buf Source binary buffer of length 2, 4, or 8.
    @return Decoded 64-bit integer or validation/overflow error. *)
val int64_of_comp :
  ?signed:bool -> ?big_endian:bool -> bytes -> (int64, Error.t) result
