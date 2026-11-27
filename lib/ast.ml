(** Phantom-dialect safe fluent SQL AST query builder and multi-dialect compiler. *)

open Result_syntax

(** IBM Db2 query-level isolation level (`WITH UR`/`CS`/`RS`/`RR`). *)
type db2_isolation =
  | Uncommitted_read  (** `WITH UR` — dirty reads permitted. *)
  | Cursor_stability  (** `WITH CS` — row lock held while cursor positioned. *)
  | Read_stability  (** `WITH RS` — qualifying rows locked for transaction. *)
  | Repeatable_read  (** `WITH RR` — full serializable scan lock. *)

(** Fluent arena-backed SQL AST query builder parameterized by phantom ['dialect]. *)
type +'dialect t = {
  raw : Raw_ffi.ocaml_orm_ast;  (** Underlying custom-block C AST handle. *)
  mutable closed : bool;  (** Tracks idempotent explicit closure. *)
}

(** Ensures [ast] has not been explicitly closed.
    @param ast AST query handle.
    @return [Ok ()] when open, or [Error Closed_handle]. *)
let ensure_open (ast : _ t) : (unit, Error.t) result =
  if ast.closed then fail Error.Closed_handle "Ast handle is closed" else Ok ()

(** Releases [ast]'s underlying C arena deterministically (idempotent).
    @param ast AST query handle.
    @return [Ok ()] or error. *)
let close (ast : _ t) : (unit, Error.t) result =
  if ast.closed then Ok ()
  else (
    ast.closed <- true;
    Error.lift_raw ~context:"Ast.close" (Raw_ffi.ocaml_orm_ast_free ast.raw))

(** Specializes a portable {!Dialect.any_dialect} query to a concrete phantom ['dialect].
    @param ast Portable AST query handle.
    @return Phantom-retagged `'dialect t` sharing the same arena. *)
let for_dialect (ast : Dialect.any_dialect t) : 'dialect t =
  { raw = ast.raw; closed = ast.closed }

(** Creates a `SELECT` query builder for [table].
    @param alias Optional SQL table alias (default `""`).
    @param table Target SQL table name.
    @return New `'d t` query handle or error. *)
let select ?(alias : string = "") (table : string) : ('d t, Error.t) result =
  let+ raw =
    Error.lift_raw ~context:"Ast.select"
      (Raw_ffi.ocaml_orm_ast_new_select table alias)
  in
  { raw; closed = false }

(** Creates an `INSERT INTO` query builder for [table].
    @param table Target SQL table name.
    @return New `'d t` query handle or error. *)
let insert (table : string) : ('d t, Error.t) result =
  let+ raw =
    Error.lift_raw ~context:"Ast.insert"
      (Raw_ffi.ocaml_orm_ast_new_insert table)
  in
  { raw; closed = false }

(** Creates an `UPDATE` query builder for [table].
    @param table Target SQL table name.
    @return New `'d t` query handle or error. *)
let update (table : string) : ('d t, Error.t) result =
  let+ raw =
    Error.lift_raw ~context:"Ast.update"
      (Raw_ffi.ocaml_orm_ast_new_update table)
  in
  { raw; closed = false }

(** Creates a `DELETE FROM` query builder for [table].
    @param table Target SQL table name.
    @return New `'d t` query handle or error. *)
let delete (table : string) : ('d t, Error.t) result =
  let+ raw =
    Error.lift_raw ~context:"Ast.delete"
      (Raw_ffi.ocaml_orm_ast_new_delete table)
  in
  { raw; closed = false }

(** Creates a dialect-portable `UPSERT` AST builder from sealed [schema].
    @param schema Sealed table schema descriptor.
    @return New `'d t` query handle or error. *)
let upsert (schema : (_, _) Schema.t) : ('d t, Error.t) result =
  let* raw_s = Schema.to_raw schema in
  let+ raw =
    Error.lift_raw ~context:"Ast.upsert"
      (Raw_ffi.ocaml_orm_ast_new_upsert raw_s)
  in
  { raw; closed = false }

(** Enables `SELECT DISTINCT` on [ast].
    @param ast Target AST query builder.
    @return Same [ast] handle for fluent chaining or error. *)
let distinct (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.distinct"
      (Raw_ffi.ocaml_orm_ast_set_distinct ast.raw)
  in
  ast

(** Appends one or more projection column expressions to [ast].
    @param cols Ordered list of SQL column names or expressions.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let columns (cols : string list) (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let* () =
    guard (cols <> []) Error.Validation "Ast.columns: column list must be non-empty"
  in
  let+ () =
    iter_list
      (fun c ->
        Error.lift_raw ~context:"Ast.columns"
          (Raw_ffi.ocaml_orm_ast_add_column ast.raw c))
      cols
  in
  ast

(** Appends a SQL function projection `FUNC(arg) AS alias` to [ast].
    @param alias Optional result column alias (default `""`).
    @param func SQL function name (`"COUNT"`, `"SUM"`, `"MAX"`, etc.).
    @param arg Argument expression (`"*"`, `"amount"`, etc.).
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let func_col ?(alias : string = "") ~(func : string) ~(arg : string)
    (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.func_col"
      (Raw_ffi.ocaml_orm_ast_add_func_col ast.raw func arg alias)
  in
  ast

(** Appends a `CAST(col AS target_type) AS alias` projection column to [ast].
    @param alias Optional result column alias (default `""`).
    @param col Source column or expression.
    @param target_type Target SQL type name.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let cast_col ?(alias : string = "") ~(col : string) ~(target_type : string)
    (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.cast_col"
      (Raw_ffi.ocaml_orm_ast_add_cast_col ast.raw col target_type alias)
  in
  ast

(** Appends an analytic window function `func_expr OVER (PARTITION BY ... ORDER BY ...)` to [ast].
    @param partition_by Optional `PARTITION BY` column expression (default `""`).
    @param order_by Optional `ORDER BY` clause inside `OVER` (default `""`).
    @param alias Optional output column alias (default `""`).
    @param func_expr Window function expression (e.g. `"ROW_NUMBER()"`).
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let window_over ?(partition_by : string = "") ?(order_by : string = "")
    ?(alias : string = "") ~(func_expr : string) (ast : 'd t) :
    ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.window_over"
      (Raw_ffi.ocaml_orm_ast_add_window_col ast.raw func_expr partition_by
         order_by alias)
  in
  ast

(** Appends a raw SQL `WHERE` predicate joined via `AND`.
    @param pred Raw SQL predicate expression.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let where_raw (pred : string) (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.where_raw"
      (Raw_ffi.ocaml_orm_ast_where_raw ast.raw 0l pred)
  in
  ast

(** Appends a raw SQL `WHERE` predicate joined via `OR`.
    @param pred Raw SQL predicate expression.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let or_where_raw (pred : string) (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.or_where_raw"
      (Raw_ffi.ocaml_orm_ast_where_raw ast.raw 1l pred)
  in
  ast

(** Internal comparison helper on [ast].
    @param use_or Boolean OR combinator flag.
    @param is_str Whether [val_str] should be SQL-quoted as a string literal.
    @param op SQL comparison operator.
    @param col SQL column name.
    @param val_str Operand text.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let where_cmp ~(use_or : bool) ~(is_str : bool) ~(op : string) ~(col : string)
    (val_str : string) (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.where_cmp"
      (Raw_ffi.ocaml_orm_ast_where_cmp ast.raw
         (if use_or then 1l else 0l)
         col op val_str
         (if is_str then 1l else 0l))
  in
  ast

(** Appends `col = 'val'` (escaped string literal) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v UTF-8 string value.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let eq_text ?(use_or : bool = false) ~(col : string) (v : string) (ast : 'd t) :
    ('d t, Error.t) result =
  where_cmp ~use_or ~is_str:true ~op:"=" ~col v ast

(** Appends `col != 'val'` (escaped string literal) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v UTF-8 string value.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let neq_text ?(use_or : bool = false) ~(col : string) (v : string) (ast : 'd t)
    : ('d t, Error.t) result =
  where_cmp ~use_or ~is_str:true ~op:"!=" ~col v ast

(** Appends `col LIKE pattern` joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param pattern SQL `LIKE` pattern string.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let like_text ?(use_or : bool = false) ~(col : string) (pattern : string)
    (ast : 'd t) : ('d t, Error.t) result =
  where_cmp ~use_or ~is_str:true ~op:"LIKE" ~col pattern ast

(** Appends `col = n` (64-bit integer) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v 64-bit signed integer.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let eq_i64 ?(use_or : bool = false) ~(col : string) (v : int64) (ast : 'd t) :
    ('d t, Error.t) result =
  where_cmp ~use_or ~is_str:false ~op:"=" ~col (Int64.to_string v) ast

(** Appends `col != n` (64-bit integer) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v 64-bit signed integer.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let neq_i64 ?(use_or : bool = false) ~(col : string) (v : int64) (ast : 'd t) :
    ('d t, Error.t) result =
  where_cmp ~use_or ~is_str:false ~op:"!=" ~col (Int64.to_string v) ast

(** Appends `col < n` (64-bit integer) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v 64-bit signed integer.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let lt_i64 ?(use_or : bool = false) ~(col : string) (v : int64) (ast : 'd t) :
    ('d t, Error.t) result =
  where_cmp ~use_or ~is_str:false ~op:"<" ~col (Int64.to_string v) ast

(** Appends `col <= n` (64-bit integer) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v 64-bit signed integer.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let lte_i64 ?(use_or : bool = false) ~(col : string) (v : int64) (ast : 'd t) :
    ('d t, Error.t) result =
  where_cmp ~use_or ~is_str:false ~op:"<=" ~col (Int64.to_string v) ast

(** Appends `col > n` (64-bit integer) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v 64-bit signed integer.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let gt_i64 ?(use_or : bool = false) ~(col : string) (v : int64) (ast : 'd t) :
    ('d t, Error.t) result =
  where_cmp ~use_or ~is_str:false ~op:">" ~col (Int64.to_string v) ast

(** Appends `col >= n` (64-bit integer) joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param v 64-bit signed integer.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let gte_i64 ?(use_or : bool = false) ~(col : string) (v : int64) (ast : 'd t) :
    ('d t, Error.t) result =
  where_cmp ~use_or ~is_str:false ~op:">=" ~col (Int64.to_string v) ast

(** Appends an exact 38-digit decimal comparison `col <op> dec` joined via `AND` or `OR`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param op SQL comparison operator (`"="`, `"!="`, `"<"`, `"<="`, `">"`, `">="`).
    @param col SQL column name.
    @param dec Exact 38-digit decimal operand.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let cmp_decimal ?(use_or : bool = false) ~(op : string) ~(col : string)
    (dec : Decimal.t) (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.cmp_decimal"
      (Raw_ffi.ocaml_orm_ast_where_cmp_decimal ast.raw
         (if use_or then 1l else 0l)
         col op (Decimal.to_pod dec))
  in
  ast

(** Appends `col BETWEEN low AND high` (64-bit integers).
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param low Inclusive lower bound.
    @param high Inclusive upper bound.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let between_i64 ?(use_or : bool = false) ~(col : string) ~(low : int64)
    ~(high : int64) (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.between_i64"
      (Raw_ffi.ocaml_orm_ast_where_between_i64 ast.raw
         (if use_or then 1l else 0l)
         col low high)
  in
  ast

(** Appends `col IS NULL` or `col IS NOT NULL`.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param negate When [true], emits `IS NOT NULL` (default [false]).
    @param col SQL column name.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let is_null ?(use_or : bool = false) ?(negate : bool = false) (col : string)
    (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.is_null"
      (Raw_ffi.ocaml_orm_ast_where_is_null ast.raw
         (if use_or then 1l else 0l)
         col
         (if negate then 1l else 0l))
  in
  ast

(** Appends `col IN (n1, n2, ...)` from a non-empty list of 64-bit integers.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param col SQL column name.
    @param values Non-empty list of 64-bit integers.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let in_i64 ?(use_or : bool = false) ~(col : string) (values : int64 list)
    (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let* () =
    guard (values <> []) Error.Validation "Ast.in_i64: value list must be non-empty"
  in
  let csv = String.concat "," (List.map Int64.to_string values) in
  let+ () =
    Error.lift_raw ~context:"Ast.in_i64"
      (Raw_ffi.ocaml_orm_ast_where_in_csv ast.raw
         (if use_or then 1l else 0l)
         col csv)
  in
  ast

(** Appends `[NOT] EXISTS (subquery)` predicate.
    @param use_or When [true], joins with `OR` instead of `AND` (default [false]).
    @param negate When [true], emits `NOT EXISTS` (default [false]).
    @param subquery Correlated or uncorrelated `SELECT` subquery AST.
    @param ast Outer AST query builder.
    @return Updated [ast] or error. *)
let exists_subquery ?(use_or : bool = false) ?(negate : bool = false)
    (subquery : _ t) (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let* () = ensure_open subquery in
  let+ () =
    Error.lift_raw ~context:"Ast.exists_subquery"
      (Raw_ffi.ocaml_orm_ast_where_exists ast.raw
         (if use_or then 1l else 0l)
         subquery.raw
         (if negate then 1l else 0l))
  in
  ast

(** Appends an `INNER JOIN table ON on_left = on_right` clause.
    @param table Joined SQL table name.
    @param on_left Left equijoin column reference.
    @param on_right Right equijoin column reference.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let join ~(table : string) ~(on_left : string) ~(on_right : string)
    (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.join"
      (Raw_ffi.ocaml_orm_ast_add_join ast.raw "INNER" table on_left on_right)
  in
  ast

(** Appends a `LEFT JOIN table ON on_left = on_right` clause.
    @param table Joined SQL table name.
    @param on_left Left equijoin column reference.
    @param on_right Right equijoin column reference.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let left_join ~(table : string) ~(on_left : string) ~(on_right : string)
    (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.left_join"
      (Raw_ffi.ocaml_orm_ast_add_join ast.raw "LEFT" table on_left on_right)
  in
  ast

(** Appends a `RIGHT JOIN table ON on_left = on_right` clause.
    @param table Joined SQL table name.
    @param on_left Left equijoin column reference.
    @param on_right Right equijoin column reference.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let right_join ~(table : string) ~(on_left : string) ~(on_right : string)
    (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.right_join"
      (Raw_ffi.ocaml_orm_ast_add_join ast.raw "RIGHT" table on_left on_right)
  in
  ast

(** Sets the `GROUP BY` column list on [ast].
    @param cols Non-empty list of grouping column expressions.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let group_by (cols : string list) (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let* () =
    guard (cols <> []) Error.Validation "Ast.group_by: column list must be non-empty"
  in
  let+ () =
    Error.lift_raw ~context:"Ast.group_by"
      (Raw_ffi.ocaml_orm_ast_add_group_by ast.raw (String.concat "," cols))
  in
  ast

(** Sets the `HAVING` predicate expression on [ast].
    @param pred Raw SQL `HAVING` predicate.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let having (pred : string) (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.having"
      (Raw_ffi.ocaml_orm_ast_set_having ast.raw pred)
  in
  ast

(** Appends an `ORDER BY col [ASC|DESC]` clause to [ast].
    @param desc When [true], sorts `DESC`; when [false] (default), sorts `ASC`.
    @param col SQL column expression.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let order_by ?(desc : bool = false) (col : string) (ast : 'd t) :
    ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.order_by"
      (Raw_ffi.ocaml_orm_ast_add_order_by ast.raw col (if desc then 1l else 0l))
  in
  ast

(** Configures `LIMIT` and optional `OFFSET` pagination on [ast].
    @param offset Optional 0-based row offset.
    @param limit Maximum row count (`>= 0`).
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let limit ?(offset : int option) (limit : int) (ast : 'd t) :
    ('d t, Error.t) result =
  let* () = ensure_open ast in
  let* () =
    guard (limit >= 0) Error.Validation "Ast.limit: limit must be >= 0"
  in
  let off64 =
    match offset with Some o when o >= 0 -> Int64.of_int o | _ -> -1L
  in
  let+ () =
    Error.lift_raw ~context:"Ast.limit"
      (Raw_ffi.ocaml_orm_ast_set_limit_offset ast.raw
         (Int64.of_int limit) off64)
  in
  ast

(** Prepends a `WITH alias AS (cte_query)` Common Table Expression to [ast].
    @param alias CTE table identifier.
    @param cte Subquery AST forming the CTE body.
    @param ast Outer AST query builder.
    @return Updated [ast] or error. *)
let with_cte ~(alias : string) (cte : _ t) (ast : 'd t) : ('d t, Error.t) result
    =
  let* () = ensure_open ast in
  let* () = ensure_open cte in
  let+ () =
    Error.lift_raw ~context:"Ast.with_cte"
      (Raw_ffi.ocaml_orm_ast_add_cte ast.raw alias cte.raw)
  in
  ast

(** Appends a `UNION` or `UNION ALL` branch query to [ast].
    @param all When [true], emits `UNION ALL`; when [false] (default), emits `UNION`.
    @param branch Second `SELECT` AST query.
    @param ast First AST query builder.
    @return Updated [ast] or error. *)
let union ?(all : bool = false) (branch : _ t) (ast : 'd t) :
    ('d t, Error.t) result =
  let* () = ensure_open ast in
  let* () = ensure_open branch in
  let+ () =
    Error.lift_raw ~context:"Ast.union"
      (Raw_ffi.ocaml_orm_ast_add_union ast.raw branch.raw
         (if all then 1l else 0l))
  in
  ast

(** Assigns a UTF-8 string column value for `INSERT`, `UPDATE`, or `UPSERT`.
    @param col SQL column name.
    @param v UTF-8 string value.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let set_text ~(col : string) (v : string) (ast : 'd t) : ('d t, Error.t) result
    =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.set_text"
      (Raw_ffi.ocaml_orm_ast_assign ast.raw col v 1l)
  in
  ast

(** Assigns a 64-bit integer column value for `INSERT`, `UPDATE`, or `UPSERT`.
    @param col SQL column name.
    @param v 64-bit integer value.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let set_i64 ~(col : string) (v : int64) (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.set_i64"
      (Raw_ffi.ocaml_orm_ast_assign ast.raw col (Int64.to_string v) 0l)
  in
  ast

(** Assigns a boolean column value for `INSERT`, `UPDATE`, or `UPSERT`.
    @param col SQL column name.
    @param v Boolean value.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let set_bool ~(col : string) (v : bool) (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.set_bool"
      (Raw_ffi.ocaml_orm_ast_assign ast.raw col (if v then "1" else "0") 0l)
  in
  ast

(** Assigns an exact 38-digit decimal column value for `INSERT`, `UPDATE`, or `UPSERT`.
    @param col SQL column name.
    @param v {!Decimal.t} value.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let set_decimal ~(col : string) (v : Decimal.t) (ast : 'd t) :
    ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.set_decimal"
      (Raw_ffi.ocaml_orm_ast_assign_decimal ast.raw col (Decimal.to_pod v))
  in
  ast

(** Assigns SQL `NULL` to [col] for `INSERT` or `UPDATE`.
    @param col SQL column name.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let set_null ~(col : string) (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.set_null"
      (Raw_ffi.ocaml_orm_ast_assign ast.raw col "NULL" 0l)
  in
  ast

(** Enables row-level locking (`FOR UPDATE` or Db2 `FOR FETCH ONLY`).
    @param read_only When [true], requests shared/read-only fetch mode (default [false]).
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let for_update ?(read_only : bool = false) (ast : 'd t) : ('d t, Error.t) result
    =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.for_update"
      (Raw_ffi.ocaml_orm_ast_set_for_update ast.raw
         (if read_only then 1l else 0l))
  in
  ast

(** Maps {!db2_isolation} to C enum integer constant.
    @param iso Isolation level.
    @return C enum integer constant. *)
let iso_to_c : db2_isolation -> int = function
  | Uncommitted_read -> Raw_ffi.Ocaml_orm_isolation.ocaml_orm_isolation_ur
  | Cursor_stability -> Raw_ffi.Ocaml_orm_isolation.ocaml_orm_isolation_cs
  | Read_stability -> Raw_ffi.Ocaml_orm_isolation.ocaml_orm_isolation_rs
  | Repeatable_read -> Raw_ffi.Ocaml_orm_isolation.ocaml_orm_isolation_rr

(** Attaches an IBM Db2 query-level isolation clause (`WITH UR`/`CS`/`RS`/`RR`),
    statically restricted to {!Dialect.db2} AST queries.
    @param iso Target Db2 isolation level.
    @param ast Db2-typed AST query builder.
    @return Updated `Dialect.db2 t` or error. *)
let with_db2_isolation (iso : db2_isolation) (ast : Dialect.db2 t) :
    (Dialect.db2 t, Error.t) result =
  let* () = ensure_open ast in
  let+ () =
    Error.lift_raw ~context:"Ast.with_db2_isolation"
      (Raw_ffi.ocaml_orm_ast_set_db2_isolation ast.raw (iso_to_c iso))
  in
  ast

(** Appends a `RETURNING` (or Db2 `SELECT ... FROM FINAL TABLE (...)`) projection list.
    @param cols Non-empty list of column names to return.
    @param ast Target AST query builder.
    @return Updated [ast] or error. *)
let returning (cols : string list) (ast : 'd t) : ('d t, Error.t) result =
  let* () = ensure_open ast in
  let* () =
    guard (cols <> []) Error.Validation "Ast.returning: column list must be non-empty"
  in
  let+ () =
    Error.lift_raw ~context:"Ast.returning"
      (Raw_ffi.ocaml_orm_ast_add_returning ast.raw (String.concat "," cols))
  in
  ast

(** Compiles [ast] into dialect-specific SQL text for [dialect].
    @param dialect Target runtime SQL dialect.
    @param ast AST query handle.
    @return Rendered SQL string or error. *)
let to_sql (dialect : Dialect.t) (ast : _ t) : (string, Error.t) result =
  let* () = ensure_open ast in
  Error.lift_raw ~context:"Ast.to_sql"
    (Raw_ffi.ocaml_orm_ast_to_sql ast.raw (Dialect.to_c dialect))

(** Executes [ast] against [db] and returns any produced rows as {!Abstract_row.t}.
    @param db Active database connection handle.
    @param ast AST query handle.
    @return Dynamic result set {!Abstract_row.t} or error. *)
let exec (db : _ Db.t) (ast : _ t) : (Abstract_row.t, Error.t) result =
  let* () = ensure_open ast in
  let+ rs =
    Db.lift_db_result ~context:"Ast.exec" db
      (Raw_ffi.ocaml_orm_ast_exec (Db.to_raw db) ast.raw)
  in
  Abstract_row.of_raw rs
