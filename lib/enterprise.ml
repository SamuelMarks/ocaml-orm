(** Enterprise database primitives: RFC 4122 UUID v4, ANSI ODBC diagnostics,
    and IBM Db2 Workload Manager (WLM) / isolation controls. *)

(** Transaction isolation level for ODBC 3.52 and IBM Db2 CLI connections. *)
type isolation =
  | Uncommitted_read  (** `READ UNCOMMITTED` / Db2 `UR`. *)
  | Cursor_stability  (** `READ COMMITTED` / Db2 `CS`. *)
  | Read_stability  (** `REPEATABLE READ` / Db2 `RS`. *)
  | Repeatable_read  (** `SERIALIZABLE` / Db2 `RR`. *)

(** Maps {!isolation} to C `ocaml_orm_isolation_t` integer constant.
    @param iso Isolation level.
    @return Integer C enum constant. *)
let isolation_to_c : isolation -> int = function
  | Uncommitted_read -> Raw_ffi.Ocaml_orm_isolation.ocaml_orm_isolation_ur
  | Cursor_stability -> Raw_ffi.Ocaml_orm_isolation.ocaml_orm_isolation_cs
  | Read_stability -> Raw_ffi.Ocaml_orm_isolation.ocaml_orm_isolation_rs
  | Repeatable_read -> Raw_ffi.Ocaml_orm_isolation.ocaml_orm_isolation_rr

(** Cryptographically seeded RFC 4122 UUID v4 generator. *)
module Uuid = struct
  (** Generates a lowercase 36-character RFC 4122 UUID v4 string.
      @param () Unit argument.
      @return 36-character UUID v4 string or {!Error.Crypto}. *)
  let v4 () : (string, Error.t) result =
    Error.lift_raw ~context:"Enterprise.Uuid.v4" (Raw_ffi.ocaml_orm_uuid_v4 ())
end

(** ANSI/ISO ODBC 3.52 connection diagnostics and isolation level controls. *)
module Odbc = struct
  (** Queries the 5-character ANSI `SQLSTATE` on [db] (`"00000"` when none).
      @param db Active database connection handle.
      @return 5-character `SQLSTATE` string or error. *)
  let sqlstate (db : _ Db.t) : (string, Error.t) result =
    Db.lift_db_result ~context:"Enterprise.Odbc.sqlstate" db
      (Raw_ffi.ocaml_orm_odbc_get_sqlstate (Db.to_raw db))

  (** Configures the transaction isolation level on an ODBC connection.
      @param iso Target transaction {!isolation} level.
      @param db Active ODBC database connection handle.
      @return [Ok ()] or error. *)
  let set_isolation (iso : isolation) (db : _ Db.t) : (unit, Error.t) result =
    Db.lift_db_result ~context:"Enterprise.Odbc.set_isolation" db
      (Raw_ffi.ocaml_orm_odbc_set_isolation (Db.to_raw db) (isolation_to_c iso))
end

(** IBM Db2 (LUW, z/OS, IBM i) Workload Manager client registers and schema controls. *)
module Db2 = struct
  (** Populates IBM Db2 Workload Manager (WLM) client accounting registers on [db].
      @param userid Client end-user identifier (`SQL_ATTR_INFO_USERID`).
      @param wrkstn Client workstation name (`SQL_ATTR_INFO_WRKSTNNAME`).
      @param applname Client application name (`SQL_ATTR_INFO_APPLNAME`).
      @param acctstr Client accounting string (`SQL_ATTR_INFO_ACCTSTR`).
      @param db Active Db2 database connection handle.
      @return [Ok ()] or error. *)
  let set_client_info ~(userid : string) ~(wrkstn : string)
      ~(applname : string) ~(acctstr : string) (db : _ Db.t) :
      (unit, Error.t) result =
    Db.lift_db_result ~context:"Enterprise.Db2.set_client_info" db
      (Raw_ffi.ocaml_orm_db2_set_client_info (Db.to_raw db) userid wrkstn
         applname acctstr)

  (** Executes `SET CURRENT SCHEMA` on an IBM Db2 connection.
      @param schema_name Target Db2 schema identifier.
      @param db Active Db2 database connection handle.
      @return [Ok ()] or error. *)
  let set_schema (schema_name : string) (db : _ Db.t) : (unit, Error.t) result =
    Db.lift_db_result ~context:"Enterprise.Db2.set_schema" db
      (Raw_ffi.ocaml_orm_db2_set_schema (Db.to_raw db) schema_name)

  (** Configures the session isolation level (`UR`, `CS`, `RS`, `RR`) on [db].
      @param iso Target Db2 {!isolation} level.
      @param db Active Db2 database connection handle.
      @return [Ok ()] or error. *)
  let set_isolation (iso : isolation) (db : _ Db.t) : (unit, Error.t) result =
    Db.lift_db_result ~context:"Enterprise.Db2.set_isolation" db
      (Raw_ffi.ocaml_orm_db2_set_isolation (Db.to_raw db) (isolation_to_c iso))
end
