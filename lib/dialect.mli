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
val to_c : t -> int

(** Renders {!t} as a canonical lowercase identifier string.
    @param d Runtime SQL dialect.
    @return Canonical name (["sqlite"], ["postgres"], ["mysql"], ["db2"], ["odbc"], ["memory"]). *)
val to_string : t -> string

(** Parses a case-insensitive dialect identifier string into {!t}.
    @param s Dialect name (e.g. ["postgres"], ["postgresql"], ["mariadb"], ["db2"]).
    @return Parsed {!t} or {!Error.Validation}. *)
val of_string : string -> (t, Error.t) result

(** Infers the SQL {!t} dialect from a connection URL or file path.
    @param url Connection URL (e.g. ["postgres://..."], ["db2://..."], [":memory:"]).
    @return Inferred {!t} dialect. *)
val of_url : string -> t

(** Total equality over {!t}.
    @param a Left dialect.
    @param b Right dialect.
    @return [true] when identical. *)
val equal : t -> t -> bool

(** Pretty-prints {!t}.
    @param fmt Destination formatter.
    @param d Dialect value.
    @return Unit after printing. *)
val pp : Format.formatter -> t -> unit
