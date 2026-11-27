(** Lossless 38-digit fixed-point decimal arithmetic and mainframe COBOL
    [COMP-3] ([PACKED-DECIMAL]), Zoned Decimal ([USAGE DISPLAY]), and [COMP]
    wire codecs. *)

open Result_syntax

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
let zero : t = { limbs = (0l, 0l, 0l, 0l); scale = 0; sign = 0; is_nan = false }

(** Exact scale-0 decimal constant [1]. *)
let one : t = { limbs = (1l, 0l, 0l, 0l); scale = 0; sign = 0; is_nan = false }

(** Maps {!rounding_mode} to the C enumeration integer constant.
    @param m Rounding mode.
    @return C [ocaml_orm_round_mode_t] integer value. *)
let round_to_c (m : rounding_mode) : int =
  match m with
  | Truncate -> Raw_ffi.Ocaml_orm_round_mode.ocaml_orm_round_truncate
  | Half_up -> Raw_ffi.Ocaml_orm_round_mode.ocaml_orm_round_half_up
  | Half_even -> Raw_ffi.Ocaml_orm_round_mode.ocaml_orm_round_half_even
  | Error_if_inexact ->
      Raw_ffi.Ocaml_orm_round_mode.ocaml_orm_round_error_if_inexact

(** Widens an unsigned 32-bit word stored in [int32] to non-negative [int64].
    @param w 32-bit word.
    @return Unsigned [0L .. 0xFFFFFFFFL] value. *)
let u32_to_i64 (w : int32) : int64 = Int64.logand (Int64.of_int32 w) 0xFFFFFFFFL

(** Converts {!t} into the low-level FFI POD struct {!Raw_ffi.ocaml_orm_decimal_pod}.
    @param dec High-level decimal value.
    @return FFI POD representation. *)
let to_pod (dec : t) : Raw_ffi.ocaml_orm_decimal_pod =
  let w0, w1, w2, w3 = dec.limbs in
  {
    Raw_ffi.limbs = [| u32_to_i64 w0; u32_to_i64 w1; u32_to_i64 w2; u32_to_i64 w3 |];
    scale = Int32.of_int dec.scale;
    sign = Int32.of_int dec.sign;
    is_nan = (if dec.is_nan then 1l else 0l);
  }

(** Converts a low-level FFI POD struct {!Raw_ffi.ocaml_orm_decimal_pod} into {!t}.
    @param pod FFI POD decimal record.
    @return High-level decimal value, or {!Error.Overflow} on malformed limbs. *)
let of_pod (pod : Raw_ffi.ocaml_orm_decimal_pod) : (t, Error.t) result =
  match pod.limbs with
  | [| a; b; c; d |] ->
      Ok
        {
          limbs =
            ( Int64.to_int32 a,
              Int64.to_int32 b,
              Int64.to_int32 c,
              Int64.to_int32 d );
          scale = Int32.to_int pod.scale;
          sign = Int32.to_int pod.sign;
          is_nan = not (Int32.equal pod.is_nan 0l);
        }
  | _ -> fail Error.Overflow "decimal_pod limbs array must have length 4"

(** Parses an ASCII decimal or scientific string into an exact 38-digit {!t}.
    @param str Base-10 string.
    @return Parsed decimal or {!Error.Decimal_syntax} / {!Error.Decimal_overflow}. *)
let of_string (str : string) : (t, Error.t) result =
  let* pod = Error.lift_raw ~context:"Decimal.of_string" (Raw_ffi.ocaml_orm_dec_from_str str) in
  of_pod pod

(** Formats {!t} into its canonical base-10 string representation.
    @param dec Decimal value to format.
    @return Canonical string or validation error. *)
let to_string (dec : t) : (string, Error.t) result =
  Error.lift_raw ~context:"Decimal.to_string"
    (Raw_ffi.ocaml_orm_dec_to_str (to_pod dec))

(** Converts a signed 64-bit integer into an exact scale-0 {!t}.
    @param n Signed 64-bit integer value.
    @return Exact scale-0 decimal. *)
let of_int64 (n : int64) : (t, Error.t) result =
  let* pod = Error.lift_raw ~context:"Decimal.of_int64" (Raw_ffi.ocaml_orm_dec_from_i64 n) in
  of_pod pod

(** Converts a signed OCaml [int] into an exact scale-0 {!t}.
    @param n Signed integer value.
    @return Exact scale-0 decimal. *)
let of_int (n : int) : (t, Error.t) result = of_int64 (Int64.of_int n)

(** Converts {!t} to [int64] using [mode] (defaults to {!Truncate}).
    @param mode Rounding mode applied to fractional digits.
    @param dec Source decimal value.
    @return Rounded 64-bit integer, or overflow/inexact error. *)
let to_int64 ?(mode : rounding_mode = Truncate) (dec : t) : (int64, Error.t) result =
  Error.lift_raw ~context:"Decimal.to_int64"
    (Raw_ffi.ocaml_orm_dec_to_i64 (to_pod dec) (round_to_c mode))

(** Computes exact fixed-point sum [a + b].
    @param a Left addend.
    @param b Right addend.
    @return Exact sum or {!Error.Decimal_overflow}. *)
let add (a : t) (b : t) : (t, Error.t) result =
  let* pod =
    Error.lift_raw ~context:"Decimal.add"
      (Raw_ffi.ocaml_orm_dec_add (to_pod a) (to_pod b))
  in
  of_pod pod

(** Computes exact fixed-point difference [a - b].
    @param a Minuend.
    @param b Subtrahend.
    @return Exact difference or {!Error.Decimal_overflow}. *)
let sub (a : t) (b : t) : (t, Error.t) result =
  let* pod =
    Error.lift_raw ~context:"Decimal.sub"
      (Raw_ffi.ocaml_orm_dec_sub (to_pod a) (to_pod b))
  in
  of_pod pod

(** Computes fixed-point product [a * b] bounded to [max_scale] fractional digits.
    @param max_scale Maximum retained fractional scale ([0..38], defaults to [38]).
    @param mode Rounding mode when scale is reduced (defaults to {!Half_even}).
    @param a Multiplicand.
    @param b Multiplier.
    @return Product or overflow/inexact error. *)
let mul ?(max_scale : int = 38) ?(mode : rounding_mode = Half_even) (a : t)
    (b : t) : (t, Error.t) result =
  let* pod =
    Error.lift_raw ~context:"Decimal.mul"
      (Raw_ffi.ocaml_orm_dec_mul (to_pod a) (to_pod b)
         (Int32.of_int max_scale) (round_to_c mode))
  in
  of_pod pod

(** Computes fixed-point quotient [a / b] rounded to [scale] fractional digits.
    @param scale Target fractional scale ([0..38], defaults to [10]).
    @param mode Rounding mode applied to remainder (defaults to {!Half_even}).
    @param a Dividend.
    @param b Divisor.
    @return Quotient or div-by-zero/overflow/inexact error. *)
let div ?(scale : int = 10) ?(mode : rounding_mode = Half_even) (a : t) (b : t) :
    (t, Error.t) result =
  let* pod =
    Error.lift_raw ~context:"Decimal.div"
      (Raw_ffi.ocaml_orm_dec_div (to_pod a) (to_pod b) (Int32.of_int scale)
         (round_to_c mode))
  in
  of_pod pod

(** Rescales [dec] to [DECIMAL(precision, scale)] under [mode].
    @param mode Rounding mode (defaults to {!Half_up}).
    @param precision Maximum total base-10 digits ([1..38]).
    @param scale Target fractional digits ([0..precision]).
    @param dec Source decimal value.
    @return Rescaled decimal or overflow/inexact/validation error. *)
let rescale ?(mode : rounding_mode = Half_up) ~(precision : int) ~(scale : int)
    (dec : t) : (t, Error.t) result =
  let* pod =
    Error.lift_raw ~context:"Decimal.rescale"
      (Raw_ffi.ocaml_orm_dec_rescale (to_pod dec) (Int32.of_int precision)
         (Int32.of_int scale) (round_to_c mode))
  in
  of_pod pod

(** Numerically compares two decimals (`-1`, `0`, or `1`).
    @param a Left decimal.
    @param b Right decimal.
    @return Comparison sign (`< 0`, `0`, or `> 0`) or error on NaN. *)
let compare (a : t) (b : t) : (int, Error.t) result =
  let+ c =
    Error.lift_raw ~context:"Decimal.compare"
      (Raw_ffi.ocaml_orm_dec_cmp (to_pod a) (to_pod b))
  in
  Int32.to_int c

(** Checks numeric equality of two decimals.
    @param a Left decimal.
    @param b Right decimal.
    @return [true] when numerically equal and valid. *)
let equal (a : t) (b : t) : bool =
  match compare a b with
  | Ok 0 -> true
  | Ok _ | Error _ -> false

(** Pretty-prints {!t} to [fmt].
    @param fmt Destination formatter.
    @param dec Decimal value.
    @return Unit after printing. *)
let pp (fmt : Format.formatter) (dec : t) : unit =
  match to_string dec with
  | Ok s -> Format.pp_print_string fmt s
  | Error _ -> Format.pp_print_string fmt "<NaN>"

(** Packs {!t} into COBOL [COMP-3] ([PACKED-DECIMAL]) bytes.
    @param signed [true] for [PIC S9], [false] for [PIC 9].
    @param int_digits Integer digit positions before implied [V].
    @param frac_digits Fractional digit positions after implied [V].
    @param dec Source decimal value.
    @return Packed BCD byte buffer or error. *)
let to_comp3 ?(signed : bool = true) ~(int_digits : int) ~(frac_digits : int)
    (dec : t) : (bytes, Error.t) result =
  Error.lift_raw ~context:"Decimal.to_comp3"
    (Raw_ffi.ocaml_orm_dec_to_comp3 (to_pod dec) (Int32.of_int int_digits)
       (Int32.of_int frac_digits)
       (if signed then 1l else 0l))

(** Unpacks COBOL [COMP-3] ([PACKED-DECIMAL]) bytes into {!t}.
    @param frac_digits Implied fractional digits after [V].
    @param buf Raw [COMP-3] byte buffer.
    @return Unpacked decimal or {!Error.Decimal_syntax}. *)
let of_comp3 ~(frac_digits : int) (buf : bytes) : (t, Error.t) result =
  let* pod =
    Error.lift_raw ~context:"Decimal.of_comp3"
      (Raw_ffi.ocaml_orm_dec_from_comp3 buf (Bytes.length buf)
         (Int32.of_int frac_digits))
  in
  of_pod pod

(** Packs {!t} into COBOL Zoned Decimal ([USAGE DISPLAY]) bytes in ASCII or EBCDIC.
    @param signed [true] for [PIC S9] (default [true]).
    @param sign_leading [true] for [SIGN IS LEADING] (default [false]).
    @param sign_separate [true] for [SEPARATE CHARACTER] (default [false]).
    @param ebcdic [true] for EBCDIC zone nybbles, [false] for ASCII (default [true]).
    @param int_digits Integer digit positions before [V].
    @param frac_digits Fractional digit positions after [V].
    @param dec Source decimal value.
    @return Zoned decimal byte buffer or error. *)
let to_zoned ?(signed : bool = true) ?(sign_leading : bool = false)
    ?(sign_separate : bool = false) ?(ebcdic : bool = true) ~(int_digits : int)
    ~(frac_digits : int) (dec : t) : (bytes, Error.t) result =
  Error.lift_raw ~context:"Decimal.to_zoned"
    (Raw_ffi.ocaml_orm_dec_to_zoned (to_pod dec) (Int32.of_int int_digits)
       (Int32.of_int frac_digits)
       (if signed then 1l else 0l)
       (if sign_leading then 1l else 0l)
       (if sign_separate then 1l else 0l)
       (if ebcdic then 1l else 0l))

(** Unpacks COBOL Zoned Decimal ([USAGE DISPLAY]) bytes into {!t}.
    @param signed [true] for [PIC S9] (default [true]).
    @param sign_leading [true] for [SIGN IS LEADING] (default [false]).
    @param sign_separate [true] for [SEPARATE CHARACTER] (default [false]).
    @param ebcdic [true] for EBCDIC zone nybbles, [false] for ASCII (default [true]).
    @param frac_digits Implied fractional digits after [V].
    @param buf Source zoned decimal bytes.
    @return Unpacked decimal or {!Error.Decimal_syntax}. *)
let of_zoned ?(signed : bool = true) ?(sign_leading : bool = false)
    ?(sign_separate : bool = false) ?(ebcdic : bool = true) ~(frac_digits : int)
    (buf : bytes) : (t, Error.t) result =
  let* pod =
    Error.lift_raw ~context:"Decimal.of_zoned"
      (Raw_ffi.ocaml_orm_dec_from_zoned buf (Bytes.length buf)
         (Int32.of_int frac_digits)
         (if signed then 1l else 0l)
         (if sign_leading then 1l else 0l)
         (if sign_separate then 1l else 0l)
         (if ebcdic then 1l else 0l))
  in
  of_pod pod

(** Encodes a 64-bit integer into a 2-, 4-, or 8-byte COBOL [COMP] or [COMP-5]
    binary buffer.
    @param big_endian [true] for mainframe [COMP], [false] for [COMP-5] (default [true]).
    @param byte_width Storage width in bytes ([2], [4], or [8]).
    @param value Signed 64-bit integer to encode.
    @return Encoded binary bytes or validation/overflow error. *)
let int64_to_comp ?(big_endian : bool = true) ~(byte_width : int)
    (value : int64) : (bytes, Error.t) result =
  Error.lift_raw ~context:"Decimal.int64_to_comp"
    (Raw_ffi.ocaml_orm_i64_to_comp value byte_width
       (if big_endian then 1l else 0l))

(** Decodes a 2-, 4-, or 8-byte COBOL [COMP] or [COMP-5] binary buffer into [int64].
    @param signed [true] for two's-complement signed, [false] for unsigned (default [true]).
    @param big_endian [true] for mainframe [COMP], [false] for [COMP-5] (default [true]).
    @param buf Source binary buffer of length 2, 4, or 8.
    @return Decoded 64-bit integer or validation/overflow error. *)
let int64_of_comp ?(signed : bool = true) ?(big_endian : bool = true)
    (buf : bytes) : (int64, Error.t) result =
  Error.lift_raw ~context:"Decimal.int64_of_comp"
    (Raw_ffi.ocaml_orm_i64_from_comp buf (Bytes.length buf)
       (if signed then 1l else 0l)
       (if big_endian then 1l else 0l))
