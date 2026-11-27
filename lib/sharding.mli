(** Deterministic hash-routed horizontal database sharding and scatter-gather queries. *)

(** Hash-routed database shard manager handle. *)
type t

(** Creates a new shard manager configured with [num_shards] slots (`>= 1`).
    @param num_shards Total shard slot count (`>= 1`).
    @return Initialized shard manager {!t} or error. *)
val create : num_shards:int -> (t, Error.t) result

(** Releases [shard] idempotently without closing caller-owned node connections.
    @param shard Shard manager handle.
    @return [Ok ()] or error. *)
val close : t -> (unit, Error.t) result

(** Binds live database connection [db] to 0-based slot [shard_idx].
    @param shard_idx 0-based shard slot index (`0 .. num_shards - 1`).
    @param db Live database connection for that shard.
    @param shard Shard manager handle.
    @return [Ok ()] or error. *)
val add_node : shard_idx:int -> _ Db.t -> t -> (unit, Error.t) result

(** Computes the deterministic 0-based shard slot index for 64-bit key [key].
    @param shard Shard manager handle.
    @param key 64-bit integer shard routing key.
    @return 0-based shard slot index or error. *)
val route_int64 : t -> int64 -> (int, Error.t) result

(** Computes the deterministic 0-based shard slot index for string key [key].
    @param shard Shard manager handle.
    @param key UTF-8 shard routing key.
    @return 0-based shard slot index or error. *)
val route_string : t -> string -> (int, Error.t) result

(** Executes [sql] across every configured shard node and merges all returned
    rows into a single {!Abstract_row.t} result set.
    @param shard Shard manager handle.
    @param sql `SELECT` query executed across all shards.
    @return Merged {!Abstract_row.t} result set or error. *)
val scatter_gather_query : t -> string -> (Abstract_row.t, Error.t) result
