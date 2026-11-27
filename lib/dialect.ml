(** Runtime SQL dialect identifiers and compile-time phantom dialect markers. *)

(** Phantom marker type representing SQLite / [memory://]. *)
type sqlite = private Sqlite_phantom  (** Uninhabited phantom marker. *)

(** Phantom marker type representing PostgreSQL. *)
type postgres = private Postgres_phantom  (** Uninhabited phantom marker. *)

(** Phantom marker type representing MySQL / MariaDB. *)
type mysql = private Mysql_phantom  (** Uninhabited phantom marker. *)

(** Phantom marker type representing IBM Db2 (LUW, z/OS, IBM i). *)
type db2 = private Db2_phantom  (** Uninhabited phantom marker. *)

(** Phantom marker type representing generic ANSI/ISO ODBC 3.52. *)
type odbc = private Odbc_phantom  (** Uninhabited phantom marker. *)

(** Phantom marker type representing a portable multi-dialect SQL AST. *)
type any_dialect = private Any_dialect_phantom  (** Uninhabited phantom marker. *)

(** Runtime SQL dialect enumeration for DDL generation and AST compilation. *)
type t =
  | Sqlite  (** SQLite 3 ([?] placeholders, [ON CONFLICT]). *)
  | Postgres  (** PostgreSQL ([$N] placeholders, [RETURNING]). *)
  | Mysql  (** MySQL / MariaDB ([ON DUPLICATE KEY UPDATE]). *)
  | Db2  (** IBM Db2 LUW / z/OS / i ([MERGE INTO], [FINAL TABLE], [WITH UR]). *)
  | Odbc  (** Generic ANSI/ISO ODBC 3.52 ([OFFSET ... FETCH NEXT]). *)
  | Memory  (** In-memory mock/test relational driver ([memory://]). *)

(** Converts {!t} to the underlying C [ocaml_orm_dialect_t] integer constant.
    @param d Runtime SQL dialect.
    @return Integer C enum constant. *)
let to_c (d : t) : int =
  match d with
  | Sqlite -> Raw_ffi.Ocaml_orm_dialect.ocaml_orm_dialect_sqlite
  | Postgres -> Raw_ffi.Ocaml_orm_dialect.ocaml_orm_dialect_postgres
  | Mysql -> Raw_ffi.Ocaml_orm_dialect.ocaml_orm_dialect_mysql
  | Db2 -> Raw_ffi.Ocaml_orm_dialect.ocaml_orm_dialect_db2
  | Odbc -> Raw_ffi.Ocaml_orm_dialect.ocaml_orm_dialect_odbc
  | Memory -> Raw_ffi.Ocaml_orm_dialect.ocaml_orm_dialect_memory

(** Renders {!t} as a canonical lowercase identifier string.
    @param d Runtime SQL dialect.
    @return Canonical name. *)
let to_string (d : t) : string =
  match d with
  | Sqlite -> "sqlite"
  | Postgres -> "postgres"
  | Mysql -> "mysql"
  | Db2 -> "db2"
  | Odbc -> "odbc"
  | Memory -> "memory"

(** Parses a case-insensitive dialect identifier string into {!t}.
    @param s Dialect name.
    @return Parsed {!t} or {!Error.Validation}. *)
let of_string (s : string) : (t, Error.t) result =
  match String.lowercase_ascii (String.trim s) with
  | "sqlite" | "sqlite3" -> Ok Sqlite
  | "postgres" | "postgresql" | "pg" -> Ok Postgres
  | "mysql" | "mariadb" -> Ok Mysql
  | "db2" | "ibm_db2" -> Ok Db2
  | "odbc" -> Ok Odbc
  | "memory" -> Ok Memory
  | _ ->
      Result_syntax.fail Error.Validation
        ("unsupported SQL dialect: " ^ s)

(** Checks whether [s] starts with [prefix] case-insensitively.
    @param prefix Lowercase prefix string.
    @param s Candidate string.
    @return [true] if [s] begins with [prefix]. *)
let starts_with_ci (prefix : string) (s : string) : bool =
  let plen = String.length prefix in
  if String.length s < plen then false
  else String.equal (String.lowercase_ascii (String.sub s 0 plen)) prefix

(** Infers the SQL {!t} dialect from a connection URL or file path.
    @param url Connection URL.
    @return Inferred {!t} dialect. *)
let of_url (url : string) : t =
  if starts_with_ci "postgres://" url || starts_with_ci "postgresql://" url then
    Postgres
  else if starts_with_ci "mysql://" url || starts_with_ci "mariadb://" url then
    Mysql
  else if starts_with_ci "db2://" url then Db2
  else if
    starts_with_ci "odbc://" url
    || starts_with_ci "driver=" url
    || starts_with_ci "dsn=" url
  then Odbc
  else if starts_with_ci "memory://" url then Memory
  else Sqlite

(** Total equality over {!t}.
    @param a Left dialect.
    @param b Right dialect.
    @return [true] when identical. *)
let equal (a : t) (b : t) : bool = Int.equal (to_c a) (to_c b)

(** Pretty-prints {!t}.
    @param fmt Destination formatter.
    @param d Dialect value.
    @return Unit after printing. *)
let pp (fmt : Format.formatter) (d : t) : unit =
  Format.pp_print_string fmt (to_string d)
