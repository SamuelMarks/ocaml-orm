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
let bigbytes_of_bytes (b : bytes) : bigbytes =
  let n = Bytes.length b in
  let ba = Bigarray.Array1.create Bigarray.int8_unsigned Bigarray.c_layout n in
  for i = 0 to n - 1 do
    Bigarray.Array1.unsafe_set ba i (Char.code (Bytes.unsafe_get b i))
  done;
  ba

(** Copies a {!bigbytes} buffer into managed OCaml [bytes].
    @param ba Source C-layout {!bigbytes}.
    @return Copied [bytes]. *)
let bytes_of_bigbytes (ba : bigbytes) : bytes =
  let n = Bigarray.Array1.dim ba in
  let b = Bytes.create n in
  for i = 0 to n - 1 do
    Bytes.unsafe_set b i (Char.chr (Bigarray.Array1.unsafe_get ba i))
  done;
  b

(** Allocates and populates a {!bigbytes} buffer from a [string].
    @param s Source string bytes.
    @return Newly allocated C-layout {!bigbytes}. *)
let bigbytes_of_string (s : string) : bigbytes =
  bigbytes_of_bytes (Bytes.of_string s)

(** Copies a {!bigbytes} buffer into an immutable OCaml [string].
    @param ba Source C-layout {!bigbytes}.
    @return Copied [string]. *)
let string_of_bigbytes (ba : bigbytes) : string =
  Bytes.unsafe_to_string (bytes_of_bigbytes ba)

(** Returns a human-readable SQL type label for [v].
    @param v Tagged SQL value.
    @return Lowercase type name. *)
let type_name (v : t) : string =
  match v with
  | Null -> "null"
  | Bool _ -> "bool"
  | Int32 _ -> "int32"
  | Int64 _ -> "int64"
  | Float _ -> "float"
  | Text _ -> "text"
  | Blob _ -> "blob"
  | Bigblob _ -> "bigblob"
  | Decimal _ -> "decimal"

(** Total value equality over {!t}.
    @param a Left value.
    @param b Right value.
    @return [true] when equal. *)
let equal (a : t) (b : t) : bool =
  match (a, b) with
  | Null, Null -> true
  | Bool x, Bool y -> Bool.equal x y
  | Int32 x, Int32 y -> Int32.equal x y
  | Int64 x, Int64 y -> Int64.equal x y
  | Float x, Float y -> Float.equal x y
  | Text x, Text y -> String.equal x y
  | Blob x, Blob y -> Bytes.equal x y
  | Bigblob x, Bigblob y ->
      Bytes.equal (bytes_of_bigbytes x) (bytes_of_bigbytes y)
  | Blob x, Bigblob y -> Bytes.equal x (bytes_of_bigbytes y)
  | Bigblob x, Blob y -> Bytes.equal (bytes_of_bigbytes x) y
  | Decimal x, Decimal y -> Decimal.equal x y
  | _ -> false

(** Pretty-prints a tagged SQL {!t} value.
    @param fmt Destination formatter.
    @param v Value to print.
    @return Unit after printing. *)
let pp (fmt : Format.formatter) (v : t) : unit =
  match v with
  | Null -> Format.pp_print_string fmt "NULL"
  | Bool b -> Format.pp_print_string fmt (if b then "TRUE" else "FALSE")
  | Int32 i -> Format.pp_print_string fmt (Int32.to_string i)
  | Int64 i -> Format.pp_print_string fmt (Int64.to_string i)
  | Float f -> Format.pp_print_string fmt (Float.to_string f)
  | Text s -> Format.fprintf fmt "%S" s
  | Blob b -> Format.fprintf fmt "<blob:%d>" (Bytes.length b)
  | Bigblob ba -> Format.fprintf fmt "<bigblob:%d>" (Bigarray.Array1.dim ba)
  | Decimal d -> Decimal.pp fmt d
