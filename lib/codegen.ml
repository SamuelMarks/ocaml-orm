(** Strongly-typed OCaml 5.5 `.ml` and `.mli` source code generator from SQL
    `CREATE TABLE` DDL and mainframe COBOL `.cpy` Copybooks. *)

open Result_syntax

(** Output representation style for generated OCaml domain models. *)
type flavor = [ `Record | `Class ]

(** Normalized column intermediate representation shared by SQL and Copybook emitters. *)
type ir_col = {
  sql_name : string;  (** Original SQL or Copybook column name. *)
  ml_name : string;  (** Sanitized lowercase OCaml identifier. *)
  base_kind : string;  (** Canonical scalar tag (`INT32`, `INT64`, `FLOAT64`, `DECIMAL`, `BOOL`, `BLOB`, `TEXT`). *)
  is_pk : bool;  (** Primary key flag. *)
  is_identity : bool;  (** Auto-increment / identity flag. *)
  is_nullable : bool;  (** Nullable flag (forced [false] on PKs). *)
  precision : int;  (** Decimal precision (`1..38`). *)
  scale : int;  (** Decimal scale (`0..38`). *)
}

(** Normalized table intermediate representation. *)
type ir_table = {
  sql_table : string;  (** Original SQL table name. *)
  mod_uid : string;  (** Capitalized OCaml module name. *)
  cols : ir_col list;  (** Non-empty ordered column list. *)
}

(** OCaml 5.5 reserved keywords requiring a trailing `_` suffix when used as identifiers. *)
let reserved_words : string list =
  [
    "and"; "as"; "assert"; "asr"; "begin"; "class"; "constraint"; "do"; "done";
    "downto"; "else"; "end"; "exception"; "external"; "false"; "for"; "fun";
    "function"; "functor"; "if"; "in"; "include"; "inherit"; "initializer";
    "land"; "lazy"; "let"; "lor"; "lsl"; "lsr"; "lxor"; "match"; "method";
    "mod"; "module"; "mutable"; "new"; "nonrec"; "object"; "of"; "open"; "or";
    "private"; "rec"; "sig"; "struct"; "then"; "to"; "true"; "try"; "type";
    "val"; "virtual"; "when"; "while"; "with"; "effect";
  ]

(** Sanitizes an arbitrary SQL/COBOL identifier into a lowercase OCaml `lident`.
    @param raw Raw SQL or COBOL identifier.
    @return Valid lowercase OCaml identifier. *)
let sanitize_lident (raw : string) : string =
  let buf = Buffer.create (String.length raw + 4) in
  String.iter
    (fun c ->
      if (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c = '_' then
        Buffer.add_char buf c
      else if c >= 'A' && c <= 'Z' then
        Buffer.add_char buf (Char.lowercase_ascii c)
      else Buffer.add_char buf '_')
    raw;
  let s0 = Buffer.contents buf in
  let s1 =
    if String.length s0 = 0 then "col_field"
    else if s0.[0] >= '0' && s0.[0] <= '9' then "f_" ^ s0
    else if s0.[0] = '_' then "f" ^ s0
    else s0
  in
  if List.exists (String.equal s1) reserved_words then s1 ^ "_" else s1

(** Sanitizes an arbitrary SQL/COBOL table name into an uppercase OCaml `Uident`.
    @param raw Raw table identifier.
    @return Valid capitalized OCaml module identifier. *)
let sanitize_uident (raw : string) : string =
  let lid = sanitize_lident raw in
  let first = Char.uppercase_ascii lid.[0] in
  String.make 1 first ^ String.sub lid 1 (String.length lid - 1)

(** Escapes characters that could unbalance OCaml doc comments.
    @param s Raw SQL or COBOL identifier shown in documentation.
    @return Comment-safe string with double-quotes and asterisks sanitized. *)
let escape_doc (s : string) : string =
  String.map (fun c -> if c = '"' then '\'' else if c = '*' then '+' else c) s

(** Minimal JSON value representation for parsing `ocaml_orm_sql_parse_ddl_json`. *)
type jval =
  | JObj of (string * jval) list  (** JSON object key-value pairs. *)
  | JArr of jval list  (** JSON array elements. *)
  | JStr of string  (** JSON string value. *)
  | JInt of int  (** JSON integer value. *)
  | JBool of bool  (** JSON boolean literal. *)

(** Advances [pos] past ASCII whitespace in [s].
    @param s Source JSON text.
    @param pos Current byte index.
    @return Next non-whitespace byte index. *)
let rec skip_ws (s : string) (pos : int) : int =
  if pos < String.length s then
    match s.[pos] with
    | ' ' | '\t' | '\r' | '\n' -> skip_ws s (pos + 1)
    | _ -> pos
  else pos

(** Parses a JSON quoted string starting immediately after the opening `'"'`.
    @param s Source JSON text.
    @param pos Byte index after opening quote.
    @return `(decoded_string, next_pos)` or error. *)
let parse_jstr (s : string) (pos : int) : (string * int, Error.t) result =
  let buf = Buffer.create 32 in
  let len = String.length s in
  let rec loop i =
    if i >= len then fail Error.Sql_parse "Unterminated JSON string in DDL metadata"
    else
      match s.[i] with
      | '"' -> Ok (Buffer.contents buf, i + 1)
      | '\\' when i + 1 < len ->
          Buffer.add_char buf s.[i + 1];
          loop (i + 2)
      | c ->
          Buffer.add_char buf c;
          loop (i + 1)
  in
  loop pos

(** Parses a single JSON value from [s] at [pos0].
    @param s Source JSON text.
    @param pos0 Starting byte index.
    @return `(jval, next_pos)` or error. *)
let rec parse_jval (s : string) (pos0 : int) : (jval * int, Error.t) result =
  let pos = skip_ws s pos0 in
  let len = String.length s in
  if pos >= len then fail Error.Sql_parse "Unexpected end of DDL metadata JSON"
  else
    match s.[pos] with
    | '"' ->
        let+ str, next_p = parse_jstr s (pos + 1) in
        (JStr str, next_p)
    | 't' when pos + 4 <= len && String.sub s pos 4 = "true" ->
        Ok (JBool true, pos + 4)
    | 'f' when pos + 5 <= len && String.sub s pos 5 = "false" ->
        Ok (JBool false, pos + 5)
    | '[' -> parse_jarr s (pos + 1) []
    | '{' -> parse_jobj s (pos + 1) []
    | c when (c >= '0' && c <= '9') || c = '-' ->
        let rec scan_num i =
          if i < len && s.[i] >= '0' && s.[i] <= '9' then scan_num (i + 1)
          else i
        in
        let p2 = scan_num (pos + 1) in
        let num_s = String.sub s pos (p2 - pos) in
        let n = match int_of_string_opt num_s with Some v -> v | None -> 0 in
        Ok (JInt n, p2)
    | _ -> fail Error.Sql_parse "Invalid token in DDL metadata JSON"

(** Parses a JSON array body after `'['`.
    @param s Source JSON text.
    @param pos0 Current byte index.
    @param acc Reversed element accumulator.
    @return `(JArr items, next_pos)` or error. *)
and parse_jarr (s : string) (pos0 : int) (acc : jval list) :
    (jval * int, Error.t) result =
  let pos = skip_ws s pos0 in
  if pos < String.length s && s.[pos] = ']' then
    Ok (JArr (List.rev acc), pos + 1)
  else
    let* item, p1 = parse_jval s pos in
    let p2 = skip_ws s p1 in
    if p2 < String.length s && s.[p2] = ',' then
      parse_jarr s (p2 + 1) (item :: acc)
    else if p2 < String.length s && s.[p2] = ']' then
      Ok (JArr (List.rev (item :: acc)), p2 + 1)
    else fail Error.Sql_parse "Expected ',' or ']' in DDL JSON array"

(** Parses a JSON object body after `'{'`.
    @param s Source JSON text.
    @param pos0 Current byte index.
    @param acc Reversed field accumulator.
    @return `(JObj fields, next_pos)` or error. *)
and parse_jobj (s : string) (pos0 : int) (acc : (string * jval) list) :
    (jval * int, Error.t) result =
  let pos = skip_ws s pos0 in
  if pos < String.length s && s.[pos] = '}' then
    Ok (JObj (List.rev acc), pos + 1)
  else if pos < String.length s && s.[pos] = '"' then
    let* key, p1 = parse_jstr s (pos + 1) in
    let p2 = skip_ws s p1 in
    if p2 >= String.length s || s.[p2] <> ':' then
      fail Error.Sql_parse "Expected ':' in DDL JSON object"
    else
      let* v, p3 = parse_jval s (p2 + 1) in
      let p4 = skip_ws s p3 in
      if p4 < String.length s && s.[p4] = ',' then
        parse_jobj s (p4 + 1) ((key, v) :: acc)
      else if p4 < String.length s && s.[p4] = '}' then
        Ok (JObj (List.rev ((key, v) :: acc)), p4 + 1)
      else fail Error.Sql_parse "Expected ',' or '}' in DDL JSON object"
  else fail Error.Sql_parse "Expected string key in DDL JSON object"

(** Looks up a string property with default [def] in [fields].
    @param def Fallback string.
    @param key Property name.
    @param fields Association list.
    @return Property string. *)
let jobj_str ~(def : string) (key : string) (fields : (string * jval) list) :
    string =
  match List.assoc_opt key fields with Some (JStr s) -> s | _ -> def

(** Looks up a boolean property with default [def] in [fields].
    @param def Fallback boolean.
    @param key Property name.
    @param fields Association list.
    @return Property boolean. *)
let jobj_bool ~(def : bool) (key : string) (fields : (string * jval) list) :
    bool =
  match List.assoc_opt key fields with Some (JBool b) -> b | _ -> def

(** Looks up an integer property with default [def] in [fields].
    @param def Fallback integer.
    @param key Property name.
    @param fields Association list.
    @return Property integer. *)
let jobj_int ~(def : int) (key : string) (fields : (string * jval) list) : int =
  match List.assoc_opt key fields with Some (JInt n) -> n | _ -> def

(** Converts parsed JSON DDL tables into {!ir_table} descriptors.
    @param json_str Raw JSON string from `ocaml_orm_sql_parse_ddl_json`.
    @return Non-empty list of {!ir_table} descriptors or error. *)
let ir_tables_of_ddl_json (json_str : string) : (ir_table list, Error.t) result =
  let* root, _ = parse_jval json_str 0 in
  match root with
  | JArr tbl_nodes when tbl_nodes <> [] ->
      map_list
        (fun node ->
          match node with
          | JObj tf -> (
              let sql_table = jobj_str ~def:"model" "table" tf in
              match List.assoc_opt "columns" tf with
              | Some (JArr col_nodes) when col_nodes <> [] ->
                  let+ cols =
                    map_list
                      (fun cn ->
                        match cn with
                        | JObj cf ->
                            let sql_name = jobj_str ~def:"col" "name" cf in
                            let is_pk = jobj_bool ~def:false "pk" cf in
                            let raw_p = jobj_int ~def:18 "precision" cf in
                            let p = if raw_p > 0 then raw_p else 18 in
                            let sc = jobj_int ~def:0 "scale" cf in
                            Ok
                              {
                                sql_name;
                                ml_name = sanitize_lident sql_name;
                                base_kind = jobj_str ~def:"TEXT" "type" cf;
                                is_pk;
                                is_identity = jobj_bool ~def:false "identity" cf;
                                is_nullable =
                                  (if is_pk then false
                                   else jobj_bool ~def:true "nullable" cf);
                                precision = p;
                                scale = sc;
                              }
                        | _ -> fail Error.Sql_parse "Invalid column JSON node")
                      col_nodes
                  in
                  { sql_table; mod_uid = sanitize_uident sql_table; cols }
              | _ -> fail Error.Sql_parse "Table has no columns in DDL JSON")
          | _ -> fail Error.Sql_parse "Invalid table JSON node")
        tbl_nodes
  | _ -> fail Error.Sql_parse "Expected non-empty table array in DDL JSON"

(** Maps an {!ir_col} to `(ocaml_type_str, default_expr_str, schema_col_type_expr)`.
    @param c Column IR descriptor.
    @return 3-tuple of OCaml type, prototype default expression, and `Ocaml_orm.Schema` GADT expression. *)
let col_ocaml_fragments (c : ir_col) : string * string * string =
  let base_ty, base_def, base_schema =
    match c.base_kind with
    | "BOOL" -> ("bool", "false", "Ocaml_orm.Schema.Bool")
    | "INT32" -> ("int32", "0l", "Ocaml_orm.Schema.Int32")
    | "INT64" -> ("int64", "0L", "Ocaml_orm.Schema.Int64")
    | "FLOAT64" -> ("float", "0.0", "Ocaml_orm.Schema.Float")
    | "BLOB" -> ("bytes", "Bytes.empty", "Ocaml_orm.Schema.Blob")
    | "DECIMAL" ->
        ( "Ocaml_orm.Decimal.t",
          "Ocaml_orm.Decimal.zero",
          Printf.sprintf "Ocaml_orm.Schema.Decimal { precision = %d; scale = %d }"
            c.precision c.scale )
    | _ -> ("string", "\"\"", "Ocaml_orm.Schema.Text")
  in
  if c.is_nullable then
    ( base_ty ^ " option",
      "None",
      "Ocaml_orm.Schema.Nullable (" ^ base_schema ^ ")" )
  else (base_ty, base_def, base_schema)

(** Chooses the primary-key strategy `(pk_ml_type, schema_pk_step_opt)` for [cols].
    @param getter_fn Function formatting `get` expression for column [ml_name].
    @param setter_fn Function formatting `set` expression for column [ml_name].
    @param cols Ordered table columns.
    @return `(pk_type_str, single_pk_col_opt)` where `single_pk_col_opt` carries `(col, pk_builder_call)` when supported. *)
let resolve_pk_plan ~(getter_fn : string -> string)
    ~(setter_fn : string -> string) (cols : ir_col list) :
    string * (ir_col * string) option =
  let pks = List.filter (fun c -> c.is_pk) cols in
  match pks with
  | [ pk ] when pk.base_kind = "INT32" ->
      let fn_name =
        if pk.is_identity then "Ocaml_orm.Schema.auto_primary_key"
        else "Ocaml_orm.Schema.primary_key_i32"
      in
      let call =
        Printf.sprintf "%s %S ~get:%s ~set:%s" fn_name pk.sql_name
          (getter_fn pk.ml_name) (setter_fn pk.ml_name)
      in
      ("int32", Some (pk, call))
  | [ pk ] when pk.base_kind = "TEXT" ->
      let call =
        Printf.sprintf "Ocaml_orm.Schema.primary_key_text %S ~get:%s ~set:%s"
          pk.sql_name (getter_fn pk.ml_name) (setter_fn pk.ml_name)
      in
      ("string", Some (pk, call))
  | [ pk ] when pk.base_kind = "DECIMAL" ->
      let call =
        Printf.sprintf
          "Ocaml_orm.Schema.primary_key_decimal ~precision:%d ~scale:%d %S ~get:%s ~set:%s"
          pk.precision pk.scale pk.sql_name (getter_fn pk.ml_name)
          (setter_fn pk.ml_name)
      in
      ("Ocaml_orm.Decimal.t", Some (pk, call))
  | _ -> ("unit", None)

(** Renders one table module in `` `Record `` or `` `Class `` flavor into `(ml_block, mli_block)`.
    @param flavor Output style.
    @param multi When [true], wraps inside `module <Mod_uid> = struct ... end`.
    @param tbl Normalized table IR.
    @return `(ml_fragment, mli_fragment)`. *)
let emit_table_pair ~(flavor : flavor) ~(multi : bool) (tbl : ir_table) :
    string * string =
  let b_ml = Buffer.create 2048 in
  let b_mli = Buffer.create 2048 in
  let ind = if multi then "  " else "" in
  let tbl_doc = escape_doc tbl.sql_table in
  if multi then (
    Buffer.add_string b_ml
      (Printf.sprintf
         "(** Generated ORM model for SQL table `%s`. *)\nmodule %s = struct\n"
         tbl_doc tbl.mod_uid);
    Buffer.add_string b_mli
      (Printf.sprintf
         "(** Generated ORM model signature for SQL table `%s`. *)\nmodule %s : sig\n"
         tbl_doc tbl.mod_uid));

  (match flavor with
  | `Record ->
      let getter m = Printf.sprintf "(fun (r : t) -> r.%s)" m in
      let setter m =
        if List.length tbl.cols = 1 then
          Printf.sprintf "(fun (_r : t) v -> { %s = v })" m
        else Printf.sprintf "(fun (r : t) v -> { r with %s = v })" m
      in
      let pk_ty, pk_step =
        resolve_pk_plan ~getter_fn:getter ~setter_fn:setter tbl.cols
      in
      Buffer.add_string b_ml
        (Printf.sprintf "%s(** Domain record for table `%s`. *)\n%stype t = {\n"
           ind tbl_doc ind);
      Buffer.add_string b_mli
        (Printf.sprintf "%s(** Domain record for table `%s`. *)\n%stype t = {\n"
           ind tbl_doc ind);
      List.iter
        (fun c ->
          let ty_s, _, _ = col_ocaml_fragments c in
          let line =
            Printf.sprintf "%s  %s : %s;  (** Column `%s`. *)\n" ind c.ml_name
              ty_s (escape_doc c.sql_name)
          in
          Buffer.add_string b_ml line;
          Buffer.add_string b_mli line)
        tbl.cols;
      Buffer.add_string b_ml (Printf.sprintf "%s}\n\n" ind);
      Buffer.add_string b_mli (Printf.sprintf "%s}\n\n" ind);

      Buffer.add_string b_ml
        (Printf.sprintf "%s(** Primary key type for {!t}. *)\n%stype pk = %s\n\n"
           ind ind pk_ty);
      Buffer.add_string b_mli
        (Printf.sprintf "%s(** Primary key type for {!t}. *)\n%stype pk = %s\n\n"
           ind ind pk_ty);

      Buffer.add_string b_ml
        (Printf.sprintf "%s(** Default prototype record for {!t}. *)\n%slet empty : t = {\n"
           ind ind);
      List.iter
        (fun c ->
          let _, def_s, _ = col_ocaml_fragments c in
          Buffer.add_string b_ml
            (Printf.sprintf "%s  %s = %s;\n" ind c.ml_name def_s))
        tbl.cols;
      Buffer.add_string b_ml (Printf.sprintf "%s}\n\n" ind);
      Buffer.add_string b_mli
        (Printf.sprintf "%s(** Default prototype record for {!t}. *)\n%sval empty : t\n\n"
           ind ind);

      Buffer.add_string b_ml
        (Printf.sprintf
           "%s(** Builds and seals the table schema descriptor for `%s`.\n%s    @param () Unit argument.\n%s    @return Sealed `(t, pk) Ocaml_orm.Schema.t` or error. *)\n%slet build_schema () : ((t, pk) Ocaml_orm.Schema.t, Ocaml_orm.Error.t) result =\n%s  Ocaml_orm.Schema.table ~empty %S\n"
           ind tbl_doc ind ind ind ind tbl.sql_table);
      (match pk_step with
      | Some (pk_c, pk_call) ->
          Buffer.add_string b_ml (Printf.sprintf "%s  |> %s\n" ind pk_call);
          List.iter
            (fun c ->
              if not (String.equal c.ml_name pk_c.ml_name) then
                let _, _, sch_s = col_ocaml_fragments c in
                Buffer.add_string b_ml
                  (Printf.sprintf
                     "%s  |> Ocaml_orm.Schema.column (Ocaml_orm.Schema.col %S (%s) ~get:%s ~set:%s)\n"
                     ind c.sql_name sch_s (getter c.ml_name) (setter c.ml_name)))
            tbl.cols
      | None ->
          List.iter
            (fun c ->
              let _, _, sch_s = col_ocaml_fragments c in
              Buffer.add_string b_ml
                (Printf.sprintf
                   "%s  |> Ocaml_orm.Schema.column (Ocaml_orm.Schema.col %S (%s) ~get:%s ~set:%s)\n"
                   ind c.sql_name sch_s (getter c.ml_name) (setter c.ml_name)))
            tbl.cols);
      Buffer.add_string b_ml
        (Printf.sprintf "%s  |> Ocaml_orm.Schema.seal\n\n" ind);
      Buffer.add_string b_mli
        (Printf.sprintf
           "%s(** Builds and seals the table schema descriptor for `%s`.\n%s    @param () Unit argument.\n%s    @return Sealed `(t, pk) Ocaml_orm.Schema.t` or error. *)\n%sval build_schema : unit -> ((t, pk) Ocaml_orm.Schema.t, Ocaml_orm.Error.t) result\n\n"
           ind tbl_doc ind ind ind);

      Buffer.add_string b_ml
        (Printf.sprintf
           "%s(** Functor instantiating a typed {!Ocaml_orm.Repo.S} repository given a sealed schema. *)\n%smodule Make_repo (S : sig\n%s  (** Sealed table schema. *)\n%s  val schema : (t, pk) Ocaml_orm.Schema.t\n%send) : Ocaml_orm.Repo.S with type record = t and type pk = pk =\n%s  Ocaml_orm.Repo.Make (struct\n%s    (** Domain record type. *)\n%s    type nonrec t = t\n\n%s    (** Primary key type. *)\n%s    type nonrec pk = pk\n\n%s    (** Sealed schema value. *)\n%s    let schema = S.schema\n%s  end)\n"
           ind ind ind ind ind ind ind ind ind ind ind ind ind);
      Buffer.add_string b_mli
        (Printf.sprintf
           "%s(** Functor instantiating a typed {!Ocaml_orm.Repo.S} repository given a sealed schema. *)\n%smodule Make_repo (_ : sig\n%s  (** Sealed table schema. *)\n%s  val schema : (t, pk) Ocaml_orm.Schema.t\n%send) : Ocaml_orm.Repo.S with type record = t and type pk = pk\n"
           ind ind ind ind ind)
  | `Class ->
      let getter m = Printf.sprintf "(fun (o : t) -> o#%s)" m in
      let setter m = Printf.sprintf "(fun (o : t) v -> o#with_%s v)" m in
      let pk_ty, pk_step =
        resolve_pk_plan ~getter_fn:getter ~setter_fn:setter tbl.cols
      in
      (* Emit class type entity_ops in both .ml and .mli *)
      let emit_ct buf =
        Buffer.add_string buf
          (Printf.sprintf
             "%s(** Object interface representing one `%s` entity row. *)\n%sclass type entity_ops = object\n"
             ind tbl_doc ind);
        List.iter
          (fun c ->
            let ty_s, _, _ = col_ocaml_fragments c in
            let cdoc = escape_doc c.sql_name in
            Buffer.add_string buf
              (Printf.sprintf
                 "%s  (** Reads `%s`.\n%s      @return Current `%s` value. *)\n%s  method %s : %s\n\n%s  (** Functional update returning an entity with updated `%s`.\n%s      @param v New field value.\n%s      @return Updated {!entity_ops} instance. *)\n%s  method with_%s : %s -> entity_ops\n\n"
                 ind cdoc ind cdoc ind c.ml_name ty_s ind cdoc ind ind ind
                 c.ml_name ty_s))
          tbl.cols;
        Buffer.add_string buf (Printf.sprintf "%send\n\n" ind)
      in
      emit_ct b_ml;
      emit_ct b_mli;

      (* Emit concrete class entity *)
      Buffer.add_string b_ml
        (Printf.sprintf "%s(** Concrete OOP entity class for `%s`.\n" ind
           tbl_doc);
      Buffer.add_string b_mli
        (Printf.sprintf "%s(** Concrete OOP entity class for `%s`.\n" ind
           tbl_doc);
      List.iter
        (fun c ->
          let pdoc =
            Printf.sprintf "%s    @param %s Initial `%s` value.\n" ind c.ml_name
              (escape_doc c.sql_name)
          in
          Buffer.add_string b_ml pdoc;
          Buffer.add_string b_mli pdoc)
        tbl.cols;
      Buffer.add_string b_ml (Printf.sprintf "%s*)\n%sclass entity" ind ind);
      Buffer.add_string b_mli (Printf.sprintf "%s*)\n%sclass entity :\n" ind ind);
      List.iter
        (fun c ->
          let ty_s, _, _ = col_ocaml_fragments c in
          Buffer.add_string b_ml
            (Printf.sprintf " ~(%s : %s)" c.ml_name ty_s);
          Buffer.add_string b_mli
            (Printf.sprintf "%s  %s:%s ->\n" ind c.ml_name ty_s))
        tbl.cols;
      Buffer.add_string b_ml " : entity_ops = object\n";
      Buffer.add_string b_mli (Printf.sprintf "%s  entity_ops\n\n" ind);

      (* Declare all instance fields before methods so every with_<col> sees all f_<col> *)
      List.iter
        (fun c ->
          Buffer.add_string b_ml
            (Printf.sprintf "%s  (** Stored `%s` value. *)\n%s  val f_%s = %s\n\n"
               ind (escape_doc c.sql_name) ind c.ml_name c.ml_name))
        tbl.cols;

      List.iter
        (fun c ->
          let ty_s, _, _ = col_ocaml_fragments c in
          let cdoc = escape_doc c.sql_name in
          Buffer.add_string b_ml
            (Printf.sprintf
               "%s  (** Reads `%s`.\n%s      @return Current `%s` value. *)\n%s  method %s : %s = f_%s\n\n%s  (** Functional update returning an entity with updated `%s`.\n%s      @param v New field value.\n%s      @return Updated {!entity_ops} instance. *)\n%s  method with_%s (v : %s) : entity_ops =\n%s    (new entity%s :> entity_ops)\n\n"
               ind cdoc ind cdoc ind c.ml_name ty_s c.ml_name ind cdoc ind ind
               ind c.ml_name ty_s ind
               (String.concat ""
                  (List.map
                     (fun oc ->
                       if String.equal oc.ml_name c.ml_name then
                         Printf.sprintf " ~%s:v" oc.ml_name
                       else Printf.sprintf " ~%s:f_%s" oc.ml_name oc.ml_name)
                     tbl.cols))))
        tbl.cols;
      Buffer.add_string b_ml (Printf.sprintf "%send\n\n" ind);

      Buffer.add_string b_ml
        (Printf.sprintf
           "%s(** Domain model alias for {!entity_ops}. *)\n%stype t = entity_ops\n\n%s(** Primary key type for {!t}. *)\n%stype pk = %s\n\n"
           ind ind ind ind pk_ty);
      Buffer.add_string b_mli
        (Printf.sprintf
           "%s(** Domain model alias for {!entity_ops}. *)\n%stype t = entity_ops\n\n%s(** Primary key type for {!t}. *)\n%stype pk = %s\n\n"
           ind ind ind ind pk_ty);

      let empty_args =
        String.concat ""
          (List.map
             (fun c ->
               let _, def_s, _ = col_ocaml_fragments c in
               Printf.sprintf " ~%s:(%s)" c.ml_name def_s)
             tbl.cols)
      in
      Buffer.add_string b_ml
        (Printf.sprintf
           "%s(** Default prototype entity instance. *)\n%slet empty : t = (new entity%s :> t)\n\n"
           ind ind empty_args);
      Buffer.add_string b_mli
        (Printf.sprintf
           "%s(** Default prototype entity instance. *)\n%sval empty : t\n\n"
           ind ind);

      Buffer.add_string b_ml
        (Printf.sprintf
           "%s(** Builds and seals the table schema descriptor for `%s`.\n%s    @param () Unit argument.\n%s    @return Sealed `(t, pk) Ocaml_orm.Schema.t` or error. *)\n%slet build_schema () : ((t, pk) Ocaml_orm.Schema.t, Ocaml_orm.Error.t) result =\n%s  Ocaml_orm.Schema.table ~empty %S\n"
           ind tbl_doc ind ind ind ind tbl.sql_table);
      (match pk_step with
      | Some (pk_c, pk_call) ->
          Buffer.add_string b_ml (Printf.sprintf "%s  |> %s\n" ind pk_call);
          List.iter
            (fun c ->
              if not (String.equal c.ml_name pk_c.ml_name) then
                let _, _, sch_s = col_ocaml_fragments c in
                Buffer.add_string b_ml
                  (Printf.sprintf
                     "%s  |> Ocaml_orm.Schema.column (Ocaml_orm.Schema.col %S (%s) ~get:%s ~set:%s)\n"
                     ind c.sql_name sch_s (getter c.ml_name) (setter c.ml_name)))
            tbl.cols
      | None ->
          List.iter
            (fun c ->
              let _, _, sch_s = col_ocaml_fragments c in
              Buffer.add_string b_ml
                (Printf.sprintf
                   "%s  |> Ocaml_orm.Schema.column (Ocaml_orm.Schema.col %S (%s) ~get:%s ~set:%s)\n"
                   ind c.sql_name sch_s (getter c.ml_name) (setter c.ml_name)))
            tbl.cols);
      Buffer.add_string b_ml
        (Printf.sprintf "%s  |> Ocaml_orm.Schema.seal\n\n" ind);
      Buffer.add_string b_mli
        (Printf.sprintf
           "%s(** Builds and seals the table schema descriptor for `%s`.\n%s    @param () Unit argument.\n%s    @return Sealed `(t, pk) Ocaml_orm.Schema.t` or error. *)\n%sval build_schema : unit -> ((t, pk) Ocaml_orm.Schema.t, Ocaml_orm.Error.t) result\n\n"
           ind tbl_doc ind ind ind);

      Buffer.add_string b_ml
        (Printf.sprintf
           "%s(** Typed OOP repository class specialized to `%s`.\n%s    @param schema Sealed table schema.\n%s    @param db Active database connection handle. *)\n%sclass repository (schema : (t, pk) Ocaml_orm.Schema.t) (db : _ Ocaml_orm.Db.t) :\n%s  [t, pk] Ocaml_orm.Orm_class.repository_ops = object\n%s  inherit [t, pk] Ocaml_orm.Orm_class.repository schema db\n%send\n"
           ind tbl_doc ind ind ind ind ind ind);
      Buffer.add_string b_mli
        (Printf.sprintf
           "%s(** Typed OOP repository class specialized to `%s`.\n%s    @param schema Sealed table schema.\n%s    @param db Active database connection handle. *)\n%sclass repository :\n%s  (t, pk) Ocaml_orm.Schema.t ->\n%s  _ Ocaml_orm.Db.t ->\n%s  [t, pk] Ocaml_orm.Orm_class.repository_ops\n"
           ind tbl_doc ind ind ind ind ind ind));

  if multi then (
    Buffer.add_string b_ml "end\n";
    Buffer.add_string b_mli "end\n");
  (Buffer.contents b_ml, Buffer.contents b_mli)

(** Emits paired `(ml_source, mli_source)` strings from a normalized DDL JSON
    payload produced by `c-orm`'s SQL parser.
    @param flavor Output model style (`` `Record `` default, or `` `Class ``).
    @param ddl_json Normalized DDL metadata JSON string.
    @return `(ml_source, mli_source)` pair or {!Error.Sql_parse}. *)
let ddl_json_to_ocaml ?(flavor : flavor = `Record) (ddl_json : string) :
    (string * string, Error.t) result =
  let+ tables = ir_tables_of_ddl_json ddl_json in
  let multi = List.length tables > 1 in
  let pairs = List.map (emit_table_pair ~flavor ~multi) tables in
  let ml_body = String.concat "\n" (List.map fst pairs) in
  let mli_body = String.concat "\n" (List.map snd pairs) in
  ( "(** Auto-generated OCaml 5.5 ORM models from SQL DDL. *)\n\n" ^ ml_body,
    "(** Auto-generated OCaml 5.5 ORM model signatures from SQL DDL. *)\n\n"
    ^ mli_body )

(** Parses one or more SQL `CREATE TABLE` DDL statements via `c-orm`'s SQL
    parser and emits paired `(ml_source, mli_source)` strings with 100% `odoc`
    coverage in either record (`Schema` + `Repo.Make`) or OOP class
    (`Orm_class.repository`) flavor.
    @param flavor Output model style (`` `Record `` default, or `` `Class ``).
    @param sql Source SQL `CREATE TABLE` DDL text.
    @return `(ml_source, mli_source)` pair or {!Error.Parse} / {!Error.Sql_parse}. *)
let sql_to_ocaml ?(flavor : flavor = `Record) (sql : string) :
    (string * string, Error.t) result =
  let* json_str =
    Error.lift_raw ~context:"Codegen.sql_to_ocaml"
      (Raw_ffi.ocaml_orm_sql_parse_ddl_json sql)
  in
  ddl_json_to_ocaml ~flavor json_str

(** Maps `Raw_ffi.Ocaml_orm_col_type` integer code from Copybook metadata to `base_kind`.
    @param code `col_type_code` from {!Copybook.field_info}.
    @return Canonical scalar kind string. *)
let base_kind_of_col_code (code : int) : string =
  if code = Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_int32 then "INT32"
  else if code = Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_int64 then "INT64"
  else if code = Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_float64 then "FLOAT64"
  else if code = Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_blob then "BLOB"
  else if code = Raw_ffi.Ocaml_orm_col_type.ocaml_orm_col_decimal then "DECIMAL"
  else "TEXT"

(** Parses a mainframe COBOL `.cpy` / `DCLGEN` Copybook and emits paired
    `(ml_source, mli_source)` strings with 100% `odoc` coverage, exact 38-digit
    {!Decimal.t} fields, sealed {!Schema.t} builders, and {!Copybook} wire
    helpers.
    @param flavor Output model style (`` `Record `` default, or `` `Class ``).
    @param copybook_src Source COBOL Copybook (`.cpy`) text.
    @return `(ml_source, mli_source)` pair or {!Error.Copybook_syntax}. *)
let copybook_to_ocaml ?(flavor : flavor = `Record) (copybook_src : string) :
    (string * string, Error.t) result =
  protect
    ~acquire:(fun () -> Copybook.parse_string copybook_src)
    ~release:Copybook.close
    (fun cpy ->
      let* rinfo = Copybook.info cpy in
      let* flds = Copybook.fields cpy in
      let* () =
        guard (flds <> []) Error.Copybook_syntax
          "Codegen.copybook_to_ocaml: copybook has no elementary fields"
      in
      let cols =
        List.map
          (fun (f : Copybook.field_info) ->
            let p = if f.precision > 0 then f.precision else 18 in
            {
              sql_name = f.name;
              ml_name = sanitize_lident f.name;
              base_kind = base_kind_of_col_code f.col_type_code;
              is_pk = f.is_pk;
              is_identity = false;
              is_nullable = (if f.is_pk then false else f.is_nullable);
              precision = p;
              scale = f.scale;
            })
          flds
      in
      let sql_table = rinfo.sql_table_name in
      let tbl = { sql_table; mod_uid = sanitize_uident sql_table; cols } in
      let ml_core, mli_core = emit_table_pair ~flavor ~multi:false tbl in
      let wire_ml =
        Printf.sprintf
          "\n(** Embedded source text of COBOL Copybook `%s`. *)\nlet copybook_source : string = %S\n\n(** Parses {!copybook_source} into a live {!Ocaml_orm.Copybook.t} handle.\n    @param () Unit argument.\n    @return Parsed Copybook handle or error. *)\nlet parse_copybook () : (Ocaml_orm.Copybook.t, Ocaml_orm.Error.t) result =\n  Ocaml_orm.Copybook.parse_string copybook_source\n"
          rinfo.record_name copybook_src
      in
      let wire_mli =
        Printf.sprintf
          "\n(** Embedded source text of COBOL Copybook `%s`. *)\nval copybook_source : string\n\n(** Parses {!copybook_source} into a live {!Ocaml_orm.Copybook.t} handle.\n    @param () Unit argument.\n    @return Parsed Copybook handle or error. *)\nval parse_copybook : unit -> (Ocaml_orm.Copybook.t, Ocaml_orm.Error.t) result\n"
          rinfo.record_name
      in
      Ok
        ( "(** Auto-generated OCaml 5.5 ORM & wire model from COBOL Copybook. *)\n\n"
          ^ ml_core ^ wire_ml,
          "(** Auto-generated OCaml 5.5 ORM & wire signature from COBOL Copybook. *)\n\n"
          ^ mli_core ^ wire_mli ))
