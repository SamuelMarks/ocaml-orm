(** Mainframe EBCDIC (`IBM037`, `IBM1047`, `IBM500`, `IBM1140`), fixed-width
    COBOL `PIC X`, and UTF-16 `GRAPHIC` character transcoders. *)

open Result_syntax

(** Supported IBM single-byte EBCDIC host codepages. *)
type codepage =
  | Ibm037  (** US/Canada z/OS & IBM i CECP (`CCSID 37`). *)
  | Ibm1047  (** z/OS UNIX System Services Open Systems Latin-1 (`CCSID 1047`). *)
  | Ibm500  (** International Latin-1 (`CCSID 500`). *)
  | Ibm1140  (** US/Canada Euro-enabled (`CCSID 1140`, `0x9F` = `€`). *)

(** Converts {!codepage} to the underlying C `ocaml_orm_codepage_t` integer constant.
    @param cp Host EBCDIC codepage.
    @return Integer C enum constant. *)
let to_c : codepage -> int = function
  | Ibm037 -> Raw_ffi.Ocaml_orm_codepage.ocaml_orm_cp_ibm037
  | Ibm1047 -> Raw_ffi.Ocaml_orm_codepage.ocaml_orm_cp_ibm1047
  | Ibm500 -> Raw_ffi.Ocaml_orm_codepage.ocaml_orm_cp_ibm500
  | Ibm1140 -> Raw_ffi.Ocaml_orm_codepage.ocaml_orm_cp_ibm1140

(** Transcodes single-byte EBCDIC [src] bytes in [cp] into a UTF-8 string.
    @param cp Source EBCDIC codepage.
    @param src Raw EBCDIC byte buffer.
    @return Decoded UTF-8 string or {!Error.Codepage}. *)
let to_utf8 (cp : codepage) (src : bytes) : (string, Error.t) result =
  Error.lift_raw ~context:"Ebcdic.to_utf8"
    (Raw_ffi.ocaml_orm_ebcdic_to_utf8 (to_c cp) src (Bytes.length src))

(** Transcodes a UTF-8 string into single-byte EBCDIC bytes in [cp].
    @param cp Target EBCDIC codepage.
    @param str Source UTF-8 text.
    @return Encoded EBCDIC byte buffer or {!Error.Codepage}. *)
let of_utf8 (cp : codepage) (str : string) : (bytes, Error.t) result =
  Error.lift_raw ~context:"Ebcdic.of_utf8"
    (Raw_ffi.ocaml_orm_utf8_to_ebcdic (to_c cp) str (String.length str))

(** Formats a UTF-8 string into a fixed-width space-padded COBOL `PIC X(width)`
    field (`0x40` EBCDIC space pad).
    @param allow_truncate When [true], truncates excess characters instead of returning {!Error.Truncation} (default [false]).
    @param justify_right When [true], left-pads (`JUSTIFIED RIGHT`) instead of right-padding (default [false]).
    @param width Fixed byte width (`>= 1`).
    @param cp Target EBCDIC codepage.
    @param str Source UTF-8 text.
    @return Fixed-width `width`-byte EBCDIC buffer or error. *)
let format_alpha ?(allow_truncate : bool = false)
    ?(justify_right : bool = false) ~(width : int) (cp : codepage)
    (str : string) : (bytes, Error.t) result =
  let* () =
    guard (width > 0) Error.Validation "Ebcdic.format_alpha: width must be >= 1"
  in
  Error.lift_raw ~context:"Ebcdic.format_alpha"
    (Raw_ffi.ocaml_orm_format_alpha str width (to_c cp)
       (if allow_truncate then 1l else 0l)
       (if justify_right then 1l else 0l))

(** Extracts a fixed-width COBOL `PIC X(width)` EBCDIC field into UTF-8.
    @param trim_spaces When [true] (default), strips trailing padding spaces.
    @param width Fixed byte width to decode (`<= Bytes.length buf`).
    @param cp Source EBCDIC codepage.
    @param buf Raw EBCDIC byte buffer.
    @return Decoded UTF-8 string or error. *)
let extract_alpha ?(trim_spaces : bool = true) ~(width : int) (cp : codepage)
    (buf : bytes) : (string, Error.t) result =
  let* () =
    guard
      (width > 0 && width <= Bytes.length buf)
      Error.Buffer_too_small
      "Ebcdic.extract_alpha: width exceeds buffer length or is <= 0"
  in
  Error.lift_raw ~context:"Ebcdic.extract_alpha"
    (Raw_ffi.ocaml_orm_extract_alpha buf width (to_c cp)
       (if trim_spaces then 1l else 0l))

(** Encodes UTF-8 text into big-endian UTF-16BE (`GRAPHIC` `CCSID 1200`) bytes.
    @param str Source UTF-8 text.
    @return Big-endian UTF-16 byte buffer or {!Error.Codepage}. *)
let utf8_to_utf16be (str : string) : (bytes, Error.t) result =
  Error.lift_raw ~context:"Ebcdic.utf8_to_utf16be"
    (Raw_ffi.ocaml_orm_utf8_to_utf16 str (String.length str) 1l)

(** Encodes UTF-8 text into little-endian UTF-16LE bytes.
    @param str Source UTF-8 text.
    @return Little-endian UTF-16 byte buffer or {!Error.Codepage}. *)
let utf8_to_utf16le (str : string) : (bytes, Error.t) result =
  Error.lift_raw ~context:"Ebcdic.utf8_to_utf16le"
    (Raw_ffi.ocaml_orm_utf8_to_utf16 str (String.length str) 0l)

(** Decodes big-endian UTF-16BE (`GRAPHIC` `CCSID 1200`) bytes into UTF-8.
    @param buf Big-endian UTF-16 byte buffer (even byte length).
    @return Decoded UTF-8 string or {!Error.Codepage}. *)
let utf16be_to_utf8 (buf : bytes) : (string, Error.t) result =
  Error.lift_raw ~context:"Ebcdic.utf16be_to_utf8"
    (Raw_ffi.ocaml_orm_utf16_to_utf8 buf (Bytes.length buf) 1l)

(** Decodes little-endian UTF-16LE bytes into UTF-8.
    @param buf Little-endian UTF-16 byte buffer (even byte length).
    @return Decoded UTF-8 string or {!Error.Codepage}. *)
let utf16le_to_utf8 (buf : bytes) : (string, Error.t) result =
  Error.lift_raw ~context:"Ebcdic.utf16le_to_utf8"
    (Raw_ffi.ocaml_orm_utf16_to_utf8 buf (Bytes.length buf) 0l)
