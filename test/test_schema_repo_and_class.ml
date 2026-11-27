(** Exhaustive unit and integration tests for {!Ocaml_orm.Schema},
    {!Ocaml_orm.Repo} (polymorphic & {!Ocaml_orm.Repo.Make}), and OOP
    {!Ocaml_orm.Orm_class}. *)

open Ocaml_orm
open Ocaml_orm.Result_syntax
open Ocaml_orm_test_support

(** Account domain record covering all GADT column types and optimistic versioning. *)
type account = {
  id : int32;  (** Primary key. *)
  active : bool;  (** Boolean flag. *)
  visits : int;  (** Native OCaml `int` column. *)
  big_total : int64;  (** 64-bit integer column. *)
  ratio : float;  (** Float64 column. *)
  name : string;  (** UTF-8 text column. *)
  payload : bytes;  (** Binary BLOB column. *)
  balance : Decimal.t;  (** Exact fixed-point decimal column. *)
  note : string option;  (** Nullable text column. *)
  ver : int32;  (** Optimistic concurrency version column. *)
}

(** Default prototype {!account} value. *)
let empty_account : account =
  {
    id = 0l;
    active = false;
    visits = 0;
    big_total = 0L;
    ratio = 0.0;
    name = "";
    payload = Bytes.empty;
    balance = Decimal.zero;
    note = None;
    ver = 1l;
  }

(** Builds the unsealed {!account} schema.
    @param () Unit argument.
    @return Unsealed `(account, int32) Schema.t`. *)
let account_schema_unsealed () : (account, int32) Schema.t =
  Schema.table ~empty:empty_account "accounts"
  |> Schema.primary_key_i32 "id"
       ~get:(fun r -> r.id)
       ~set:(fun r v -> { r with id = v })
  |> Schema.column
       (Schema.col "active" Schema.Bool
          ~get:(fun r -> r.active)
          ~set:(fun r v -> { r with active = v }))
  |> Schema.column
       (Schema.col "visits" Schema.Int
          ~get:(fun r -> r.visits)
          ~set:(fun r v -> { r with visits = v }))
  |> Schema.column
       (Schema.col "big_total" Schema.Int64
          ~get:(fun r -> r.big_total)
          ~set:(fun r v -> { r with big_total = v }))
  |> Schema.column
       (Schema.col "ratio" Schema.Float
          ~get:(fun r -> r.ratio)
          ~set:(fun r v -> { r with ratio = v }))
  |> Schema.column
       (Schema.col "name" Schema.Text
          ~get:(fun r -> r.name)
          ~set:(fun r v -> { r with name = v }))
  |> Schema.column
       (Schema.col "payload" Schema.Blob
          ~get:(fun r -> r.payload)
          ~set:(fun r v -> { r with payload = v }))
  |> Schema.column
       (Schema.col "balance"
          (Schema.Decimal { precision = 18; scale = 2 })
          ~get:(fun r -> r.balance)
          ~set:(fun r v -> { r with balance = v }))
  |> Schema.column
       (Schema.col "note" (Schema.Nullable Schema.Text)
          ~get:(fun r -> r.note)
          ~set:(fun r v -> { r with note = v }))
  |> Schema.column
       (Schema.version_col "ver"
          ~get:(fun r -> r.ver)
          ~set:(fun r v -> { r with ver = v }))

(** Child order record for testing relationships. *)
type order_row = {
  oid : int32;  (** Order primary key. *)
  account_id : int32;  (** Foreign key referencing `accounts.id`. *)
  item : string;  (** Item description. *)
}

(** Builds and seals the child `orders` schema.
    @param () Unit argument.
    @return Sealed `(order_row, int32) Schema.t` or error. *)
let build_order_schema () : ((order_row, int32) Schema.t, Error.t) result =
  Schema.table
    ~empty:{ oid = 0l; account_id = 0l; item = "" }
    "orders"
  |> Schema.auto_primary_key "oid"
       ~get:(fun r -> r.oid)
       ~set:(fun r v -> { r with oid = v })
  |> Schema.column
       (Schema.col "account_id" Schema.Int32
          ~get:(fun r -> r.account_id)
          ~set:(fun r v -> { r with account_id = v }))
  |> Schema.column
       (Schema.col "item" Schema.Text
          ~get:(fun r -> r.item)
          ~set:(fun r v -> { r with item = v }))
  |> Schema.seal

(** Exercises `Schema` guards, `Int` overflow checks, all PK strategies, and relations.
    @param ctx Test assertion context.
    @return [()]. *)
let test_schema_and_pk_strategies ctx =
  (* Empty schema seal guard & unsealed to_raw guard *)
  let empty_tbl = Schema.table ~empty:() "empty_tbl" in
  Test_runner.assert_false ctx "unsealed" (Schema.is_sealed empty_tbl);
  Test_runner.assert_err ctx "to_raw unsealed" (Schema.to_raw empty_tbl) ignore;
  Test_runner.assert_err ctx "seal empty cols" (Schema.seal empty_tbl) ignore;

  let res =
    let* ord_s = build_order_schema () in
    Test_runner.assert_true ctx "sealed" (Schema.is_sealed ord_s);
    Test_runner.assert_string_eq ctx "table_name" "orders"
      (Schema.table_name ord_s);
    Test_runner.assert_int_eq ctx "3 cols" 3
      (List.length (Schema.column_names ord_s));

    (* Register all 5 relationship kinds across parent/child schemas *)
    let* acc_s =
      let base = account_schema_unsealed () in
      let* r1 =
        Schema.has_many ~name:"orders" ~target:ord_s ~local_col:"id"
          ~foreign_col:"account_id" base
      in
      let* r2 =
        Schema.has_one ~name:"latest_order" ~target:ord_s ~local_col:"id"
          ~foreign_col:"account_id" r1
      in
      let* r3 =
        Schema.many_to_many ~name:"tagged_orders" ~target:ord_s ~local_col:"id"
          ~foreign_col:"oid" ~through_table:"acc_orders"
          ~join_local_col:"acc_id" ~join_foreign_col:"ord_id" r2
      in
      let* r4 =
        Schema.has_many_through ~name:"indirect_orders" ~target:ord_s
          ~local_col:"id" ~foreign_col:"oid" ~through_table:"acc_orders"
          ~join_local_col:"acc_id" ~join_foreign_col:"ord_id" r3
      in
      Schema.seal r4
    in
    let* _ord_with_belongs =
      let* b =
        Schema.belongs_to ~name:"owner" ~target:acc_s ~local_col:"account_id"
          ~foreign_col:"id"
          (Schema.table ~empty:{ oid = 0l; account_id = 0l; item = "" } "orders2"
          |> Schema.auto_primary_key "oid"
               ~get:(fun r -> r.oid)
               ~set:(fun r v -> { r with oid = v })
          |> Schema.column
               (Schema.col "account_id" Schema.Int32
                  ~get:(fun r -> r.account_id)
                  ~set:(fun r v -> { r with account_id = v })))
      in
      Schema.seal b
    in

    (* encode_batch empty guard & decode_all_and_free with/without ~count *)
    Test_runner.assert_err ctx "encode_batch empty"
      (Schema.encode_batch acc_s []) ignore;
    let* one_buf = Schema.encode_one acc_s empty_account in
    let* dec_rows = Schema.decode_all_and_free acc_s one_buf in
    Test_runner.assert_int_eq ctx "decode_all_and_free 1" 1
      (List.length dec_rows);

    Db.with_connection "sqlite://:memory:" (fun db ->
        let* () = Repo.create_table acc_s db in
        let* () = Repo.create_table ~dialect:Dialect.Sqlite ord_s db in

        (* 64-bit SQLite value overflowing 63-bit OCaml `int` (< min_int and > max_int) *)
        let* bal0 = Decimal.of_string "10.50" in
        let* () =
          Repo.insert acc_s db
            {
              empty_account with
              id = 100l;
              name = "ovf";
              payload = Bytes.of_string "init";
              balance = bal0;
            }
        in
        let* () =
          Stmt.execute db "UPDATE accounts SET visits = ? WHERE id = 100"
            Stmt.Param_spec.i64 Int64.max_int
        in
        Test_runner.assert_err ctx "Int > max_int overflow"
          (Repo.find acc_s db 100l) (fun e ->
            Test_runner.assert_true ctx "overflow"
              (Error.equal_code Error.Overflow e.code));
        let* () =
          Stmt.execute db "UPDATE accounts SET visits = ? WHERE id = 100"
            Stmt.Param_spec.i64 Int64.min_int
        in
        Test_runner.assert_err ctx "Int < min_int overflow"
          (Repo.find acc_s db 100l) (fun e ->
            Test_runner.assert_true ctx "overflow"
              (Error.equal_code Error.Overflow e.code));
        let* () = Repo.delete_by_id acc_s db 100l in

        (* Unkeyed Pk_none schema guards *)
        let* unkeyed_s =
          Schema.table ~empty:"hello" "logs"
          |> Schema.column
               (Schema.col "msg" Schema.Text ~get:Fun.id ~set:(fun _ v -> v))
          |> Schema.seal
        in
        let* () = Repo.create_table unkeyed_s db in
        let* () = Repo.insert unkeyed_s db "entry1" in
        Test_runner.assert_err ctx "find Pk_none" (Repo.find unkeyed_s db ()) ignore;
        Test_runner.assert_err ctx "find_opt Pk_none propagates Invalid_handle"
          (Repo.find_opt unkeyed_s db ()) ignore;
        Test_runner.assert_err ctx "find_for_update Pk_none"
          (Repo.find_for_update unkeyed_s db ()) ignore;
        Test_runner.assert_err ctx "exists Pk_none"
          (Repo.exists unkeyed_s db ()) ignore;
        Test_runner.assert_err ctx "update Pk_none"
          (Repo.update unkeyed_s db "entry2") ignore;
        Test_runner.assert_err ctx "delete Pk_none"
          (Repo.delete unkeyed_s db "entry1") ignore;
        Test_runner.assert_err ctx "delete_by_id Pk_none"
          (Repo.delete_by_id unkeyed_s db ()) ignore;
        Test_runner.assert_err ctx "find_by_composite on non-composite"
          (Repo.find_by_composite acc_s db 1l) ignore;
        Test_runner.assert_err ctx "delete_by_composite on non-composite"
          (Repo.delete_by_composite acc_s db 1l) ignore;

        (* Text PK, Decimal PK, and Composite PK roundtrips *)
        let* kv_s =
          Schema.table ~empty:("k", "v") "kv_store"
          |> Schema.primary_key_text "k" ~get:fst ~set:(fun (_, v) k -> (k, v))
          |> Schema.column
               (Schema.col "v" Schema.Text ~get:snd ~set:(fun (k, _) v -> (k, v)))
          |> Schema.seal
        in
        let* () = Repo.create_table kv_s db in
        let* () = Repo.insert kv_s db ("alpha", "one") in
        let* ex_k = Repo.exists kv_s db "alpha" in
        Test_runner.assert_true ctx "exists text pk" ex_k;
        let* _, kv_v = Repo.find_for_update kv_s db "alpha" in
        Test_runner.assert_string_eq ctx "find_for_update text" "one" kv_v;
        let* () = Repo.update kv_s db ("alpha", "two") in
        let* _, kv_v2 = Repo.find kv_s db "alpha" in
        Test_runner.assert_string_eq ctx "updated text pk" "two" kv_v2;
        let* () = Repo.delete kv_s db ("alpha", "two") in

        let* dec_pk_s =
          Schema.table ~empty:(Decimal.zero, "n") "dec_items"
          |> Schema.primary_key_decimal ~precision:10 ~scale:2 "code" ~get:fst
               ~set:(fun (_, s) d -> (d, s))
          |> Schema.column
               (Schema.col "label" Schema.Text ~get:snd
                  ~set:(fun (d, _) s -> (d, s)))
          |> Schema.seal
        in
        let* () = Repo.create_table dec_pk_s db in
        let* dkey = Decimal.of_string "42.50" in
        let* () = Repo.insert dec_pk_s db (dkey, "forty-two") in
        let* () = Repo.update dec_pk_s db (dkey, "forty-two") in
        let* ex_d = Repo.exists dec_pk_s db dkey in
        Test_runner.assert_true ctx "exists dec pk" ex_d;
        let* _, dlbl = Repo.find dec_pk_s db dkey in
        Test_runner.assert_string_eq ctx "find dec pk" "forty-two" dlbl;
        let* () = Repo.delete dec_pk_s db (dkey, "forty-two") in

        let* comp_s =
          Schema.table ~empty:(0l, "", 0L) "memberships"
          |> Schema.composite_key2 ~col1_name:"org_id" ~col1_type:Schema.Int32
               ~get1:(fun (a, _, _) -> a)
               ~set1:(fun (_, b, c) a -> (a, b, c))
               ~col2_name:"role" ~col2_type:Schema.Text
               ~get2:(fun (_, b, _) -> b)
               ~set2:(fun (a, _, c) b -> (a, b, c))
          |> Schema.column
               (Schema.col "quota" Schema.Int64
                  ~get:(fun (_, _, c) -> c)
                  ~set:(fun (a, b, _) c -> (a, b, c)))
          |> Schema.seal
        in
        let* () = Repo.create_table comp_s db in
        Test_runner.assert_err ctx "find_for_update unsupported on composite"
          (Repo.find_for_update comp_s db (7l, "admin")) ignore;
        let* () = Repo.insert comp_s db (7l, "admin", 100L) in
        let* () = Repo.update comp_s db (7l, "admin", 250L) in
        let* ex_c = Repo.exists comp_s db (7l, "admin") in
        Test_runner.assert_true ctx "exists composite" ex_c;
        let* _, _, q = Repo.find comp_s db (7l, "admin") in
        Test_runner.assert_int64_eq ctx "composite quota" 250L q;
        let* () = Repo.delete_by_id comp_s db (7l, "admin") in
        let* () = Repo.insert comp_s db (7l, "admin", 250L) in
        let* () = Repo.delete comp_s db (7l, "admin", 250L) in
        let* opt_c = Repo.find_opt comp_s db (7l, "admin") in
        Test_runner.assert_true ctx "deleted composite" (Option.is_none opt_c);

        (* Exercise make_composite_key_buf encode_key OOM cleanup across k=1..6 *)
        for k = 1 to 6 do
          let _ = Test_hooks.set_fail_alloc_at k in
          let _ = Repo.find_by_composite comp_s db (7l, "admin") in
          let _ = Test_hooks.set_fail_alloc_at 0 in
          ()
        done;

        (* Relations: find_with_relation & lazy_load_paginated *)
        let* () =
          Repo.insert acc_s db
            {
              id = 1l;
              active = true;
              visits = 5;
              big_total = 500L;
              ratio = 1.5;
              name = "Ada";
              payload = Bytes.of_string "pk";
              balance = bal0;
              note = Some "vip";
              ver = 1l;
            }
        in
        let* () =
          Repo.insert_batch ord_s db
            [
              { oid = 10l; account_id = 1l; item = "book" };
              { oid = 11l; account_id = 1l; item = "pen" };
              { oid = 12l; account_id = 1l; item = "lamp" };
            ]
        in
        let* parent, children =
          Repo.find_with_relation ~parent_schema:acc_s ~child_schema:ord_s
            ~rel_name:"orders" db 1l
        in
        Test_runner.assert_string_eq ctx "parent name" "Ada" parent.name;
        Test_runner.assert_int_eq ctx "3 eager children" 3
          (List.length children);
        let* page =
          Repo.lazy_load_paginated ~parent_schema:acc_s ~child_schema:ord_s
            ~rel_name:"orders" ~limit:2 ~offset:1 db parent
        in
        Test_runner.assert_int_eq ctx "2 paged children" 2 (List.length page);
        Ok ())
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "schema+pk+rel flow" res ignore

(** Exercises every operation of `Repo.Make` and OOP `Orm_class`.
    @param ctx Test assertion context.
    @return [()]. *)
let test_repo_functor_and_orm_class ctx =
  let res =
    let* sealed_acc = Schema.seal (account_schema_unsealed ()) in
    let module Acc_repo = Repo.Make (struct
      type t = account
      type pk = int32
      let schema = sealed_acc
    end) in
    let _ = Acc_repo.schema in
    let* ddl = Acc_repo.create_table_sql Dialect.Postgres in
    Test_runner.assert_true ctx "postgres ddl" (String.length ddl > 10);

    Db.with_connection "sqlite://:memory:" (fun db ->
        let* () = Acc_repo.create_table db in
        let* b1 = Decimal.of_string "125.75" in
        let* b2 = Decimal.of_string "250.00" in
        let a1 =
          {
            id = 1l;
            active = true;
            visits = 3;
            big_total = 999L;
            ratio = 0.75;
            name = "Grace";
            payload = Bytes.of_string "\xAA\xBB";
            balance = b1;
            note = None;
            ver = 1l;
          }
        in
        let a2 = { a1 with id = 2l; active = false; name = "Linus"; note = Some "hi"; balance = b2 } in
        let* () = Acc_repo.validate a1 in

        (* Validation guards on batch chunk_size = 0 and partial columns = [] *)
        Test_runner.assert_err ctx "insert_batch chunk 0"
          (Acc_repo.insert_batch ~chunk_size:0 db [ a1 ]) ignore;
        Test_runner.assert_err ctx "upsert_batch chunk 0"
          (Acc_repo.upsert_batch ~chunk_size:0 db [ a1 ]) ignore;
        Test_runner.assert_err ctx "update_batch chunk 0"
          (Acc_repo.update_batch ~chunk_size:0 db [ a1 ]) ignore;
        Test_runner.assert_err ctx "delete_batch chunk 0"
          (Acc_repo.delete_batch ~chunk_size:0 db [ a1 ]) ignore;
        Test_runner.assert_err ctx "open_batch_cursor chunk 0"
          (Acc_repo.open_batch_cursor ~chunk_size:0 db) ignore;
        Test_runner.assert_err ctx "update_partial empty cols"
          (Acc_repo.update_partial ~columns:[] db a1) ignore;

        let* () = Acc_repo.insert db a1 in
        let* () = Acc_repo.save db { a1 with visits = 4 } in
        let* () = Acc_repo.upsert db a2 in
        let* () = Acc_repo.upsert_batch ~chunk_size:1 db [ a1; a2 ] in
        let* () = Repo.upsert_batch sealed_acc db [ a1; a2 ] in
        let* () =
          Acc_repo.update_partial ~columns:[ "name" ] db
            { a1 with name = "Grace Hopper" }
        in
        let* () =
          Acc_repo.update_batch ~chunk_size:1 db
            [ { a1 with name = "Grace H." }; a2 ]
        in
        let* () = Repo.update_batch sealed_acc db [ a2 ] in

        (* Exercise remaining Acc_repo functor delegates *)
        let* af1 = Acc_repo.find db 1l in
        Test_runner.assert_int32_eq ctx "Acc_repo.find" 1l af1.id;
        let* afo = Acc_repo.find_opt db 999l in
        Test_runner.assert_true ctx "Acc_repo.find_opt" (Option.is_none afo);
        let* afl = Acc_repo.find_for_update db 1l in
        Test_runner.assert_int32_eq ctx "Acc_repo.find_for_update" 1l afl.id;
        let* aex = Acc_repo.exists db 1l in
        Test_runner.assert_true ctx "Acc_repo.exists" aex;
        let* () = Acc_repo.update db { af1 with name = "Grace M. H." } in
        let* () =
          Acc_repo.update_optimistic db { af1 with name = "Grace V2"; ver = 2l }
        in

        (* Batch cursor streaming across multiple 1-row chunks + default args *)
        let* streamed =
          Acc_repo.with_batch_cursor ~chunk_size:1 db (fun cur ->
              Cursor.collect_all cur)
        in
        Test_runner.assert_int_eq ctx "streamed 2" 2 (List.length streamed);
        let* _streamed_def =
          Repo.with_batch_cursor sealed_acc db (fun cur -> Cursor.collect_all cur)
        in
        let* cur_def = Repo.open_batch_cursor sealed_acc db in
        let* () = Cursor.close cur_def in
        let* cur2 = Acc_repo.open_batch_cursor ~chunk_size:2 db in
        let* _ = Cursor.collect_all cur2 in
        let* () = Cursor.close cur2 in
        let* () = Cursor.close cur2 in

        (* JSON roundtrip *)
        let* j = Acc_repo.to_json a2 in
        let* a2_back = Acc_repo.of_json j in
        Test_runner.assert_string_eq ctx "json name" "Linus" a2_back.name;

        (* Delete helpers *)
        Test_runner.assert_err ctx "find_by_composite on i32"
          (Acc_repo.find_by_composite db 1l) ignore;
        Test_runner.assert_err ctx "delete_by_composite on i32"
          (Acc_repo.delete_by_composite db 1l) ignore;
        let* () = Acc_repo.delete db a2 in
        let* () = Acc_repo.insert db a2 in
        let* () = Acc_repo.delete_by_id db 2l in
        let* () = Acc_repo.insert db a2 in
        let* () = Acc_repo.delete_batch db [ a1 ] in
        let* () = Acc_repo.delete_all db in
        let* all0 = Acc_repo.find_all db in
        Test_runner.assert_int_eq ctx "0 after delete_all" 0 (List.length all0);

        (* OOP Orm_class: session, repository, batch_cursor *)
        let* oop_db = Db.connect "sqlite://:memory:" in
        let sess = new Orm_class.session oop_db in
        let repo = new Orm_class.repository sealed_acc oop_db in
        let* () = sess#enable_cache ~max_entries:8 in
        let* () = repo#create_table () in
        let* () = repo#insert a1 in
        let* () = repo#insert_batch [ a2 ] in
        let* () = repo#upsert { a2 with visits = 9 } in
        let* _ = sess#last_insert_rowid in
        let* () = sess#exec "SELECT 1;" in
        let* () = sess#sync in

        let* f1 = repo#find 1l in
        Test_runner.assert_string_eq ctx "oop find" "Grace" f1.name;
        let* fo = repo#find_opt 99l in
        Test_runner.assert_true ctx "oop find_opt none" (Option.is_none fo);
        let* locked = repo#find_for_update 1l in
        Test_runner.assert_int32_eq ctx "oop lock" 1l locked.id;
        let* ex = repo#exists 1l in
        Test_runner.assert_true ctx "oop exists" ex;
        let* all_oop = repo#find_all in
        Test_runner.assert_int_eq ctx "oop find_all" 2 (List.length all_oop);

        let* bcur = repo#open_cursor ~chunk_size:1 () in
        Test_runner.assert_false ctx "bcur open" bcur#is_closed;
        let* first_row = bcur#next in
        Test_runner.assert_true ctx "bcur first some" (Option.is_some first_row);
        let* rem_rows = bcur#collect_all in
        Test_runner.assert_int_eq ctx "bcur rem 1" 1 (List.length rem_rows);
        let* () = bcur#close in
        Test_runner.assert_true ctx "bcur closed" bcur#is_closed;

        let* () = repo#update { a1 with name = "Updated" } in
        (* Optimistic update transitions ver 1 -> 2, then stale ver 2 conflicts *)
        let* () = repo#update_optimistic { a1 with name = "OptV2"; ver = 2l } in
        Test_runner.assert_err ctx "optimistic conflict"
          (repo#update_optimistic { a1 with name = "Stale"; ver = 2l }) ignore;

        let* j_oop = repo#to_json a1 in
        let* from_j = repo#of_json j_oop in
        Test_runner.assert_int32_eq ctx "oop json id" 1l from_j.id;

        let* () = repo#delete a2 in
        let* () = repo#delete_by_id 1l in
        let* is_op = sess#is_open in
        Test_runner.assert_true ctx "sess open" is_op;
        let* () = sess#close in
        Ok ())
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "repo+class flow" res ignore

(** Suite entrypoint for `test_schema_repo_and_class`. *)
let () =
  Stdlib.exit
    (Test_runner.run_suite "schema_repo_and_class"
       [
         { name = "schema_and_pk_strategies"; fn = test_schema_and_pk_strategies };
         { name = "repo_functor_and_orm_class"; fn = test_repo_functor_and_orm_class };
       ])
