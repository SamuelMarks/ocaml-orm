(** Enterprise database primitives: RFC 4122 UUID v4, ANSI ODBC diagnostics,
    and IBM Db2 Workload Manager (WLM) / isolation controls. *)

(** Transaction isolation level for ODBC 3.52 and IBM Db2 CLI connections. *)
type isolation =
  | Uncommitted_read  (** `READ UNCOMMITTED` / Db2 `UR`. *)
  | Cursor_stability  (** `READ COMMITTED` / Db2 `CS`. *)
  | Read_stability  (** `REPEATABLE READ` / Db2 `RS`. *)
  | Repeatable_read  (** `SERIALIZABLE` / Db2 `RR`. *)

(** Cryptographically seeded RFC 4122 UUID v4 generator. *)
module Uuid : sig
  (** Generates a lowercase 36-character RFC 4122 UUID v4 string.
      @param () Unit argument.
      @return 36-character UUID v4 string or {!Error.Crypto}. *)
  val v4 : unit -> (string, Error.t) result
end

(** ANSI/ISO ODBC 3.52 connection diagnostics and isolation level controls. *)
module Odbc : sig
  (** Queries the 5-character ANSI `SQLSTATE` on [db] (`"00000"` when none).
      @param db Active database connection handle.
      @return 5-character `SQLSTATE` string or error. *)
  val sqlstate : _ Db.t -> (string, Error.t) result

  (** Configures the transaction isolation level on an ODBC connection.
      @param iso Target transaction {!isolation} level.
      @param db Active ODBC database connection handle.
      @return [Ok ()] or error. *)
  val set_isolation : isolation -> _ Db.t -> (unit, Error.t) result
end

(** IBM Db2 (LUW, z/OS, IBM i) Workload Manager client registers and schema controls. *)
module Db2 : sig
  (** Populates IBM Db2 Workload Manager (WLM) client accounting registers on [db].
      @param userid Client end-user identifier (`SQL_ATTR_INFO_USERID`).
      @param wrkstn Client workstation name (`SQL_ATTR_INFO_WRKSTNNAME`).
      @param applname Client application name (`SQL_ATTR_INFO_APPLNAME`).
      @param acctstr Client accounting string (`SQL_ATTR_INFO_ACCTSTR`).
      @param db Active Db2 database connection handle.
      @return [Ok ()] or error. *)
  val set_client_info :
    userid:string ->
    wrkstn:string ->
    applname:string ->
    acctstr:string ->
    _ Db.t ->
    (unit, Error.t) result

  (** Executes `SET CURRENT SCHEMA` on an IBM Db2 connection.
      @param schema_name Target Db2 schema identifier.
      @param db Active Db2 database connection handle.
      @return [Ok ()] or error. *)
  val set_schema : string -> _ Db.t -> (unit, Error.t) result

  (** Configures the session isolation level (`UR`, `CS`, `RS`, `RR`) on [db].
      @param iso Target Db2 {!isolation} level.
      @param db Active Db2 database connection handle.
      @return [Ok ()] or error. *)
  val set_isolation : isolation -> _ Db.t -> (unit, Error.t) result
end
