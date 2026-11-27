(** Phantom-typed database transactions and nested SQL savepoints.

    Top-level transactions transition {!Db.outside_tx} handles into {!Db.in_tx}
    handles statically, while savepoints require an active {!Db.in_tx} scope at
    compile time. *)

(** Begins a database transaction on [db], returning a phantom-typed {!Db.in_tx}
    handle.
    @param db Active connection outside of a transaction.
    @return Phantom-retagged {!Db.in_tx} handle or error. *)
val begin_ : Db.outside_tx Db.t -> (Db.in_tx Db.t, Error.t) result

(** Commits an active transaction on [tx_db].
    @param tx_db Connection inside an active transaction.
    @return [Ok ()] or commit error. *)
val commit : Db.in_tx Db.t -> (unit, Error.t) result

(** Rolls back an active transaction on [tx_db].
    @param tx_db Connection inside an active transaction.
    @return [Ok ()] or rollback error. *)
val rollback : Db.in_tx Db.t -> (unit, Error.t) result

(** Executes [f] inside an atomic database transaction, automatically committing
    on [Ok] and rolling back on [Error].
    @param db Active connection outside of a transaction.
    @param f Scoped transactional body receiving {!Db.in_tx}.
    @return Result of [f]. *)
val with_transaction :
  Db.outside_tx Db.t -> (Db.in_tx Db.t -> ('a, Error.t) result) -> ('a, Error.t) result

(** Creates a named savepoint inside active transaction [tx_db].
    @param name SQL savepoint identifier.
    @param tx_db Active transactional connection handle.
    @return [Ok ()] or error. *)
val savepoint : name:string -> Db.in_tx Db.t -> (unit, Error.t) result

(** Releases a named savepoint inside active transaction [tx_db].
    @param name SQL savepoint identifier.
    @param tx_db Active transactional connection handle.
    @return [Ok ()] or error. *)
val release_savepoint : name:string -> Db.in_tx Db.t -> (unit, Error.t) result

(** Rolls back to a named savepoint inside active transaction [tx_db].
    @param name SQL savepoint identifier.
    @param tx_db Active transactional connection handle.
    @return [Ok ()] or error. *)
val rollback_to_savepoint :
  name:string -> Db.in_tx Db.t -> (unit, Error.t) result

(** Executes [f] inside a nested savepoint [name], releasing the savepoint on
    [Ok] and rolling back to [name] (then releasing it) on [Error].
    @param name SQL savepoint identifier.
    @param tx_db Active transactional connection handle.
    @param f Nested transactional computation.
    @return Result of [f]. *)
val with_savepoint :
  name:string ->
  Db.in_tx Db.t ->
  (Db.in_tx Db.t -> ('a, Error.t) result) ->
  ('a, Error.t) result
