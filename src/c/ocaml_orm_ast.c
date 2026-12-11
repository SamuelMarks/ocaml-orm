/**
 * @file ocaml_orm_ast.c
 * @module ocaml_orm_ast
 * @brief Arena-backed fluent SQL AST query builder, multi-dialect SQL renderer,
 * and live parameterized/abstract query execution.
 */

/* clang-format off */
#include "ocaml_orm_internal.h"
#include "c_orm_query_builder.h"
#include "c_orm_string_builder.h"
#include <stdio.h>
#include <string.h>
/* clang-format on */

/**
 * @brief Validates an active `ocaml_orm_ast_t` handle.
 * @param[in] ast AST handle to validate.
 * @return OCAML_ORM_OK on success, or NULL/closed error.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ast_check(const ocaml_orm_ast_t *ast) {
  if (!ast) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!ast->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Allocates a fresh `ocaml_orm_ast_t` wrapping `c_orm_query_new`.
 * @param[out] out_ast Receives allocated AST wrapper.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_MEMORY`.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ast_alloc_handle(ocaml_orm_ast_t **out_ast) {
  ocaml_orm_ast_t *a = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  *out_ast = NULL;
  rc = ocaml_orm_calloc(1u, sizeof(*a), (void **)&a);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_query_new(&a->q);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(a);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  a->is_open = 1;
  *out_ast = a;
  return OCAML_ORM_OK;
}

/**
 * @brief Appends a formatted projection fragment onto `ast->proj_buf` and
 * updates `ast->q->select_`.
 * @param[in,out] ast Active AST handle.
 * @param[in] expr SQL projection fragment.
 * @return OCAML_ORM_OK on success, or error code.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ast_append_projection(ocaml_orm_ast_t *ast, const char *expr) {
  char *next_buf = NULL;
  size_t add_len = strlen(expr);
  ocaml_orm_error_t rc;

  if (!ast->proj_buf) {
    rc = ocaml_orm_strdup(expr, &next_buf);
    if (rc != OCAML_ORM_OK) {
      return rc;
    }
  } else {
    size_t old_len = strlen(ast->proj_buf);
    rc = ocaml_orm_alloc(old_len + 2u + add_len + 1u, (void **)&next_buf);
    if (rc != OCAML_ORM_OK) {
      return rc;
    }
    memcpy(next_buf, ast->proj_buf, old_len);
    next_buf[old_len] = ',';
    next_buf[old_len + 1u] = ' ';
    memcpy(next_buf + old_len + 2u, expr, add_len + 1u);
    rc = ocaml_orm_free_ptr(ast->proj_buf);
    (void)rc;
  }
  ast->proj_buf = next_buf;
  return ocaml_orm_map_err(ast->q->select_(ast->q, ast->proj_buf));
}

/**
 * @brief Duplicates a NUL-terminated string into `arena` so AST node pointers
 * outlive caller stack frames and OCaml FFI string buffers.
 * @param[in,out] arena Destination query arena.
 * @param[in] src Source NUL-terminated string.
 * @param[out] out_copy Receives arena-owned string copy.
 * @return `C_ORM_OK` on success, or `C_ORM_ERROR_MEMORY`.
 */
static OCAML_ORM_NO_DISCARD c_orm_error_t
ast_arena_strdup(c_orm_arena_t *arena, const char *src, const char **out_copy) {
  size_t len = strlen(src) + 1u;
  char *buf = NULL;
  c_orm_error_t crc = c_orm_arena_alloc(arena, len, (void **)&buf);
  if (crc != C_ORM_OK) {
    return crc;
  }
  memcpy(buf, src, len);
  *out_copy = buf;
  return C_ORM_OK;
}

/**
 * @brief Attaches `cond` to `ast->q` via `where` (if first predicate),
 * `or_where`, or `and_where`.
 * @param[in,out] ast Active AST handle.
 * @param[in] is_or Non-zero to combine with `OR`, `0` for `AND`.
 * @param[in] cond Arena-allocated condition node.
 * @return OCAML_ORM_OK on success, or error code.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ast_attach_where(ocaml_orm_ast_t *ast, int is_or, c_orm_ast_node_t *cond) {
  c_orm_ast_node_t *cur = ast->q->ast_head;
  int has_where = 0;
  while (cur) {
    if (cur->type == C_ORM_AST_NODE_WHERE) {
      has_where = 1;
      break;
    }
    cur = cur->next;
  }
  if (!has_where) {
    return ocaml_orm_map_err(ast->q->where(ast->q, cond));
  }
  if (is_or) {
    return ocaml_orm_map_err(ast->q->or_where(ast->q, cond));
  }
  return ocaml_orm_map_err(ast->q->and_where(ast->q, cond));
}

/**
 * @brief Creates a new `SELECT` AST query builder for `table_name`.
 * @param[in] table_name Source SQL table name (or `""` for CTE/subquery).
 * @param[in] alias Optional table alias (`""` if none).
 * @param[out] out_ast Receives AST handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_new_select(const char *table_name, const char *alias,
                         ocaml_orm_ast_t **out_ast) {
  ocaml_orm_ast_t *a = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!table_name || !alias || !out_ast) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_ast = NULL;
  rc = ast_alloc_handle(&a);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = a->q->select_(a->q, "*");
  if (crc == C_ORM_OK && table_name[0] != '\0') {
    if (alias[0] != '\0') {
      const char *tbl_c = NULL;
      const char *ali_c = NULL;
      crc = ast_arena_strdup(a->q->arena, table_name, &tbl_c);
      if (crc == C_ORM_OK) {
        crc = ast_arena_strdup(a->q->arena, alias, &ali_c);
      }
      if (crc == C_ORM_OK) {
        crc = a->q->from_alias(a->q, tbl_c, ali_c);
      }
    } else {
      crc = a->q->from(a->q, table_name);
    }
  }
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_ast_free(a);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  *out_ast = a;
  return OCAML_ORM_OK;
}

/**
 * @brief Creates a new `INSERT INTO` AST query builder for `table_name`.
 * @param[in] table_name Target SQL table name.
 * @param[out] out_ast Receives AST handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_new_insert(const char *table_name, ocaml_orm_ast_t **out_ast) {
  ocaml_orm_ast_t *a = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!table_name || !out_ast) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_ast = NULL;
  if (table_name[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = ast_alloc_handle(&a);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = a->q->insert_into(a->q, table_name);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_ast_free(a);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  *out_ast = a;
  return OCAML_ORM_OK;
}

/**
 * @brief Creates a new `UPDATE` AST query builder for `table_name`.
 * @param[in] table_name Target SQL table name.
 * @param[out] out_ast Receives AST handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_new_update(const char *table_name, ocaml_orm_ast_t **out_ast) {
  ocaml_orm_ast_t *a = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!table_name || !out_ast) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_ast = NULL;
  if (table_name[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = ast_alloc_handle(&a);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = a->q->update_table(a->q, table_name);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_ast_free(a);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  *out_ast = a;
  return OCAML_ORM_OK;
}

/**
 * @brief Creates a new `DELETE FROM` AST query builder for `table_name`.
 * @param[in] table_name Target SQL table name.
 * @param[out] out_ast Receives AST handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_new_delete(const char *table_name, ocaml_orm_ast_t **out_ast) {
  ocaml_orm_ast_t *a = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!table_name || !out_ast) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_ast = NULL;
  if (table_name[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = ast_alloc_handle(&a);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = a->q->delete_from(a->q, table_name);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_ast_free(a);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  *out_ast = a;
  return OCAML_ORM_OK;
}

/**
 * @brief Creates an upsert (`ON CONFLICT` / `ON DUPLICATE KEY` / `MERGE INTO`)
 * AST builder for sealed `schema`.
 * @param[in] schema Sealed schema handle describing PK and columns.
 * @param[out] out_ast Receives AST handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_new_upsert(const ocaml_orm_schema_t *schema,
                         ocaml_orm_ast_t **out_ast) {
  ocaml_orm_ast_t *a = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!schema || !out_ast) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!schema->is_sealed) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  rc = ast_alloc_handle(&a);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = a->q->insert_into(a->q, schema->table_name);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_ast_free(a);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  a->upsert_schema = schema;
  *out_ast = a;
  return OCAML_ORM_OK;
}

/**
 * @brief Enables `SELECT DISTINCT` on `ast`.
 * @param[in] ast Active AST handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_set_distinct(ocaml_orm_ast_t *ast) {
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(ast->q->distinct(ast->q));
}

/**
 * @brief Sets or appends projection column(s) on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] col_expr Column identifier or comma-separated projection list.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_add_column(ocaml_orm_ast_t *ast, const char *col_expr) {
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!col_expr) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (col_expr[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  return ast_append_projection(ast, col_expr);
}

/**
 * @brief Appends two consecutive strings `first` and `second` to `sb`.
 * @param[in] sb Destination string builder.
 * @param[in] first First NUL-terminated string fragment.
 * @param[in] second Second NUL-terminated string fragment.
 * @return `C_ORM_OK` on success, or `C_ORM_ERROR_MEMORY`.
 */
static OCAML_ORM_NO_DISCARD c_orm_error_t ast_sb_append2(
    c_orm_string_builder_t *sb, const char *first, const char *second) {
  c_orm_error_t crc = c_orm_string_builder_append(sb, first);
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, second);
  }
  return crc;
}

/**
 * @brief Appends an aggregate or scalar SQL function projection `FUNC(arg) AS
 * alias`.
 * @param[in] ast Active AST handle.
 * @param[in] func_name SQL function name (e.g. `"COUNT"`, `"SUM"`).
 * @param[in] arg_expr Function argument expression.
 * @param[in] alias Optional result alias (`""` if none).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_add_func_col(ocaml_orm_ast_t *ast, const char *func_name,
                           const char *arg_expr, const char *alias) {
  c_orm_string_builder_t *sb = NULL;
  char *expr = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!func_name || !arg_expr || !alias) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (func_name[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  crc = c_orm_string_builder_init(&sb);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  crc = c_orm_string_builder_append(sb, func_name);
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, "(");
  }
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, arg_expr);
  }
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, ")");
  }
  if (crc == C_ORM_OK && alias[0] != '\0') {
    crc = ast_sb_append2(sb, " AS ", alias);
  }
  if (crc == C_ORM_OK) {
    const char *s = NULL;
    (void)c_orm_string_builder_get(sb, &s);
    rc = ocaml_orm_strdup(s, &expr);
  }
  {
    c_orm_error_t fcrc = c_orm_string_builder_free(sb);
    (void)fcrc;
  }
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ast_append_projection(ast, expr);
  {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(expr);
    (void)frc;
  }
  return rc;
}

/**
 * @brief Appends a `CAST(col AS target_type)` projection column on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] col_expr Source column expression.
 * @param[in] target_type Target SQL type name.
 * @param[in] alias Optional result alias (`""` if none).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_add_cast_col(ocaml_orm_ast_t *ast, const char *col_expr,
                           const char *target_type, const char *alias) {
  c_orm_string_builder_t *sb = NULL;
  char *expr = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!col_expr || !target_type || !alias) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (col_expr[0] == '\0' || target_type[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  crc = c_orm_string_builder_init(&sb);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  crc = ast_sb_append2(sb, "CAST(", col_expr);
  if (crc == C_ORM_OK) {
    crc = ast_sb_append2(sb, " AS ", target_type);
  }
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, ")");
  }
  if (crc == C_ORM_OK && alias[0] != '\0') {
    crc = ast_sb_append2(sb, " AS ", alias);
  }
  if (crc == C_ORM_OK) {
    const char *s = NULL;
    (void)c_orm_string_builder_get(sb, &s);
    rc = ocaml_orm_strdup(s, &expr);
  }
  {
    c_orm_error_t fcrc = c_orm_string_builder_free(sb);
    (void)fcrc;
  }
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ast_append_projection(ast, expr);
  {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(expr);
    (void)frc;
  }
  return rc;
}

/**
 * @brief Appends a window function `FUNC OVER (PARTITION BY ... ORDER BY ...)`
 * projection column on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] func_expr Window function expression (e.g. `"ROW_NUMBER()"`).
 * @param[in] partition_by Partition-by column list (`""` if none).
 * @param[in] order_by Order-by clause (`""` if none).
 * @param[in] alias Optional result alias (`""` if none).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_add_window_col(ocaml_orm_ast_t *ast, const char *func_expr,
                             const char *partition_by, const char *order_by,
                             const char *alias) {
  c_orm_string_builder_t *sb = NULL;
  char *expr = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!func_expr || !partition_by || !order_by || !alias) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (func_expr[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  crc = c_orm_string_builder_init(&sb);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  crc = c_orm_string_builder_append(sb, func_expr);
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, " OVER (");
  }
  if (crc == C_ORM_OK && partition_by[0] != '\0') {
    crc = c_orm_string_builder_append(sb, "PARTITION BY ");
    if (crc == C_ORM_OK) {
      crc = c_orm_string_builder_append(sb, partition_by);
    }
    if (crc == C_ORM_OK && order_by[0] != '\0') {
      crc = c_orm_string_builder_append(sb, " ");
    }
  }
  if (crc == C_ORM_OK && order_by[0] != '\0') {
    crc = c_orm_string_builder_append(sb, "ORDER BY ");
    if (crc == C_ORM_OK) {
      crc = c_orm_string_builder_append(sb, order_by);
    }
  }
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, ")");
  }
  if (crc == C_ORM_OK && alias[0] != '\0') {
    crc = ast_sb_append2(sb, " AS ", alias);
  }
  if (crc == C_ORM_OK) {
    const char *s = NULL;
    (void)c_orm_string_builder_get(sb, &s);
    rc = ocaml_orm_strdup(s, &expr);
  }
  {
    c_orm_error_t fcrc = c_orm_string_builder_free(sb);
    (void)fcrc;
  }
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ast_append_projection(ast, expr);
  {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(expr);
    (void)frc;
  }
  return rc;
}

/**
 * @brief Adds a comparison predicate (`=`, `!=`, `<`, `<=`, `>`, `>=`, `LIKE`)
 * with a string or unquoted literal operand, combined via `AND` (`is_or == 0`)
 * or `OR` (`is_or != 0`).
 * @param[in] ast Active AST handle.
 * @param[in] is_or Non-zero to combine with `OR`, `0` for `AND`.
 * @param[in] col Column name.
 * @param[in] op_str SQL comparison operator (`"="`, `"!="`, `"<"`, `"<="`,
 * `">"`, `">="`, `"LIKE"`).
 * @param[in] val_str Operand string representation.
 * @param[in] is_string_lit Non-zero for string literal, `0` for numeric/raw.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_ast_where_cmp(
    ocaml_orm_ast_t *ast, int is_or, const char *col, const char *op_str,
    const char *val_str, int is_string_lit) {
  c_orm_ast_node_t *lhs = NULL;
  c_orm_ast_node_t *rhs = NULL;
  c_orm_ast_node_t *cond = NULL;
  const char *val_c = NULL;
  const char *op_c = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!col || !op_str || !val_str) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (col[0] == '\0' || op_str[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  crc = ast->q->col(ast->q, col, &lhs);
  if (crc == C_ORM_OK) {
    crc = ast_arena_strdup(ast->q->arena, val_str, &val_c);
  }
  if (crc == C_ORM_OK) {
    crc = ast->q->lit(ast->q, val_c, is_string_lit ? 1 : 0, &rhs);
  }
  if (crc == C_ORM_OK) {
    crc = ast_arena_strdup(ast->q->arena, op_str, &op_c);
  }
  if (crc == C_ORM_OK) {
    crc = ast->q->op(ast->q, op_c, lhs, rhs, &cond);
  }
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ast_attach_where(ast, is_or, cond);
}

/**
 * @brief Adds an exact decimal comparison predicate on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] is_or Non-zero to combine with `OR`, `0` for `AND`.
 * @param[in] col Column name.
 * @param[in] op_str SQL comparison operator.
 * @param[in] dec Exact POD decimal value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_where_cmp_decimal(ocaml_orm_ast_t *ast, int is_or,
                                const char *col, const char *op_str,
                                const ocaml_orm_decimal_pod_t *dec) {
  c_orm_decimal_t cdec;
  c_orm_ast_node_t *lhs = NULL;
  c_orm_ast_node_t *rhs = NULL;
  c_orm_ast_node_t *cond = NULL;
  const char *op_c = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!col || !op_str || !dec) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (col[0] == '\0' || op_str[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = ocaml_orm_pod_to_c_dec(dec, &cdec);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = ast->q->col(ast->q, col, &lhs);
  if (crc == C_ORM_OK) {
    crc = ast->q->lit_decimal(ast->q, &cdec, &rhs);
  }
  if (crc == C_ORM_OK) {
    crc = ast_arena_strdup(ast->q->arena, op_str, &op_c);
  }
  if (crc == C_ORM_OK) {
    crc = ast->q->op(ast->q, op_c, lhs, rhs, &cond);
  }
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ast_attach_where(ast, is_or, cond);
}

/**
 * @brief Formats a signed 64-bit integer into a stack buffer in strict C89.
 * @param[in] v Signed 64-bit integer.
 * @param[out] buf Destination 32-byte buffer.
 * @return OCAML_ORM_OK.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t ast_fmt_i64(int64_t v,
                                                          char buf[32]) {
  c_orm_decimal_t d;
  (void)c_orm_decimal_from_int64(v, &d);
  (void)c_orm_decimal_to_str(&d, buf, 32u, NULL);
  return OCAML_ORM_OK;
}

/**
 * @brief Adds a `col BETWEEN low AND high` 64-bit integer predicate on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] is_or Non-zero to combine with `OR`, `0` for `AND`.
 * @param[in] col Column name.
 * @param[in] low Inclusive lower bound.
 * @param[in] high Inclusive upper bound.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_where_between_i64(ocaml_orm_ast_t *ast, int is_or,
                                const char *col, int64_t low, int64_t high) {
  const char *col_c = NULL;
  char *bounds = NULL;
  c_orm_ast_node_t *cond = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!col) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (col[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  crc = ast_arena_strdup(ast->q->arena, col, &col_c);
  if (crc == C_ORM_OK) {
    crc = c_orm_arena_alloc(ast->q->arena, 64u, (void **)&bounds);
  }
  if (crc == C_ORM_OK) {
    (void)ast_fmt_i64(low, bounds);
    (void)ast_fmt_i64(high, bounds + 32);
    crc = ast->q->between(ast->q, col_c, bounds, bounds + 32, 0, &cond);
  }
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ast_attach_where(ast, is_or, cond);
}

/**
 * @brief Adds `col IS [NOT] NULL` predicate on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] is_or Non-zero to combine with `OR`, `0` for `AND`.
 * @param[in] col Column name.
 * @param[in] is_not Non-zero for `IS NOT NULL`, `0` for `IS NULL`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_where_is_null(ocaml_orm_ast_t *ast, int is_or, const char *col,
                            int is_not) {
  c_orm_ast_node_t *cond = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!col) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (col[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  crc = ast->q->is_null(ast->q, col, is_not ? 1 : 0, &cond);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ast_attach_where(ast, is_or, cond);
}

/**
 * @brief Adds `col IN (...)` predicate from a comma-separated list on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] is_or Non-zero to combine with `OR`, `0` for `AND`.
 * @param[in] col Column name.
 * @param[in] csv_values Comma-separated literal values.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_where_in_csv(ocaml_orm_ast_t *ast, int is_or, const char *col,
                           const char *csv_values) {
  c_orm_ast_node_t *cond = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!col || !csv_values) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (col[0] == '\0' || csv_values[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  crc = ast->q->in(ast->q, col, csv_values, &cond);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ast_attach_where(ast, is_or, cond);
}

/**
 * @brief Clones `src->q` and registers ownership on `ast->children_head` so
 * `ocaml_orm_ast_free` releases all nested `EXISTS` / `WITH` / `UNION` arenas.
 * @param[in,out] ast Outer AST handle taking ownership of the clone.
 * @param[in] src Source subquery/CTE/union AST handle to clone.
 * @param[out] out_cloned Receives cloned `c_orm_ast_query_t` pointer.
 * @return OCAML_ORM_OK on success, or OOM/handle error.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ast_clone_and_own(ocaml_orm_ast_t *ast, const ocaml_orm_ast_t *src,
                  c_orm_ast_query_t **out_cloned) {
  struct ocaml_orm_ast_child *link = NULL;
  c_orm_ast_query_t *cloned = NULL;
  c_orm_error_t crc;

  *out_cloned = NULL;
  crc = c_orm_arena_alloc(ast->q->arena, sizeof(*link), (void **)&link);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  crc = src->q->clone(src->q, &cloned);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  link->q = cloned;
  link->next = ast->children_head;
  ast->children_head = link;
  *out_cloned = cloned;
  return OCAML_ORM_OK;
}

/**
 * @brief Adds `[NOT] EXISTS (subquery)` predicate on `ast`.
 * @param[in] ast Active outer AST handle.
 * @param[in] is_or Non-zero to combine with `OR`, `0` for `AND`.
 * @param[in] subquery Subquery AST handle (cloned into `ast`'s arena).
 * @param[in] is_not Non-zero for `NOT EXISTS`, `0` for `EXISTS`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_where_exists(ocaml_orm_ast_t *ast, int is_or,
                           const ocaml_orm_ast_t *subquery, int is_not) {
  c_orm_ast_query_t *cloned = NULL;
  c_orm_ast_node_t *cond = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ast_check(subquery);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ast_clone_and_own(ast, subquery, &cloned);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = ast->q->exists(ast->q, cloned, is_not ? 1 : 0, &cond);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ast_attach_where(ast, is_or, cond);
}

/**
 * @brief Adds a raw SQL `WHERE` predicate expression on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] is_or Non-zero to combine with `OR`, `0` for `AND`.
 * @param[in] raw_pred Raw SQL boolean expression.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_where_raw(ocaml_orm_ast_t *ast, int is_or, const char *raw_pred) {
  c_orm_ast_node_t *cond = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!raw_pred) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (raw_pred[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  crc = ast->q->raw(ast->q, raw_pred, &cond);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ast_attach_where(ast, is_or, cond);
}

/**
 * @brief Appends a `JOIN` clause (`INNER`, `LEFT`, `RIGHT`) on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] join_kind Join type (`"INNER"`, `"LEFT"`, `"RIGHT"`).
 * @param[in] table_name Joined table name.
 * @param[in] on_left Left column in `ON left = right`.
 * @param[in] on_right Right column in `ON left = right`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_ast_add_join(
    ocaml_orm_ast_t *ast, const char *join_kind, const char *table_name,
    const char *on_left, const char *on_right) {
  c_orm_ast_node_t *lhs = NULL;
  c_orm_ast_node_t *rhs = NULL;
  c_orm_ast_node_t *on_cond = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!join_kind || !table_name || !on_left || !on_right) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (join_kind[0] == '\0' || table_name[0] == '\0' || on_left[0] == '\0' ||
      on_right[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  crc = ast->q->col(ast->q, on_left, &lhs);
  if (crc == C_ORM_OK) {
    crc = ast->q->col(ast->q, on_right, &rhs);
  }
  if (crc == C_ORM_OK) {
    crc = ast->q->op(ast->q, "=", lhs, rhs, &on_cond);
  }
  if (crc == C_ORM_OK) {
    crc = ast->q->join(ast->q, table_name, join_kind, on_cond);
  }
  return ocaml_orm_map_err(crc);
}

/**
 * @brief Sets the `GROUP BY` column list on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] cols_csv Comma-separated grouping column list.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_add_group_by(ocaml_orm_ast_t *ast, const char *cols_csv) {
  const char *cols_c = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!cols_csv) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (cols_csv[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  crc = ast_arena_strdup(ast->q->arena, cols_csv, &cols_c);
  if (crc == C_ORM_OK) {
    crc = ast->q->group_by(ast->q, cols_c);
  }
  return ocaml_orm_map_err(crc);
}

/**
 * @brief Sets the `HAVING` predicate expression on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] having_sql Raw SQL `HAVING` condition.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_set_having(ocaml_orm_ast_t *ast, const char *having_sql) {
  c_orm_ast_node_t *cond = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!having_sql) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (having_sql[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  crc = ast->q->raw(ast->q, having_sql, &cond);
  if (crc == C_ORM_OK) {
    crc = ast->q->having(ast->q, cond);
  }
  return ocaml_orm_map_err(crc);
}

/**
 * @brief Appends an `ORDER BY column [ASC|DESC]` clause on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] col Sort column expression.
 * @param[in] is_desc Non-zero for `DESC`, `0` for `ASC`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_add_order_by(ocaml_orm_ast_t *ast, const char *col, int is_desc) {
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!col) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (col[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  return ocaml_orm_map_err(ast->q->order_by(ast->q, col, is_desc ? 1 : 0));
}

/**
 * @brief Sets `LIMIT` and/or `OFFSET` (`< 0` leaves unset) on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] limit_rows Maximum rows (`>= 0` to apply, `< 0` to skip).
 * @param[in] offset_rows Offset rows (`>= 0` to apply, `< 0` to skip).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_set_limit_offset(ocaml_orm_ast_t *ast, int64_t limit_rows,
                               int64_t offset_rows) {
  c_orm_error_t crc = C_ORM_OK;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (limit_rows >= 0) {
    crc = ast->q->limit(ast->q, (size_t)limit_rows);
  }
  if (offset_rows >= 0) {
    crc = ast->q->offset(ast->q, (size_t)offset_rows);
  }
  return ocaml_orm_map_err(crc);
}

/**
 * @brief Prepends a `WITH alias AS (cte_query)` Common Table Expression on
 * `ast`.
 * @param[in] ast Active outer AST handle.
 * @param[in] alias CTE identifier.
 * @param[in] cte_query CTE query AST handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_ast_add_cte(
    ocaml_orm_ast_t *ast, const char *alias, const ocaml_orm_ast_t *cte_query) {
  c_orm_ast_query_t *cloned = NULL;
  const char *ali_c = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ast_check(cte_query);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!alias) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (alias[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = ast_clone_and_own(ast, cte_query, &cloned);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = ast_arena_strdup(ast->q->arena, alias, &ali_c);
  if (crc == C_ORM_OK) {
    crc = ast->q->with(ast->q, ali_c, cloned);
  }
  return ocaml_orm_map_err(crc);
}

/**
 * @brief Appends a `UNION` or `UNION ALL` branch query on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] other_query Branch AST query handle.
 * @param[in] is_all Non-zero for `UNION ALL`, `0` for `UNION`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_ast_add_union(
    ocaml_orm_ast_t *ast, const ocaml_orm_ast_t *other_query, int is_all) {
  c_orm_ast_query_t *cloned = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ast_check(other_query);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ast_clone_and_own(ast, other_query, &cloned);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = ast->q->union_(ast->q, cloned, is_all ? 1 : 0);
  return ocaml_orm_map_err(crc);
}

/**
 * @brief Appends a column assignment (`INSERT` / `UPDATE`) on `ast`.
 * @param[in] ast Active `INSERT` or `UPDATE` AST handle.
 * @param[in] col Target column name.
 * @param[in] val_str Value literal representation.
 * @param[in] is_string_lit Non-zero if quoted string, `0` if numeric/raw SQL.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_assign(ocaml_orm_ast_t *ast, const char *col, const char *val_str,
                     int is_string_lit) {
  c_orm_ast_node_t *lit_node = NULL;
  const char *val_c = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!col || !val_str) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (col[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  crc = ast_arena_strdup(ast->q->arena, val_str, &val_c);
  if (crc == C_ORM_OK) {
    crc = ast->q->lit(ast->q, val_c, is_string_lit ? 1 : 0, &lit_node);
  }
  if (crc == C_ORM_OK) {
    crc = ast->q->set_col(ast->q, col, lit_node);
  }
  return ocaml_orm_map_err(crc);
}

/**
 * @brief Appends an exact decimal column assignment (`INSERT` / `UPDATE`) on
 * `ast`.
 * @param[in] ast Active `INSERT` or `UPDATE` AST handle.
 * @param[in] col Target column name.
 * @param[in] dec Exact POD decimal value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_assign_decimal(ocaml_orm_ast_t *ast, const char *col,
                             const ocaml_orm_decimal_pod_t *dec) {
  c_orm_decimal_t cdec;
  c_orm_ast_node_t *lit_node = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!col || !dec) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (col[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = ocaml_orm_pod_to_c_dec(dec, &cdec);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = ast->q->lit_decimal(ast->q, &cdec, &lit_node);
  if (crc == C_ORM_OK) {
    crc = ast->q->set_col(ast->q, col, lit_node);
  }
  return ocaml_orm_map_err(crc);
}

/**
 * @brief Enables row-level locking (`FOR UPDATE` / `FOR FETCH ONLY`) on `ast`.
 * @param[in] ast Active `SELECT` AST handle.
 * @param[in] read_only Non-zero for `FOR FETCH ONLY`, `0` for `FOR UPDATE`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_set_for_update(ocaml_orm_ast_t *ast, int read_only) {
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (read_only) {
    return ocaml_orm_map_err(
        ast->q->with_lock(ast->q, C_ORM_AST_LOCK_FOR_FETCH_ONLY));
  }
  /* Store FOR UPDATE via C_ORM_AST_LOCK_WITH_RS + suffix handled in to_sql */
  ast->is_open = 2;
  return OCAML_ORM_OK;
}

/**
 * @brief Sets an IBM Db2 query-level isolation clause (`WITH
 * UR`/`CS`/`RS`/`RR`) on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] iso Db2 isolation level.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_set_db2_isolation(ocaml_orm_ast_t *ast,
                                ocaml_orm_isolation_t iso) {
  c_orm_ast_lock_mode_t mode;
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  switch (iso) {
  case OCAML_ORM_ISOLATION_UR:
    mode = C_ORM_AST_LOCK_WITH_UR;
    break;
  case OCAML_ORM_ISOLATION_CS:
    mode = C_ORM_AST_LOCK_WITH_CS;
    break;
  case OCAML_ORM_ISOLATION_RS:
    mode = C_ORM_AST_LOCK_WITH_RS;
    break;
  case OCAML_ORM_ISOLATION_RR:
    mode = C_ORM_AST_LOCK_WITH_RR;
    break;
  default:
    return OCAML_ORM_ERROR_VALIDATION;
  }
  return ocaml_orm_map_err(ast->q->with_lock(ast->q, mode));
}

/**
 * @brief Appends a `RETURNING` (or Db2 `SELECT ... FROM FINAL TABLE`) clause on
 * `ast`.
 * @param[in] ast Active DML AST handle.
 * @param[in] cols_csv Comma-separated returning columns (or `"*"`).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_add_returning(ocaml_orm_ast_t *ast, const char *cols_csv) {
  ocaml_orm_error_t rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!cols_csv) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (cols_csv[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  return ocaml_orm_map_err(ast->q->returning(ast->q, cols_csv));
}

/**
 * @brief Renders `ast` into a dialect-specific SQL string (inlining bound
 * literals safely or emitting dialect SQL).
 * @param[in] ast Active AST handle.
 * @param[in] dialect Target SQL dialect.
 * @param[out] out_sql Receives heap-allocated SQL string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_ast_to_sql(
    ocaml_orm_ast_t *ast, ocaml_orm_dialect_t dialect, char **out_sql) {
  c_orm_dialect_t cd = C_ORM_DIALECT_SQLITE;
  char *raw_sql = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = ast_check(ast);

  if (!out_sql) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_sql = NULL;
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_to_c_dialect(dialect, &cd);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }

  if (ast->upsert_schema) {
    c_orm_insert_builder_t *ib = NULL;
    crc = c_orm_insert_builder_init(&ast->upsert_schema->meta, &ib);
    if (crc == C_ORM_OK) {
      crc = c_orm_insert_builder_set_dialect_kind(ib, cd);
    }
    if (crc == C_ORM_OK) {
      crc = c_orm_insert_builder_set_upsert(ib, 1);
    }
    if (crc == C_ORM_OK) {
      crc = c_orm_insert_builder_compile(ib, out_sql);
    }
    {
      c_orm_error_t fcrc = c_orm_insert_builder_free(ib);
      (void)fcrc;
    }
    return ocaml_orm_map_err(crc);
  }

  crc = c_orm_query_to_sql(ast->q, cd, &raw_sql, NULL);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  if (ast->is_open == 2 && dialect != OCAML_ORM_DIALECT_SQLITE &&
      dialect != OCAML_ORM_DIALECT_MEMORY) {
    size_t len = strlen(raw_sql);
    char *with_lock = NULL;
    rc = ocaml_orm_alloc(len + sizeof(" FOR UPDATE"), (void **)&with_lock);
    if (rc != OCAML_ORM_OK) {
      ocaml_orm_error_t frc = ocaml_orm_free_ptr(raw_sql);
      (void)frc;
      return rc;
    }
    memcpy(with_lock, raw_sql, len);
    memcpy(with_lock + len, " FOR UPDATE", sizeof(" FOR UPDATE"));
    rc = ocaml_orm_free_ptr(raw_sql);
    (void)rc;
    *out_sql = with_lock;
    return OCAML_ORM_OK;
  }
  *out_sql = raw_sql;
  return OCAML_ORM_OK;
}

/**
 * @brief Binds extracted `c_orm_query_params_t` onto a prepared
 * `c_orm_query_t`.
 * @param[in] db_raw Active `c-orm` database handle.
 * @param[in] q Prepared statement handle.
 * @param[in] params Extracted query parameter array.
 * @return `C_ORM_OK` on success, or driver bind error.
 */
static OCAML_ORM_NO_DISCARD c_orm_error_t ast_bind_params(
    c_orm_db_t *db_raw, c_orm_query_t *q, const c_orm_query_params_t *params) {
  size_t i;
  c_orm_error_t crc = C_ORM_OK;
  for (i = 0; i < params->count; i++) {
    const c_orm_query_param_t *p = &params->params[i];
    if (p->param_type == C_ORM_TYPE_DECIMAL) {
      if (db_raw->vtable->bind_decimal) {
        crc = db_raw->vtable->bind_decimal(q, (int)(i + 1u), &p->decimal_val);
      } else {
        char dbuf[64];
        (void)c_orm_decimal_to_str(&p->decimal_val, dbuf, sizeof(dbuf), NULL);
        crc = db_raw->vtable->bind_string(q, (int)(i + 1u), dbuf);
      }
    } else {
      crc = db_raw->vtable->bind_string(q, (int)(i + 1u), p->value);
    }
    if (crc != C_ORM_OK) {
      return crc;
    }
  }
  return C_ORM_OK;
}

/**
 * @brief Infers `c_orm_dialect_t` from `db_raw->driver_name`.
 * @param[in] db_raw Active `c_orm_db_t`.
 * @param[out] out_d Receives dialect enum.
 * @return OCAML_ORM_OK.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ast_infer_db_dialect(const c_orm_db_t *db_raw, c_orm_dialect_t *out_d) {
  const char *drv = db_raw->driver_name ? db_raw->driver_name : "";
  if (strcmp(drv, "postgres") == 0 || strcmp(drv, "postgresql") == 0) {
    *out_d = C_ORM_DIALECT_POSTGRES;
  } else if (strcmp(drv, "mysql") == 0 || strcmp(drv, "mariadb") == 0) {
    *out_d = C_ORM_DIALECT_MYSQL;
  } else if (strcmp(drv, "db2") == 0) {
    *out_d = C_ORM_DIALECT_DB2;
  } else if (strcmp(drv, "odbc") == 0) {
    *out_d = C_ORM_DIALECT_ODBC;
  } else {
    *out_d = C_ORM_DIALECT_SQLITE;
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Executes `ast` against `db` and returns any produced rows as a dynamic
 * result set.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] ast Active AST handle.
 * @param[out] out_rs Receives dynamic result-set handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_ast_exec(
    ocaml_orm_db_t *db, ocaml_orm_ast_t *ast, ocaml_orm_rs_t **out_rs) {
  c_orm_dialect_t cd = C_ORM_DIALECT_SQLITE;
  c_orm_query_params_t params;
  char *sql = NULL;
  c_orm_query_t *q = NULL;
  ocaml_orm_rs_t *rs = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!db || !out_rs) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_rs = NULL;
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  rc = ast_check(ast);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ast_infer_db_dialect(db->raw, &cd);
  (void)rc;

  (void)c_orm_query_params_init(&params);
  crc = c_orm_query_to_sql(ast->q, cd, &sql, &params);
  if (crc != C_ORM_OK) {
    c_orm_error_t fcrc = c_orm_query_params_cleanup(&params);
    (void)fcrc;
    return ocaml_orm_map_err(crc);
  }

  rc = ocaml_orm_calloc(1u, sizeof(*rs), (void **)&rs);
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(sql);
    c_orm_error_t fcrc = c_orm_query_params_cleanup(&params);
    (void)frc;
    (void)fcrc;
    return rc;
  }

  crc = c_orm_prepare_cached(db->raw, sql, &q);
  if (crc == C_ORM_OK) {
    crc = ast_bind_params(db->raw, q, &params);
    if (crc == C_ORM_OK) {
      crc = c_orm_hydrate_abstract_all(db->raw, q, &rs->arr);
    }
    {
      c_orm_error_t fcrc = c_orm_finalize_cached(db->raw, q);
      if (crc == C_ORM_OK && fcrc != C_ORM_OK) {
        crc = fcrc;
      }
    }
  }

  {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(sql);
    c_orm_error_t fcrc = c_orm_query_params_cleanup(&params);
    (void)frc;
    (void)fcrc;
  }
  if (crc != C_ORM_OK) {
    c_orm_error_t fcrc = c_orm_abstract_free(&rs->arr);
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(rs);
    (void)fcrc;
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  rs->is_open = 1;
  *out_rs = rs;
  return OCAML_ORM_OK;
}

/**
 * @brief Releases an AST query handle and its arena memory.
 * @param[in] ast AST handle to free.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_free(ocaml_orm_ast_t *ast) {
  ocaml_orm_error_t rc = OCAML_ORM_OK;
  if (!ast) {
    return OCAML_ORM_OK;
  }
  if (ast->is_open) {
    struct ocaml_orm_ast_child *cur = ast->children_head;
    while (cur) {
      struct ocaml_orm_ast_child *next = cur->next;
      (void)c_orm_query_free(cur->q);
      cur = next;
    }
    ast->children_head = NULL;
    (void)c_orm_query_free(ast->q);
    ast->q = NULL;
    ast->is_open = 0;
  }
  rc = ocaml_orm_free_ptr(ast->proj_buf);
  rc = ocaml_orm_free_ptr(ast);
  return rc;
}
