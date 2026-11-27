# Usage Guide (`USAGE.md`)

All SDK modules live under `Ocaml_orm` and return `('a, Ocaml_orm.Error.t) result`. Open `Ocaml_orm.Result_syntax` for `let*`, `let+`, `and+`, and `protect`.

---

## 1. Connections, Pooling & Phantom-Typed Transactions

```ocaml
open Ocaml_orm
open Ocaml_orm.Result_syntax

let transfer_funds pool ~from_id ~to_id ~delta =
  Pool.with_connection pool (fun db ->
      let* () = Db.enable_statement_cache ~max_entries:64 db in
      let* () = Db.set_timezone ~tz_name:"UTC" ~offset_minutes:0 db in
      (* db : Db.outside_tx Db.t -> tx : Db.in_tx Db.t *)
      Tx.with_transaction db (fun tx ->
          let deduct = "UPDATE wallets SET bal = bal - ? WHERE id = ?" in
          let credit = "UPDATE wallets SET bal = bal + ? WHERE id = ?" in
          let spec = Stmt.Param_spec.(i64 & i32) in
          let* () = Stmt.execute_cached tx deduct spec (delta, from_id) in
          (* Nested savepoint rolls back independently on Error *)
          Tx.with_savepoint ~name:"credit_leg" tx (fun sp_tx ->
              Stmt.execute_cached sp_tx credit spec (delta, to_id))))
```

---

## 2. GADT Prepared Statements, Applicative Decoders & `Bigarray` BLOBs

```ocaml
open Ocaml_orm
open Ocaml_orm.Result_syntax

type artifact = {
  id : int32;
  label : string;
  price : Decimal.t;
  payload : Value.bigbytes;
  notes : string option;
}

let artifact_decoder : artifact Stmt.Decoder.t =
  let open Stmt.Decoder in
  let+ id = col_i32 0
  and+ label = col_text 1
  and+ price = col_decimal 2
  and+ payload = col_bigblob 3
  and+ notes = col_opt 4 (col_text 4) in
  { id; label; price; payload; notes }

let insert_and_fetch db =
  let ins_spec =
    let open Stmt.Param_spec in
    i32 & text & decimal & bigblob & opt Text
  in
  let* price = Decimal.of_string "499.95" in
  let raw_blob = Value.bigbytes_of_string "\x89PNG\r\n" in
  let* () =
    Stmt.execute db "INSERT INTO artifacts VALUES (?, ?, ?, ?, ?)" ins_spec
      (10l, ("blueprint", (price, (raw_blob, Some "rev-A"))))
  in
  Stmt.query_one db "SELECT * FROM artifacts WHERE id = ?"
    Stmt.Param_spec.i32 10l artifact_decoder
```

---

## 3. Declarative `Schema`, `Repo.Make`, Composite Keys & Relations

```ocaml
open Ocaml_orm
open Ocaml_orm.Result_syntax

type membership = { org_id : int32; role : string; seats : int64 }

let membership_schema () =
  Schema.table ~empty:{ org_id = 0l; role = ""; seats = 0L } "memberships"
  |> Schema.composite_key2
       ~col1_name:"org_id" ~col1_type:Schema.Int32
       ~get1:(fun r -> r.org_id) ~set1:(fun r v -> { r with org_id = v })
       ~col2_name:"role" ~col2_type:Schema.Text
       ~get2:(fun r -> r.role) ~set2:(fun r v -> { r with role = v })
  |> Schema.column
       (Schema.col "seats" Schema.Int64
          ~get:(fun r -> r.seats)
          ~set:(fun r v -> { r with seats = v }))
  |> Schema.seal

let stream_memberships schema db =
  Repo.with_batch_cursor ~chunk_size:128 schema db (fun cur ->
      Cursor.fold ~init:0L ~f:(fun acc m -> Ok (Int64.add acc m.seats)) cur)
```

---

## 4. Object-Oriented `Orm_class` Facade

```ocaml
open Ocaml_orm
open Ocaml_orm.Result_syntax

let oop_workflow schema url row =
  Db.with_connection url (fun db ->
      let sess = new Orm_class.session db in
      let repo = new Orm_class.repository schema db in
      let* () = sess#enable_cache ~max_entries:32 in
      let* () = repo#create_table () in
      let* () = repo#upsert row in
      let* cur = repo#open_cursor ~chunk_size:50 () in
      let* all = cur#collect_all in
      let+ () = cur#close in
      all)
```

---

## 5. Phantom-Dialect Fluent `Ast` & Dynamic `Abstract_row`

```ocaml
open Ocaml_orm
open Ocaml_orm.Result_syntax

let build_db2_report min_credit =
  let* base = Ast.select ~alias:"u" "users" in
  let* base = Ast.columns [ "u.id"; "u.region" ] base in
  let* base = Ast.cmp_decimal ~op:">=" ~col:"u.credit" min_credit base in
  let* base = Ast.order_by ~desc:true "u.id" base in
  let* base = Ast.limit 50 base in
  (* Specialize portable query to IBM Db2 to attach WITH UR *)
  let db2_q : Dialect.db2 Ast.t = Ast.for_dialect base in
  let* db2_q = Ast.with_db2_isolation Ast.Uncommitted_read db2_q in
  let* sql = Ast.to_sql Dialect.Db2 db2_q in
  let+ () = Ast.close db2_q in
  sql
```

---

## 6. Mainframe COBOL Copybooks, `COMP-3` & `EBCDIC` Wire CRUD

```ocaml
open Ocaml_orm
open Ocaml_orm.Result_syntax

let ingest_mainframe_wire copybook_src db =
  protect
    ~acquire:(fun () -> Copybook.parse_string copybook_src)
    ~release:Copybook.close
    (fun cpy ->
      let* () = Copybook.create_table cpy db in
      let json = "{\"acct_id\": 501, \"acct_status\": \"O\", \"acct_bal\": \"9800.25\"}" in
      let* () = Copybook.validate_level88 cpy json in
      let* wire =
        Copybook.pack_wire ~encoding:(Copybook.Ebcdic Ebcdic.Ibm037) cpy json
      in
      let* () = Copybook.insert_wire cpy db wire in
      Copybook.find_wire_i32 cpy db 501l)
```

---

## 7. Migrations, Schema Diffing & Horizontal Sharding

```ocaml
open Ocaml_orm
open Ocaml_orm.Result_syntax

let migrate_and_route db0 db1 ~mig_dir =
  let* _applied = Migrations.up ~dir:mig_dir db0 in
  let* valid = Migrations.verify ~dir:mig_dir db0 in
  let* () = guard valid Error.Validation "migration checksum mismatch" in
  protect
    ~acquire:(fun () -> Sharding.create ~num_shards:2)
    ~release:Sharding.close
    (fun sh ->
      let* () = Sharding.add_node ~shard_idx:0 db0 sh in
      let* () = Sharding.add_node ~shard_idx:1 db1 sh in
      let* slot = Sharding.route_string sh "tenant-apac-42" in
      let* rs = Sharding.scatter_gather_query sh "SELECT COUNT(*) FROM orders" in
      let* rows = Abstract_row.to_list rs in
      let+ () = Abstract_row.close rs in
      (slot, rows))
```

---

## 8. OCaml 5.5 Algebraic Effects (`Effects`)

```ocaml
open Ocaml_orm
open Ocaml_orm.Result_syntax

let run_traced_service pool =
  Effects.with_pool_provider pool (fun () ->
      Effects.with_busy_retry ~max_retries:4 ~base_delay_ms:5 (fun () ->
          Effects.with_query_tracer
            ~on_query:(fun ~sql ~elapsed_ns ->
              Printf.eprintf "[SQL %Ld ns] %s\n%!" elapsed_ns sql)
            (fun () ->
              let* db = Effects.current_db () in
              Effects.traced ~sql:"SELECT 1" (fun () ->
                  Stmt.query_one db "SELECT 1" Stmt.Param_spec.empty ()
                    (Stmt.Decoder.col_int 0)))))
```

---

## 9. Code Generation & CLI

Generate 100%-documented OCaml `.ml` and `.mli` modules in either record (`Repo.Make`) or OOP class (`Orm_class.repository`) style:

```sh
# From SQL DDL -> Record + Repo.Make
ocaml-orm sql-to-ocaml -i schema.sql -o models.ml --mli models.mli --kind record

# From COBOL Copybook -> OOP entity + Orm_class.repository
ocaml-orm cpy-to-ocaml -i ACCTREC.cpy -o acct_model.ml --mli acct_model.mli --kind class

# From COBOL Copybook -> IBM Db2 CREATE TABLE DDL with level-88 CHECK constraints
ocaml-orm cpy-to-sql -i ACCTREC.cpy -o acct_db2.sql --dialect db2
```
