# Mainframe Decimal, EBCDIC & COBOL Copybooks (`docs/MAINFRAME_COPYBOOKS.md`)

`ocaml-orm` provides first-class z/OS and IBM i mainframe data interchange over `c-orm`'s ISO C89 numeric, codepage, and `.cpy` / Db2 `DCLGEN` engines:

1. **`Ocaml_orm.Decimal`** — Lossless 38-digit fixed-point decimal arithmetic plus COBOL `COMP-3` (`PACKED-DECIMAL`), Zoned Decimal (`USAGE DISPLAY`), and `COMP` / `COMP-5` binary integer codecs.
2. **`Ocaml_orm.Ebcdic`** — Pure table-driven `IBM037`, `IBM1047`, `IBM500`, and `IBM1140` single-byte transcoding, `PIC X(n)` justification/padding, and UTF-16BE/LE `GRAPHIC` (`CCSID 1200`) codecs.
3. **`Ocaml_orm.Copybook`** — COBOL `.cpy` & Db2 `DCLGEN` parser, level-`88` condition validator, dialect SQL DDL generator, binary wire packer/unpacker, and direct wire-to-SQL CRUD.
4. **`Ocaml_orm.Codegen` / `ocaml-orm` CLI** — Generates 100%-documented OCaml `.ml`/`.mli` record or OOP class modules and SQL DDL directly from `.cpy` files.

---

## 1. 38-Digit Fixed-Point `Decimal` & COBOL Numeric Wire Formats

`Decimal.t` stores an exact 128-bit unsigned unscaled mantissa (`int32 * int32 * int32 * int32`), fractional `scale` (`0..38`), and `sign` without IEEE-754 binary floating-point rounding drift.

### Rounding Modes (`Decimal.rounding_mode`)
- `Truncate` — Truncates toward zero (COBOL default when `ROUNDED` is omitted).
- `Half_up` — Rounds half away from zero (COBOL `ROUNDED`).
- `Half_even` — Banker's rounding (IEEE 754r / IBM Db2 `ROUND_HALF_EVEN`).
- `Error_if_inexact` — Fails with `Error.Decimal_inexact` if any non-zero digit would be discarded.

### `COMP-3`, Zoned Decimal & `COMP` Example

```ocaml
open Ocaml_orm
open Ocaml_orm.Result_syntax

let encode_cobol_fields () =
  let* amount = Decimal.of_string "-12345.67" in
  (* PIC S9(7)V99 COMP-3 -> 5 packed BCD bytes ending in 0xD sign nibble *)
  let* comp3 = Decimal.to_comp3 ~signed:true ~int_digits:7 ~frac_digits:2 amount in
  let* roundtrip = Decimal.of_comp3 ~frac_digits:2 comp3 in
  (* PIC S9(5)V99 USAGE DISPLAY in EBCDIC zone nibbles *)
  let* zoned =
    Decimal.to_zoned ~signed:true ~ebcdic:true ~int_digits:5 ~frac_digits:2 amount
  in
  (* PIC S9(9) COMP -> 4-byte big-endian binary integer *)
  let+ comp_bin = Decimal.int64_to_comp ~big_endian:true ~byte_width:4 900100L in
  (roundtrip, zoned, comp_bin)
```

---

## 2. `Ebcdic` Codepages, `PIC X(n)` Padding & UTF-16 `GRAPHIC`

Supported single-byte host CCSIDs:
- `Ebcdic.Ibm037` — US/Canada z/OS & IBM i CECP (`CCSID 37`)
- `Ebcdic.Ibm1047` — z/OS UNIX System Services Latin-1 (`CCSID 1047`)
- `Ebcdic.Ibm500` — International Latin-1 (`CCSID 500`)
- `Ebcdic.Ibm1140` — US/Canada with Euro sign `€` at `0x9F` (`CCSID 1140`)

```ocaml
open Ocaml_orm
open Ocaml_orm.Result_syntax

let format_customer_name name =
  (* Right-pads with 0x40 EBCDIC spaces to PIC X(20); rejects overflow with Error.Truncation *)
  let* field_bytes =
    Ebcdic.format_alpha ~allow_truncate:false ~justify_right:false ~width:20
      Ebcdic.Ibm1140 name
  in
  Ebcdic.extract_alpha ~trim_spaces:true ~width:20 Ebcdic.Ibm1140 field_bytes
```

For DBCS `PIC G(n)` / `PIC N(n) USAGE NATIONAL` columns, `Ebcdic.utf8_to_utf16be` and `Ebcdic.utf16be_to_utf8` (plus `le` variants) transcode UTF-8 to/from surrogate-validated UTF-16.

---

## 3. COBOL Copybook (`.cpy` & `DCLGEN`) Wire Packing & SQL CRUD

`Copybook.parse_string` and `Copybook.parse_file` accept both traditional fixed 80-column (`columns 8..72`) and `>>SOURCE FORMAT FREE` COBOL copybooks, flattening group items, `PIC` clauses, `USAGE` representations (`DISPLAY`, `COMP`, `COMP-3`, `COMP-5`, `COMP-1`, `COMP-2`, `DISPLAY-1`), and level-`88` condition values.

```ocaml
open Ocaml_orm
open Ocaml_orm.Result_syntax

let cpy_src =
  "       01  ACCT-REC.\n\
  \           05  ACCT-ID       PIC S9(9) COMP.\n\
  \           05  ACCT-STATUS   PIC X(1).\n\
  \               88  STATUS-OPEN   VALUE 'O'.\n\
  \               88  STATUS-CLOSED VALUE 'C'.\n\
  \           05  ACCT-BAL      PIC S9(13)V99 COMP-3.\n"

let process_wire_record db =
  protect
    ~acquire:(fun () -> Copybook.parse_string ~format:Copybook.Fixed cpy_src)
    ~release:Copybook.close
    (fun cpy ->
      let* ddl = Copybook.emit_ddl Dialect.Db2 cpy in
      let* () = Copybook.create_table cpy db in
      let row_json =
        "{\"acct_id\": 1001, \"acct_status\": \"O\", \"acct_bal\": \"75250.50\"}"
      in
      let* () = Copybook.validate_level88 cpy row_json in
      let* wire =
        Copybook.pack_wire ~encoding:(Copybook.Ebcdic Ebcdic.Ibm037) cpy row_json
      in
      let* () = Copybook.insert_wire cpy db wire in
      let+ fetched_wire = Copybook.find_wire_i32 cpy db 1001l in
      (ddl, fetched_wire))
```

---

## 4. Generating OCaml Models or SQL DDL from `.cpy` Files

```sh
# Emit strongly-typed OCaml 5.5 record + Schema.t + Repo.Make + Copybook wire helpers
ocaml-orm cpy-to-ocaml -i ACCTREC.cpy -o acct.ml --mli acct.mli --kind record

# Emit OOP entity class + Orm_class.repository subclass
ocaml-orm cpy-to-ocaml -i ACCTREC.cpy -o acct_oop.ml --mli acct_oop.mli --kind class

# Emit dialect SQL CREATE TABLE with DECIMAL(p,s) and level-88 CHECK constraints
ocaml-orm cpy-to-sql -i ACCTREC.cpy -o acct.sql --dialect postgres
```
