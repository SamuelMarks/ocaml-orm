(** Deterministic hash-routed horizontal database sharding and scatter-gather queries. *)

open Result_syntax

(** Hash-routed database shard manager handle. *)
type t = {
  raw : Raw_ffi.ocaml_orm_shard;  (** Underlying custom-block C shard handle. *)
  mutable closed : bool;  (** Tracks idempotent explicit closure. *)
}

(** Ensures [shard] has not been explicitly closed.
    @param shard Shard manager handle.
    @return [Ok ()] when open, or [Error Closed_handle]. *)
let ensure_open (shard : t) : (unit, Error.t) result =
  if shard.closed then fail Error.Closed_handle "Sharding handle is closed"
  else Ok ()

(** Creates a new shard manager configured with [num_shards] slots (`>= 1`).
    @param num_shards Total shard slot count (`>= 1`).
    @return Initialized shard manager {!t} or error. *)
let create ~(num_shards : int) : (t, Error.t) result =
  let* () =
    guard (num_shards > 0) Error.Validation
      "Sharding.create: num_shards must be >= 1"
  in
  let+ raw =
    Error.lift_raw ~context:"Sharding.create"
      (Raw_ffi.ocaml_orm_shard_create num_shards)
  in
  { raw; closed = false }

(** Releases [shard] idempotently without closing caller-owned node connections.
    @param shard Shard manager handle.
    @return [Ok ()] or error. *)
let close (shard : t) : (unit, Error.t) result =
  if shard.closed then Ok ()
  else (
    shard.closed <- true;
    Error.lift_raw ~context:"Sharding.close"
      (Raw_ffi.ocaml_orm_shard_free shard.raw))

(** Binds live database connection [db] to 0-based slot [shard_idx].
    @param shard_idx 0-based shard slot index (`0 .. num_shards - 1`).
    @param db Live database connection for that shard.
    @param shard Shard manager handle.
    @return [Ok ()] or error. *)
let add_node ~(shard_idx : int) (db : _ Db.t) (shard : t) :
    (unit, Error.t) result =
  let* () = ensure_open shard in
  let* () =
    guard (shard_idx >= 0) Error.Out_of_range
      "Sharding.add_node: shard_idx must be >= 0"
  in
  Error.lift_raw ~context:"Sharding.add_node"
    (Raw_ffi.ocaml_orm_shard_add_node shard.raw shard_idx (Db.to_raw db))

(** Computes the deterministic 0-based shard slot index for 64-bit key [key].
    @param shard Shard manager handle.
    @param key 64-bit integer shard routing key.
    @return 0-based shard slot index or error. *)
let route_int64 (shard : t) (key : int64) : (int, Error.t) result =
  let* () = ensure_open shard in
  Error.lift_raw ~context:"Sharding.route_int64"
    (Raw_ffi.ocaml_orm_shard_route_i64 shard.raw key)

(** Computes the deterministic 0-based shard slot index for string key [key].
    @param shard Shard manager handle.
    @param key UTF-8 shard routing key.
    @return 0-based shard slot index or error. *)
let route_string (shard : t) (key : string) : (int, Error.t) result =
  let* () = ensure_open shard in
  Error.lift_raw ~context:"Sharding.route_string"
    (Raw_ffi.ocaml_orm_shard_route_str shard.raw key)

(** Executes [sql] across every configured shard node and merges all returned
    rows into a single {!Abstract_row.t} result set.
    @param shard Shard manager handle.
    @param sql `SELECT` query executed across all shards.
    @return Merged {!Abstract_row.t} result set or error. *)
let scatter_gather_query (shard : t) (sql : string) :
    (Abstract_row.t, Error.t) result =
  let* () = ensure_open shard in
  let+ rs =
    Error.lift_raw ~context:"Sharding.scatter_gather_query"
      (Raw_ffi.ocaml_orm_shard_scatter_gather_sql shard.raw sql)
  in
  Abstract_row.of_raw rs
