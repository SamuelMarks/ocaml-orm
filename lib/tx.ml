(** Phantom-typed database transactions and nested SQL savepoints. *)

open Result_syntax

(** Begins a database transaction on [db], returning a phantom-typed {!Db.in_tx}
    handle.
    @param db Active connection outside of a transaction.
    @return Phantom-retagged {!Db.in_tx} handle or error. *)
let begin_ (db : Db.outside_tx Db.t) : (Db.in_tx Db.t, Error.t) result =
  let+ () =
    Db.lift_db_result ~context:"Tx.begin_" db
      (Raw_ffi.ocaml_orm_tx_begin (Db.to_raw db))
  in
  Db.enter_tx db

(** Commits an active transaction on [tx_db].
    @param tx_db Connection inside an active transaction.
    @return [Ok ()] or commit error. *)
let commit (tx_db : Db.in_tx Db.t) : (unit, Error.t) result =
  Db.lift_db_result ~context:"Tx.commit" tx_db
    (Raw_ffi.ocaml_orm_tx_commit (Db.to_raw tx_db))

(** Rolls back an active transaction on [tx_db].
    @param tx_db Connection inside an active transaction.
    @return [Ok ()] or rollback error. *)
let rollback (tx_db : Db.in_tx Db.t) : (unit, Error.t) result =
  Db.lift_db_result ~context:"Tx.rollback" tx_db
    (Raw_ffi.ocaml_orm_tx_rollback (Db.to_raw tx_db))

(** Executes [f] inside an atomic database transaction, automatically committing
    on [Ok] and rolling back on [Error].
    @param db Active connection outside of a transaction.
    @param f Scoped transactional body receiving {!Db.in_tx}.
    @return Result of [f]. *)
let with_transaction (db : Db.outside_tx Db.t)
    (f : Db.in_tx Db.t -> ('a, Error.t) result) : ('a, Error.t) result =
  let* tx_db = begin_ db in
  match f tx_db with
  | Ok v ->
      let+ () = commit tx_db in
      v
  | Error err ->
      let _ignored : (unit, Error.t) result = rollback tx_db in
      Error err

(** Creates a named savepoint inside active transaction [tx_db].
    @param name SQL savepoint identifier.
    @param tx_db Active transactional connection handle.
    @return [Ok ()] or error. *)
let savepoint ~(name : string) (tx_db : Db.in_tx Db.t) : (unit, Error.t) result =
  Db.lift_db_result ~context:"Tx.savepoint" tx_db
    (Raw_ffi.ocaml_orm_tx_savepoint (Db.to_raw tx_db) name)

(** Releases a named savepoint inside active transaction [tx_db].
    @param name SQL savepoint identifier.
    @param tx_db Active transactional connection handle.
    @return [Ok ()] or error. *)
let release_savepoint ~(name : string) (tx_db : Db.in_tx Db.t) :
    (unit, Error.t) result =
  Db.lift_db_result ~context:"Tx.release_savepoint" tx_db
    (Raw_ffi.ocaml_orm_tx_release_savepoint (Db.to_raw tx_db) name)

(** Rolls back to a named savepoint inside active transaction [tx_db].
    @param name SQL savepoint identifier.
    @param tx_db Active transactional connection handle.
    @return [Ok ()] or error. *)
let rollback_to_savepoint ~(name : string) (tx_db : Db.in_tx Db.t) :
    (unit, Error.t) result =
  Db.lift_db_result ~context:"Tx.rollback_to_savepoint" tx_db
    (Raw_ffi.ocaml_orm_tx_rollback_to_savepoint (Db.to_raw tx_db) name)

(** Executes [f] inside a nested savepoint [name], releasing the savepoint on
    [Ok] and rolling back to [name] on [Error].
    @param name SQL savepoint identifier.
    @param tx_db Active transactional connection handle.
    @param f Nested transactional computation.
    @return Result of [f]. *)
let with_savepoint ~(name : string) (tx_db : Db.in_tx Db.t)
    (f : Db.in_tx Db.t -> ('a, Error.t) result) : ('a, Error.t) result =
  let* () = savepoint ~name tx_db in
  match f tx_db with
  | Ok v ->
      let+ () = release_savepoint ~name tx_db in
      v
  | Error err ->
      let _ignored1 : (unit, Error.t) result =
        rollback_to_savepoint ~name tx_db
      in
      let _ignored2 : (unit, Error.t) result = release_savepoint ~name tx_db in
      Error err
