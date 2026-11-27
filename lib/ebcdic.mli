(** Mainframe EBCDIC (`IBM037`, `IBM1047`, `IBM500`, `IBM1140`), fixed-width
    COBOL `PIC X`, and UTF-16 `GRAPHIC` character transcoders. *)

(** Supported IBM single-byte EBCDIC host codepages. *)
type codepage =
  | Ibm037  (** US/Canada z/OS & IBM i CECP (`CCSID 37`). *)
  | Ibm1047  (** z/OS UNIX System Services Open Systems Latin-1 (`CCSID 1047`). *)
  | Ibm500  (** International Latin-1 (`CCSID 500`). *)
  | Ibm1140  (** US/Canada Euro-enabled (`CCSID 1140`, `0x9F` = `€`). *)

(** Converts {!codepage} to the underlying C `ocaml_orm_codepage_t` integer constant.
    @param cp Host EBCDIC codepage.
    @return Integer C enum constant. *)
val to_c : codepage -> int

(** Transcodes single-byte EBCDIC [src] bytes in [cp] into a UTF-8 string.
    @param cp Source EBCDIC codepage.
    @param src Raw EBCDIC byte buffer.
    @return Decoded UTF-8 string or {!Error.Codepage}. *)
val to_utf8 : codepage -> bytes -> (string, Error.t) result

(** Transcodes a UTF-8 string into single-byte EBCDIC bytes in [cp].
    @param cp Target EBCDIC codepage.
    @param str Source UTF-8 text.
    @return Encoded EBCDIC byte buffer or {!Error.Codepage}. *)
val of_utf8 : codepage -> string -> (bytes, Error.t) result

(** Formats a UTF-8 string into a fixed-width space-padded COBOL `PIC X(width)`
    field (`0x40` EBCDIC space pad).
    @param allow_truncate When [true], truncates excess characters instead of returning {!Error.Truncation} (default [false]).
    @param justify_right When [true], left-pads (`JUSTIFIED RIGHT`) instead of right-padding (default [false]).
    @param width Fixed byte width (`>= 1`).
    @param cp Target EBCDIC codepage.
    @param str Source UTF-8 text.
    @return Fixed-width `width`-byte EBCDIC buffer or error. *)
val format_alpha :
  ?allow_truncate:bool ->
  ?justify_right:bool ->
  width:int ->
  codepage ->
  string ->
  (bytes, Error.t) result

(** Extracts a fixed-width COBOL `PIC X(width)` EBCDIC field into UTF-8.
    @param trim_spaces When [true] (default), strips trailing padding spaces.
    @param width Fixed byte width to decode (`<= Bytes.length buf`).
    @param cp Source EBCDIC codepage.
    @param buf Raw EBCDIC byte buffer.
    @return Decoded UTF-8 string or error. *)
val extract_alpha :
  ?trim_spaces:bool ->
  width:int ->
  codepage ->
  bytes ->
  (string, Error.t) result

(** Encodes UTF-8 text into big-endian UTF-16BE (`GRAPHIC` `CCSID 1200`) bytes.
    @param str Source UTF-8 text.
    @return Big-endian UTF-16 byte buffer or {!Error.Codepage}. *)
val utf8_to_utf16be : string -> (bytes, Error.t) result

(** Encodes UTF-8 text into little-endian UTF-16LE bytes.
    @param str Source UTF-8 text.
    @return Little-endian UTF-16 byte buffer or {!Error.Codepage}. *)
val utf8_to_utf16le : string -> (bytes, Error.t) result

(** Decodes big-endian UTF-16BE (`GRAPHIC` `CCSID 1200`) bytes into UTF-8.
    @param buf Big-endian UTF-16 byte buffer (even byte length).
    @return Decoded UTF-8 string or {!Error.Codepage}. *)
val utf16be_to_utf8 : bytes -> (string, Error.t) result

(** Decodes little-endian UTF-16LE bytes into UTF-8.
    @param buf Little-endian UTF-16 byte buffer (even byte length).
    @return Decoded UTF-8 string or {!Error.Codepage}. *)
val utf16le_to_utf8 : bytes -> (string, Error.t) result
