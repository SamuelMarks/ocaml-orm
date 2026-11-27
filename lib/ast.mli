(** Phantom-dialect safe fluent SQL AST query builder and multi-dialect compiler. *)

(** IBM Db2 query-level isolation level (`WITH UR`/`CS`/`RS`/`RR`). *)
type db2_isolation =
  | Uncommitted_read  (** `WITH UR` — dirty reads permitted. *)
  | Cursor_stability  (** `WITH CS` — row lock held while cursor positioned. *)
  | Read_stability  (** `WITH RS` — qualifying rows locked for transaction. *)
  | Repeatable_read  (** `WITH RR` — full serializable scan lock. *)

(** Fluent arena-backed SQL AST query builder parameterized by phantom ['dialect]
    (e.g. {!Dialect.any_dialect}, {!Dialect.db2}, {!Dialect.postgres}). *)
type +'dialect t

(** Releases [ast]'s underlying C arena deterministically (idempotent).
    @param ast AST query handle.
    @return [Ok ()] or error. *)
val close : _ t -> (unit, Error.t) result

(** Specializes a portable {!Dialect.any_dialect} query to a concrete phantom ['dialect].
    @param ast Portable AST query handle.
    @return Phantom-retagged `'dialect t` sharing the same arena. *)
val for_dialect : Dialect.any_dialect t -> 'dialect t

(** Creates a `SELECT` query builder for [table].
    @param alias Optional SQL table alias (default `""`).
    @param table Target SQL table name.
    @return New `'d t` query handle or error. *)
val select : ?alias:string -> string -> ('d t, Error.t) result

(** Creates an `INSERT INTO` query builder for [table].
    @param table Target SQL table name.
    @return New `'d t` query handle or error. *)
val insert : string -> ('d t, Error.t) result

(** Creates an `UPDATE` query builder for [table].
    @param table Target SQL table name.
    @return New `'d t` query handle or error. *)
val update : string -> ('d t, Error.t) result

(** Creates a `DELETE FROM` query builder for [table].
    @param table Target SQL table name.
    @return New `'d t` query handle or error. *)
val delete : string -> ('d t, Error.t) result

(** Creates a dialect-portable `UPSERT` AST builder from sealed [schema].
    @param schema Sealed table schema descriptor.
    @return New `'d t` query handle or error. *)
val upsert : (_, _) Schema.t -> ('d t, Error.t) result

(** Enables `SELECT DISTINCT` on [ast].
    @param ast Target AST query builder.
    @return Same [ast] handle for fluent chaining or error. *)
val distinct : 'd t -> ('d t, Error.t) result

(** Appends one or more projection column expressions to [ast].
    @param cols Ordered list of SQL column names or expressions.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val columns : string list -> 'd t -> ('d t, Error.t) result

(** Appends a SQL function projection `FUNC(arg) AS alias` to [ast].
    @param alias Optional result column alias (default `""`).
    @param func SQL function name (`"COUNT"`, `"SUM"`, `"MAX"`, etc.).
    @param arg Argument expression (`"*"`, `"amount"`, etc.).
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val func_col :
  ?alias:string -> func:string -> arg:string -> 'd t -> ('d t, Error.t) result

(** Appends a `CAST(col AS target_type) AS alias` projection column to [ast].
    @param alias Optional result column alias (default `""`).
    @param col Source column or expression.
    @param target_type Target SQL type name.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val cast_col :
  ?alias:string ->
  col:string ->
  target_type:string ->
  'd t ->
  ('d t, Error.t) result

(** Appends an analytic window function `func_expr OVER (PARTITION BY ... ORDER BY ...)` to [ast].
    @param partition_by Optional `PARTITION BY` column expression (default `""`).
    @param order_by Optional `ORDER BY` clause inside `OVER` (default `""`).
    @param alias Optional output column alias (default `""`).
    @param func_expr Window function expression (e.g. `"ROW_NUMBER()"`).
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val window_over :
  ?partition_by:string ->
  ?order_by:string ->
  ?alias:string ->
  func_expr:string ->
  'd t ->
  ('d t, Error.t) result

(** Appends a raw SQL `WHERE` predicate joined via `AND`.
    @param pred Raw SQL predicate expression.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val where_raw : string -> 'd t -> ('d t, Error.t) result

(** Appends a raw SQL `WHERE` predicate joined via `OR`.
    @param pred Raw SQL predicate expression.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val or_where_raw : string -> 'd t -> ('d t, Error.t) result

(** Appends `col = 'val'` (escaped string literal) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v UTF-8 string value.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val eq_text :
  ?use_or:bool -> col:string -> string -> 'd t -> ('d t, Error.t) result

(** Appends `col != 'val'` (escaped string literal) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v UTF-8 string value.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val neq_text :
  ?use_or:bool -> col:string -> string -> 'd t -> ('d t, Error.t) result

(** Appends `col LIKE pattern` joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param pattern SQL `LIKE` pattern string.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val like_text :
  ?use_or:bool -> col:string -> string -> 'd t -> ('d t, Error.t) result

(** Appends `col = n` (64-bit integer) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v 64-bit signed integer.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val eq_i64 :
  ?use_or:bool -> col:string -> int64 -> 'd t -> ('d t, Error.t) result

(** Appends `col != n` (64-bit integer) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v 64-bit signed integer.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val neq_i64 :
  ?use_or:bool -> col:string -> int64 -> 'd t -> ('d t, Error.t) result

(** Appends `col < n` (64-bit integer) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v 64-bit signed integer.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val lt_i64 :
  ?use_or:bool -> col:string -> int64 -> 'd t -> ('d t, Error.t) result

(** Appends `col <= n` (64-bit integer) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v 64-bit signed integer.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val lte_i64 :
  ?use_or:bool -> col:string -> int64 -> 'd t -> ('d t, Error.t) result

(** Appends `col > n` (64-bit integer) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v 64-bit signed integer.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val gt_i64 :
  ?use_or:bool -> col:string -> int64 -> 'd t -> ('d t, Error.t) result

(** Appends `col >= n` (64-bit integer) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v 64-bit signed integer.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val gte_i64 :
  ?use_or:bool -> col:string -> int64 -> 'd t -> ('d t, Error.t) result

(** Appends an exact 38-digit decimal comparison `col <op> dec` joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param op SQL comparison operator (`"="`, `"!="`, `"<"`, `"<="`, `">"`, `">="`).
    @param col SQL column name.
    @param dec Exact 38-digit decimal operand.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val cmp_decimal :
  ?use_or:bool ->
  op:string ->
  col:string ->
  Decimal.t ->
  'd t ->
  ('d t, Error.t) result

(** Appends `col BETWEEN low AND high` (64-bit integers).
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param low Inclusive lower bound.
    @param high Inclusive upper bound.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val between_i64 :
  ?use_or:bool ->
  col:string ->
  low:int64 ->
  high:int64 ->
  'd t ->
  ('d t, Error.t) result

(** Appends `col IS NULL` or `col IS NOT NULL`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param negate When [true], emits `IS NOT NULL` (default [false]).
    @param col SQL column name.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val is_null :
  ?use_or:bool -> ?negate:bool -> string -> 'd t -> ('d t, Error.t) result

(** Appends `col IN (n1, n2, ...)` from a non-empty list of 64-bit integers.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param values Non-empty list of 64-bit integers.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val in_i64 :
  ?use_or:bool -> col:string -> int64 list -> 'd t -> ('d t, Error.t) result

(** Appends `[NOT] EXISTS (subquery)` predicate.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param negate When [true], emits `NOT EXISTS` (default [false]).
    @param subquery Correlated or uncorrelated `SELECT` subquery AST.
    @param ast Outer AST query builder.
    @return Updated [ast] or error. *)
val exists_subquery :
  ?use_or:bool -> ?negate:bool -> _ t -> 'd t -> ('d t, Error.t) result

(** Appends an `INNER JOIN table ON on_left = on_right` clause.
    @param table Joined SQL table name.
    @param on_left Left equijoin column reference.
    @param on_right Right equijoin column reference.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val join :
  table:string -> on_left:string -> on_right:string -> 'd t -> ('d t, Error.t) result

(** Appends a `LEFT JOIN table ON on_left = on_right` clause.
    @param table Joined SQL table name.
    @param on_left Left equijoin column reference.
    @param on_right Right equijoin column reference.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val left_join :
  table:string -> on_left:string -> on_right:string -> 'd t -> ('d t, Error.t) result

(** Appends a `RIGHT JOIN table ON on_left = on_right` clause.
    @param table Joined SQL table name.
    @param on_left Left equijoin column reference.
    @param on_right Right equijoin column reference.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val right_join :
  table:string -> on_left:string -> on_right:string -> 'd t -> ('d t, Error.t) result

(** Sets the `GROUP BY` column list on [ast].
    @param cols Non-empty list of grouping column expressions.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val group_by : string list -> 'd t -> ('d t, Error.t) result

(** Sets the `HAVING` predicate expression on [ast].
    @param pred Raw SQL `HAVING` predicate.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val having : string -> 'd t -> ('d t, Error.t) result

(** Appends an `ORDER BY col [ASC|DESC]` clause to [ast].
    @param desc When [true], sorts `DESC`; when [false] (default), sorts `ASC`.
    @param col SQL column expression.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val order_by : ?desc:bool -> string -> 'd t -> ('d t, Error.t) result

(** Configures `LIMIT` and optional `OFFSET` pagination on [ast].
    @param offset Optional 0-based row offset.
    @param limit Maximum row count (`>= 0`).
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val limit : ?offset:int -> int -> 'd t -> ('d t, Error.t) result

(** Prepends a `WITH alias AS (cte_query)` Common Table Expression to [ast].
    @param alias CTE table identifier.
    @param cte Subquery AST forming the CTE body.
    @param ast Outer AST query builder.
    @return Updated [ast] or error. *)
val with_cte : alias:string -> _ t -> 'd t -> ('d t, Error.t) result

(** Appends a `UNION` or `UNION ALL` branch query to [ast].
    @param all When [true], emits `UNION ALL`; when [false] (default), emits `UNION`.
    @param branch Second `SELECT` AST query.
    @param ast First AST query builder.
    @return Updated [ast] or error. *)
val union : ?all:bool -> _ t -> 'd t -> ('d t, Error.t) result

(** Assigns a UTF-8 string column value for `INSERT`, `UPDATE`, or `UPSERT`.
    @param col SQL column name.
    @param v UTF-8 string value.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val set_text : col:string -> string -> 'd t -> ('d t, Error.t) result

(** Assigns a 64-bit integer column value for `INSERT`, `UPDATE`, or `UPSERT`.
    @param col SQL column name.
    @param v 64-bit integer value.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val set_i64 : col:string -> int64 -> 'd t -> ('d t, Error.t) result

(** Assigns a boolean column value for `INSERT`, `UPDATE`, or `UPSERT`.
    @param col SQL column name.
    @param v Boolean value.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val set_bool : col:string -> bool -> 'd t -> ('d t, Error.t) result

(** Assigns an exact 38-digit decimal column value for `INSERT`, `UPDATE`, or `UPSERT`.
    @param col SQL column name.
    @param v {!Decimal.t} value.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val set_decimal : col:string -> Decimal.t -> 'd t -> ('d t, Error.t) result

(** Assigns SQL `NULL` to [col] for `INSERT` or `UPDATE`.
    @param col SQL column name.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val set_null : col:string -> 'd t -> ('d t, Error.t) result

(** Enables row-level locking (`FOR UPDATE` or Db2 `FOR FETCH ONLY`).
    @param read_only When [true], requests shared/read-only fetch mode (default [false]).
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val for_update : ?read_only:bool -> 'd t -> ('d t, Error.t) result

(** Attaches an IBM Db2 query-level isolation clause (`WITH UR`/`CS`/`RS`/`RR`),
    statically restricted to {!Dialect.db2} AST queries.
    @param iso Target Db2 isolation level.
    @param ast Db2-typed AST query builder.
    @return Updated `Dialect.db2 t` or error. *)
val with_db2_isolation :
  db2_isolation -> Dialect.db2 t -> (Dialect.db2 t, Error.t) result

(** Appends a `RETURNING` (or Db2 `SELECT ... FROM FINAL TABLE (...)`) projection list.
    @param cols Non-empty list of column names to return.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
val returning : string list -> 'd t -> ('d t, Error.t) result

(** Compiles [ast] into dialect-specific SQL text for [dialect].
    @param dialect Target runtime SQL dialect.
    @param ast AST query handle.
    @return Rendered SQL string or error. *)
val to_sql : Dialect.t -> _ t -> (string, Error.t) result

(** Executes [ast] against [db] and returns any produced rows as {!Abstract_row.t}.
    @param db Active database connection handle.
    @param ast AST query handle.
    @return Dynamic result set {!Abstract_row.t} or error. *)
val exec : _ Db.t -> _ t -> (Abstract_row.t, Error.t) result
