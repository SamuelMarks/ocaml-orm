(** OCaml 5.5 Multicore `Domain` concurrency, `Pool.t`, zero-copy `Bigarray` BLOB,
    and aggressive `Gc.compact` stress test suite. *)

open Ocaml_orm
open Ocaml_orm.Result_syntax
open Ocaml_orm_test_support

(** Worker record stored per domain iteration in the shared SQLite WAL file. *)
type job_row = {
  jid : int32;  (** Unique job primary key. *)
  worker : int32;  (** Worker domain index. *)
  tag : string;  (** Text payload. *)
}

(** Builds and seals the `jobs` schema used across concurrent worker domains.
    @param () Unit argument.
    @return Sealed `(job_row, int32) Schema.t` or error. *)
let build_job_schema () : ((job_row, int32) Schema.t, Error.t) result =
  Schema.table ~empty:{ jid = 0l; worker = 0l; tag = "" } "jobs"
  |> Schema.primary_key_i32 "jid"
       ~get:(fun r -> r.jid)
       ~set:(fun r v -> { r with jid = v })
  |> Schema.column
       (Schema.col "worker" Schema.Int32
          ~get:(fun r -> r.worker)
          ~set:(fun r v -> { r with worker = v }))
  |> Schema.column
       (Schema.col "tag" Schema.Text
          ~get:(fun r -> r.tag)
          ~set:(fun r v -> { r with tag = v }))
  |> Schema.seal

(** Spawns 8 concurrent `Domain` workers hammering `Pool.t`, `Repo`, `Stmt`, and
    out-of-heap `Bigarray` BLOBs while a 9th companion domain loops `Gc.full_major`
    and `Gc.compact` continuously.
    @param ctx Test assertion context.
    @return [()]. *)
let test_eight_domains_with_gc_compactor ctx =
  let db_file =
    Filename.concat
      (Filename.get_temp_dir_name ())
      (Printf.sprintf "ocaml_orm_mc_%d.sqlite" (Unix.getpid ()))
  in
  if Sys.file_exists db_file then Sys.remove db_file;
  let url = "sqlite://" ^ db_file in
  let stop_gc = Atomic.make false in

  let res =
    let* schema = build_job_schema () in
    let* () =
      Db.with_connection url (fun db ->
          let* () =
            Db.exec db "PRAGMA journal_mode=WAL; PRAGMA busy_timeout=5000;"
          in
          let* () = Repo.create_table schema db in
          Db.exec db
            "CREATE TABLE blobs (id INT PRIMARY KEY, data BLOB NOT NULL);")
    in
    let* pool =
      Pool.create ~min_conns:2 ~max_conns:8 ~timeout_ms:5000 url
    in
    (* Initialize busy_timeout on pooled connections as they are used *)
    let gc_domain =
      Domain.spawn (fun () ->
          let rounds = ref 0 in
          while not (Atomic.get stop_gc) do
            Gc.full_major ();
            if !rounds mod 4 = 0 then Gc.compact ();
            incr rounds;
            Domain.cpu_relax ()
          done)
    in

    let num_workers = 8 in
    let iters_per_worker = 12 in
    let workers =
      List.init num_workers (fun w ->
          Domain.spawn (fun () ->
              let rec loop i =
                if i >= iters_per_worker then Ok ()
                else
                  let jid = Int32.of_int ((w * 1000) + i + 1) in
                  let payload_str =
                    Printf.sprintf "domain-%d-iter-%d-payload" w i
                  in
                  let big = Value.bigbytes_of_string payload_str in
                  let step_res =
                    Effects.with_busy_retry ~max_retries:25 ~base_delay_ms:2
                      (fun () ->
                        Pool.with_connection pool (fun db ->
                            let* () =
                              Db.exec db "PRAGMA busy_timeout=5000;"
                            in
                            let* () =
                              Repo.upsert schema db
                                {
                                  jid;
                                  worker = Int32.of_int w;
                                  tag = payload_str;
                                }
                            in
                            let* fetched = Repo.find schema db jid in
                            let* () =
                              guard
                                (String.equal fetched.tag payload_str)
                                Error.Validation "corrupted tag under GC"
                            in
                            let* () =
                              Stmt.execute_cached db
                                "INSERT OR REPLACE INTO blobs VALUES (?, ?)"
                                Stmt.Param_spec.(i32 & bigblob)
                                (jid, big)
                            in
                            let* out_big =
                              Stmt.query_one db
                                "SELECT data FROM blobs WHERE id = ?"
                                Stmt.Param_spec.i32 jid
                                (Stmt.Decoder.col_bigblob 0)
                            in
                            guard
                              (String.equal payload_str
                                 (Value.string_of_bigbytes out_big))
                              Error.Validation "corrupted bigblob under GC"))
                  in
                  let* () = step_res in
                  loop (i + 1)
              in
              loop 0))
    in

    let worker_results = List.map Domain.join workers in
    Atomic.set stop_gc true;
    Domain.join gc_domain;

    let* () = iter_list Fun.id worker_results in
    let* total_jobs =
      Pool.with_connection pool (fun db ->
          let+ all = Repo.find_all schema db in
          List.length all)
    in
    Test_runner.assert_int_eq ctx "all 8*12 jobs persisted"
      (num_workers * iters_per_worker)
      total_jobs;
    let* () = Pool.close pool in
    Gc.full_major ();
    Gc.compact ();
    Ok ()
  in
  List.iter
    (fun suffix ->
      let p = db_file ^ suffix in
      if Sys.file_exists p then Sys.remove p)
    [ ""; "-wal"; "-shm" ];
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "8 domains + gc compact" res
    ignore

(** Suite entrypoint for `test_multicore_domains_and_gc`. *)
let () =
  Stdlib.exit
    (Test_runner.run_suite "multicore_domains_and_gc"
       [
         {
           name = "eight_domains_with_gc_compactor";
           fn = test_eight_domains_with_gc_compactor;
         };
       ])
