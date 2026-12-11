/**
 * @file ocaml_orm_schema_crud.c
 * @module ocaml_orm_schema_crud
 * @brief Dynamic `c_orm_table_meta_t` / `c_orm_relation_meta_t` synthesizer,
 * contiguous row buffer marshaling, and full `c-orm` CRUD / cursor / relation /
 * JSON operations.
 */

/* clang-format off */
#include "ocaml_orm_internal.h"
#include "c_orm_string_builder.h"
#include <stddef.h>
#include <string.h>
/* clang-format on */

/**
 * @brief Generic `c-orm` dynamic array container matching `struct
 * Generic_Array` in `c_orm_api.c`.
 */
struct ocaml_orm_c_array {
  void *data;      /**< Heap array of `length` contiguous structs */
  size_t length;   /**< Active hydrated element count */
  size_t capacity; /**< Allocated element slot capacity */
};

/**
 * @brief Inline relation slot embedded inside dynamically synthesized row
 * buffers, matching `c-orm` lazy-load and `Generic_Array` field layouts.
 */
struct ocaml_orm_rel_slot {
  c_orm_lazy_load_context_t lazy_ctx; /**< Deferred lazy-load context */
  void *data;                         /**< Child struct ptr or array data */
  size_t length;                      /**< Child array active length */
  size_t capacity;                    /**< Child array allocated capacity */
};

/**
 * @brief Aligns `offset` upward to a power-of-two `align` boundary.
 * @param[in] offset Current byte offset.
 * @param[in] align Required alignment (`1`, `4`, or `8`).
 * @param[out] out_aligned Receives aligned byte offset.
 * @return OCAML_ORM_OK.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
schema_align_up(size_t offset, size_t align, size_t *out_aligned) {
  size_t rem = offset % align;
  *out_aligned = (rem == 0u) ? offset : (offset + (align - rem));
  return OCAML_ORM_OK;
}

/**
 * @brief Maps `ocaml_orm_col_type_t` to `c_orm_type_t` and computes inline C
 * field size and alignment.
 * @param[in] kind Facade column type enum.
 * @param[in] is_nullable Non-zero if column allows SQL `NULL`.
 * @param[out] out_ctype Receives `c_orm_type_t`.
 * @param[out] out_size Receives field byte size in synthesized struct.
 * @param[out] out_align Receives field byte alignment in synthesized struct.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_VALIDATION`.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t schema_col_layout(
    ocaml_orm_col_type_t kind, int is_nullable, c_orm_type_t *out_ctype,
    size_t *out_size, size_t *out_align) {
  switch (kind) {
  case OCAML_ORM_COL_BOOL:
    *out_ctype = C_ORM_TYPE_BOOL;
    *out_size = is_nullable ? sizeof(void *) : sizeof(unsigned char);
    *out_align = is_nullable ? sizeof(void *) : 1u;
    return OCAML_ORM_OK;
  case OCAML_ORM_COL_INT32:
    *out_ctype = C_ORM_TYPE_INT32;
    *out_size = is_nullable ? sizeof(void *) : sizeof(int32_t);
    *out_align = is_nullable ? sizeof(void *) : sizeof(int32_t);
    return OCAML_ORM_OK;
  case OCAML_ORM_COL_INT64:
    *out_ctype = C_ORM_TYPE_INT64;
    *out_size = is_nullable ? sizeof(void *) : sizeof(int64_t);
    *out_align = is_nullable ? sizeof(void *) : sizeof(int64_t);
    return OCAML_ORM_OK;
  case OCAML_ORM_COL_FLOAT64:
    *out_ctype = C_ORM_TYPE_DOUBLE;
    *out_size = is_nullable ? sizeof(void *) : sizeof(double);
    *out_align = is_nullable ? sizeof(void *) : sizeof(double);
    return OCAML_ORM_OK;
  case OCAML_ORM_COL_TEXT:
    *out_ctype = C_ORM_TYPE_STRING;
    *out_size = sizeof(char *);
    *out_align = sizeof(char *);
    return OCAML_ORM_OK;
  case OCAML_ORM_COL_BLOB:
    *out_ctype = C_ORM_TYPE_BLOB;
    *out_size = sizeof(c_orm_blob_t);
    *out_align = sizeof(void *);
    return OCAML_ORM_OK;
  case OCAML_ORM_COL_DECIMAL:
    *out_ctype = C_ORM_TYPE_DECIMAL;
    *out_size = is_nullable ? sizeof(void *) : sizeof(c_orm_decimal_t);
    *out_align = is_nullable ? sizeof(void *) : 4u;
    return OCAML_ORM_OK;
  case OCAML_ORM_COL_NULL:
  default:
    return OCAML_ORM_ERROR_VALIDATION;
  }
}

/**
 * @brief Maps `ocaml_orm_rel_kind_t` to `c_orm_relation_type_t`.
 * @param[in] kind Facade relation kind.
 * @param[out] out_type Receives `c_orm_relation_type_t`.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_VALIDATION`.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t schema_map_rel_kind(
    ocaml_orm_rel_kind_t kind, c_orm_relation_type_t *out_type) {
  switch (kind) {
  case OCAML_ORM_REL_ONE_TO_ONE:
    *out_type = C_ORM_RELATION_ONE_TO_ONE;
    return OCAML_ORM_OK;
  case OCAML_ORM_REL_BELONGS_TO:
    *out_type = C_ORM_RELATION_BELONGS_TO;
    return OCAML_ORM_OK;
  case OCAML_ORM_REL_ONE_TO_MANY:
    *out_type = C_ORM_RELATION_ONE_TO_MANY;
    return OCAML_ORM_OK;
  case OCAML_ORM_REL_MANY_TO_MANY:
    *out_type = C_ORM_RELATION_MANY_TO_MANY;
    return OCAML_ORM_OK;
  case OCAML_ORM_REL_HAS_MANY_THROUGH:
    *out_type = C_ORM_RELATION_HAS_MANY_THROUGH;
    return OCAML_ORM_OK;
  default:
    return OCAML_ORM_ERROR_VALIDATION;
  }
}

/**
 * @brief Extracts a heap-duplicated SQL string from a `c_orm_string_builder_t`
 * and frees the builder.
 * @param[in] sb String builder handle to finalize.
 * @param[out] out_str Receives duplicated SQL string.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_MEMORY`.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
schema_sb_finish(c_orm_string_builder_t *sb, char **out_str) {
  const char *raw = NULL;
  ocaml_orm_error_t rc;
  (void)c_orm_string_builder_get(sb, &raw);
  rc = ocaml_orm_strdup(raw, out_str);
  (void)c_orm_string_builder_free(sb);
  return rc;
}

/**
 * @brief Appends `" WHERE pk1 = ? AND pk2 = ?"` for all primary key columns on
 * `schema` onto `sb`.
 * @param[in] schema Schema being sealed.
 * @param[in] sb Destination string builder.
 * @param[out] out_pk_count Receives number of PK columns appended.
 * @return OCAML_ORM_OK on success, or error code.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
schema_append_where_pk(const ocaml_orm_schema_t *schema,
                       c_orm_string_builder_t *sb, size_t *out_pk_count) {
  size_t i;
  size_t pk_n = 0;
  c_orm_error_t crc;
  for (i = 0; i < schema->num_cols; i++) {
    if (schema->cols[i].is_pk) {
      crc = c_orm_string_builder_append(sb, pk_n == 0u ? " WHERE " : " AND ");
      if (crc != C_ORM_OK) {
        return ocaml_orm_map_err(crc);
      }
      crc = c_orm_string_builder_append(sb, schema->cols[i].name);
      if (crc != C_ORM_OK) {
        return ocaml_orm_map_err(crc);
      }
      crc = c_orm_string_builder_append(sb, " = ?");
      if (crc != C_ORM_OK) {
        return ocaml_orm_map_err(crc);
      }
      pk_n++;
    }
  }
  *out_pk_count = pk_n;
  return OCAML_ORM_OK;
}

/**
 * @brief Appends an optional `", "` separator followed by `item` to `sb`.
 * @param[in] sb Destination string builder.
 * @param[in] with_comma Non-zero to prepend `", "`.
 * @param[in] item NUL-terminated identifier or fragment.
 * @return `C_ORM_OK` on success, or `C_ORM_ERROR_MEMORY`.
 */
static OCAML_ORM_NO_DISCARD c_orm_error_t schema_sb_append_item(
    c_orm_string_builder_t *sb, int with_comma, const char *item) {
  c_orm_error_t crc = C_ORM_OK;
  if (with_comma) {
    crc = c_orm_string_builder_append(sb, ", ");
  }
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, item);
  }
  return crc;
}

/**
 * @brief Synthesizes all 6 SQL query templates (`SELECT`, `SELECT BY PK`,
 * `SELECT FOR UPDATE`, `INSERT`, `UPDATE`, `DELETE`) on `schema`.
 * @param[in,out] schema Schema handle being sealed.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_MEMORY`.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
schema_build_queries(ocaml_orm_schema_t *schema) {
  c_orm_string_builder_t *sb = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  size_t i;
  size_t ins_n = 0;
  size_t pk_n = 0;

  /* 1. query_select_all */
  crc = c_orm_string_builder_init(&sb);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  crc = c_orm_string_builder_append(sb, "SELECT ");
  for (i = 0; crc == C_ORM_OK && i < schema->num_cols; i++) {
    crc = schema_sb_append_item(sb, i > 0u ? 1 : 0, schema->cols[i].name);
  }
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, " FROM ");
  }
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, schema->table_name);
  }
  if (crc != C_ORM_OK) {
    crc = c_orm_string_builder_free(sb);
    return OCAML_ORM_ERROR_MEMORY;
  }
  rc = schema_sb_finish(sb, &schema->q_select_all);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }

  /* 2. query_select_by_pk + query_select_by_pk_for_update */
  crc = c_orm_string_builder_init(&sb);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  crc = c_orm_string_builder_append(sb, schema->q_select_all);
  if (crc != C_ORM_OK) {
    crc = c_orm_string_builder_free(sb);
    return OCAML_ORM_ERROR_MEMORY;
  }
  rc = schema_append_where_pk(schema, sb, &pk_n);
  if (rc != OCAML_ORM_OK) {
    crc = c_orm_string_builder_free(sb);
    return rc;
  }
  rc = schema_sb_finish(sb, &schema->q_select_pk);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }

  crc = c_orm_string_builder_init(&sb);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  crc = c_orm_string_builder_append(sb, schema->q_select_pk);
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, " FOR UPDATE");
  }
  if (crc != C_ORM_OK) {
    crc = c_orm_string_builder_free(sb);
    return OCAML_ORM_ERROR_MEMORY;
  }
  rc = schema_sb_finish(sb, &schema->q_select_pk_upd);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }

  /* 3. query_insert (skip auto-increment PK so c_orm_insert matches binding) */
  crc = c_orm_string_builder_init(&sb);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  crc = c_orm_string_builder_append(sb, "INSERT INTO ");
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, schema->table_name);
  }
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, " (");
  }
  for (i = 0; crc == C_ORM_OK && i < schema->num_cols; i++) {
    if (schema->col_auto_inc[i]) {
      continue;
    }
    crc = schema_sb_append_item(sb, ins_n > 0u ? 1 : 0, schema->cols[i].name);
    ins_n++;
  }
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, ") VALUES (");
  }
  for (i = 0; crc == C_ORM_OK && i < ins_n; i++) {
    crc = c_orm_string_builder_append(sb, i == 0u ? "?" : ", ?");
  }
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, ")");
  }
  if (crc != C_ORM_OK) {
    crc = c_orm_string_builder_free(sb);
    return OCAML_ORM_ERROR_MEMORY;
  }
  rc = schema_sb_finish(sb, &schema->q_insert);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }

  /* 4. query_update (SET all columns = ?, WHERE pk = ? matching c_orm_api.c) */
  crc = c_orm_string_builder_init(&sb);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  crc = c_orm_string_builder_append(sb, "UPDATE ");
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, schema->table_name);
  }
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, " SET ");
  }
  for (i = 0; crc == C_ORM_OK && i < schema->num_cols; i++) {
    crc = schema_sb_append_item(sb, i > 0u ? 1 : 0, schema->cols[i].name);
    if (crc == C_ORM_OK) {
      crc = c_orm_string_builder_append(sb, " = ?");
    }
  }
  if (crc != C_ORM_OK) {
    crc = c_orm_string_builder_free(sb);
    return OCAML_ORM_ERROR_MEMORY;
  }
  rc = schema_append_where_pk(schema, sb, &pk_n);
  if (rc != OCAML_ORM_OK) {
    crc = c_orm_string_builder_free(sb);
    return rc;
  }
  rc = schema_sb_finish(sb, &schema->q_update);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }

  /* 5. query_delete_by_pk */
  crc = c_orm_string_builder_init(&sb);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  crc = c_orm_string_builder_append(sb, "DELETE FROM ");
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, schema->table_name);
  }
  if (crc != C_ORM_OK) {
    crc = c_orm_string_builder_free(sb);
    return OCAML_ORM_ERROR_MEMORY;
  }
  rc = schema_append_where_pk(schema, sb, &pk_n);
  if (rc != OCAML_ORM_OK) {
    crc = c_orm_string_builder_free(sb);
    return rc;
  }
  return schema_sb_finish(sb, &schema->q_delete_pk);
}

/**
 * @brief Allocates a mutable ORM table schema builder for `table_name`.
 * @param[in] table_name SQL table identifier.
 * @param[out] out_schema Receives unsealed schema builder handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_new(const char *table_name, ocaml_orm_schema_t **out_schema) {
  ocaml_orm_schema_t *s = NULL;
  ocaml_orm_error_t rc;

  if (!table_name || !out_schema) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_schema = NULL;
  if (table_name[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = ocaml_orm_calloc(1u, sizeof(*s), (void **)&s);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  s->version_col_idx = -1;
  rc = ocaml_orm_strdup(table_name, &s->table_name);
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(s);
    (void)frc;
    return rc;
  }
  *out_schema = s;
  return OCAML_ORM_OK;
}

/**
 * @brief Appends a typed column definition to an unsealed `schema`.
 * @param[in] schema Unsealed schema handle.
 * @param[in] col_name SQL column identifier.
 * @param[in] col_type Scalar column type discriminator.
 * @param[in] is_pk Non-zero if part of primary key.
 * @param[in] is_auto_inc Non-zero if auto-incrementing identity column.
 * @param[in] is_nullable Non-zero if SQL `NULL` is permitted.
 * @param[in] precision Decimal precision (`1..38`, or `0`).
 * @param[in] scale Decimal scale (`0..38`).
 * @param[out] out_col_idx Receives 0-based column index.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_add_col(ocaml_orm_schema_t *schema, const char *col_name,
                         ocaml_orm_col_type_t col_type, int is_pk,
                         int is_auto_inc, int is_nullable, int32_t precision,
                         int32_t scale, int32_t *out_col_idx) {
  c_orm_type_t ctype = C_ORM_TYPE_UNKNOWN;
  size_t f_size = 0;
  size_t f_align = 0;
  char *dup_name = NULL;
  ocaml_orm_error_t rc;

  if (!schema || !col_name || !out_col_idx) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (schema->is_sealed) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (col_name[0] == '\0' || precision < 0 || precision > 38 || scale < 0 ||
      scale > 38 || (precision > 0 && scale > precision)) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = schema_col_layout(col_type, is_nullable, &ctype, &f_size, &f_align);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }

  if (schema->num_cols == schema->cap_cols) {
    size_t ncap = schema->cap_cols == 0u ? 8u : schema->cap_cols * 2u;
    void *p = NULL;
    rc = ocaml_orm_realloc(schema->col_names, ncap * sizeof(char *), &p);
    if (rc != OCAML_ORM_OK) {
      return rc;
    }
    schema->col_names = (char **)p;
    rc = ocaml_orm_realloc(schema->col_kinds,
                           ncap * sizeof(ocaml_orm_col_type_t), &p);
    if (rc != OCAML_ORM_OK) {
      return rc;
    }
    schema->col_kinds = (ocaml_orm_col_type_t *)p;
    rc = ocaml_orm_realloc(schema->col_auto_inc, ncap * sizeof(int), &p);
    if (rc != OCAML_ORM_OK) {
      return rc;
    }
    schema->col_auto_inc = (int *)p;
    rc =
        ocaml_orm_realloc(schema->cols, ncap * sizeof(c_orm_column_meta_t), &p);
    if (rc != OCAML_ORM_OK) {
      return rc;
    }
    schema->cols = (c_orm_column_meta_t *)p;
    schema->cap_cols = ncap;
  }

  rc = ocaml_orm_strdup(col_name, &dup_name);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  schema->col_names[schema->num_cols] = dup_name;
  schema->col_kinds[schema->num_cols] = col_type;
  schema->col_auto_inc[schema->num_cols] = is_auto_inc ? 1 : 0;
  memset(&schema->cols[schema->num_cols], 0, sizeof(c_orm_column_meta_t));
  schema->cols[schema->num_cols].name = dup_name;
  schema->cols[schema->num_cols].type = ctype;
  schema->cols[schema->num_cols].is_pk = (bool)(is_pk ? 1 : 0);
  schema->cols[schema->num_cols].is_nullable = (bool)(is_nullable ? 1 : 0);
  schema->cols[schema->num_cols].precision = (unsigned char)precision;
  schema->cols[schema->num_cols].scale = (unsigned char)scale;

  *out_col_idx = (int32_t)schema->num_cols;
  schema->num_cols++;
  return OCAML_ORM_OK;
}

/**
 * @brief Designates `col_idx` as the optimistic concurrency version column.
 * @param[in] schema Unsealed schema handle.
 * @param[in] col_idx 0-based integer column index.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_set_version_col(ocaml_orm_schema_t *schema, int32_t col_idx) {
  if (!schema) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (schema->is_sealed) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (col_idx < 0 || (size_t)col_idx >= schema->num_cols) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  if (schema->col_kinds[col_idx] != OCAML_ORM_COL_INT32 &&
      schema->col_kinds[col_idx] != OCAML_ORM_COL_INT64) {
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  }
  schema->version_col_idx = col_idx;
  return OCAML_ORM_OK;
}

/**
 * @brief Frees owned heap strings inside a single `struct ocaml_orm_rel_owned`.
 * @param[in,out] r Relation storage entry.
 * @return OCAML_ORM_OK.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
schema_free_rel_owned(struct ocaml_orm_rel_owned *r) {
  ocaml_orm_error_t rc;
  rc = ocaml_orm_free_ptr(r->rel_name);
  rc = ocaml_orm_free_ptr(r->target_table);
  rc = ocaml_orm_free_ptr(r->local_col);
  rc = ocaml_orm_free_ptr(r->foreign_col);
  rc = ocaml_orm_free_ptr(r->through_table);
  rc = ocaml_orm_free_ptr(r->join_local_col);
  rc = ocaml_orm_free_ptr(r->join_foreign_col);
  memset(r, 0, sizeof(*r));
  return rc;
}

/**
 * @brief Registers a relationship descriptor on an unsealed `schema`.
 * @param[in] schema Unsealed parent schema handle.
 * @param[in] rel_name Relation field name.
 * @param[in] rel_kind Cardinality kind (`ONE_TO_ONE`, `ONE_TO_MANY`, etc.).
 * @param[in] target_schema Sealed target table schema handle.
 * @param[in] local_col Local key column name.
 * @param[in] foreign_col Target foreign key column name.
 * @param[in] through_table Join table name for `MANY_TO_MANY` (or `""`).
 * @param[in] join_local_col Join-table column referencing parent (or `""`).
 * @param[in] join_foreign_col Join-table column referencing target (or `""`).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_add_relation(ocaml_orm_schema_t *schema, const char *rel_name,
                              ocaml_orm_rel_kind_t rel_kind,
                              const ocaml_orm_schema_t *target_schema,
                              const char *local_col, const char *foreign_col,
                              const char *through_table,
                              const char *join_local_col,
                              const char *join_foreign_col) {
  c_orm_relation_type_t rtype = C_ORM_RELATION_ONE_TO_ONE;
  struct ocaml_orm_rel_owned entry;
  ocaml_orm_error_t rc;

  if (!schema || !rel_name || !target_schema || !local_col || !foreign_col) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (schema->is_sealed || !target_schema->is_sealed) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (rel_name[0] == '\0' || local_col[0] == '\0' || foreign_col[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = schema_map_rel_kind(rel_kind, &rtype);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }

  if (schema->num_rels == schema->cap_rels) {
    size_t ncap = schema->cap_rels == 0u ? 4u : schema->cap_rels * 2u;
    void *p = NULL;
    rc = ocaml_orm_realloc(schema->rel_owned,
                           ncap * sizeof(struct ocaml_orm_rel_owned), &p);
    if (rc != OCAML_ORM_OK) {
      return rc;
    }
    schema->rel_owned = (struct ocaml_orm_rel_owned *)p;
    rc = ocaml_orm_realloc(schema->rels, ncap * sizeof(c_orm_relation_meta_t),
                           &p);
    if (rc != OCAML_ORM_OK) {
      return rc;
    }
    schema->rels = (c_orm_relation_meta_t *)p;
    schema->cap_rels = ncap;
  }

  memset(&entry, 0, sizeof(entry));
  entry.kind = rel_kind;
  entry.target = target_schema;
  rc = ocaml_orm_strdup(rel_name, &entry.rel_name);
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_strdup(target_schema->table_name, &entry.target_table);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_strdup(local_col, &entry.local_col);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_strdup(foreign_col, &entry.foreign_col);
  }
  if (rc == OCAML_ORM_OK && through_table && through_table[0] != '\0') {
    rc = ocaml_orm_strdup(through_table, &entry.through_table);
  }
  if (rc == OCAML_ORM_OK && join_local_col && join_local_col[0] != '\0') {
    rc = ocaml_orm_strdup(join_local_col, &entry.join_local_col);
  }
  if (rc == OCAML_ORM_OK && join_foreign_col && join_foreign_col[0] != '\0') {
    rc = ocaml_orm_strdup(join_foreign_col, &entry.join_foreign_col);
  }
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = schema_free_rel_owned(&entry);
    (void)frc;
    return rc;
  }

  schema->rel_owned[schema->num_rels] = entry;
  memset(&schema->rels[schema->num_rels], 0, sizeof(c_orm_relation_meta_t));
  schema->rels[schema->num_rels].field_name = entry.rel_name;
  schema->rels[schema->num_rels].type = rtype;
  schema->rels[schema->num_rels].target_table = entry.target_table;
  schema->rels[schema->num_rels].local_key = entry.local_col;
  schema->rels[schema->num_rels].foreign_key = entry.foreign_col;
  schema->rels[schema->num_rels].target_meta = &target_schema->meta;
  schema->rels[schema->num_rels].join_table = entry.through_table;
  schema->rels[schema->num_rels].join_local_key = entry.join_local_col;
  schema->rels[schema->num_rels].join_foreign_key = entry.join_foreign_col;
  schema->num_rels++;
  return OCAML_ORM_OK;
}

/**
 * @brief Seals `schema`, computing aligned C struct offsets and query
 * templates.
 * @param[in] schema Schema handle to seal.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_seal(ocaml_orm_schema_t *schema) {
  size_t off = 0;
  size_t i;
  ocaml_orm_error_t rc;

  if (!schema) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (schema->is_sealed) {
    return OCAML_ORM_OK;
  }
  if (schema->num_cols == 0u) {
    return OCAML_ORM_ERROR_VALIDATION;
  }

  for (i = 0; i < schema->num_cols; i++) {
    c_orm_type_t ctype = C_ORM_TYPE_UNKNOWN;
    size_t fsize = 0;
    size_t falign = 1u;
    (void)schema_col_layout(schema->col_kinds[i],
                            schema->cols[i].is_nullable ? 1 : 0, &ctype, &fsize,
                            &falign);
    (void)schema_align_up(off, falign, &off);
    schema->cols[i].offset = off;
    off += fsize;
  }

  for (i = 0; i < schema->num_rels; i++) {
    (void)schema_align_up(off, sizeof(void *), &off);
    schema->rels[i].struct_offset = off;
    schema->rels[i].lazy_ctx_offset =
        off + offsetof(struct ocaml_orm_rel_slot, lazy_ctx);
    schema->rels[i].data_offset =
        off + offsetof(struct ocaml_orm_rel_slot, data);
    schema->rels[i].target_array_len_offset =
        off + offsetof(struct ocaml_orm_rel_slot, length);
    off += sizeof(struct ocaml_orm_rel_slot);
  }

  (void)schema_align_up(off, sizeof(void *), &off);

  rc = schema_build_queries(schema);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }

  memset(&schema->meta, 0, sizeof(schema->meta));
  schema->meta.name = schema->table_name;
  schema->meta.columns = schema->cols;
  schema->meta.num_columns = schema->num_cols;
  schema->meta.struct_size = off;
  schema->meta.query_select_all = schema->q_select_all;
  schema->meta.query_select_by_pk = schema->q_select_pk;
  schema->meta.query_select_by_pk_for_update = schema->q_select_pk_upd;
  schema->meta.query_insert = schema->q_insert;
  schema->meta.query_update = schema->q_update;
  schema->meta.query_delete_by_pk = schema->q_delete_pk;
  schema->meta.relations = schema->rels;
  schema->meta.num_relations = schema->num_rels;
  schema->is_sealed = 1;
  return OCAML_ORM_OK;
}

/**
 * @brief Frees a schema handle and all owned metadata strings/templates.
 * @param[in] schema Schema handle to release.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_free(ocaml_orm_schema_t *schema) {
  size_t i;
  ocaml_orm_error_t rc = OCAML_ORM_OK;
  if (!schema) {
    return OCAML_ORM_OK;
  }
  for (i = 0; i < schema->num_cols; i++) {
    rc = ocaml_orm_free_ptr(schema->col_names[i]);
  }
  for (i = 0; i < schema->num_rels; i++) {
    rc = schema_free_rel_owned(&schema->rel_owned[i]);
  }
  rc = ocaml_orm_free_ptr((void *)schema->col_names);
  rc = ocaml_orm_free_ptr(schema->col_kinds);
  rc = ocaml_orm_free_ptr(schema->col_auto_inc);
  rc = ocaml_orm_free_ptr(schema->cols);
  rc = ocaml_orm_free_ptr(schema->rel_owned);
  rc = ocaml_orm_free_ptr(schema->rels);
  rc = ocaml_orm_free_ptr(schema->q_select_all);
  rc = ocaml_orm_free_ptr(schema->q_select_pk);
  rc = ocaml_orm_free_ptr(schema->q_select_pk_upd);
  rc = ocaml_orm_free_ptr(schema->q_insert);
  rc = ocaml_orm_free_ptr(schema->q_update);
  rc = ocaml_orm_free_ptr(schema->q_delete_pk);
  rc = ocaml_orm_free_ptr(schema->table_name);
  schema->is_sealed = 0;
  rc = ocaml_orm_free_ptr(schema);
  return rc;
}

/**
 * @brief Syncs `buf->null_flags` from hydrated `c-orm` row memory across
 * `0 .. buf->count - 1`.
 * @param[in,out] buf Hydrated row buffer.
 * @return OCAML_ORM_OK.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
row_buf_sync_null_flags(ocaml_orm_row_buf_t *buf) {
  size_t r;
  size_t c;
  const ocaml_orm_schema_t *s = buf->schema;
  for (r = 0; r < buf->count; r++) {
    const uint8_t *row = buf->data + (r * s->meta.struct_size);
    for (c = 0; c < s->num_cols; c++) {
      const void *fp = row + s->cols[c].offset;
      uint8_t is_n = 0u;
      if (s->col_kinds[c] == OCAML_ORM_COL_TEXT) {
        is_n = (*(const char *const *)fp == NULL) ? 1u : 0u;
      } else if (s->col_kinds[c] == OCAML_ORM_COL_BLOB) {
        const c_orm_blob_t *b = (const c_orm_blob_t *)fp;
        is_n = (s->cols[c].is_nullable && b->data == NULL) ? 1u : 0u;
      } else if (s->cols[c].is_nullable) {
        is_n = (*(const void *const *)fp == NULL) ? 1u : 0u;
      }
      buf->null_flags[r * s->num_cols + c] = is_n;
    }
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Allocates a contiguous `c-orm` row buffer for `row_count` records of
 * sealed `schema`.
 * @param[in] schema Sealed schema handle.
 * @param[in] row_count Number of row slots (`>= 1`).
 * @param[out] out_buf Receives initialized row buffer handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_new(const ocaml_orm_schema_t *schema, size_t row_count,
                      ocaml_orm_row_buf_t **out_buf) {
  ocaml_orm_row_buf_t *b = NULL;
  size_t cap;
  ocaml_orm_error_t rc;

  if (!schema || !out_buf) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  if (!schema->is_sealed) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  cap = row_count > 0u ? row_count : 1u;
  rc = ocaml_orm_calloc(1u, sizeof(*b), (void **)&b);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  b->schema = schema;
  b->count = row_count;
  b->capacity = cap;
  rc = ocaml_orm_calloc(cap, schema->meta.struct_size, (void **)&b->data);
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(b);
    (void)frc;
    return rc;
  }
  rc = ocaml_orm_calloc(cap * schema->num_cols, sizeof(uint8_t),
                        (void **)&b->null_flags);
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(b->data);
    frc = ocaml_orm_free_ptr(b);
    (void)frc;
    return rc;
  }
  *out_buf = b;
  return OCAML_ORM_OK;
}

/**
 * @brief Queries the active row count stored inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[out] out_count Receives active row count.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_count(const ocaml_orm_row_buf_t *buf, size_t *out_count) {
  if (!buf || !out_count) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_count = buf->count;
  return OCAML_ORM_OK;
}

/**
 * @brief Frees a row buffer and all nested column/relation heap allocations.
 * @param[in] buf Row buffer handle to release.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_free(ocaml_orm_row_buf_t *buf) {
  size_t i;
  ocaml_orm_error_t rc = OCAML_ORM_OK;
  if (!buf) {
    return OCAML_ORM_OK;
  }
  if (buf->data) {
    for (i = 0; i < buf->capacity; i++) {
      void *row = buf->data + (i * buf->schema->meta.struct_size);
      (void)c_orm_free_relations(&buf->schema->meta, row);
      (void)c_orm_free_columns(&buf->schema->meta, row);
    }
  }
  rc = ocaml_orm_free_ptr(buf->data);
  rc = ocaml_orm_free_ptr(buf->null_flags);
  rc = ocaml_orm_free_ptr(buf);
  return rc;
}

/**
 * @brief Validates `(buf, row_idx, col_idx)` and resolves the mutable field
 * address.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[in] expected Expected scalar column type (`OCAML_ORM_COL_NULL` skips).
 * @param[out] out_field_ptr Receives field address inside `buf->data`.
 * @return OCAML_ORM_OK on success, or range/type/null error.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
row_buf_resolve_mut(ocaml_orm_row_buf_t *buf, size_t row_idx, int32_t col_idx,
                    ocaml_orm_col_type_t expected, void **out_field_ptr) {
  if (!buf || !buf->schema) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (row_idx >= buf->count || col_idx < 0 ||
      (size_t)col_idx >= buf->schema->num_cols) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  if (expected != OCAML_ORM_COL_NULL &&
      buf->schema->col_kinds[col_idx] != expected) {
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  }
  *out_field_ptr = buf->data + (row_idx * buf->schema->meta.struct_size) +
                   buf->schema->cols[col_idx].offset;
  return OCAML_ORM_OK;
}

/**
 * @brief Validates `(buf, row_idx, col_idx)` and resolves the const field
 * address.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[in] expected Expected scalar column type (`OCAML_ORM_COL_NULL` skips).
 * @param[out] out_field_ptr Receives const field address.
 * @return OCAML_ORM_OK on success, or range/type/null error.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t row_buf_resolve_const(
    const ocaml_orm_row_buf_t *buf, size_t row_idx, int32_t col_idx,
    ocaml_orm_col_type_t expected, const void **out_field_ptr) {
  if (!buf || !buf->schema) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (row_idx >= buf->count || col_idx < 0 ||
      (size_t)col_idx >= buf->schema->num_cols) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  if (expected != OCAML_ORM_COL_NULL &&
      buf->schema->col_kinds[col_idx] != expected) {
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  }
  *out_field_ptr = buf->data + (row_idx * buf->schema->meta.struct_size) +
                   buf->schema->cols[col_idx].offset;
  return OCAML_ORM_OK;
}

/**
 * @brief Marks `(row_idx, col_idx)` as SQL `NULL` inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_set_null(ocaml_orm_row_buf_t *buf, size_t row_idx,
                           int32_t col_idx) {
  void *fp = NULL;
  ocaml_orm_col_type_t kind;
  ocaml_orm_error_t rc =
      row_buf_resolve_mut(buf, row_idx, col_idx, OCAML_ORM_COL_NULL, &fp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  kind = buf->schema->col_kinds[col_idx];
  if (kind == OCAML_ORM_COL_TEXT) {
    rc = ocaml_orm_free_ptr(*(char **)fp);
    *(char **)fp = NULL;
  } else if (kind == OCAML_ORM_COL_BLOB) {
    c_orm_blob_t *b = (c_orm_blob_t *)fp;
    rc = ocaml_orm_free_ptr(b->data);
    b->data = NULL;
    b->size = 0u;
  } else if (buf->schema->cols[col_idx].is_nullable) {
    rc = ocaml_orm_free_ptr(*(void **)fp);
    *(void **)fp = NULL;
  } else {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  buf->null_flags[row_idx * buf->schema->num_cols + (size_t)col_idx] = 1u;
  return rc;
}

/**
 * @brief Writes a scalar value of `val_size` bytes into `fp` (boxing on heap
 * when `is_nullable` is set).
 * @param[in,out] buf Row buffer handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[in,out] fp Field pointer inside row struct.
 * @param[in] val_ptr Source scalar bytes.
 * @param[in] val_size Byte width of scalar.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_MEMORY`.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
row_buf_write_scalar(ocaml_orm_row_buf_t *buf, size_t row_idx, int32_t col_idx,
                     void *fp, const void *val_ptr, size_t val_size) {
  if (buf->schema->cols[col_idx].is_nullable) {
    void *box = *(void **)fp;
    if (!box) {
      ocaml_orm_error_t rc = ocaml_orm_alloc(val_size, &box);
      if (rc != OCAML_ORM_OK) {
        return rc;
      }
      *(void **)fp = box;
    }
    memcpy(box, val_ptr, val_size);
  } else {
    memcpy(fp, val_ptr, val_size);
  }
  buf->null_flags[row_idx * buf->schema->num_cols + (size_t)col_idx] = 0u;
  return OCAML_ORM_OK;
}

/**
 * @brief Sets boolean column `col_idx` on `row_idx` inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @param[in] val Boolean value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_set_bool(ocaml_orm_row_buf_t *buf, size_t row_idx,
                           int32_t col_idx, int val) {
  void *fp = NULL;
  unsigned char bval = (unsigned char)(val != 0 ? 1u : 0u);
  ocaml_orm_error_t rc =
      row_buf_resolve_mut(buf, row_idx, col_idx, OCAML_ORM_COL_BOOL, &fp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return row_buf_write_scalar(buf, row_idx, col_idx, fp, &bval, sizeof(bval));
}

/**
 * @brief Sets 32-bit integer column `col_idx` on `row_idx` inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @param[in] val Signed 32-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_set_i32(ocaml_orm_row_buf_t *buf, size_t row_idx,
                          int32_t col_idx, int32_t val) {
  void *fp = NULL;
  ocaml_orm_error_t rc =
      row_buf_resolve_mut(buf, row_idx, col_idx, OCAML_ORM_COL_INT32, &fp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return row_buf_write_scalar(buf, row_idx, col_idx, fp, &val, sizeof(val));
}

/**
 * @brief Sets 64-bit integer column `col_idx` on `row_idx` inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @param[in] val Signed 64-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_set_i64(ocaml_orm_row_buf_t *buf, size_t row_idx,
                          int32_t col_idx, int64_t val) {
  void *fp = NULL;
  ocaml_orm_error_t rc =
      row_buf_resolve_mut(buf, row_idx, col_idx, OCAML_ORM_COL_INT64, &fp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return row_buf_write_scalar(buf, row_idx, col_idx, fp, &val, sizeof(val));
}

/**
 * @brief Sets double-precision column `col_idx` on `row_idx` inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @param[in] val IEEE-754 double value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_set_f64(ocaml_orm_row_buf_t *buf, size_t row_idx,
                          int32_t col_idx, double val) {
  void *fp = NULL;
  ocaml_orm_error_t rc =
      row_buf_resolve_mut(buf, row_idx, col_idx, OCAML_ORM_COL_FLOAT64, &fp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return row_buf_write_scalar(buf, row_idx, col_idx, fp, &val, sizeof(val));
}

/**
 * @brief Sets UTF-8 text column `col_idx` on `row_idx` inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @param[in] text NUL-terminated UTF-8 string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_set_text(ocaml_orm_row_buf_t *buf, size_t row_idx,
                           int32_t col_idx, const char *text) {
  void *fp = NULL;
  char *dup = NULL;
  ocaml_orm_error_t rc;
  if (!text) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = row_buf_resolve_mut(buf, row_idx, col_idx, OCAML_ORM_COL_TEXT, &fp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_strdup(text, &dup);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_free_ptr(*(char **)fp);
  *(char **)fp = dup;
  buf->null_flags[row_idx * buf->schema->num_cols + (size_t)col_idx] = 0u;
  return rc;
}

/**
 * @brief Sets binary BLOB column `col_idx` on `row_idx` inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @param[in] data Byte buffer pointer.
 * @param[in] len Byte length.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_set_blob(ocaml_orm_row_buf_t *buf, size_t row_idx,
                           int32_t col_idx, const uint8_t *data, size_t len) {
  void *fp = NULL;
  void *copy = NULL;
  c_orm_blob_t *b = NULL;
  ocaml_orm_error_t rc;
  if (!data && len > 0u) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = row_buf_resolve_mut(buf, row_idx, col_idx, OCAML_ORM_COL_BLOB, &fp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_alloc(len > 0u ? len : 1u, &copy);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (len > 0u) {
    memcpy(copy, data, len);
  }
  b = (c_orm_blob_t *)fp;
  rc = ocaml_orm_free_ptr(b->data);
  b->data = copy;
  b->size = len;
  buf->null_flags[row_idx * buf->schema->num_cols + (size_t)col_idx] = 0u;
  return rc;
}

/**
 * @brief Sets exact 38-digit decimal column `col_idx` on `row_idx` inside
 * `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @param[in] dec Source POD decimal value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_set_decimal(ocaml_orm_row_buf_t *buf, size_t row_idx,
                              int32_t col_idx,
                              const ocaml_orm_decimal_pod_t *dec) {
  void *fp = NULL;
  c_orm_decimal_t cdec;
  ocaml_orm_error_t rc;
  if (!dec) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = row_buf_resolve_mut(buf, row_idx, col_idx, OCAML_ORM_COL_DECIMAL, &fp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_pod_to_c_dec(dec, &cdec);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return row_buf_write_scalar(buf, row_idx, col_idx, fp, &cdec, sizeof(cdec));
}

/**
 * @brief Checks whether `(row_idx, col_idx)` is SQL `NULL` inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_is_null Receives non-zero if `NULL`, 0 otherwise.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_is_null(const ocaml_orm_row_buf_t *buf, size_t row_idx,
                          int32_t col_idx, int *out_is_null) {
  const void *fp = NULL;
  ocaml_orm_error_t rc;
  if (!out_is_null) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = row_buf_resolve_const(buf, row_idx, col_idx, OCAML_ORM_COL_NULL, &fp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  *out_is_null =
      buf->null_flags[row_idx * buf->schema->num_cols + (size_t)col_idx] ? 1
                                                                         : 0;
  return OCAML_ORM_OK;
}

/**
 * @brief Unboxes a non-null scalar field pointer from `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[in] expected Expected scalar column type.
 * @param[out] out_val_ptr Receives unboxed scalar address.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_TYPE_MISMATCH` if NULL.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t row_buf_unbox_scalar(
    const ocaml_orm_row_buf_t *buf, size_t row_idx, int32_t col_idx,
    ocaml_orm_col_type_t expected, const void **out_val_ptr) {
  const void *fp = NULL;
  ocaml_orm_error_t rc =
      row_buf_resolve_const(buf, row_idx, col_idx, expected, &fp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (buf->null_flags[row_idx * buf->schema->num_cols + (size_t)col_idx]) {
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  }
  if (buf->schema->cols[col_idx].is_nullable) {
    const void *box = *(const void *const *)fp;
    if (!box) {
      return OCAML_ORM_ERROR_TYPE_MISMATCH;
    }
    *out_val_ptr = box;
  } else {
    *out_val_ptr = fp;
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Reads boolean column `col_idx` from `row_idx` inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives boolean value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_get_bool(const ocaml_orm_row_buf_t *buf, size_t row_idx,
                           int32_t col_idx, int *out_val) {
  const void *vp = NULL;
  ocaml_orm_error_t rc;
  if (!out_val) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = row_buf_unbox_scalar(buf, row_idx, col_idx, OCAML_ORM_COL_BOOL, &vp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  *out_val = (*(const unsigned char *)vp != 0u) ? 1 : 0;
  return OCAML_ORM_OK;
}

/**
 * @brief Reads 32-bit integer column `col_idx` from `row_idx` inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives 32-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_get_i32(const ocaml_orm_row_buf_t *buf, size_t row_idx,
                          int32_t col_idx, int32_t *out_val) {
  const void *vp = NULL;
  ocaml_orm_error_t rc;
  if (!out_val) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = row_buf_unbox_scalar(buf, row_idx, col_idx, OCAML_ORM_COL_INT32, &vp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  memcpy(out_val, vp, sizeof(*out_val));
  return OCAML_ORM_OK;
}

/**
 * @brief Reads 64-bit integer column `col_idx` from `row_idx` inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives 64-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_get_i64(const ocaml_orm_row_buf_t *buf, size_t row_idx,
                          int32_t col_idx, int64_t *out_val) {
  const void *vp = NULL;
  ocaml_orm_error_t rc;
  if (!out_val) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = row_buf_unbox_scalar(buf, row_idx, col_idx, OCAML_ORM_COL_INT64, &vp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  memcpy(out_val, vp, sizeof(*out_val));
  return OCAML_ORM_OK;
}

/**
 * @brief Reads double-precision column `col_idx` from `row_idx` inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives double value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_get_f64(const ocaml_orm_row_buf_t *buf, size_t row_idx,
                          int32_t col_idx, double *out_val) {
  const void *vp = NULL;
  ocaml_orm_error_t rc;
  if (!out_val) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = row_buf_unbox_scalar(buf, row_idx, col_idx, OCAML_ORM_COL_FLOAT64, &vp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  memcpy(out_val, vp, sizeof(*out_val));
  return OCAML_ORM_OK;
}

/**
 * @brief Reads UTF-8 text column `col_idx` from `row_idx` inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_text Receives borrowed NUL-terminated string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_get_text(const ocaml_orm_row_buf_t *buf, size_t row_idx,
                           int32_t col_idx, const char **out_text) {
  const void *fp = NULL;
  const char *s;
  ocaml_orm_error_t rc;
  if (!out_text) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = row_buf_resolve_const(buf, row_idx, col_idx, OCAML_ORM_COL_TEXT, &fp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  s = *(const char *const *)fp;
  if (!s &&
      buf->null_flags[row_idx * buf->schema->num_cols + (size_t)col_idx]) {
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  }
  *out_text = s ? s : "";
  return OCAML_ORM_OK;
}

/**
 * @brief Reads binary BLOB column `col_idx` from `row_idx` inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_buf Receives heap-allocated byte copy.
 * @param[out] out_len Receives byte count.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_get_blob(const ocaml_orm_row_buf_t *buf, size_t row_idx,
                           int32_t col_idx, uint8_t **out_buf,
                           size_t *out_len) {
  const void *fp = NULL;
  const c_orm_blob_t *b;
  uint8_t *copy = NULL;
  ocaml_orm_error_t rc;
  if (!out_buf || !out_len) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  *out_len = 0u;
  rc = row_buf_resolve_const(buf, row_idx, col_idx, OCAML_ORM_COL_BLOB, &fp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (buf->null_flags[row_idx * buf->schema->num_cols + (size_t)col_idx]) {
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  }
  b = (const c_orm_blob_t *)fp;
  rc = ocaml_orm_alloc(b->size > 0u ? b->size : 1u, (void **)&copy);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (b->data && b->size > 0u) {
    memcpy(copy, b->data, b->size);
  }
  *out_buf = copy;
  *out_len = b->size;
  return OCAML_ORM_OK;
}

/**
 * @brief Reads exact 38-digit decimal column `col_idx` from `row_idx` inside
 * `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_dec Receives POD decimal value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_get_decimal(const ocaml_orm_row_buf_t *buf, size_t row_idx,
                              int32_t col_idx,
                              ocaml_orm_decimal_pod_t *out_dec) {
  const void *vp = NULL;
  ocaml_orm_error_t rc;
  if (!out_dec) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = row_buf_unbox_scalar(buf, row_idx, col_idx, OCAML_ORM_COL_DECIMAL, &vp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_c_dec_to_pod((const c_orm_decimal_t *)vp, out_dec);
}

/**
 * @brief Validates `(db, schema, row_buf)` for single-row or batch operations.
 * @param[in] db Database handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] row_buf Optional row buffer handle (or NULL when unused).
 * @param[in] require_row Non-zero if `row_buf` must be non-NULL with `>= 1`
 * row.
 * @return OCAML_ORM_OK on success, or specific error code.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
schema_check_db_buf(const ocaml_orm_db_t *db, const ocaml_orm_schema_t *schema,
                    const ocaml_orm_row_buf_t *row_buf, int require_row) {
  if (!db || !schema || (require_row && !row_buf)) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!schema->is_sealed) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (row_buf) {
    if (row_buf->schema != schema) {
      return OCAML_ORM_ERROR_SCHEMA_MISMATCH;
    }
    if (row_buf->count == 0u) {
      return OCAML_ORM_ERROR_OUT_OF_RANGE;
    }
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Emits dialect-specific `CREATE TABLE` DDL SQL for `schema`.
 * @param[in] schema Sealed schema handle.
 * @param[in] dialect Target SQL dialect.
 * @param[out] out_sql Receives heap-allocated DDL SQL string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_emit_create_table_sql(const ocaml_orm_schema_t *schema,
                                       ocaml_orm_dialect_t dialect,
                                       char **out_sql) {
  c_to_sql_dialect_t ddl_d = C_TO_SQL_DIALECT_SQLITE;
  size_t pk_count = 0u;
  size_t i;
  ocaml_orm_error_t rc;
  if (!schema || !out_sql) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_sql = NULL;
  if (!schema->is_sealed) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  rc = ocaml_orm_to_ddl_dialect(dialect, &ddl_d);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  for (i = 0u; i < schema->num_cols; i++) {
    if (schema->cols[i].is_pk) {
      pk_count++;
    }
  }
  if (pk_count <= 1u) {
    return ocaml_orm_map_err(
        c_orm_table_meta_to_sql_create_table(&schema->meta, ddl_d, out_sql));
  }
  {
    c_orm_column_meta_t *tmp_cols = NULL;
    c_orm_table_meta_t tmp_meta = schema->meta;
    char *base_sql = NULL;
    char *close_p = NULL;
    c_orm_string_builder_t *sb = NULL;
    c_orm_error_t crc;
    size_t seen_pk = 0u;

    rc = ocaml_orm_calloc(schema->num_cols, sizeof(c_orm_column_meta_t),
                          (void **)&tmp_cols);
    if (rc != OCAML_ORM_OK) {
      return rc;
    }
    for (i = 0u; i < schema->num_cols; i++) {
      tmp_cols[i] = schema->cols[i];
      tmp_cols[i].is_pk = (bool)0;
    }
    tmp_meta.columns = tmp_cols;
    crc = c_orm_table_meta_to_sql_create_table(&tmp_meta, ddl_d, &base_sql);
    (void)ocaml_orm_free_ptr(tmp_cols);
    if (crc != C_ORM_OK) {
      return ocaml_orm_map_err(crc);
    }
    close_p = strrchr(base_sql, ')');
    *close_p = '\0';
    crc = c_orm_string_builder_init(&sb);
    if (crc != C_ORM_OK) {
      (void)ocaml_orm_free_ptr(base_sql);
      return ocaml_orm_map_err(crc);
    }
    crc = c_orm_string_builder_append(sb, base_sql);
    (void)ocaml_orm_free_ptr(base_sql);
    if (crc == C_ORM_OK) {
      crc = c_orm_string_builder_append(sb, ", PRIMARY KEY (");
    }
    for (i = 0u; crc == C_ORM_OK && i < schema->num_cols; i++) {
      if (schema->cols[i].is_pk) {
        crc = schema_sb_append_item(sb, seen_pk > 0u ? 1 : 0,
                                    schema->cols[i].name);
        seen_pk++;
      }
    }
    if (crc == C_ORM_OK) {
      crc = c_orm_string_builder_append(sb, "));");
    }
    if (crc != C_ORM_OK) {
      (void)c_orm_string_builder_free(sb);
      return ocaml_orm_map_err(crc);
    }
    return schema_sb_finish(sb, out_sql);
  }
}

/**
 * @brief Creates the table described by `schema` on `db` (`IF NOT EXISTS` when
 * supported).
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] dialect Target SQL dialect.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_create_table(ocaml_orm_db_t *db,
                              const ocaml_orm_schema_t *schema,
                              ocaml_orm_dialect_t dialect) {
  char *ddl = NULL;
  ocaml_orm_error_t rc = schema_check_db_buf(db, schema, NULL, 0);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_schema_emit_create_table_sql(schema, dialect, &ddl);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_map_err(c_orm_execute_raw(db->raw, ddl));
  (void)ocaml_orm_free_ptr(ddl);
  return rc;
}

/**
 * @brief Validates row `0` in `row_buf` against `schema` NOT NULL and precision
 * rules.
 * @param[in] schema Sealed schema handle.
 * @param[in] row_buf Single-row buffer handle.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_VALIDATION`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_validate(const ocaml_orm_schema_t *schema,
                          const ocaml_orm_row_buf_t *row_buf) {
  size_t c;
  if (!schema || !row_buf) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!schema->is_sealed) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (row_buf->schema != schema) {
    return OCAML_ORM_ERROR_SCHEMA_MISMATCH;
  }
  if (row_buf->count == 0u) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  for (c = 0; c < schema->num_cols; c++) {
    if (!schema->cols[c].is_nullable && !schema->col_auto_inc[c] &&
        row_buf->null_flags[c]) {
      return OCAML_ORM_ERROR_VALIDATION;
    }
  }
  return ocaml_orm_map_err(c_orm_validate(&schema->meta, row_buf->data));
}

/**
 * @brief Inserts row `0` of `row_buf` into `db` via `c_orm_insert`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] row_buf Single-row buffer handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_insert(ocaml_orm_db_t *db, const ocaml_orm_schema_t *schema,
                        const ocaml_orm_row_buf_t *row_buf) {
  ocaml_orm_error_t rc = schema_check_db_buf(db, schema, row_buf, 1);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(c_orm_insert(db->raw, &schema->meta, row_buf->data));
}

/**
 * @brief Inserts all rows of `batch_buf` in bulk via `c_orm_insert_batch`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] batch_buf Multi-row buffer handle.
 * @param[in] chunk_size Rows per SQL statement (`0` for automatic).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_insert_batch(ocaml_orm_db_t *db,
                              const ocaml_orm_schema_t *schema,
                              const ocaml_orm_row_buf_t *batch_buf,
                              size_t chunk_size) {
  ocaml_orm_error_t rc = schema_check_db_buf(db, schema, batch_buf, 1);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(c_orm_insert_batch(
      db->raw, &schema->meta, batch_buf->data, batch_buf->count, chunk_size));
}

/**
 * @brief Saves row `0` of `row_buf` via `c_orm_save`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] row_buf Single-row buffer handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_save(ocaml_orm_db_t *db, const ocaml_orm_schema_t *schema,
                      const ocaml_orm_row_buf_t *row_buf) {
  ocaml_orm_error_t rc = schema_check_db_buf(db, schema, row_buf, 1);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(c_orm_save(db->raw, &schema->meta, row_buf->data));
}

/**
 * @brief Upserts row `0` of `row_buf` via `c_orm_upsert`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] row_buf Single-row buffer handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_upsert(ocaml_orm_db_t *db, const ocaml_orm_schema_t *schema,
                        const ocaml_orm_row_buf_t *row_buf) {
  ocaml_orm_error_t rc = schema_check_db_buf(db, schema, row_buf, 1);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(c_orm_upsert(db->raw, &schema->meta, row_buf->data));
}

/**
 * @brief Upserts all rows of `batch_buf` in bulk via `c_orm_upsert_batch`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] batch_buf Multi-row buffer handle.
 * @param[in] chunk_size Rows per SQL statement (`0` for automatic).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_upsert_batch(ocaml_orm_db_t *db,
                              const ocaml_orm_schema_t *schema,
                              const ocaml_orm_row_buf_t *batch_buf,
                              size_t chunk_size) {
  ocaml_orm_error_t rc = schema_check_db_buf(db, schema, batch_buf, 1);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(c_orm_upsert_batch(
      db->raw, &schema->meta, batch_buf->data, batch_buf->count, chunk_size));
}

/**
 * @brief Wraps a single-row `c-orm` fetch operation into a freshly allocated
 * `ocaml_orm_row_buf_t`.
 * @param[in] schema Sealed schema handle.
 * @param[out] out_buf Receives 1-row buffer.
 * @return OCAML_ORM_OK on success, or error code.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t schema_alloc_one_buf(
    const ocaml_orm_schema_t *schema, ocaml_orm_row_buf_t **out_buf) {
  *out_buf = NULL;
  return ocaml_orm_row_buf_new(schema, 1u, out_buf);
}

/**
 * @brief Fetches a single record by 32-bit integer primary key.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] pk 32-bit integer primary key.
 * @param[out] out_buf Receives hydrated 1-row buffer handle.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_NOT_FOUND`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_find_by_i32(ocaml_orm_db_t *db,
                             const ocaml_orm_schema_t *schema, int32_t pk,
                             ocaml_orm_row_buf_t **out_buf) {
  ocaml_orm_row_buf_t *b = NULL;
  ocaml_orm_error_t rc;
  if (!out_buf) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  rc = schema_check_db_buf(db, schema, NULL, 0);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = schema_alloc_one_buf(schema, &b);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_map_err(
      c_orm_find_by_id_int32(db->raw, &schema->meta, pk, b->data));
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(b);
    (void)frc;
    return rc;
  }
  rc = row_buf_sync_null_flags(b);
  *out_buf = b;
  return rc;
}

/**
 * @brief Fetches a single record by UTF-8 string primary key.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] pk String primary key.
 * @param[out] out_buf Receives hydrated 1-row buffer handle.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_NOT_FOUND`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_find_by_str(ocaml_orm_db_t *db,
                             const ocaml_orm_schema_t *schema, const char *pk,
                             ocaml_orm_row_buf_t **out_buf) {
  ocaml_orm_row_buf_t *b = NULL;
  ocaml_orm_error_t rc;
  if (!pk || !out_buf) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  rc = schema_check_db_buf(db, schema, NULL, 0);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = schema_alloc_one_buf(schema, &b);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_map_err(
      c_orm_find_by_id_string(db->raw, &schema->meta, pk, b->data));
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(b);
    (void)frc;
    return rc;
  }
  rc = row_buf_sync_null_flags(b);
  *out_buf = b;
  return rc;
}

/**
 * @brief Fetches a single record by exact 38-digit decimal primary key.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] pk Decimal primary key POD value.
 * @param[out] out_buf Receives hydrated 1-row buffer handle.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_NOT_FOUND`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_find_by_decimal(ocaml_orm_db_t *db,
                                 const ocaml_orm_schema_t *schema,
                                 const ocaml_orm_decimal_pod_t *pk,
                                 ocaml_orm_row_buf_t **out_buf) {
  c_orm_decimal_t cdec;
  ocaml_orm_row_buf_t *b = NULL;
  ocaml_orm_error_t rc;
  if (!pk || !out_buf) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  rc = schema_check_db_buf(db, schema, NULL, 0);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_pod_to_c_dec(pk, &cdec);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = schema_alloc_one_buf(schema, &b);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_map_err(
      c_orm_find_by_id_decimal(db->raw, &schema->meta, &cdec, b->data));
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(b);
    (void)frc;
    return rc;
  }
  rc = row_buf_sync_null_flags(b);
  *out_buf = b;
  return rc;
}

/**
 * @brief Extracts `CddCVariant` array of primary key values from row `0` of
 * `key_buf`.
 * @param[in] db Active database handle (used to inspect `bind_decimal`).
 * @param[in] schema Sealed schema handle.
 * @param[in] key_buf Row buffer carrying composite PK values on row `0`.
 * @param[out] out_vars Receives allocated `cdd_c_variant_t` array.
 * @param[out] out_count Receives number of PK entries.
 * @return OCAML_ORM_OK on success, or error code.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t schema_extract_pk_variants(
    const ocaml_orm_db_t *db, const ocaml_orm_schema_t *schema,
    const ocaml_orm_row_buf_t *key_buf, cdd_c_variant_t **out_vars,
    size_t *out_count) {
  size_t i;
  size_t n_pk = 0;
  size_t k = 0;
  cdd_c_variant_t *vars = NULL;
  ocaml_orm_error_t rc;

  for (i = 0; i < schema->num_cols; i++) {
    if (schema->cols[i].is_pk) {
      n_pk++;
    }
  }
  if (n_pk == 0u) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = ocaml_orm_calloc(n_pk, sizeof(cdd_c_variant_t), (void **)&vars);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  for (i = 0; i < schema->num_cols; i++) {
    if (!schema->cols[i].is_pk) {
      continue;
    }
    switch (schema->col_kinds[i]) {
    case OCAML_ORM_COL_INT32: {
      int32_t v32 = 0;
      rc = ocaml_orm_row_buf_get_i32(key_buf, 0u, (int32_t)i, &v32);
      vars[k].type = CDD_C_VARIANT_TYPE_INT;
      vars[k].value.i_val = (int64_t)v32;
      break;
    }
    case OCAML_ORM_COL_INT64: {
      int64_t v64 = 0;
      rc = ocaml_orm_row_buf_get_i64(key_buf, 0u, (int32_t)i, &v64);
      vars[k].type = CDD_C_VARIANT_TYPE_INT;
      vars[k].value.i_val = v64;
      break;
    }
    case OCAML_ORM_COL_TEXT: {
      const char *s = NULL;
      rc = ocaml_orm_row_buf_get_text(key_buf, 0u, (int32_t)i, &s);
      vars[k].type = CDD_C_VARIANT_TYPE_STRING;
      rc =
          (rc == OCAML_ORM_OK) ? ocaml_orm_strdup(s, &vars[k].value.s_val) : rc;
      break;
    }
    case OCAML_ORM_COL_DECIMAL: {
      const void *vp = NULL;
      rc = row_buf_unbox_scalar(key_buf, 0u, (int32_t)i, OCAML_ORM_COL_DECIMAL,
                                &vp);
      if (rc == OCAML_ORM_OK) {
        c_orm_decimal_t d = *(const c_orm_decimal_t *)vp;
        if (schema->cols[i].precision > 0u) {
          c_orm_error_t drc = c_orm_decimal_rescale(
              &d, schema->cols[i].precision, schema->cols[i].scale,
              C_ORM_ROUND_HALF_UP, &d);
          rc = ocaml_orm_map_err(drc);
        }
        if (rc == OCAML_ORM_OK) {
          if (db->raw->vtable->bind_decimal) {
            vars[k].type = CDD_C_VARIANT_TYPE_DECIMAL;
            vars[k].value.d_val = d;
          } else {
            char dbuf[64];
            (void)c_orm_decimal_to_str(&d, dbuf, sizeof(dbuf), NULL);
            vars[k].type = CDD_C_VARIANT_TYPE_STRING;
            rc = ocaml_orm_strdup(dbuf, &vars[k].value.s_val);
          }
        }
      }
      break;
    }
    default:
      rc = OCAML_ORM_ERROR_TYPE_MISMATCH;
      break;
    }
    if (rc != OCAML_ORM_OK) {
      size_t j;
      for (j = 0; j <= k; j++) {
        if (vars[j].type == CDD_C_VARIANT_TYPE_STRING) {
          ocaml_orm_error_t frc = ocaml_orm_free_ptr(vars[j].value.s_val);
          (void)frc;
        }
      }
      {
        ocaml_orm_error_t frc = ocaml_orm_free_ptr(vars);
        (void)frc;
      }
      return rc;
    }
    k++;
  }
  *out_vars = vars;
  *out_count = n_pk;
  return OCAML_ORM_OK;
}

/**
 * @brief Releases a `cdd_c_variant_t` array created by
 * `schema_extract_pk_variants`.
 * @param[in] vars Variant array.
 * @param[in] count Number of elements.
 * @return OCAML_ORM_OK.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
schema_free_pk_variants(cdd_c_variant_t *vars, size_t count) {
  size_t i;
  for (i = 0; i < count; i++) {
    if (vars[i].type == CDD_C_VARIANT_TYPE_STRING) {
      ocaml_orm_error_t frc = ocaml_orm_free_ptr(vars[i].value.s_val);
      (void)frc;
    }
  }
  return ocaml_orm_free_ptr(vars);
}

/**
 * @brief Fetches a single record matching all PK columns set on row `0` of
 * `key_buf` via `c_orm_find_by_composite_key`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] key_buf Row buffer carrying composite PK values on row `0`.
 * @param[out] out_buf Receives hydrated 1-row buffer handle.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_NOT_FOUND`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_find_by_composite(ocaml_orm_db_t *db,
                                   const ocaml_orm_schema_t *schema,
                                   const ocaml_orm_row_buf_t *key_buf,
                                   ocaml_orm_row_buf_t **out_buf) {
  cdd_c_variant_t *vars = NULL;
  size_t n_pk = 0;
  ocaml_orm_row_buf_t *b = NULL;
  ocaml_orm_error_t rc;
  if (!out_buf) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  rc = schema_check_db_buf(db, schema, key_buf, 1);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = schema_alloc_one_buf(schema, &b);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = schema_extract_pk_variants(db, schema, key_buf, &vars, &n_pk);
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(b);
    (void)frc;
    return rc;
  }
  rc = ocaml_orm_map_err(
      c_orm_find_by_composite_key(db->raw, &schema->meta, n_pk, vars, b->data));
  {
    ocaml_orm_error_t frc = schema_free_pk_variants(vars, n_pk);
    (void)frc;
  }
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(b);
    (void)frc;
    return rc;
  }
  rc = row_buf_sync_null_flags(b);
  *out_buf = b;
  return rc;
}

/**
 * @brief Fetches and locks (`FOR UPDATE`) a record by 32-bit integer PK.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] pk 32-bit integer primary key.
 * @param[out] out_buf Receives hydrated 1-row buffer handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_find_for_update_i32(ocaml_orm_db_t *db,
                                     const ocaml_orm_schema_t *schema,
                                     int32_t pk,
                                     ocaml_orm_row_buf_t **out_buf) {
  ocaml_orm_row_buf_t *b = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!out_buf) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  rc = schema_check_db_buf(db, schema, NULL, 0);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = schema_alloc_one_buf(schema, &b);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_find_for_update_by_id_int32(db->raw, &schema->meta, pk, b->data);
  if (crc == C_ORM_ERROR_SQL && db->raw->driver_name &&
      (strcmp(db->raw->driver_name, "sqlite") == 0 ||
       strcmp(db->raw->driver_name, "memory") == 0)) {
    crc = c_orm_find_by_id_int32(db->raw, &schema->meta, pk, b->data);
  }
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(b);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  rc = row_buf_sync_null_flags(b);
  *out_buf = b;
  return rc;
}

/**
 * @brief Fetches and locks (`FOR UPDATE`) a record by string PK.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] pk String primary key.
 * @param[out] out_buf Receives hydrated 1-row buffer handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_find_for_update_str(ocaml_orm_db_t *db,
                                     const ocaml_orm_schema_t *schema,
                                     const char *pk,
                                     ocaml_orm_row_buf_t **out_buf) {
  ocaml_orm_row_buf_t *b = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!pk || !out_buf) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  rc = schema_check_db_buf(db, schema, NULL, 0);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = schema_alloc_one_buf(schema, &b);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_find_for_update_by_id_string(db->raw, &schema->meta, pk, b->data);
  if (crc == C_ORM_ERROR_SQL && db->raw->driver_name &&
      (strcmp(db->raw->driver_name, "sqlite") == 0 ||
       strcmp(db->raw->driver_name, "memory") == 0)) {
    crc = c_orm_find_by_id_string(db->raw, &schema->meta, pk, b->data);
  }
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(b);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  rc = row_buf_sync_null_flags(b);
  *out_buf = b;
  return rc;
}

/**
 * @brief Checks whether a record with 32-bit integer `pk` exists.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] pk 32-bit integer primary key.
 * @param[out] out_exists Receives non-zero if present, 0 otherwise.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_exists_i32(ocaml_orm_db_t *db,
                            const ocaml_orm_schema_t *schema, int32_t pk,
                            int *out_exists) {
  ocaml_orm_error_t rc;
  if (!out_exists) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = schema_check_db_buf(db, schema, NULL, 0);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(
      c_orm_exists_int32(db->raw, &schema->meta, pk, out_exists));
}

/**
 * @brief Checks whether a record with string `pk` exists.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] pk String primary key.
 * @param[out] out_exists Receives non-zero if present, 0 otherwise.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_exists_str(ocaml_orm_db_t *db,
                            const ocaml_orm_schema_t *schema, const char *pk,
                            int *out_exists) {
  ocaml_orm_error_t rc;
  if (!pk || !out_exists) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = schema_check_db_buf(db, schema, NULL, 0);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(
      c_orm_exists_string(db->raw, &schema->meta, pk, out_exists));
}

/**
 * @brief Adopts a `struct ocaml_orm_c_array` hydrated by `c-orm` into a newly
 * allocated `ocaml_orm_row_buf_t`.
 * @param[in] schema Sealed target schema.
 * @param[in,out] arr Hydrated generic array (ownership transferred or freed on
 * failure).
 * @param[out] out_buf Receives adopted row buffer handle.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_MEMORY`.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t row_buf_adopt_c_array(
    const ocaml_orm_schema_t *schema, struct ocaml_orm_c_array *arr,
    ocaml_orm_row_buf_t **out_buf) {
  ocaml_orm_row_buf_t *b = NULL;
  ocaml_orm_error_t rc;

  if (arr->length == 0u) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(arr->data);
    (void)frc;
    arr->data = NULL;
    return ocaml_orm_row_buf_new(schema, 0u, out_buf);
  }
  rc = ocaml_orm_calloc(1u, sizeof(*b), (void **)&b);
  if (rc != OCAML_ORM_OK) {
    size_t i;
    for (i = 0; i < arr->length; i++) {
      void *row = (uint8_t *)arr->data + (i * schema->meta.struct_size);
      (void)c_orm_free_relations(&schema->meta, row);
      (void)c_orm_free_columns(&schema->meta, row);
    }
    {
      ocaml_orm_error_t frc = ocaml_orm_free_ptr(arr->data);
      (void)frc;
    }
    return rc;
  }
  b->schema = schema;
  b->data = (uint8_t *)arr->data;
  b->count = arr->length;
  b->capacity = arr->capacity;
  rc = ocaml_orm_calloc(b->capacity * schema->num_cols, sizeof(uint8_t),
                        (void **)&b->null_flags);
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(b);
    (void)frc;
    return rc;
  }
  arr->data = NULL;
  arr->length = 0u;
  arr->capacity = 0u;
  rc = row_buf_sync_null_flags(b);
  *out_buf = b;
  return rc;
}

/**
 * @brief Fetches all records of `schema` into a multi-row buffer.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[out] out_buf Receives hydrated multi-row buffer handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_find_all(ocaml_orm_db_t *db, const ocaml_orm_schema_t *schema,
                          ocaml_orm_row_buf_t **out_buf) {
  struct ocaml_orm_c_array arr;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!out_buf) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  rc = schema_check_db_buf(db, schema, NULL, 0);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  memset(&arr, 0, sizeof(arr));
  crc = c_orm_select_raw(db->raw, schema->meta.query_select_all, &schema->meta,
                         &arr);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return row_buf_adopt_c_array(schema, &arr, out_buf);
}

/**
 * @brief Opens a streaming chunked batch iterator (`c_orm_find_batch_init`) for
 * `schema`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] custom_sql Optional custom SELECT SQL (`""` for default).
 * @param[in] chunk_size Rows fetched per batch (`>= 1`).
 * @param[out] out_iter Receives streaming iterator handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_iter_open(ocaml_orm_db_t *db, const ocaml_orm_schema_t *schema,
                           const char *custom_sql, size_t chunk_size,
                           ocaml_orm_iter_t **out_iter) {
  ocaml_orm_iter_t *it = NULL;
  const char *sql_arg = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!out_iter) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_iter = NULL;
  rc = schema_check_db_buf(db, schema, NULL, 0);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (chunk_size == 0u) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = ocaml_orm_calloc(1u, sizeof(*it), (void **)&it);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (custom_sql && custom_sql[0] != '\0') {
    rc = ocaml_orm_strdup(custom_sql, &it->sql_owned);
    if (rc != OCAML_ORM_OK) {
      ocaml_orm_error_t frc = ocaml_orm_free_ptr(it);
      (void)frc;
      return rc;
    }
    sql_arg = it->sql_owned;
  }
  crc = c_orm_find_batch_init(db->raw, &schema->meta, sql_arg, chunk_size,
                              &it->raw);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(it->sql_owned);
    frc = ocaml_orm_free_ptr(it);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  it->schema = schema;
  it->chunk_size = chunk_size;
  it->is_open = 1;
  *out_iter = it;
  return OCAML_ORM_OK;
}

/**
 * @brief Fetches the next chunk of rows from `iter`.
 * @blocking
 * @param[in] iter Active batch iterator handle.
 * @param[out] out_chunk Receives hydrated chunk row buffer (`count == 0` at
 * EOF).
 * @param[out] out_fetched Receives number of rows fetched in this chunk.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_iter_next(ocaml_orm_iter_t *iter,
                           ocaml_orm_row_buf_t **out_chunk,
                           size_t *out_fetched) {
  ocaml_orm_row_buf_t *b = NULL;
  size_t fetched = 0u;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!iter || !out_chunk || !out_fetched) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_chunk = NULL;
  *out_fetched = 0u;
  if (!iter->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  rc = ocaml_orm_row_buf_new(iter->schema, iter->chunk_size, &b);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_iterator_next(iter->raw, b->data, &fetched);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(b);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  b->count = fetched;
  rc = row_buf_sync_null_flags(b);
  *out_chunk = b;
  *out_fetched = fetched;
  return rc;
}

/**
 * @brief Closes and releases a streaming batch iterator handle.
 * @param[in] iter Batch iterator handle to close.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_iter_close(ocaml_orm_iter_t *iter) {
  ocaml_orm_error_t rc = OCAML_ORM_OK;
  if (!iter) {
    return OCAML_ORM_OK;
  }
  if (iter->is_open) {
    (void)c_orm_iterator_close(iter->raw);
    iter->raw = NULL;
    iter->is_open = 0;
  }
  rc = ocaml_orm_free_ptr(iter->sql_owned);
  rc = ocaml_orm_free_ptr(iter);
  return rc;
}

/**
 * @brief Updates row `0` of `row_buf` by primary key via `c_orm_update`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] row_buf Single-row buffer handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_update(ocaml_orm_db_t *db, const ocaml_orm_schema_t *schema,
                        const ocaml_orm_row_buf_t *row_buf) {
  ocaml_orm_error_t rc = schema_check_db_buf(db, schema, row_buf, 1);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(c_orm_update(db->raw, &schema->meta, row_buf->data));
}

/**
 * @brief Partially updates only the comma-separated `cols_csv` columns of row
 * `0` via `c_orm_update_partial`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] row_buf Single-row buffer handle.
 * @param[in] cols_csv Comma-separated column names to update.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_update_partial(ocaml_orm_db_t *db,
                                const ocaml_orm_schema_t *schema,
                                const ocaml_orm_row_buf_t *row_buf,
                                const char *cols_csv) {
  char *dup = NULL;
  const char **fields = NULL;
  size_t count = 0u;
  size_t i;
  char *p;
  ocaml_orm_error_t rc;

  if (!cols_csv) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = schema_check_db_buf(db, schema, row_buf, 1);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (cols_csv[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = ocaml_orm_strdup(cols_csv, &dup);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  count = 1u;
  for (i = 0; dup[i] != '\0'; i++) {
    if (dup[i] == ',') {
      count++;
    }
  }
  rc = ocaml_orm_calloc(count, sizeof(char *), (void **)&fields);
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(dup);
    (void)frc;
    return rc;
  }
  i = 0u;
  p = dup;
  while (p) {
    char *comma = strchr(p, ',');
    if (comma) {
      *comma = '\0';
    }
    while (*p == ' ' || *p == '\t') {
      p++;
    }
    fields[i++] = p;
    p = comma ? (comma + 1) : NULL;
  }
  rc = ocaml_orm_map_err(
      c_orm_update_partial(db->raw, &schema->meta, row_buf->data, fields, i));
  {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr((void *)fields);
    frc = ocaml_orm_free_ptr(dup);
    (void)frc;
  }
  return rc;
}

/**
 * @brief Updates row `0` of `row_buf` using optimistic version-column checking
 * via `c_orm_update_optimistic`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle with configured version column.
 * @param[in] row_buf Single-row buffer handle.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_NOT_FOUND` on conflict.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_update_optimistic(ocaml_orm_db_t *db,
                                   const ocaml_orm_schema_t *schema,
                                   const ocaml_orm_row_buf_t *row_buf) {
  ocaml_orm_error_t rc = schema_check_db_buf(db, schema, row_buf, 1);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (schema->version_col_idx < 0) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  return ocaml_orm_map_err(c_orm_update_optimistic(
      db->raw, &schema->meta, schema->cols[schema->version_col_idx].name,
      row_buf->data));
}

/**
 * @brief Updates all rows in `batch_buf` in bulk via `c_orm_update_batch`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] batch_buf Multi-row buffer handle.
 * @param[in] chunk_size Rows per SQL statement (`0` for automatic).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_update_batch(ocaml_orm_db_t *db,
                              const ocaml_orm_schema_t *schema,
                              const ocaml_orm_row_buf_t *batch_buf,
                              size_t chunk_size) {
  ocaml_orm_error_t rc = schema_check_db_buf(db, schema, batch_buf, 1);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(c_orm_update_batch(
      db->raw, &schema->meta, batch_buf->data, batch_buf->count, chunk_size));
}

/**
 * @brief Updates a record by composite primary key via
 * `c_orm_update_by_composite_key`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] row_buf Single-row buffer carrying PK and updated values.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_update_by_composite(ocaml_orm_db_t *db,
                                     const ocaml_orm_schema_t *schema,
                                     const ocaml_orm_row_buf_t *row_buf) {
  cdd_c_variant_t *vars = NULL;
  size_t n_pk = 0;
  ocaml_orm_error_t rc = schema_check_db_buf(db, schema, row_buf, 1);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = schema_extract_pk_variants(db, schema, row_buf, &vars, &n_pk);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_map_err(c_orm_update_by_composite_key(
      db->raw, &schema->meta, n_pk, vars, row_buf->data));
  {
    ocaml_orm_error_t frc = schema_free_pk_variants(vars, n_pk);
    (void)frc;
  }
  return rc;
}

/**
 * @brief Deletes a record by 32-bit integer primary key.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] pk 32-bit integer primary key.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_delete_by_i32(ocaml_orm_db_t *db,
                               const ocaml_orm_schema_t *schema, int32_t pk) {
  ocaml_orm_error_t rc = schema_check_db_buf(db, schema, NULL, 0);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(
      c_orm_delete_by_id_int32(db->raw, &schema->meta, pk));
}

/**
 * @brief Deletes a record by string primary key.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] pk String primary key.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_delete_by_str(ocaml_orm_db_t *db,
                               const ocaml_orm_schema_t *schema,
                               const char *pk) {
  ocaml_orm_error_t rc;
  if (!pk) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = schema_check_db_buf(db, schema, NULL, 0);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(
      c_orm_delete_by_id_string(db->raw, &schema->meta, pk));
}

/**
 * @brief Deletes a record matching composite PK columns on row `0` of
 * `key_buf`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] key_buf Row buffer carrying composite PK values.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_delete_by_composite(ocaml_orm_db_t *db,
                                     const ocaml_orm_schema_t *schema,
                                     const ocaml_orm_row_buf_t *key_buf) {
  cdd_c_variant_t *vars = NULL;
  size_t n_pk = 0;
  ocaml_orm_error_t rc = schema_check_db_buf(db, schema, key_buf, 1);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = schema_extract_pk_variants(db, schema, key_buf, &vars, &n_pk);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_map_err(
      c_orm_delete_by_composite_key(db->raw, &schema->meta, n_pk, vars));
  {
    ocaml_orm_error_t frc = schema_free_pk_variants(vars, n_pk);
    (void)frc;
  }
  return rc;
}

/**
 * @brief Deletes all records matching PKs in `batch_buf` via
 * `c_orm_delete_batch`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @param[in] batch_buf Multi-row buffer handle.
 * @param[in] chunk_size Rows per SQL statement (`0` for automatic).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_delete_batch(ocaml_orm_db_t *db,
                              const ocaml_orm_schema_t *schema,
                              const ocaml_orm_row_buf_t *batch_buf,
                              size_t chunk_size) {
  ocaml_orm_error_t rc = schema_check_db_buf(db, schema, batch_buf, 1);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(c_orm_delete_batch(
      db->raw, &schema->meta, batch_buf->data, batch_buf->count, chunk_size));
}

/**
 * @brief Deletes all rows from `schema`'s table via `c_orm_delete_all`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_delete_all(ocaml_orm_db_t *db,
                            const ocaml_orm_schema_t *schema) {
  ocaml_orm_error_t rc = schema_check_db_buf(db, schema, NULL, 0);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(c_orm_delete_all(db->raw, &schema->meta));
}

/**
 * @brief Extracts hydrated relation slot `rel_idx` from `parent_row` into a
 * standalone `ocaml_orm_row_buf_t`, detaching ownership from `parent_row`.
 * @param[in] schema Sealed parent schema.
 * @param[in] rel_idx Index of relation in `schema->rels`.
 * @param[in,out] parent_row Hydrated parent struct pointer.
 * @param[out] out_children Receives detached target row buffer.
 * @return OCAML_ORM_OK on success, or error code.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t schema_detach_relation_buf(
    const ocaml_orm_schema_t *schema, size_t rel_idx, uint8_t *parent_row,
    ocaml_orm_row_buf_t **out_children) {
  const c_orm_relation_meta_t *rel = &schema->rels[rel_idx];
  const ocaml_orm_schema_t *target = schema->rel_owned[rel_idx].target;
  struct ocaml_orm_rel_slot *slot =
      (struct ocaml_orm_rel_slot *)(void *)(parent_row + rel->struct_offset);
  struct ocaml_orm_c_array arr;

  memset(&arr, 0, sizeof(arr));
  if (rel->type == C_ORM_RELATION_ONE_TO_ONE ||
      rel->type == C_ORM_RELATION_BELONGS_TO) {
    if (slot->data) {
      arr.data = slot->data;
      arr.length = 1u;
      arr.capacity = 1u;
      slot->data = NULL;
      slot->lazy_ctx.is_loaded = 0;
    }
  } else {
    arr.data = slot->data;
    arr.length = slot->length;
    arr.capacity = slot->capacity;
    slot->data = NULL;
    slot->length = 0u;
    slot->capacity = 0u;
    slot->lazy_ctx.is_loaded = 0;
  }
  return row_buf_adopt_c_array(target, &arr, out_children);
}

/**
 * @brief Locates relation index by `rel_name` on `schema`.
 * @param[in] schema Sealed parent schema.
 * @param[in] rel_name Relation identifier.
 * @param[out] out_idx Receives 0-based relation index.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_NOT_FOUND`.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t schema_find_rel_idx(
    const ocaml_orm_schema_t *schema, const char *rel_name, size_t *out_idx) {
  size_t i;
  for (i = 0; i < schema->num_rels; i++) {
    if (strcmp(schema->rels[i].field_name, rel_name) == 0) {
      *out_idx = i;
      return OCAML_ORM_OK;
    }
  }
  return OCAML_ORM_ERROR_NOT_FOUND;
}

/**
 * @brief Fetches parent record `pk` and eagerly loads `rel_name` children into
 * `out_children_buf`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed parent schema handle.
 * @param[in] pk 32-bit integer parent primary key.
 * @param[in] rel_name Registered relation name on `schema`.
 * @param[out] out_parent_buf Receives 1-row parent buffer.
 * @param[out] out_children_buf Receives hydrated related target rows buffer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_find_with_relation_i32(
    ocaml_orm_db_t *db, const ocaml_orm_schema_t *schema, int32_t pk,
    const char *rel_name, ocaml_orm_row_buf_t **out_parent_buf,
    ocaml_orm_row_buf_t **out_children_buf) {
  size_t rel_idx = 0u;
  ocaml_orm_row_buf_t *pbuf = NULL;
  ocaml_orm_row_buf_t *cbuf = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!rel_name || !out_parent_buf || !out_children_buf) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_parent_buf = NULL;
  *out_children_buf = NULL;
  rc = schema_check_db_buf(db, schema, NULL, 0);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = schema_find_rel_idx(schema, rel_name, &rel_idx);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = schema_alloc_one_buf(schema, &pbuf);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (schema->rels[rel_idx].type == C_ORM_RELATION_ONE_TO_ONE ||
      schema->rels[rel_idx].type == C_ORM_RELATION_BELONGS_TO) {
    crc = c_orm_find_with_relation_int32(db->raw, &schema->meta, pk, rel_name,
                                         pbuf->data);
  } else {
    crc = c_orm_find_by_id_int32(db->raw, &schema->meta, pk, pbuf->data);
    if (crc == C_ORM_OK) {
      crc = c_orm_lazy_load(db->raw, &schema->meta, pbuf->data, rel_name);
    }
  }
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(pbuf);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  (void)row_buf_sync_null_flags(pbuf);
  rc = schema_detach_relation_buf(schema, rel_idx, pbuf->data, &cbuf);
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(pbuf);
    (void)frc;
    return rc;
  }
  *out_parent_buf = pbuf;
  *out_children_buf = cbuf;
  return OCAML_ORM_OK;
}

/**
 * @brief Lazily loads a paginated slice of `rel_name` related rows for parent
 * row `0` in `parent_buf`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed parent schema handle.
 * @param[in] parent_buf Parent 1-row buffer handle.
 * @param[in] rel_name Registered relation name on `schema`.
 * @param[in] limit Maximum related rows to fetch.
 * @param[in] offset Number of related rows to skip.
 * @param[out] out_children_buf Receives hydrated related rows buffer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_lazy_load_paginated(ocaml_orm_db_t *db,
                                     const ocaml_orm_schema_t *schema,
                                     const ocaml_orm_row_buf_t *parent_buf,
                                     const char *rel_name, size_t limit,
                                     size_t offset,
                                     ocaml_orm_row_buf_t **out_children_buf) {
  size_t rel_idx = 0u;
  uint8_t *scratch = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!rel_name || !out_children_buf) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_children_buf = NULL;
  rc = schema_check_db_buf(db, schema, parent_buf, 1);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = schema_find_rel_idx(schema, rel_name, &rel_idx);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_calloc(1u, schema->meta.struct_size, (void **)&scratch);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  memcpy(scratch, parent_buf->data, schema->meta.struct_size);
  memset(scratch + schema->rels[rel_idx].struct_offset, 0,
         sizeof(struct ocaml_orm_rel_slot));

  crc = c_orm_lazy_load_paginated(db->raw, &schema->meta, scratch, rel_name,
                                  limit, offset);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(scratch);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  rc = schema_detach_relation_buf(schema, rel_idx, scratch, out_children_buf);
  (void)ocaml_orm_free_ptr(scratch);
  return rc;
}

/**
 * @brief Serializes row `row_idx` of `row_buf` to JSON via `c_orm_to_json`.
 * @param[in] schema Sealed schema handle.
 * @param[in] row_buf Row buffer handle.
 * @param[in] row_idx 0-based row index.
 * @param[out] out_json Receives heap-allocated JSON object string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_to_json(const ocaml_orm_schema_t *schema,
                         const ocaml_orm_row_buf_t *row_buf, size_t row_idx,
                         char **out_json) {
  const void *row_ptr;
  if (!schema || !row_buf || !out_json) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_json = NULL;
  if (!schema->is_sealed) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (row_buf->schema != schema) {
    return OCAML_ORM_ERROR_SCHEMA_MISMATCH;
  }
  if (row_idx >= row_buf->count) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  row_ptr = row_buf->data + (row_idx * schema->meta.struct_size);
  return ocaml_orm_map_err(c_orm_to_json(&schema->meta, row_ptr, out_json));
}

/**
 * @brief Case-insensitive identifier match treating `-` and `_` equivalently.
 * @param[in] a First identifier string.
 * @param[in] b Second identifier string.
 * @param[out] out_eq Receives 1 when identifiers match, 0 otherwise.
 * @return OCAML_ORM_OK.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
schema_json_ident_eq(const char *a, const char *b, int *out_eq) {
  size_t i = 0u;
  while (a[i] != '\0' && b[i] != '\0') {
    unsigned char ca = (unsigned char)a[i];
    unsigned char cb = (unsigned char)b[i];
    if (ca >= 'a' && ca <= 'z') {
      ca = (unsigned char)(ca - ('a' - 'A'));
    }
    if (cb >= 'a' && cb <= 'z') {
      cb = (unsigned char)(cb - ('a' - 'A'));
    }
    if (ca == '-') {
      ca = '_';
    }
    if (cb == '-') {
      cb = '_';
    }
    if (ca != cb) {
      *out_eq = 0;
      return OCAML_ORM_OK;
    }
    i++;
  }
  *out_eq = (a[i] == '\0' && b[i] == '\0') ? 1 : 0;
  return OCAML_ORM_OK;
}

/**
 * @brief Applies a single parsed `cdd_c_variant_t` onto column `col_idx` of
 * `b`.
 * @param[in,out] b Target 1-row buffer.
 * @param[in] col_idx 0-based column index.
 * @param[in] v Parsed JSON variant value.
 * @return OCAML_ORM_OK on success, or type/decimal/allocation error.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t schema_apply_json_col(
    ocaml_orm_row_buf_t *b, int32_t col_idx, const cdd_c_variant_t *v) {
  ocaml_orm_col_type_t kind = b->schema->col_kinds[col_idx];
  ocaml_orm_decimal_pod_t dpod;
  ocaml_orm_error_t rc;

  if (!v || v->type == CDD_C_VARIANT_TYPE_NULL) {
    if (b->schema->cols[col_idx].is_nullable) {
      return ocaml_orm_row_buf_set_null(b, 0u, col_idx);
    }
    return OCAML_ORM_OK;
  }

  switch (kind) {
  case OCAML_ORM_COL_BOOL:
    if (v->type != CDD_C_VARIANT_TYPE_INT) {
      return OCAML_ORM_ERROR_TYPE_MISMATCH;
    }
    return ocaml_orm_row_buf_set_bool(b, 0u, col_idx,
                                      v->value.i_val != 0 ? 1 : 0);
  case OCAML_ORM_COL_INT32:
    if (v->type != CDD_C_VARIANT_TYPE_INT) {
      return OCAML_ORM_ERROR_TYPE_MISMATCH;
    }
    return ocaml_orm_row_buf_set_i32(b, 0u, col_idx, (int32_t)v->value.i_val);
  case OCAML_ORM_COL_INT64:
    if (v->type != CDD_C_VARIANT_TYPE_INT) {
      return OCAML_ORM_ERROR_TYPE_MISMATCH;
    }
    return ocaml_orm_row_buf_set_i64(b, 0u, col_idx, (int64_t)v->value.i_val);
  case OCAML_ORM_COL_FLOAT64:
    if (v->type == CDD_C_VARIANT_TYPE_FLOAT) {
      return ocaml_orm_row_buf_set_f64(b, 0u, col_idx, v->value.f_val);
    }
    if (v->type == CDD_C_VARIANT_TYPE_INT) {
      return ocaml_orm_row_buf_set_f64(b, 0u, col_idx, (double)v->value.i_val);
    }
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  case OCAML_ORM_COL_TEXT:
    if (v->type != CDD_C_VARIANT_TYPE_STRING) {
      return OCAML_ORM_ERROR_TYPE_MISMATCH;
    }
    return ocaml_orm_row_buf_set_text(b, 0u, col_idx, v->value.s_val);
  case OCAML_ORM_COL_BLOB:
    if (v->type == CDD_C_VARIANT_TYPE_STRING) {
      const char *s = v->value.s_val;
      return ocaml_orm_row_buf_set_blob(b, 0u, col_idx, (const uint8_t *)s,
                                        strlen(s));
    }
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  default: /* OCAML_ORM_COL_DECIMAL */
    if (v->type == CDD_C_VARIANT_TYPE_STRING) {
      rc = ocaml_orm_dec_from_str(v->value.s_val, &dpod);
    } else if (v->type == CDD_C_VARIANT_TYPE_INT) {
      rc = ocaml_orm_dec_from_i64((int64_t)v->value.i_val, &dpod);
    } else {
      return OCAML_ORM_ERROR_TYPE_MISMATCH;
    }
    if (rc != OCAML_ORM_OK) {
      return rc;
    }
    return ocaml_orm_row_buf_set_decimal(b, 0u, col_idx, &dpod);
  }
}

/**
 * @brief Deserializes a JSON object string into a 1-row buffer via
 * `c_orm_from_json`.
 * @param[in] schema Sealed schema handle.
 * @param[in] json_str NUL-terminated JSON object text.
 * @param[out] out_buf Receives hydrated 1-row buffer handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_from_json(const ocaml_orm_schema_t *schema,
                           const char *json_str,
                           ocaml_orm_row_buf_t **out_buf) {
  cdd_c_abstract_struct_t dict;
  ocaml_orm_row_buf_t *b = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  size_t c;
  size_t k;

  if (!schema || !json_str || !out_buf) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  if (!schema->is_sealed) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  memset(&dict, 0, sizeof(dict));
  crc = c_orm_abstract_from_json(json_str, &dict);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  rc = schema_alloc_one_buf(schema, &b);
  if (rc != OCAML_ORM_OK) {
    crc = cdd_c_abstract_struct_free(&dict);
    (void)crc;
    return rc;
  }
  for (c = 0u; rc == OCAML_ORM_OK && c < schema->num_cols; c++) {
    const cdd_c_variant_t *matched = NULL;
    for (k = 0u; k < dict.count; k++) {
      int eq = 0;
      (void)schema_json_ident_eq(dict.kvs[k].key, schema->cols[c].name, &eq);
      if (eq) {
        matched = &dict.kvs[k].value;
        break;
      }
    }
    rc = schema_apply_json_col(b, (int32_t)c, matched);
  }
  crc = cdd_c_abstract_struct_free(&dict);
  (void)crc;
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(b);
    (void)frc;
    return rc;
  }
  *out_buf = b;
  return OCAML_ORM_OK;
}
