/**
 * @file test_c_schema_crud_ast.c
 * @module ocaml_orm_c_tests
 * @brief Exhaustive ISO C89 unit tests for `ocaml_orm_schema_crud.c`,
 * `ocaml_orm_abstract.c`, and `ocaml_orm_ast.c`.
 */

/* clang-format off */
#include "test_c_common.h"
/* clang-format on */

/** @brief Mock driver mode selector for `test_c_schema_crud_ast`. */
static int g_sc_mock_mode = 0;

/** @brief Per-query mock step counter (`0` -> 1 row, `>0` -> EOF). */
static int g_sc_step_cnt = 0;

static c_orm_error_t sc_mock_prepare(c_orm_db_t *db, const char *sql,
                                     c_orm_query_t **out_q) {
  static int dummy_q = 1;
  (void)db;
  (void)sql;
  g_sc_step_cnt = 0;
  *out_q = (c_orm_query_t *)(void *)&dummy_q;
  return C_ORM_OK;
}

static c_orm_error_t sc_mock_finalize(c_orm_query_t *q) {
  (void)q;
  return (g_sc_mock_mode == 8) ? C_ORM_ERROR_SQL : C_ORM_OK;
}

static c_orm_error_t sc_mock_step(c_orm_query_t *q, int *out_has_row) {
  (void)q;
  if (g_sc_mock_mode == 1) {
    return C_ORM_ERROR_SQL;
  }
  if (g_sc_mock_mode == 8) {
    *out_has_row = 0;
    return C_ORM_OK;
  }
  *out_has_row = (g_sc_step_cnt++ == 0) ? 1 : 0;
  return C_ORM_OK;
}

static c_orm_error_t sc_mock_col_cnt(c_orm_query_t *q, int *out_cnt) {
  (void)q;
  if (g_sc_mock_mode == 2) {
    return C_ORM_ERROR_SQL;
  }
  *out_cnt = 1;
  return C_ORM_OK;
}

static c_orm_error_t sc_mock_col_name(c_orm_query_t *q, int idx,
                                      const char **out_nm) {
  (void)q;
  (void)idx;
  if (g_sc_mock_mode == 3) {
    return C_ORM_ERROR_SQL;
  }
  *out_nm = NULL;
  return C_ORM_OK;
}

static c_orm_error_t sc_mock_is_null(c_orm_query_t *q, int idx, int *out_n) {
  (void)q;
  (void)idx;
  if (g_sc_mock_mode == 4) {
    return C_ORM_ERROR_SQL;
  }
  *out_n = 0;
  return C_ORM_OK;
}

static c_orm_error_t sc_mock_get_i64(c_orm_query_t *q, int idx, int64_t *out) {
  (void)q;
  (void)idx;
  (void)out;
  return C_ORM_ERROR_TYPE_MISMATCH;
}

static c_orm_error_t sc_mock_get_f64(c_orm_query_t *q, int idx, double *out) {
  (void)q;
  (void)idx;
  (void)out;
  return C_ORM_ERROR_TYPE_MISMATCH;
}

static c_orm_error_t sc_mock_get_str(c_orm_query_t *q, int idx,
                                     const char **out) {
  (void)q;
  (void)idx;
  if (g_sc_mock_mode == 5) {
    *out = NULL;
    return C_ORM_OK;
  }
  return C_ORM_ERROR_TYPE_MISMATCH;
}

static c_orm_error_t sc_mock_get_blob(c_orm_query_t *q, int idx,
                                      const void **out_b, size_t *out_n) {
  (void)q;
  (void)idx;
  if (g_sc_mock_mode == 6) {
    *out_b = NULL;
    *out_n = 0u;
    return C_ORM_OK;
  }
  return C_ORM_ERROR_TYPE_MISMATCH;
}

/**
 * @brief Exercises dynamic schema builder, all column types (nullable &
 * non-nullable), CRUD, batch operations, chunked iterators, optimistic locking,
 * composite keys, relations, and JSON serialization.
 * @return 0 on success, 1 on failure.
 */
static int test_schema_and_crud(void) {
  ocaml_orm_db_t *db = NULL;
  ocaml_orm_schema_t *user_s = NULL;
  ocaml_orm_schema_t *post_s = NULL;
  ocaml_orm_schema_t *prof_s = NULL;
  ocaml_orm_schema_t *comp_s = NULL;
  ocaml_orm_schema_t *str_s = NULL;
  ocaml_orm_schema_t *dec_s = NULL;
  ocaml_orm_schema_t *unsealed_s = NULL;
  ocaml_orm_row_buf_t *rb = NULL;
  ocaml_orm_row_buf_t *batch = NULL;
  ocaml_orm_row_buf_t *found = NULL;
  ocaml_orm_row_buf_t *pbuf = NULL;
  ocaml_orm_row_buf_t *cbuf = NULL;
  ocaml_orm_iter_t *iter = NULL;
  ocaml_orm_decimal_pod_t dec;
  ocaml_orm_decimal_pod_t dec_out;
  static const uint8_t blob_bytes[3] = {1u, 2u, 3u};
  uint8_t *blob_out = NULL;
  size_t blob_len = 0u;
  char *ddl = NULL;
  char *json = NULL;
  int32_t cidx = 0;
  int bval = 0;
  int32_t i32v = 0;
  int64_t i64v = 0;
  double f64v = 0.0;
  const char *txt = NULL;
  int is_null = 0;
  int exists = 0;
  size_t cnt = 0u;
  size_t fetched = 0u;
  int d;

  T_OK(ocaml_orm_connect("sqlite://:memory:", &db));
  T_OK(ocaml_orm_dec_from_str("12345.67", &dec));

  /* Schema builder validation & growth (>8 cols, >4 relations) */
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_schema_new(NULL, &user_s));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_schema_new("users", NULL));
  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_schema_new("", &user_s));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_schema_seal(NULL));

  T_OK(ocaml_orm_schema_new("empty_tbl", &unsealed_s));
  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_schema_seal(unsealed_s));

  /* Target schemas for relations */
  T_OK(ocaml_orm_schema_new("profiles", &prof_s));
  T_OK(ocaml_orm_schema_add_col(prof_s, "id", OCAML_ORM_COL_INT32, 1, 0, 0, 0,
                                0, &cidx));
  T_OK(ocaml_orm_schema_add_col(prof_s, "user_id", OCAML_ORM_COL_INT32, 0, 0, 0,
                                0, 0, &cidx));
  T_OK(ocaml_orm_schema_add_col(prof_s, "bio", OCAML_ORM_COL_TEXT, 0, 0, 1, 0,
                                0, &cidx));
  T_OK(ocaml_orm_schema_seal(prof_s));
  T_OK(ocaml_orm_schema_seal(prof_s)); /* idempotent seal */

  T_OK(ocaml_orm_schema_new("posts", &post_s));
  T_OK(ocaml_orm_schema_add_col(post_s, "id", OCAML_ORM_COL_INT32, 1, 0, 0, 0,
                                0, &cidx));
  T_OK(ocaml_orm_schema_add_col(post_s, "user_id", OCAML_ORM_COL_INT32, 0, 0, 0,
                                0, 0, &cidx));
  T_OK(ocaml_orm_schema_add_col(post_s, "title", OCAML_ORM_COL_TEXT, 0, 0, 0, 0,
                                0, &cidx));
  T_OK(ocaml_orm_schema_seal(post_s));

  /* Rich 14-column user schema covering every scalar type both inline & boxed
   */
  T_OK(ocaml_orm_schema_new("users", &user_s));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_schema_add_col(NULL, "x", OCAML_ORM_COL_INT32, 0, 0, 0, 0, 0,
                                 &cidx));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_schema_add_col(user_s, "", OCAML_ORM_COL_INT32, 0, 0, 0, 0, 0,
                                 &cidx));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_schema_add_col(user_s, "x", OCAML_ORM_COL_NULL, 0, 0, 0, 0, 0,
                                 &cidx));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_schema_add_col(user_s, "x", OCAML_ORM_COL_DECIMAL, 0, 0, 0, 4,
                                 8, &cidx));

  T_OK(ocaml_orm_schema_add_col(user_s, "id", OCAML_ORM_COL_INT32, 1, 0, 0, 0,
                                0, &cidx)); /* 0 */
  T_OK(ocaml_orm_schema_add_col(user_s, "active", OCAML_ORM_COL_BOOL, 0, 0, 0,
                                0, 0, &cidx)); /* 1 */
  T_OK(ocaml_orm_schema_add_col(user_s, "n_bool", OCAML_ORM_COL_BOOL, 0, 0, 1,
                                0, 0, &cidx)); /* 2 */
  T_OK(ocaml_orm_schema_add_col(user_s, "ver", OCAML_ORM_COL_INT32, 0, 0, 0, 0,
                                0, &cidx)); /* 3 */
  T_OK(ocaml_orm_schema_add_col(user_s, "n_i32", OCAML_ORM_COL_INT32, 0, 0, 1,
                                0, 0, &cidx)); /* 4 */
  T_OK(ocaml_orm_schema_add_col(user_s, "pts", OCAML_ORM_COL_INT64, 0, 0, 0, 0,
                                0, &cidx)); /* 5 */
  T_OK(ocaml_orm_schema_add_col(user_s, "n_i64", OCAML_ORM_COL_INT64, 0, 0, 1,
                                0, 0, &cidx)); /* 6 */
  T_OK(ocaml_orm_schema_add_col(user_s, "score", OCAML_ORM_COL_FLOAT64, 0, 0, 0,
                                0, 0, &cidx)); /* 7 */
  T_OK(ocaml_orm_schema_add_col(user_s, "n_f64", OCAML_ORM_COL_FLOAT64, 0, 0, 1,
                                0, 0, &cidx)); /* 8 (>8 realloc!) */
  T_OK(ocaml_orm_schema_add_col(user_s, "name", OCAML_ORM_COL_TEXT, 0, 0, 0, 0,
                                0, &cidx)); /* 9 */
  T_OK(ocaml_orm_schema_add_col(user_s, "n_txt", OCAML_ORM_COL_TEXT, 0, 0, 1, 0,
                                0, &cidx)); /* 10 */
  T_OK(ocaml_orm_schema_add_col(user_s, "raw", OCAML_ORM_COL_BLOB, 0, 0, 1, 0,
                                0, &cidx)); /* 11 */
  T_OK(ocaml_orm_schema_add_col(user_s, "bal", OCAML_ORM_COL_DECIMAL, 0, 0, 0,
                                12, 2, &cidx)); /* 12 */
  T_OK(ocaml_orm_schema_add_col(user_s, "n_dec", OCAML_ORM_COL_DECIMAL, 0, 0, 1,
                                12, 2, &cidx)); /* 13 */

  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_schema_set_version_col(NULL, 3));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
        ocaml_orm_schema_set_version_col(user_s, 99));
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
        ocaml_orm_schema_set_version_col(user_s, 9));
  T_OK(ocaml_orm_schema_set_version_col(user_s, 3));

  /* Relations: all 5 kinds (>= 5 triggers realloc on cap_rels == 4) */
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_schema_add_relation(NULL, "r", OCAML_ORM_REL_ONE_TO_ONE,
                                      prof_s, "id", "user_id", "", "", ""));
  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
        ocaml_orm_schema_add_relation(user_s, "r", OCAML_ORM_REL_ONE_TO_ONE,
                                      unsealed_s, "id", "user_id", "", "", ""));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_schema_add_relation(user_s, "", OCAML_ORM_REL_ONE_TO_ONE,
                                      prof_s, "id", "user_id", "", "", ""));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_schema_add_relation(user_s, "r", (ocaml_orm_rel_kind_t)99,
                                      prof_s, "id", "user_id", "", "", ""));

  T_OK(ocaml_orm_schema_add_relation(user_s, "profile",
                                     OCAML_ORM_REL_ONE_TO_ONE, prof_s, "id",
                                     "user_id", "", "", ""));
  T_OK(ocaml_orm_schema_add_relation(user_s, "parent_prof",
                                     OCAML_ORM_REL_BELONGS_TO, prof_s, "id",
                                     "id", "", "", ""));
  T_OK(ocaml_orm_schema_add_relation(user_s, "posts", OCAML_ORM_REL_ONE_TO_MANY,
                                     post_s, "id", "user_id", "", "", ""));
  T_OK(ocaml_orm_schema_add_relation(user_s, "m2m_posts",
                                     OCAML_ORM_REL_MANY_TO_MANY, post_s, "id",
                                     "id", "user_posts", "user_id", "post_id"));
  T_OK(ocaml_orm_schema_add_relation(
      user_s, "thru_posts", OCAML_ORM_REL_HAS_MANY_THROUGH, post_s, "id", "id",
      "user_posts", "user_id", "post_id"));

  T_OK(ocaml_orm_schema_seal(user_s));
  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
        ocaml_orm_schema_add_col(user_s, "late", OCAML_ORM_COL_INT32, 0, 0, 0,
                                 0, 0, &cidx));
  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
        ocaml_orm_schema_set_version_col(user_s, 3));

  /* Emit DDL across all dialects */
  for (d = 0; d <= (int)OCAML_ORM_DIALECT_MEMORY; d++) {
    T_OK(ocaml_orm_schema_emit_create_table_sql(user_s, (ocaml_orm_dialect_t)d,
                                                &ddl));
    T_ASSERT(ddl != NULL && strstr(ddl, "users") != NULL);
    T_OK(ocaml_orm_free_ptr(ddl));
  }
  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
        ocaml_orm_schema_emit_create_table_sql(unsealed_s,
                                               OCAML_ORM_DIALECT_SQLITE, &ddl));

  T_OK(ocaml_orm_schema_create_table(db, prof_s, OCAML_ORM_DIALECT_SQLITE));
  T_OK(ocaml_orm_schema_create_table(db, post_s, OCAML_ORM_DIALECT_SQLITE));
  T_OK(ocaml_orm_schema_create_table(db, user_s, OCAML_ORM_DIALECT_SQLITE));

  /* Empty find_all before inserts */
  T_OK(ocaml_orm_schema_find_all(db, user_s, &found));
  T_OK(ocaml_orm_row_buf_count(found, &cnt));
  T_ASSERT(cnt == 0u);
  T_OK(ocaml_orm_row_buf_free(found));

  /* Row buffer setters, getters, nullability, and validation */
  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
        ocaml_orm_row_buf_new(unsealed_s, 1u, &rb));
  T_OK(ocaml_orm_row_buf_new(user_s, 1u, &rb));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_row_buf_set_null(rb, 0u, 0)); /* non-nullable PK */
  T_OK(ocaml_orm_row_buf_set_null(rb, 0u, 9));  /* non-nullable text */
  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_schema_validate(user_s, rb));

  T_OK(ocaml_orm_row_buf_set_i32(rb, 0u, 0, 10));
  T_OK(ocaml_orm_row_buf_set_bool(rb, 0u, 1, 1));
  T_OK(ocaml_orm_row_buf_set_bool(rb, 0u, 2, 1));
  T_OK(ocaml_orm_row_buf_set_bool(rb, 0u, 2, 0)); /* overwrite existing box */
  T_OK(ocaml_orm_row_buf_set_i32(rb, 0u, 3, 1));
  T_OK(ocaml_orm_row_buf_set_i32(rb, 0u, 4, 77));
  T_OK(ocaml_orm_row_buf_set_i64(rb, 0u, 5, (int64_t)1000));
  T_OK(ocaml_orm_row_buf_set_i64(rb, 0u, 6, (int64_t)2000));
  T_OK(ocaml_orm_row_buf_set_f64(rb, 0u, 7, 9.5));
  T_OK(ocaml_orm_row_buf_set_f64(rb, 0u, 8, 4.25));
  T_OK(ocaml_orm_row_buf_set_text(rb, 0u, 9, "Alice"));
  T_OK(ocaml_orm_row_buf_set_text(rb, 0u, 10, "Note"));
  T_OK(ocaml_orm_row_buf_set_blob(rb, 0u, 11, blob_bytes, 3u));
  T_OK(ocaml_orm_row_buf_set_decimal(rb, 0u, 12, &dec));
  T_OK(ocaml_orm_row_buf_set_decimal(rb, 0u, 13, &dec));
  T_OK(ocaml_orm_schema_validate(user_s, rb));

  /* Verify all getters before NULLing nullable fields */
  T_OK(ocaml_orm_row_buf_get_bool(rb, 0u, 2, &bval));
  T_ASSERT(bval == 0);
  T_OK(ocaml_orm_row_buf_get_i32(rb, 0u, 4, &i32v));
  T_ASSERT(i32v == 77);
  T_OK(ocaml_orm_row_buf_get_i64(rb, 0u, 6, &i64v));
  T_ASSERT(i64v == 2000);
  T_OK(ocaml_orm_row_buf_get_f64(rb, 0u, 8, &f64v));
  T_ASSERT(f64v > 4.2 && f64v < 4.3);
  T_OK(ocaml_orm_row_buf_get_text(rb, 0u, 10, &txt));
  T_ASSERT(strcmp(txt, "Note") == 0);
  T_OK(ocaml_orm_row_buf_get_blob(rb, 0u, 11, &blob_out, &blob_len));
  T_ASSERT(blob_len == 3u);
  T_OK(ocaml_orm_free_ptr(blob_out));
  T_OK(ocaml_orm_row_buf_get_decimal(rb, 0u, 13, &dec_out));

  /* Now set nullable columns to NULL and verify is_null + TYPE_MISMATCH */
  T_OK(ocaml_orm_row_buf_set_null(rb, 0u, 2));
  T_OK(ocaml_orm_row_buf_set_null(rb, 0u, 10));
  T_OK(ocaml_orm_row_buf_set_null(rb, 0u, 11));
  T_OK(ocaml_orm_row_buf_is_null(rb, 0u, 2, &is_null));
  T_ASSERT(is_null == 1);
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
        ocaml_orm_row_buf_get_bool(rb, 0u, 2, &bval));
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
        ocaml_orm_row_buf_get_text(rb, 0u, 10, &txt));
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
        ocaml_orm_row_buf_get_blob(rb, 0u, 11, &blob_out, &blob_len));

  /* BELONGS_TO (`parent_prof` -> `prof_s`) validates target existence on insert
   */
  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_schema_insert(db, user_s, rb));

  /* Insert profile row first so BELONGS_TO + 1:1 relations resolve cleanly */
  {
    ocaml_orm_row_buf_t *prof_rb = NULL;
    T_OK(ocaml_orm_row_buf_new(prof_s, 1u, &prof_rb));
    T_OK(ocaml_orm_row_buf_set_i32(prof_rb, 0u, 0, 10));
    T_OK(ocaml_orm_row_buf_set_i32(prof_rb, 0u, 1, 10));
    T_OK(ocaml_orm_row_buf_set_text(prof_rb, 0u, 2, "Bio"));
    T_OK(ocaml_orm_schema_insert(db, prof_s, prof_rb));
    T_OK(ocaml_orm_row_buf_free(prof_rb));
  }

  /* Insert, save, upsert, find_by_i32, find_for_update, exists, JSON */
  T_OK(ocaml_orm_schema_insert(db, user_s, rb));
  T_OK(ocaml_orm_schema_exists_i32(db, user_s, 10, &exists));
  T_ASSERT(exists == 1);
  T_OK(ocaml_orm_schema_find_by_i32(db, user_s, 10, &found));
  T_OK(ocaml_orm_schema_to_json(user_s, found, 0u, &json));
  T_OK(ocaml_orm_row_buf_free(found));
  T_OK(ocaml_orm_schema_from_json(user_s, json, &found));
  T_OK(ocaml_orm_free_ptr(json));
  T_OK(ocaml_orm_row_buf_free(found));

  T_OK(ocaml_orm_schema_find_for_update_i32(db, user_s, 10, &found));
  T_OK(ocaml_orm_row_buf_free(found));
  T_ERR(OCAML_ORM_ERROR_NOT_FOUND,
        ocaml_orm_schema_find_by_i32(db, user_s, 999, &found));

  /* Update, partial update, optimistic update + conflict */
  T_OK(ocaml_orm_row_buf_set_text(rb, 0u, 9, "Alice2"));
  T_OK(ocaml_orm_schema_update(db, user_s, rb));
  T_OK(ocaml_orm_row_buf_set_text(rb, 0u, 9, "Alice3"));
  T_OK(ocaml_orm_row_buf_set_f64(rb, 0u, 7, 19.5));
  T_OK(ocaml_orm_schema_update_partial(db, user_s, rb, "name, \tscore"));
  T_OK(ocaml_orm_schema_save(db, user_s, rb));
  T_OK(ocaml_orm_schema_upsert(db, user_s, rb));

  /* Optimistic update checks expected_ver = new_ver - 1 (1 -> 2), then stale
   * ver=2 fails */
  T_OK(ocaml_orm_row_buf_set_i32(rb, 0u, 3, 2));
  T_OK(ocaml_orm_schema_update_optimistic(db, user_s, rb));
  T_ERR(OCAML_ORM_ERROR_NOT_FOUND,
        ocaml_orm_schema_update_optimistic(db, user_s, rb));
  T_ERR(OCAML_ORM_ERROR_SCHEMA_MISMATCH,
        ocaml_orm_schema_update_optimistic(db, post_s, rb));
  T_OK(ocaml_orm_row_buf_free(rb));

  /* Batch insert, batch upsert, batch update, iterator, batch delete */
  T_OK(ocaml_orm_row_buf_new(post_s, 2u, &batch));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_schema_update_optimistic(db, post_s, batch));
  T_OK(ocaml_orm_row_buf_set_i32(batch, 0u, 0, 1));
  T_OK(ocaml_orm_row_buf_set_i32(batch, 0u, 1, 10));
  T_OK(ocaml_orm_row_buf_set_text(batch, 0u, 2, "P1"));
  T_OK(ocaml_orm_row_buf_set_i32(batch, 1u, 0, 2));
  T_OK(ocaml_orm_row_buf_set_i32(batch, 1u, 1, 10));
  T_OK(ocaml_orm_row_buf_set_text(batch, 1u, 2, "P2"));
  T_OK(ocaml_orm_schema_insert_batch(db, post_s, batch, 0u));
  T_OK(ocaml_orm_row_buf_set_text(batch, 0u, 2, "P1u"));
  T_OK(ocaml_orm_schema_upsert_batch(db, post_s, batch, 1u));
  T_OK(ocaml_orm_schema_update_batch(db, post_s, batch, 1u));

  /* Profile row already inserted above for BELONGS_TO + 1:1 relations */

  T_OK(ocaml_orm_schema_find_with_relation_i32(db, user_s, 10, "profile", &pbuf,
                                               &cbuf));
  T_OK(ocaml_orm_row_buf_count(cbuf, &cnt));
  T_ASSERT(cnt == 1u);
  T_OK(ocaml_orm_row_buf_free(cbuf));

  T_OK(ocaml_orm_schema_lazy_load_paginated(db, user_s, pbuf, "posts", 1u, 0u,
                                            &cbuf));
  T_OK(ocaml_orm_row_buf_count(cbuf, &cnt));
  T_ASSERT(cnt == 1u);
  T_OK(ocaml_orm_row_buf_free(cbuf));
  T_OK(ocaml_orm_row_buf_free(pbuf));

  T_OK(ocaml_orm_schema_find_with_relation_i32(db, user_s, 10, "posts", &pbuf,
                                               &cbuf));
  T_OK(ocaml_orm_row_buf_count(cbuf, &cnt));
  T_ASSERT(cnt == 2u);
  T_OK(ocaml_orm_row_buf_free(cbuf));
  T_OK(ocaml_orm_row_buf_free(pbuf));

  T_ERR(OCAML_ORM_ERROR_NOT_FOUND,
        ocaml_orm_schema_find_with_relation_i32(db, user_s, 10, "no_such_rel",
                                                &pbuf, &cbuf));

  /* Streaming iterator (default & custom SQL) */
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_schema_iter_open(db, post_s, "", 0u, &iter));
  T_OK(ocaml_orm_schema_iter_open(
      db, post_s, "SELECT id, user_id, title FROM posts ORDER BY id", 1u,
      &iter));
  T_OK(ocaml_orm_schema_iter_next(iter, &found, &fetched));
  T_ASSERT(fetched == 1u);
  T_OK(ocaml_orm_row_buf_free(found));
  T_OK(ocaml_orm_schema_iter_next(iter, &found, &fetched));
  T_ASSERT(fetched == 1u);
  T_OK(ocaml_orm_row_buf_free(found));
  T_OK(ocaml_orm_schema_iter_next(iter, &found, &fetched));
  T_ASSERT(fetched == 0u);
  T_OK(ocaml_orm_row_buf_free(found));
  T_OK(ocaml_orm_schema_iter_close(iter));

  T_OK(ocaml_orm_schema_delete_batch(db, post_s, batch, 1u));
  T_OK(ocaml_orm_row_buf_free(batch));
  T_OK(ocaml_orm_schema_delete_by_i32(db, user_s, 10));
  T_OK(ocaml_orm_schema_delete_all(db, prof_s));

  /* String PK, Decimal PK, and Composite PK schemas */
  T_OK(ocaml_orm_schema_new("kv_str", &str_s));
  T_OK(ocaml_orm_schema_add_col(str_s, "k", OCAML_ORM_COL_TEXT, 1, 0, 0, 0, 0,
                                &cidx));
  T_OK(ocaml_orm_schema_add_col(str_s, "v", OCAML_ORM_COL_TEXT, 0, 0, 0, 0, 0,
                                &cidx));
  T_OK(ocaml_orm_schema_seal(str_s));
  T_OK(ocaml_orm_schema_create_table(db, str_s, OCAML_ORM_DIALECT_SQLITE));
  T_OK(ocaml_orm_row_buf_new(str_s, 1u, &rb));
  T_OK(ocaml_orm_row_buf_set_text(rb, 0u, 0, "k1"));
  T_OK(ocaml_orm_row_buf_set_text(rb, 0u, 1, "v1"));
  T_OK(ocaml_orm_schema_insert(db, str_s, rb));
  T_OK(ocaml_orm_row_buf_free(rb));
  T_OK(ocaml_orm_schema_exists_str(db, str_s, "k1", &exists));
  T_ASSERT(exists == 1);
  T_OK(ocaml_orm_schema_find_by_str(db, str_s, "k1", &found));
  T_OK(ocaml_orm_row_buf_free(found));
  T_OK(ocaml_orm_schema_find_for_update_str(db, str_s, "k1", &found));
  T_OK(ocaml_orm_row_buf_free(found));
  T_OK(ocaml_orm_schema_delete_by_str(db, str_s, "k1"));

  T_OK(ocaml_orm_schema_new("kv_dec", &dec_s));
  T_OK(ocaml_orm_schema_add_col(dec_s, "k", OCAML_ORM_COL_DECIMAL, 1, 0, 0, 10,
                                2, &cidx));
  T_OK(ocaml_orm_schema_add_col(dec_s, "v", OCAML_ORM_COL_INT32, 0, 0, 0, 0, 0,
                                &cidx));
  T_OK(ocaml_orm_schema_seal(dec_s));
  T_OK(ocaml_orm_schema_create_table(db, dec_s, OCAML_ORM_DIALECT_SQLITE));
  T_OK(ocaml_orm_row_buf_new(dec_s, 1u, &rb));
  T_OK(ocaml_orm_row_buf_set_decimal(rb, 0u, 0, &dec));
  T_OK(ocaml_orm_row_buf_set_i32(rb, 0u, 1, 55));
  T_OK(ocaml_orm_schema_insert(db, dec_s, rb));
  T_OK(ocaml_orm_row_buf_free(rb));
  T_OK(ocaml_orm_schema_find_by_decimal(db, dec_s, &dec, &found));
  T_OK(ocaml_orm_row_buf_free(found));

  T_OK(ocaml_orm_schema_new("comp_tbl", &comp_s));
  T_OK(ocaml_orm_schema_add_col(comp_s, "k1", OCAML_ORM_COL_INT32, 1, 0, 0, 0,
                                0, &cidx));
  T_OK(ocaml_orm_schema_add_col(comp_s, "k2", OCAML_ORM_COL_INT64, 1, 0, 0, 0,
                                0, &cidx));
  T_OK(ocaml_orm_schema_add_col(comp_s, "k3", OCAML_ORM_COL_TEXT, 1, 0, 0, 0, 0,
                                &cidx));
  T_OK(ocaml_orm_schema_add_col(comp_s, "k4", OCAML_ORM_COL_DECIMAL, 1, 0, 0,
                                10, 2, &cidx));
  T_OK(ocaml_orm_schema_add_col(comp_s, "val", OCAML_ORM_COL_TEXT, 0, 0, 0, 0,
                                0, &cidx));
  T_OK(ocaml_orm_schema_seal(comp_s));
  T_OK(ocaml_orm_schema_create_table(db, comp_s, OCAML_ORM_DIALECT_SQLITE));
  T_OK(ocaml_orm_row_buf_new(comp_s, 1u, &rb));
  T_OK(ocaml_orm_row_buf_set_i32(rb, 0u, 0, 1));
  T_OK(ocaml_orm_row_buf_set_i64(rb, 0u, 1, 2));
  T_OK(ocaml_orm_row_buf_set_text(rb, 0u, 2, "three"));
  T_OK(ocaml_orm_row_buf_set_decimal(rb, 0u, 3, &dec));
  T_OK(ocaml_orm_row_buf_set_text(rb, 0u, 4, "orig"));
  T_OK(ocaml_orm_schema_insert(db, comp_s, rb));
  T_OK(ocaml_orm_row_buf_set_text(rb, 0u, 4, "updated"));
  T_OK(ocaml_orm_schema_update_by_composite(db, comp_s, rb));
  T_OK(ocaml_orm_schema_find_by_composite(db, comp_s, rb, &found));
  T_OK(ocaml_orm_row_buf_get_text(found, 0u, 4, &txt));
  T_ASSERT(strcmp(txt, "updated") == 0);
  T_OK(ocaml_orm_row_buf_free(found));
  T_OK(ocaml_orm_schema_delete_by_composite(db, comp_s, rb));
  T_OK(ocaml_orm_row_buf_free(rb));

  T_OK(ocaml_orm_schema_free(comp_s));
  T_OK(ocaml_orm_schema_free(dec_s));
  T_OK(ocaml_orm_schema_free(str_s));

  /* Exhaustive NULL, unsealed, closed, mismatch, range, auto-inc, and JSON
   * guards */
  {
    struct ocaml_orm_db closed_db;
    struct ocaml_orm_iter closed_it;
    ocaml_orm_schema_t *ai_s = NULL;
    ocaml_orm_schema_t *nopk_s = NULL;
    ocaml_orm_schema_t *badpk_s = NULL;
    ocaml_orm_row_buf_t *rb0 = NULL;
    ocaml_orm_row_buf_t *rb1 = NULL;
    ocaml_orm_decimal_pod_t bad_dec;
    memset(&closed_db, 0, sizeof(closed_db));
    memset(&closed_it, 0, sizeof(closed_it));
    memset(&bad_dec, 0, sizeof(bad_dec));
    bad_dec.is_nan = 1;

    /* Auto-increment column in schema_build_queries + schema_validate */
    T_OK(ocaml_orm_schema_new("ai_tbl", &ai_s));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_add_col(ai_s, NULL, OCAML_ORM_COL_INT32, 0, 0, 0, 0,
                                   0, &cidx));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_add_col(ai_s, "x", OCAML_ORM_COL_INT32, 0, 0, 0, 0,
                                   0, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_schema_add_col(ai_s, "x", (ocaml_orm_col_type_t)99, 0, 0, 0,
                                   0, 0, &cidx));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_schema_add_col(ai_s, "x", OCAML_ORM_COL_DECIMAL, 0, 0, 0,
                                   -1, 0, &cidx));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_schema_add_col(ai_s, "x", OCAML_ORM_COL_DECIMAL, 0, 0, 0,
                                   39, 0, &cidx));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_schema_add_col(ai_s, "x", OCAML_ORM_COL_DECIMAL, 0, 0, 0, 0,
                                   -1, &cidx));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_schema_add_col(ai_s, "x", OCAML_ORM_COL_DECIMAL, 0, 0, 0, 0,
                                   39, &cidx));
    T_OK(ocaml_orm_schema_add_col(ai_s, "id", OCAML_ORM_COL_INT64, 1, 1, 0, 0,
                                  0, &cidx));
    T_OK(ocaml_orm_schema_add_col(ai_s, "ver", OCAML_ORM_COL_INT64, 0, 0, 0, 0,
                                  0, &cidx));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_schema_set_version_col(ai_s, -1));
    T_OK(ocaml_orm_schema_set_version_col(ai_s, 1));

    /* Relation NULL & empty guards */
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_add_relation(ai_s, NULL, OCAML_ORM_REL_ONE_TO_ONE,
                                        prof_s, "id", "id", "", "", ""));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_add_relation(ai_s, "r", OCAML_ORM_REL_ONE_TO_ONE,
                                        NULL, "id", "id", "", "", ""));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_add_relation(ai_s, "r", OCAML_ORM_REL_ONE_TO_ONE,
                                        prof_s, NULL, "id", "", "", ""));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_add_relation(ai_s, "r", OCAML_ORM_REL_ONE_TO_ONE,
                                        prof_s, "id", NULL, "", "", ""));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_schema_add_relation(ai_s, "r", OCAML_ORM_REL_ONE_TO_ONE,
                                        prof_s, "", "id", "", "", ""));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_schema_add_relation(ai_s, "r", OCAML_ORM_REL_ONE_TO_ONE,
                                        prof_s, "id", "", "", "", ""));
    T_OK(ocaml_orm_schema_add_relation(ai_s, "r", OCAML_ORM_REL_ONE_TO_ONE,
                                       prof_s, "id", "id", NULL, NULL, NULL));
    T_OK(ocaml_orm_schema_seal(ai_s));
    T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
          ocaml_orm_schema_add_relation(ai_s, "r2", OCAML_ORM_REL_ONE_TO_ONE,
                                        prof_s, "id", "id", "", "", ""));

    /* Row buffer NULL, count=0, range, and type-mismatch guards */
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_row_buf_new(NULL, 1u, &rb0));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_row_buf_new(ai_s, 1u, NULL));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_row_buf_count(NULL, &cnt));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_row_buf_count(found, NULL));

    T_OK(ocaml_orm_row_buf_new(user_s, 0u, &rb0));
    T_OK(ocaml_orm_row_buf_new(user_s, 1u, &rb1));
    /* Fresh nullable scalar box == NULL before set -> TYPE_MISMATCH */
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_row_buf_get_i32(rb1, 0u, 4, &i32v));
    /* Empty text & empty blob roundtrip on rb1 */
    T_OK(ocaml_orm_row_buf_get_text(rb1, 0u, 9, &txt));
    T_ASSERT(strcmp(txt, "") == 0);
    T_OK(ocaml_orm_row_buf_set_blob(rb1, 0u, 11, NULL, 0u));
    T_OK(ocaml_orm_row_buf_get_blob(rb1, 0u, 11, &blob_out, &blob_len));
    T_ASSERT(blob_len == 0u);
    T_OK(ocaml_orm_free_ptr(blob_out));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_row_buf_set_null(NULL, 0u, 0));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_row_buf_set_null(rb0, 0u, 0));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_row_buf_set_null(rb1, 0u, -1));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_row_buf_set_null(rb1, 0u, 99));

    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_row_buf_set_bool(rb1, 0u, 0, 1));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_row_buf_set_i32(rb1, 0u, 1, 1));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_row_buf_set_i64(rb1, 0u, 0, 1));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_row_buf_set_f64(rb1, 0u, 0, 1.0));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_row_buf_set_text(rb1, 0u, 9, NULL));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_row_buf_set_text(rb1, 0u, 0, "x"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_row_buf_set_blob(rb1, 0u, 11, NULL, 2u));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_row_buf_set_blob(rb1, 0u, 0, blob_bytes, 3u));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_row_buf_set_decimal(rb1, 0u, 12, NULL));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_row_buf_set_decimal(rb1, 0u, 0, &dec));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
          ocaml_orm_row_buf_set_decimal(rb1, 0u, 12, &bad_dec));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_row_buf_is_null(rb1, 0u, 0, NULL));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_row_buf_is_null(NULL, 0u, 0, &is_null));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_row_buf_is_null(rb0, 0u, 0, &is_null));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_row_buf_is_null(rb1, 0u, -1, &is_null));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_row_buf_is_null(rb1, 0u, 99, &is_null));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_row_buf_get_bool(rb1, 0u, 1, NULL));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_row_buf_get_i32(rb1, 0u, 0, NULL));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_row_buf_get_i32(rb1, 0u, 1, &i32v));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_row_buf_get_i64(rb1, 0u, 5, NULL));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_row_buf_get_i64(rb1, 0u, 0, &i64v));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_row_buf_get_f64(rb1, 0u, 7, NULL));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_row_buf_get_f64(rb1, 0u, 0, &f64v));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_row_buf_get_text(rb1, 0u, 9, NULL));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_row_buf_get_text(rb1, 0u, 0, &txt));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_row_buf_get_blob(rb1, 0u, 11, NULL, &blob_len));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_row_buf_get_blob(rb1, 0u, 11, &blob_out, NULL));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_row_buf_get_blob(rb1, 0u, 0, &blob_out, &blob_len));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_row_buf_get_decimal(rb1, 0u, 12, NULL));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_row_buf_get_decimal(rb1, 0u, 0, &dec_out));

    /* DDL & CRUD schema_check_db_buf / validate / PK / JSON error guards */
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_emit_create_table_sql(NULL, OCAML_ORM_DIALECT_SQLITE,
                                                 &ddl));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_emit_create_table_sql(
              user_s, OCAML_ORM_DIALECT_SQLITE, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_schema_emit_create_table_sql(
              user_s, (ocaml_orm_dialect_t)99, &ddl));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_schema_create_table(&closed_db, user_s,
                                        OCAML_ORM_DIALECT_SQLITE));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_schema_create_table(db, user_s, (ocaml_orm_dialect_t)99));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_schema_validate(NULL, rb1));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_validate(user_s, NULL));
    T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
          ocaml_orm_schema_validate(unsealed_s, rb1));
    T_ERR(OCAML_ORM_ERROR_SCHEMA_MISMATCH,
          ocaml_orm_schema_validate(post_s, rb1));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_schema_validate(user_s, rb0));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_insert(NULL, user_s, rb1));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_schema_insert(db, NULL, rb1));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_insert(db, user_s, NULL));
    T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
          ocaml_orm_schema_insert(db, unsealed_s, rb1));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_schema_insert(db, user_s, rb0));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_schema_insert_batch(db, user_s, rb0, 0u));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_schema_save(db, user_s, rb0));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_schema_upsert(db, user_s, rb0));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_schema_upsert_batch(db, user_s, rb0, 0u));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_schema_update(db, user_s, rb0));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_update_partial(db, user_s, rb1, NULL));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_schema_update_partial(db, user_s, rb0, "name"));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_schema_update_partial(db, user_s, rb1, ""));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_schema_update_optimistic(db, user_s, rb0));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_schema_update_batch(db, user_s, rb0, 0u));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_schema_update_by_composite(db, user_s, rb0));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_schema_delete_by_i32(&closed_db, user_s, 1));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_delete_by_str(db, user_s, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_schema_delete_by_str(&closed_db, user_s, "x"));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_schema_delete_by_composite(db, user_s, rb0));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_schema_delete_batch(db, user_s, rb0, 0u));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_schema_delete_all(&closed_db, user_s));

    /* Finders NULL / closed / not-found / composite edge cases */
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_find_by_i32(db, user_s, 1, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_schema_find_by_i32(&closed_db, user_s, 1, &found));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_find_by_str(db, user_s, NULL, &found));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_find_by_str(db, user_s, "a", NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_schema_find_by_str(&closed_db, user_s, "a", &found));
    T_ERR(OCAML_ORM_ERROR_NOT_FOUND,
          ocaml_orm_schema_find_by_str(db, user_s, "no_k", &found));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_find_by_decimal(db, user_s, NULL, &found));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_find_by_decimal(db, user_s, &dec, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_schema_find_by_decimal(&closed_db, user_s, &dec, &found));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
          ocaml_orm_schema_find_by_decimal(db, user_s, &bad_dec, &found));
    T_ERR(OCAML_ORM_ERROR_NOT_FOUND,
          ocaml_orm_schema_find_by_decimal(db, user_s, &dec, &found));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_find_by_composite(db, user_s, rb1, NULL));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_schema_find_by_composite(db, user_s, rb0, &found));
    T_ERR(OCAML_ORM_ERROR_NOT_FOUND,
          ocaml_orm_schema_find_by_composite(db, user_s, rb1, &found));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_find_for_update_i32(db, user_s, 1, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_schema_find_for_update_i32(&closed_db, user_s, 1, &found));
    T_ERR(OCAML_ORM_ERROR_NOT_FOUND,
          ocaml_orm_schema_find_for_update_i32(db, user_s, 999, &found));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_find_for_update_str(db, user_s, NULL, &found));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_find_for_update_str(db, user_s, "a", NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE, ocaml_orm_schema_find_for_update_str(
                                             &closed_db, user_s, "a", &found));
    T_ERR(OCAML_ORM_ERROR_NOT_FOUND,
          ocaml_orm_schema_find_for_update_str(db, user_s, "no_k", &found));

    /* Also test find_for_update fallback on "memory" driver */
    {
      ocaml_orm_db_t *mdb = NULL;
      T_OK(ocaml_orm_connect("memory://", &mdb));
      T_OK(
          ocaml_orm_schema_create_table(mdb, prof_s, OCAML_ORM_DIALECT_MEMORY));
      T_ERR(OCAML_ORM_ERROR_NOT_FOUND,
            ocaml_orm_schema_find_for_update_i32(mdb, prof_s, 1, &found));
      T_ERR(OCAML_ORM_ERROR_NOT_FOUND,
            ocaml_orm_schema_find_for_update_str(mdb, prof_s, "1", &found));
      T_OK(ocaml_orm_disconnect(mdb));
    }

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_exists_i32(db, user_s, 1, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_schema_exists_i32(&closed_db, user_s, 1, &exists));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_exists_str(db, user_s, NULL, &exists));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_exists_str(db, user_s, "a", NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_schema_exists_str(&closed_db, user_s, "a", &exists));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_find_all(db, user_s, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_schema_find_all(&closed_db, user_s, &found));

    /* Composite PK with 0 PKs & unsupported BLOB PK */
    T_OK(ocaml_orm_schema_new("nopk", &nopk_s));
    T_OK(ocaml_orm_schema_add_col(nopk_s, "v", OCAML_ORM_COL_INT32, 0, 0, 0, 0,
                                  0, &cidx));
    T_OK(ocaml_orm_schema_seal(nopk_s));
    {
      ocaml_orm_row_buf_t *nprb = NULL;
      T_OK(ocaml_orm_row_buf_new(nopk_s, 1u, &nprb));
      T_ERR(OCAML_ORM_ERROR_VALIDATION,
            ocaml_orm_schema_find_by_composite(db, nopk_s, nprb, &found));
      T_ERR(OCAML_ORM_ERROR_VALIDATION,
            ocaml_orm_schema_update_by_composite(db, nopk_s, nprb));
      T_ERR(OCAML_ORM_ERROR_VALIDATION,
            ocaml_orm_schema_delete_by_composite(db, nopk_s, nprb));
      T_OK(ocaml_orm_row_buf_free(nprb));
    }
    T_OK(ocaml_orm_schema_free(nopk_s));

    T_OK(ocaml_orm_schema_new("badpk", &badpk_s));
    T_OK(ocaml_orm_schema_add_col(badpk_s, "k1", OCAML_ORM_COL_TEXT, 1, 0, 0, 0,
                                  0, &cidx));
    T_OK(ocaml_orm_schema_add_col(badpk_s, "k2", OCAML_ORM_COL_BLOB, 1, 0, 0, 0,
                                  0, &cidx));
    T_OK(ocaml_orm_schema_add_col(badpk_s, "k3", OCAML_ORM_COL_DECIMAL, 1, 0, 0,
                                  0, 0, &cidx));
    T_OK(ocaml_orm_schema_seal(badpk_s));
    {
      ocaml_orm_row_buf_t *bprb = NULL;
      T_OK(ocaml_orm_row_buf_new(badpk_s, 1u, &bprb));
      T_OK(ocaml_orm_row_buf_set_text(bprb, 0u, 0, "a"));
      /* k1 is STRING (allocated), k2 is BLOB -> TYPE_MISMATCH frees
       * vars[0].s_val! */
      T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
            ocaml_orm_schema_find_by_composite(db, badpk_s, bprb, &found));
      T_OK(ocaml_orm_row_buf_free(bprb));
    }
    T_OK(ocaml_orm_schema_free(badpk_s));

    /* Iterator & relation & JSON error guards */
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_iter_open(db, post_s, "", 1u, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_schema_iter_open(&closed_db, post_s, "", 1u, &iter));
    T_ERR(OCAML_ORM_ERROR_SQL,
          ocaml_orm_schema_iter_open(db, post_s, "BAD SQL", 1u, &iter));
    T_OK(ocaml_orm_schema_iter_open(db, post_s, NULL, 1u, &iter));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_iter_next(NULL, &found, &fetched));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_iter_next(iter, NULL, &fetched));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_iter_next(iter, &found, NULL));
    T_OK(ocaml_orm_schema_iter_close(iter));
    {
      ocaml_orm_iter_t *dead_it = NULL;
      T_OK(ocaml_orm_calloc(1u, sizeof(*dead_it), (void **)&dead_it));
      T_OK(ocaml_orm_schema_iter_close(dead_it));
    }

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_schema_find_with_relation_i32(
                                            db, user_s, 1, NULL, &pbuf, &cbuf));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_find_with_relation_i32(db, user_s, 1, "posts", NULL,
                                                  &cbuf));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_find_with_relation_i32(db, user_s, 1, "posts", &pbuf,
                                                  NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_schema_find_with_relation_i32(&closed_db, user_s, 1,
                                                  "posts", &pbuf, &cbuf));
    T_ERR(OCAML_ORM_ERROR_NOT_FOUND,
          ocaml_orm_schema_find_with_relation_i32(db, user_s, 999, "posts",
                                                  &pbuf, &cbuf));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_lazy_load_paginated(db, user_s, rb1, NULL, 1u, 0u,
                                               &cbuf));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_lazy_load_paginated(db, user_s, rb1, "posts", 1u, 0u,
                                               NULL));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_schema_lazy_load_paginated(db, user_s, rb0, "posts", 1u, 0u,
                                               &cbuf));
    T_ERR(OCAML_ORM_ERROR_NOT_FOUND,
          ocaml_orm_schema_lazy_load_paginated(db, user_s, rb1, "no_rel", 1u,
                                               0u, &cbuf));

    /* JSON to_json & from_json all variant/mismatch/hyphen branches */
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_to_json(NULL, rb1, 0u, &json));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_to_json(user_s, NULL, 0u, &json));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_to_json(user_s, rb1, 0u, NULL));
    T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
          ocaml_orm_schema_to_json(unsealed_s, rb1, 0u, &json));
    T_ERR(OCAML_ORM_ERROR_SCHEMA_MISMATCH,
          ocaml_orm_schema_to_json(post_s, rb1, 0u, &json));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_schema_to_json(user_s, rb1, 5u, &json));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_from_json(NULL, "{}", &found));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_from_json(user_s, NULL, &found));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_from_json(user_s, "{}", NULL));
    T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
          ocaml_orm_schema_from_json(unsealed_s, "{}", &found));
    T_ASSERT(ocaml_orm_schema_from_json(user_s, "NOT JSON", &found) !=
             OCAML_ORM_OK);
    /* Hyphenated key `N-BOOL`, int->f64 `score:7`, string->blob `raw:"ab"`,
     * int->decimal `bal:5` */
    T_OK(ocaml_orm_schema_from_json(
        user_s, "{\"ID\":1,\"N-BOOL\":1,\"score\":7,\"raw\":\"ab\",\"bal\":5}",
        &found));
    T_OK(ocaml_orm_row_buf_free(found));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_schema_from_json(user_s, "{\"active\":\"bad\"}", &found));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_schema_from_json(user_s, "{\"id\":\"bad\"}", &found));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_schema_from_json(user_s, "{\"pts\":\"bad\"}", &found));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_schema_from_json(user_s, "{\"score\":\"bad\"}", &found));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_schema_from_json(user_s, "{\"name\":123}", &found));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_schema_from_json(user_s, "{\"raw\":123}", &found));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_schema_from_json(user_s, "{\"bal\":1.5}", &found));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
          ocaml_orm_schema_from_json(user_s, "{\"bal\":\"bad\"}", &found));

    /* Additional edge branches in schema_crud.c */
    {
      struct ocaml_orm_row_buf zero_rb;
      ocaml_orm_row_buf_t *dead_rb = NULL;
      ocaml_orm_row_buf_t *ai_rb = NULL;
      ocaml_orm_schema_t *nn_blob_s = NULL;
      ocaml_orm_schema_t *pk_edge_s = NULL;
      ocaml_orm_row_buf_t *nnb_rb = NULL;
      ocaml_orm_row_buf_t *pke_rb = NULL;
      ocaml_orm_schema_t *fu_str_s = NULL;
      ocaml_orm_row_buf_t *fu_str_rb = NULL;
      uint8_t *bcopy = NULL;
      size_t blen = 0u;
      int32_t tmp_i32 = 0;
      const char *orig_drv = db->raw->driver_name;
      c_orm_driver_vtable_t vt_copy = *db->raw->vtable;
      const c_orm_driver_vtable_t *orig_vt = db->raw->vtable;

      memset(&zero_rb, 0, sizeof(zero_rb));
      T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
            ocaml_orm_row_buf_set_i32(&zero_rb, 0u, 0, 1));
      T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
            ocaml_orm_row_buf_get_i32(&zero_rb, 0u, 0, &tmp_i32));
      T_OK(ocaml_orm_calloc(1u, sizeof(*dead_rb), (void **)&dead_rb));
      T_OK(ocaml_orm_row_buf_free(dead_rb));

      /* Validate auto-inc non-nullable column when null_flag is set */
      T_OK(ocaml_orm_row_buf_new(ai_s, 1u, &ai_rb));
      ai_rb->null_flags[0] = 1u;
      T_OK(ocaml_orm_schema_validate(ai_s, ai_rb));
      T_OK(ocaml_orm_row_buf_free(ai_rb));

      /* Non-nullable BLOB + fresh b->data == NULL & b->size == 0u + hyphen col
       */
      T_OK(ocaml_orm_schema_new("nn_blob_t", &nn_blob_s));
      T_OK(ocaml_orm_schema_add_col(nn_blob_s, "id", OCAML_ORM_COL_INT32, 1, 0,
                                    0, 0, 0, &cidx));
      T_OK(ocaml_orm_schema_add_col(nn_blob_s, "raw_col", OCAML_ORM_COL_BLOB, 0,
                                    0, 0, 0, 0, &cidx));
      T_OK(ocaml_orm_schema_seal(nn_blob_s));
      T_OK(ocaml_orm_schema_create_table(db, nn_blob_s,
                                         OCAML_ORM_DIALECT_SQLITE));
      T_OK(ocaml_orm_row_buf_new(nn_blob_s, 1u, &nnb_rb));
      /* Fresh row_buf: b->data == NULL && b->size == 0u */
      T_OK(ocaml_orm_row_buf_get_blob(nnb_rb, 0u, 1, &bcopy, &blen));
      T_OK(ocaml_orm_free_ptr(bcopy));
      T_OK(ocaml_orm_row_buf_set_i32(nnb_rb, 0u, 0, 1));
      {
        static const uint8_t zbyte[1] = {0u};
        T_OK(ocaml_orm_row_buf_set_blob(nnb_rb, 0u, 1, zbyte, 0u));
        T_OK(ocaml_orm_row_buf_get_blob(nnb_rb, 0u, 1, &bcopy, &blen));
        T_OK(ocaml_orm_free_ptr(bcopy));
        T_OK(ocaml_orm_row_buf_set_blob(nnb_rb, 0u, 1, zbyte, 1u));
      }
      T_OK(ocaml_orm_schema_insert(db, nn_blob_s, nnb_rb));
      T_OK(ocaml_orm_schema_find_by_i32(db, nn_blob_s, 1, &found));
      T_OK(ocaml_orm_row_buf_free(found));
      T_OK(ocaml_orm_row_buf_free(nnb_rb));
      T_OK(ocaml_orm_schema_free(nn_blob_s));
      /* Hyphen in schema col `raw-col` + `> 'z'` char `~` + both length
       * mismatches */
      {
        ocaml_orm_schema_t *hyph_s = NULL;
        T_OK(ocaml_orm_schema_new("hyph_t", &hyph_s));
        T_OK(ocaml_orm_schema_add_col(hyph_s, "RAW-COL", OCAML_ORM_COL_BLOB, 1,
                                      0, 0, 0, 0, &cidx));
        T_OK(ocaml_orm_schema_add_col(hyph_s, "low~col", OCAML_ORM_COL_TEXT, 0,
                                      0, 1, 0, 0, &cidx));
        T_OK(ocaml_orm_schema_seal(hyph_s));
        T_OK(ocaml_orm_schema_from_json(
            hyph_s,
            "{\"raw\":\"x\",\"raw_col_extra\":\"w\",\"raw_col\":\"y\","
            "\"low~col\":\"z\"}",
            &found));
        T_OK(ocaml_orm_row_buf_free(found));
        T_OK(ocaml_orm_schema_free(hyph_s));
      }

      /* Composite PK edge cases: NULL text/dec PKs, precision=0, rescale
       * overflow, bind_decimal=NULL */
      T_OK(ocaml_orm_schema_new("pk_edge_t", &pk_edge_s));
      T_OK(ocaml_orm_schema_add_col(pk_edge_s, "k_txt", OCAML_ORM_COL_TEXT, 1,
                                    0, 1, 0, 0, &cidx));
      T_OK(ocaml_orm_schema_add_col(pk_edge_s, "k_dec0", OCAML_ORM_COL_DECIMAL,
                                    1, 0, 1, 0, 0, &cidx));
      T_OK(ocaml_orm_schema_add_col(pk_edge_s, "k_dec4", OCAML_ORM_COL_DECIMAL,
                                    1, 0, 0, 4, 2, &cidx));
      T_OK(ocaml_orm_schema_seal(pk_edge_s));
      T_OK(ocaml_orm_schema_create_table(db, pk_edge_s,
                                         OCAML_ORM_DIALECT_SQLITE));
      T_OK(ocaml_orm_row_buf_new(pk_edge_s, 1u, &pke_rb));
      /* k_txt is NULL -> get_text fails at 1887 */
      T_OK(ocaml_orm_row_buf_set_null(pke_rb, 0u, 0));
      T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
            ocaml_orm_schema_find_by_composite(db, pk_edge_s, pke_rb, &found));
      /* k_txt valid, k_dec0 is NULL -> unbox_scalar fails at 1894 */
      T_OK(ocaml_orm_row_buf_set_text(pke_rb, 0u, 0, "A"));
      T_OK(ocaml_orm_row_buf_set_null(pke_rb, 0u, 1));
      T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
            ocaml_orm_schema_find_by_composite(db, pk_edge_s, pke_rb, &found));
      /* k_dec0 valid (precision=0), k_dec4 overflows DECIMAL(4,2) -> rescale
       * fails at 1902 */
      {
        ocaml_orm_decimal_pod_t small_d;
        ocaml_orm_decimal_pod_t huge_d;
        T_OK(ocaml_orm_dec_from_str("1.25", &small_d));
        T_OK(ocaml_orm_dec_from_str("99999.99", &huge_d));
        T_OK(ocaml_orm_row_buf_set_decimal(pke_rb, 0u, 1, &small_d));
        T_OK(ocaml_orm_row_buf_set_decimal(pke_rb, 0u, 2, &huge_d));
        T_ERR(
            OCAML_ORM_ERROR_DECIMAL_OVERFLOW,
            ocaml_orm_schema_find_by_composite(db, pk_edge_s, pke_rb, &found));
        /* Valid k_dec4 + bind_decimal == NULL fallback */
        T_OK(ocaml_orm_row_buf_set_decimal(pke_rb, 0u, 2, &small_d));
        T_OK(ocaml_orm_schema_insert(db, pk_edge_s, pke_rb));
        vt_copy.bind_decimal = NULL;
        db->raw->vtable = &vt_copy;
        T_OK(ocaml_orm_schema_find_by_composite(db, pk_edge_s, pke_rb, &found));
        T_OK(ocaml_orm_row_buf_free(found));
        db->raw->vtable = orig_vt;
      }
      T_OK(ocaml_orm_row_buf_free(pke_rb));
      T_OK(ocaml_orm_schema_free(pk_edge_s));

      /* Insert user 77 first for find_for_update & relation tests */
      T_OK(ocaml_orm_exec_raw(
          db,
          "INSERT INTO users (id, active, pts, score, name, ver, bal) VALUES "
          "(77, 1, 0, 0.0, 'noprof', 1, '0.00');"));

      /* find_for_update_i32 & find_for_update_str driver_name branches */
      T_OK(ocaml_orm_schema_new("str_fu_t", &fu_str_s));
      T_OK(ocaml_orm_schema_add_col(fu_str_s, "k", OCAML_ORM_COL_TEXT, 1, 0, 0,
                                    0, 0, &cidx));
      T_OK(ocaml_orm_schema_seal(fu_str_s));
      T_OK(ocaml_orm_schema_create_table(db, fu_str_s,
                                         OCAML_ORM_DIALECT_SQLITE));
      T_OK(ocaml_orm_row_buf_new(fu_str_s, 1u, &fu_str_rb));
      T_OK(ocaml_orm_row_buf_set_text(fu_str_rb, 0u, 0, "K1"));
      T_OK(ocaml_orm_schema_insert(db, fu_str_s, fu_str_rb));
      db->raw->driver_name = "memory";
      T_OK(ocaml_orm_schema_find_for_update_i32(db, user_s, 77, &found));
      T_OK(ocaml_orm_row_buf_free(found));
      T_OK(ocaml_orm_schema_find_for_update_str(db, fu_str_s, "K1", &found));
      T_OK(ocaml_orm_row_buf_free(found));
      db->raw->driver_name = "postgres";
      T_ERR(OCAML_ORM_ERROR_SQL,
            ocaml_orm_schema_find_for_update_i32(db, user_s, 77, &found));
      T_ERR(OCAML_ORM_ERROR_SQL,
            ocaml_orm_schema_find_for_update_str(db, fu_str_s, "K1", &found));
      db->raw->driver_name = NULL;
      T_ERR(OCAML_ORM_ERROR_SQL,
            ocaml_orm_schema_find_for_update_i32(db, user_s, 77, &found));
      T_ERR(OCAML_ORM_ERROR_SQL,
            ocaml_orm_schema_find_for_update_str(db, fu_str_s, "K1", &found));
      db->raw->driver_name = orig_drv;
      T_OK(ocaml_orm_row_buf_free(fu_str_rb));
      T_OK(ocaml_orm_schema_free(fu_str_s));

      /* iter_open with empty string "" */
      T_OK(ocaml_orm_schema_iter_open(db, post_s, "", 1u, &iter));
      T_OK(ocaml_orm_schema_iter_close(iter));

      /* ONE_TO_ONE with missing child (slot->data == NULL) + BELONGS_TO */
      T_OK(ocaml_orm_schema_find_with_relation_i32(db, user_s, 77, "profile",
                                                   &pbuf, &cbuf));
      T_OK(ocaml_orm_row_buf_free(cbuf));
      T_OK(ocaml_orm_row_buf_free(pbuf));
      {
        ocaml_orm_schema_t *bt_post_s = NULL;
        T_OK(ocaml_orm_exec_raw(
            db,
            "INSERT INTO posts (id, user_id, title) VALUES (770, 77, 'hi');"));
        T_OK(ocaml_orm_schema_new("posts", &bt_post_s));
        T_OK(ocaml_orm_schema_add_col(bt_post_s, "id", OCAML_ORM_COL_INT32, 1,
                                      0, 0, 0, 0, &cidx));
        T_OK(ocaml_orm_schema_add_col(bt_post_s, "user_id", OCAML_ORM_COL_INT32,
                                      0, 0, 0, 0, 0, &cidx));
        T_OK(ocaml_orm_schema_add_col(bt_post_s, "title", OCAML_ORM_COL_TEXT, 0,
                                      0, 0, 0, 0, &cidx));
        T_OK(ocaml_orm_schema_add_relation(bt_post_s, "author",
                                           OCAML_ORM_REL_BELONGS_TO, user_s,
                                           "user_id", "id", "", "", ""));
        T_OK(ocaml_orm_schema_seal(bt_post_s));
        T_OK(ocaml_orm_schema_find_with_relation_i32(db, bt_post_s, 770,
                                                     "author", &pbuf, &cbuf));
        T_OK(ocaml_orm_row_buf_free(cbuf));
        T_OK(ocaml_orm_row_buf_free(pbuf));
        T_OK(ocaml_orm_schema_free(bt_post_s));
      }
    }

    T_OK(ocaml_orm_row_buf_free(rb1));
    T_OK(ocaml_orm_row_buf_free(rb0));
    T_OK(ocaml_orm_schema_free(ai_s));
  }
  T_OK(ocaml_orm_schema_free(unsealed_s));
  T_OK(ocaml_orm_schema_free(user_s));
  T_OK(ocaml_orm_schema_free(post_s));
  T_OK(ocaml_orm_schema_free(prof_s));
  T_OK(ocaml_orm_disconnect(db));
  return 0;
}

/**
 * @brief Exercises `ocaml_orm_abstract.c` dynamic result-set queries, typed
 * readers, and JSON roundtrips.
 * @return 0 on success, 1 on failure.
 */
static int test_abstract_module(void) {
  ocaml_orm_db_t *db = NULL;
  ocaml_orm_rs_t *rs = NULL;
  ocaml_orm_rs_t *empty_rs = NULL;
  ocaml_orm_rs_t *jrs = NULL;
  size_t rows = 0u;
  size_t cols = 0u;
  const char *nm = NULL;
  ocaml_orm_col_type_t ct = OCAML_ORM_COL_NULL;
  int is_null = 0;
  int bval = 0;
  int32_t i32v = 0;
  int64_t i64v = 0;
  double f64v = 0.0;
  const char *txt = NULL;
  uint8_t *blob = NULL;
  size_t blen = 0u;
  ocaml_orm_decimal_pod_t dec;
  char *json = NULL;

  T_OK(ocaml_orm_connect("sqlite://:memory:", &db));
  T_OK(ocaml_orm_exec_raw(
      db, "CREATE TABLE dyn (i INT, f REAL, s TEXT, b BLOB, n INT, ns TEXT);"));
  T_OK(ocaml_orm_exec_raw(
      db, "INSERT INTO dyn VALUES (42, 2.5, '123.45', X'CAFE', NULL, '99');"));

  T_OK(ocaml_orm_query_abstract(db, "SELECT * FROM dyn WHERE 1 = 0;",
                                &empty_rs));
  T_OK(ocaml_orm_rs_row_count(empty_rs, &rows));
  T_ASSERT(rows == 0u);
  T_OK(ocaml_orm_rs_col_count(empty_rs, 0u, &cols));
  T_ASSERT(cols == 0u);
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
        ocaml_orm_rs_col_count(empty_rs, 1u, &cols));
  T_OK(ocaml_orm_rs_free(empty_rs));

  T_OK(ocaml_orm_query_abstract(db, "SELECT i, f, s, b, n, ns FROM dyn;", &rs));
  T_OK(ocaml_orm_rs_row_count(rs, &rows));
  T_OK(ocaml_orm_rs_col_count(rs, 0u, &cols));
  T_ASSERT(rows == 1u && cols == 6u);

  T_OK(ocaml_orm_rs_col_name(rs, 0u, 0u, &nm));
  T_ASSERT(strcmp(nm, "i") == 0);
  T_OK(ocaml_orm_rs_col_type(rs, 0u, 0u, &ct));
  T_ASSERT(ct == OCAML_ORM_COL_INT64);
  T_OK(ocaml_orm_rs_col_type(rs, 0u, 1u, &ct));
  T_ASSERT(ct == OCAML_ORM_COL_FLOAT64);
  T_OK(ocaml_orm_rs_col_type(rs, 0u, 2u, &ct));
  T_ASSERT(ct == OCAML_ORM_COL_TEXT);
  T_OK(ocaml_orm_rs_col_type(rs, 0u, 3u, &ct));
  T_ASSERT(ct == OCAML_ORM_COL_BLOB);
  T_OK(ocaml_orm_rs_col_type(rs, 0u, 4u, &ct));
  T_ASSERT(ct == OCAML_ORM_COL_NULL);

  T_OK(ocaml_orm_rs_is_null(rs, 0u, 4u, &is_null));
  T_ASSERT(is_null == 1);
  T_OK(ocaml_orm_rs_get_bool(rs, 0u, 0u, &bval));
  T_ASSERT(bval == 1);
  T_OK(ocaml_orm_rs_get_i32(rs, 0u, 0u, &i32v));
  T_ASSERT(i32v == 42);
  T_OK(ocaml_orm_rs_get_i64(rs, 0u, 5u, &i64v)); /* string -> int64 */
  T_ASSERT(i64v == 99);
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH, ocaml_orm_rs_get_i64(rs, 0u, 2u, &i64v));
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH, ocaml_orm_rs_get_i64(rs, 0u, 1u, &i64v));
  T_OK(ocaml_orm_rs_get_f64(rs, 0u, 1u, &f64v));
  T_OK(ocaml_orm_rs_get_f64(rs, 0u, 0u, &f64v)); /* int -> f64 */
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH, ocaml_orm_rs_get_f64(rs, 0u, 2u, &f64v));
  T_OK(ocaml_orm_rs_get_text(rs, 0u, 2u, &txt));
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH, ocaml_orm_rs_get_text(rs, 0u, 0u, &txt));
  T_OK(ocaml_orm_rs_get_blob(rs, 0u, 3u, &blob, &blen));
  T_ASSERT(blen == 2u);
  T_OK(ocaml_orm_free_ptr(blob));
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
        ocaml_orm_rs_get_blob(rs, 0u, 0u, &blob, &blen));
  T_OK(ocaml_orm_rs_get_decimal(rs, 0u, 2u, &dec)); /* string -> decimal */
  T_OK(ocaml_orm_rs_get_decimal(rs, 0u, 0u, &dec)); /* int -> decimal */
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
        ocaml_orm_rs_get_decimal(rs, 0u, 3u, &dec));

  T_OK(ocaml_orm_rs_to_json(rs, &json));
  T_ASSERT(json != NULL);
  T_OK(ocaml_orm_free_ptr(json));
  T_OK(ocaml_orm_rs_from_json("{\"k\":\"v\",\"n\":7}", &jrs));
  T_OK(ocaml_orm_rs_free(jrs));

  T_OK(ocaml_orm_rs_free(rs));
  {
    /* Exhaustive NULL, closed, out-of-range, variant, and mock-vtable guards
     * for abstract */
    struct ocaml_orm_db closed_db;
    struct ocaml_orm_rs closed_rs;
    ocaml_orm_rs_t *vr = NULL;
    memset(&closed_db, 0, sizeof(closed_db));
    memset(&closed_rs, 0, sizeof(closed_rs));

    T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
          ocaml_orm_query_abstract(NULL, "SELECT 1", &vr));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_query_abstract(&closed_db, "SELECT 1", &vr));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_query_abstract(db, NULL, &vr));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_query_abstract(db, "SELECT 1", NULL));
    T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_query_abstract(db, "BAD SQL", &vr));

    T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_rs_row_count(NULL, &rows));
    T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
          ocaml_orm_rs_col_count(NULL, 0u, &cols));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_rs_col_count(&closed_rs, 0u, &cols));

    T_OK(ocaml_orm_rs_from_json("{\"a\":\"baddec\",\"b\":\"\"}", &vr));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_rs_row_count(vr, NULL));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_rs_col_count(vr, 0u, NULL));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_rs_col_name(vr, 0u, 0u, NULL));
    T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
          ocaml_orm_rs_col_name(NULL, 0u, 0u, &nm));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_rs_col_name(&closed_rs, 0u, 0u, &nm));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_rs_col_name(vr, 5u, 0u, &nm));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_rs_col_name(vr, 0u, 5u, &nm));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_rs_col_type(vr, 0u, 0u, NULL));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_rs_col_type(vr, 5u, 0u, &ct));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_rs_is_null(vr, 0u, 0u, NULL));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_rs_is_null(vr, 5u, 0u, &is_null));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_rs_get_bool(vr, 0u, 0u, NULL));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_rs_get_bool(vr, 0u, 0u, &bval));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_rs_get_i32(vr, 0u, 0u, NULL));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_rs_get_i32(vr, 0u, 0u, &i32v));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_rs_get_i64(vr, 0u, 0u, NULL));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_rs_get_i64(vr, 5u, 0u, &i64v));
    T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
          ocaml_orm_rs_get_i64(vr, 0u, 1u, &i64v)); /* empty string */
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_rs_get_f64(vr, 0u, 0u, NULL));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_rs_get_f64(vr, 5u, 0u, &f64v));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_rs_get_text(vr, 0u, 0u, NULL));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_rs_get_text(vr, 5u, 0u, &txt));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_rs_get_blob(vr, 0u, 0u, NULL, &blen));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_rs_get_blob(vr, 0u, 0u, &blob, NULL));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_rs_get_blob(vr, 5u, 0u, &blob, &blen));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_rs_get_decimal(vr, 0u, 0u, NULL));
    T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
          ocaml_orm_rs_get_decimal(vr, 5u, 0u, &dec));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
          ocaml_orm_rs_get_decimal(vr, 0u, 0u, &dec));

    /* Test DECIMAL & unknown variant tags + zero-size BLOB + NULL key/s_val */
    {
      char *saved_k = vr->arr.items[0].kvs[0].key;
      char *saved_s = vr->arr.items[0].kvs[0].value.value.s_val;
      vr->arr.items[0].kvs[0].key = NULL;
      vr->arr.items[0].kvs[0].value.value.s_val = NULL;
      T_OK(ocaml_orm_rs_col_name(vr, 0u, 0u, &nm));
      T_ASSERT(strcmp(nm, "") == 0);
      T_OK(ocaml_orm_rs_get_text(vr, 0u, 0u, &txt));
      T_ASSERT(strcmp(txt, "") == 0);
      T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
            ocaml_orm_rs_get_i64(vr, 0u, 0u, &i64v));
      T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
            ocaml_orm_rs_get_decimal(vr, 0u, 0u, &dec));

      vr->arr.items[0].kvs[0].value.type = CDD_C_VARIANT_TYPE_BLOB;
      vr->arr.items[0].kvs[0].value.value.b_val.data = NULL;
      vr->arr.items[0].kvs[0].value.value.b_val.size = 0u;
      T_OK(ocaml_orm_rs_get_blob(vr, 0u, 0u, &blob, &blen));
      T_ASSERT(blen == 0u);
      T_OK(ocaml_orm_free_ptr(blob));

      vr->arr.items[0].kvs[0].value.type = CDD_C_VARIANT_TYPE_DECIMAL;
      (void)c_orm_decimal_from_int64(
          7, &vr->arr.items[0].kvs[0].value.value.d_val);
      T_OK(ocaml_orm_rs_col_type(vr, 0u, 0u, &ct));
      T_ASSERT(ct == OCAML_ORM_COL_DECIMAL);
      T_OK(ocaml_orm_rs_get_decimal(vr, 0u, 0u, &dec));

      vr->arr.items[0].kvs[0].value.type = (CddCVariantType)99;
      T_OK(ocaml_orm_rs_col_type(vr, 0u, 0u, &ct));
      T_ASSERT(ct == OCAML_ORM_COL_NULL);

      vr->arr.items[0].kvs[0].key = saved_k;
      vr->arr.items[0].kvs[0].value.type = CDD_C_VARIANT_TYPE_STRING;
      vr->arr.items[0].kvs[0].value.value.s_val = saved_s;
    }

    T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_rs_to_json(NULL, &json));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_rs_to_json(&closed_rs, &json));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_rs_to_json(vr, NULL));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_rs_from_json(NULL, &jrs));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_rs_from_json("{}", NULL));
    T_ASSERT(ocaml_orm_rs_from_json("NOT JSON", &jrs) != OCAML_ORM_OK);
    T_OK(ocaml_orm_rs_free(vr));
    {
      ocaml_orm_rs_t *dead_rs = NULL;
      c_orm_db_t m_raw;
      c_orm_driver_vtable_t m_vt;
      struct ocaml_orm_db m_db;

      T_OK(ocaml_orm_calloc(1u, sizeof(*dead_rs), (void **)&dead_rs));
      T_OK(ocaml_orm_rs_free(dead_rs));

      /* Exercise rs_hydrate_row & query_abstract mock vtable edge paths */
      memset(&m_raw, 0, sizeof(m_raw));
      memset(&m_vt, 0, sizeof(m_vt));
      m_vt.prepare = sc_mock_prepare;
      m_vt.finalize = sc_mock_finalize;
      m_vt.step = sc_mock_step;
      m_vt.get_column_count = sc_mock_col_cnt;
      m_vt.get_column_name = sc_mock_col_name;
      m_vt.is_null = sc_mock_is_null;
      m_vt.get_int64 = sc_mock_get_i64;
      m_vt.get_double = sc_mock_get_f64;
      m_vt.get_string = sc_mock_get_str;
      m_vt.get_blob = sc_mock_get_blob;
      m_raw.vtable = &m_vt;
      memset(&m_db, 0, sizeof(m_db));
      m_db.raw = &m_raw;
      m_db.is_open = 1;

      g_sc_mock_mode = 1; /* step error */
      T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_query_abstract(&m_db, "S", &vr));
      g_sc_mock_mode = 2; /* get_column_count error */
      T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_query_abstract(&m_db, "S", &vr));
      g_sc_mock_mode = 3; /* get_column_name error */
      T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_query_abstract(&m_db, "S", &vr));
      g_sc_mock_mode = 4; /* is_null error */
      T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_query_abstract(&m_db, "S", &vr));
      g_sc_mock_mode = 5; /* get_string NULL sv + NULL col_name */
      T_OK(ocaml_orm_query_abstract(&m_db, "S", &vr));
      T_OK(ocaml_orm_rs_free(vr));
      g_sc_mock_mode = 6; /* get_blob bn == 0u */
      T_OK(ocaml_orm_query_abstract(&m_db, "S", &vr));
      T_OK(ocaml_orm_rs_free(vr));
      g_sc_mock_mode = 7; /* get_blob error -> NULL variant fallback */
      T_OK(ocaml_orm_query_abstract(&m_db, "S", &vr));
      T_OK(ocaml_orm_rs_free(vr));
      m_vt.get_blob = NULL; /* get_blob == NULL -> NULL variant fallback */
      T_OK(ocaml_orm_query_abstract(&m_db, "S", &vr));
      T_OK(ocaml_orm_rs_free(vr));
      g_sc_mock_mode = 8; /* finalize error after clean EOF */
      T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_query_abstract(&m_db, "S", &vr));
      g_sc_mock_mode = 0;
    }
  }
  T_OK(ocaml_orm_disconnect(db));
  return 0;
}

/**
 * @brief Exercises `ocaml_orm_ast.c` fluent query builders, multi-dialect SQL
 * rendering, and live execution.
 * @return 0 on success, 1 on failure.
 */
static int test_ast_module(void) {
  ocaml_orm_db_t *db = NULL;
  ocaml_orm_schema_t *s = NULL;
  ocaml_orm_ast_t *q = NULL;
  ocaml_orm_ast_t *sub = NULL;
  ocaml_orm_ast_t *cte = NULL;
  ocaml_orm_ast_t *uni = NULL;
  ocaml_orm_ast_t *ins = NULL;
  ocaml_orm_ast_t *upd = NULL;
  ocaml_orm_ast_t *del = NULL;
  ocaml_orm_ast_t *ups = NULL;
  ocaml_orm_rs_t *rs = NULL;
  ocaml_orm_decimal_pod_t dec;
  char *sql = NULL;
  int32_t cidx = 0;
  size_t rows = 0u;
  int d;

  T_OK(ocaml_orm_connect("sqlite://:memory:", &db));
  T_OK(ocaml_orm_dec_from_str("50.25", &dec));
  T_OK(ocaml_orm_schema_new("orders", &s));
  T_OK(ocaml_orm_schema_add_col(s, "id", OCAML_ORM_COL_INT32, 1, 0, 0, 0, 0,
                                &cidx));
  T_OK(ocaml_orm_schema_add_col(s, "amt", OCAML_ORM_COL_DECIMAL, 0, 0, 0, 10, 2,
                                &cidx));
  T_OK(ocaml_orm_schema_seal(s));
  T_OK(ocaml_orm_schema_create_table(db, s, OCAML_ORM_DIALECT_SQLITE));

  /* INSERT, UPDATE, DELETE, UPSERT ASTs */
  T_OK(ocaml_orm_ast_new_insert("orders", &ins));
  T_OK(ocaml_orm_ast_assign(ins, "id", "1", 0));
  T_OK(ocaml_orm_ast_assign_decimal(ins, "amt", &dec));
  T_OK(ocaml_orm_ast_exec(db, ins, &rs));
  T_OK(ocaml_orm_rs_free(rs));
  T_OK(ocaml_orm_ast_add_returning(ins, "id"));
  T_OK(ocaml_orm_ast_to_sql(ins, OCAML_ORM_DIALECT_POSTGRES, &sql));
  T_OK(ocaml_orm_free_ptr(sql));
  T_OK(ocaml_orm_ast_free(ins));

  T_OK(ocaml_orm_ast_new_update("orders", &upd));
  T_OK(ocaml_orm_ast_assign(upd, "id", "1", 0));
  T_OK(ocaml_orm_ast_where_cmp(upd, 0, "id", "=", "1", 0));
  T_OK(ocaml_orm_ast_exec(db, upd, &rs));
  T_OK(ocaml_orm_rs_free(rs));
  T_OK(ocaml_orm_ast_free(upd));

  T_OK(ocaml_orm_ast_new_upsert(s, &ups));
  for (d = 0; d <= (int)OCAML_ORM_DIALECT_ODBC; d++) {
    T_OK(ocaml_orm_ast_to_sql(ups, (ocaml_orm_dialect_t)d, &sql));
    T_ASSERT(sql != NULL);
    T_OK(ocaml_orm_free_ptr(sql));
  }
  T_OK(ocaml_orm_ast_free(ups));

  /* Rich SELECT AST with CTE, subquery EXISTS, UNION, JOIN, WINDOW, CAST, FUNC
   */
  T_OK(ocaml_orm_ast_new_select("orders", "", &sub));
  T_OK(ocaml_orm_ast_where_cmp(sub, 0, "id", "=", "1", 0));

  T_OK(ocaml_orm_ast_new_select("orders", "", &cte));
  T_OK(ocaml_orm_ast_new_select("orders", "", &uni));

  T_OK(ocaml_orm_ast_new_select("orders", "o", &q));
  T_OK(ocaml_orm_ast_set_distinct(q));
  T_OK(ocaml_orm_ast_add_column(q, "o.id"));
  T_OK(ocaml_orm_ast_add_func_col(q, "COUNT", "o.id", "cnt"));
  T_OK(ocaml_orm_ast_add_func_col(q, "MAX", "o.id", ""));
  T_OK(ocaml_orm_ast_add_cast_col(q, "o.id", "TEXT", "id_s"));
  T_OK(ocaml_orm_ast_add_cast_col(q, "o.id", "INTEGER", ""));
  T_OK(ocaml_orm_ast_add_window_col(q, "ROW_NUMBER()", "o.id", "o.id DESC",
                                    "rn"));
  T_OK(ocaml_orm_ast_add_window_col(q, "COUNT(*)", "", "", ""));
  T_OK(ocaml_orm_ast_add_join(q, "LEFT", "orders", "o.id", "orders.id"));
  T_OK(ocaml_orm_ast_where_cmp(q, 0, "o.id", ">=", "0", 0));
  T_OK(ocaml_orm_ast_where_cmp_decimal(q, 0, "o.amt", ">=", &dec));
  T_OK(ocaml_orm_ast_where_between_i64(q, 0, "o.id", 0, 100));
  T_OK(ocaml_orm_ast_where_is_null(q, 0, "o.id", 1));
  T_OK(ocaml_orm_ast_where_in_csv(q, 0, "o.id", "1, 2"));
  T_OK(ocaml_orm_ast_where_exists(q, 0, sub, 0));
  T_OK(ocaml_orm_ast_where_raw(q, 1, "1 = 1"));
  T_OK(ocaml_orm_ast_add_group_by(q, "o.id"));
  T_OK(ocaml_orm_ast_set_having(q, "COUNT(o.id) > 0"));
  T_OK(ocaml_orm_ast_add_order_by(q, "o.id", 1));
  T_OK(ocaml_orm_ast_set_limit_offset(q, 10, 0));
  T_OK(ocaml_orm_ast_add_cte(q, "cte_o", cte));
  T_OK(ocaml_orm_ast_set_for_update(q, 1));
  T_OK(ocaml_orm_ast_set_db2_isolation(q, OCAML_ORM_ISOLATION_UR));
  T_OK(ocaml_orm_ast_set_db2_isolation(q, OCAML_ORM_ISOLATION_CS));
  T_OK(ocaml_orm_ast_set_db2_isolation(q, OCAML_ORM_ISOLATION_RS));
  T_OK(ocaml_orm_ast_set_db2_isolation(q, OCAML_ORM_ISOLATION_RR));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_ast_set_db2_isolation(q, (ocaml_orm_isolation_t)99));
  T_OK(ocaml_orm_ast_set_for_update(q, 0));

  for (d = 0; d <= (int)OCAML_ORM_DIALECT_MEMORY; d++) {
    T_OK(ocaml_orm_ast_to_sql(q, (ocaml_orm_dialect_t)d, &sql));
    T_ASSERT(sql != NULL);
    T_OK(ocaml_orm_free_ptr(sql));
  }

  /* Execute simple SELECT + UNION + DELETE */
  T_OK(ocaml_orm_ast_add_union(sub, uni, 1));
  T_OK(ocaml_orm_ast_exec(db, sub, &rs));
  T_OK(ocaml_orm_rs_row_count(rs, &rows));
  T_ASSERT(rows >= 1u);
  T_OK(ocaml_orm_rs_free(rs));

  T_OK(ocaml_orm_ast_new_delete("orders", &del));
  T_OK(ocaml_orm_ast_where_cmp(del, 0, "id", "=", "1", 0));
  T_OK(ocaml_orm_ast_exec(db, del, &rs));
  T_OK(ocaml_orm_rs_free(rs));

  T_OK(ocaml_orm_ast_free(del));
  T_OK(ocaml_orm_ast_free(uni));
  T_OK(ocaml_orm_ast_free(cte));
  T_OK(ocaml_orm_ast_free(sub));
  T_OK(ocaml_orm_ast_free(q));
  {
    /* Exhaustive NULL, closed, empty-string, dialect, and exec error guards for
     * AST */
    struct ocaml_orm_ast closed_ast;
    struct ocaml_orm_db closed_db;
    ocaml_orm_schema_t *unsealed = NULL;
    ocaml_orm_decimal_pod_t bad_dec;
    static const char *drv_names[7] = {
        "postgres", "postgresql", "mysql", "mariadb", "db2", "odbc", NULL};
    int k;

    memset(&closed_ast, 0, sizeof(closed_ast));
    memset(&closed_db, 0, sizeof(closed_db));
    memset(&bad_dec, 0, sizeof(bad_dec));
    bad_dec.is_nan = 1;

    T_OK(ocaml_orm_schema_new("un", &unsealed));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_new_select(NULL, "", &q));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_new_select("t", NULL, &q));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_new_select("t", "", NULL));
    T_OK(ocaml_orm_ast_new_select("", "", &q)); /* empty table_name branch */
    T_OK(ocaml_orm_ast_set_limit_offset(q, -1, -1));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_new_insert(NULL, &ins));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_new_insert("t", NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_ast_new_insert("", &ins));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_new_update(NULL, &upd));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_new_update("t", NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_ast_new_update("", &upd));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_new_delete(NULL, &del));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_new_delete("t", NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_ast_new_delete("", &del));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_new_upsert(NULL, &ups));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_new_upsert(s, NULL));
    T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
          ocaml_orm_ast_new_upsert(unsealed, &ups));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_set_distinct(NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_add_column(&closed_ast, "a"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_add_column(q, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_ast_add_column(q, ""));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_add_func_col(&closed_ast, "F", "x", ""));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_add_func_col(q, NULL, "x", ""));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_add_func_col(q, "F", NULL, ""));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_add_func_col(q, "F", "x", NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_add_func_col(q, "", "x", ""));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_add_cast_col(&closed_ast, "x", "INT", ""));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_add_cast_col(q, NULL, "INT", ""));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_add_cast_col(q, "x", NULL, ""));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_add_cast_col(q, "x", "INT", NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_add_cast_col(q, "", "INT", ""));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_add_cast_col(q, "x", "", ""));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_add_window_col(&closed_ast, "F()", "", "", ""));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_add_window_col(q, NULL, "", "", ""));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_add_window_col(q, "F()", NULL, "", ""));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_add_window_col(q, "F()", "", NULL, ""));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_add_window_col(q, "F()", "", "", NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_add_window_col(q, "", "", "", ""));
    T_OK(ocaml_orm_ast_add_window_col(q, "F()", "x", "", ""));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_where_cmp(&closed_ast, 0, "c", "=", "1", 1));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_where_cmp(q, 0, NULL, "=", "1", 1));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_where_cmp(q, 0, "c", NULL, "1", 1));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_where_cmp(q, 0, "c", "=", NULL, 1));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_where_cmp(q, 0, "", "=", "1", 1));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_where_cmp(q, 0, "c", "", "1", 1));
    T_OK(ocaml_orm_ast_where_cmp(q, 0, "c", "=", "s", 1));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_where_cmp_decimal(&closed_ast, 0, "c", "=", &dec));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_where_cmp_decimal(q, 0, NULL, "=", &dec));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_where_cmp_decimal(q, 0, "c", NULL, &dec));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_where_cmp_decimal(q, 0, "c", "=", NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_where_cmp_decimal(q, 0, "", "=", &dec));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_where_cmp_decimal(q, 0, "c", "", &dec));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
          ocaml_orm_ast_where_cmp_decimal(q, 0, "c", "=", &bad_dec));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_where_between_i64(&closed_ast, 0, "c", 0, 1));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_where_between_i64(q, 0, NULL, 0, 1));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_where_between_i64(q, 0, "", 0, 1));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_where_is_null(&closed_ast, 0, "c", 0));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_where_is_null(q, 0, NULL, 0));
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_ast_where_is_null(q, 0, "", 0));
    T_OK(ocaml_orm_ast_where_is_null(q, 0, "c", 0));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_where_in_csv(&closed_ast, 0, "c", "1"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_where_in_csv(q, 0, NULL, "1"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_where_in_csv(q, 0, "c", NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_where_in_csv(q, 0, "", "1"));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_where_in_csv(q, 0, "c", ""));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_where_exists(&closed_ast, 0, q, 1));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_where_exists(q, 0, &closed_ast, 1));
    T_OK(ocaml_orm_ast_where_exists(q, 0, q, 1));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_where_raw(&closed_ast, 0, "1=1"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_where_raw(q, 0, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_ast_where_raw(q, 0, ""));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_add_join(&closed_ast, "INNER", "t", "a", "b"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_add_join(q, NULL, "t", "a", "b"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_add_join(q, "INNER", NULL, "a", "b"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_add_join(q, "INNER", "t", NULL, "b"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_add_join(q, "INNER", "t", "a", NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_add_join(q, "", "t", "a", "b"));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_add_join(q, "INNER", "", "a", "b"));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_add_join(q, "INNER", "t", "", "b"));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_add_join(q, "INNER", "t", "a", ""));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_add_group_by(&closed_ast, "a"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_add_group_by(q, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_ast_add_group_by(q, ""));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_set_having(&closed_ast, "1=1"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_set_having(q, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_ast_set_having(q, ""));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_add_order_by(&closed_ast, "a", 0));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_add_order_by(q, NULL, 0));
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_ast_add_order_by(q, "", 0));
    T_OK(ocaml_orm_ast_add_order_by(q, "a", 0));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_set_limit_offset(&closed_ast, 1, 1));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_add_cte(&closed_ast, "c", q));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_add_cte(q, "c", &closed_ast));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_add_cte(q, NULL, q));
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_ast_add_cte(q, "", q));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_add_union(&closed_ast, q, 0));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_add_union(q, &closed_ast, 0));
    T_OK(ocaml_orm_ast_add_union(q, q, 0));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_assign(&closed_ast, "c", "1", 1));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_assign(q, NULL, "1", 1));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_assign(q, "c", NULL, 1));
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_ast_assign(q, "", "1", 1));
    T_OK(ocaml_orm_ast_assign(q, "c", "s", 1));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_assign_decimal(&closed_ast, "c", &dec));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_assign_decimal(q, NULL, &dec));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_assign_decimal(q, "c", NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_assign_decimal(q, "", &dec));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
          ocaml_orm_ast_assign_decimal(q, "c", &bad_dec));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_set_for_update(&closed_ast, 0));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_set_db2_isolation(&closed_ast, OCAML_ORM_ISOLATION_CS));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_add_returning(&closed_ast, "id"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_add_returning(q, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_ast_add_returning(q, ""));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ast_to_sql(q, OCAML_ORM_DIALECT_SQLITE, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_to_sql(&closed_ast, OCAML_ORM_DIALECT_SQLITE, &sql));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_ast_to_sql(q, (ocaml_orm_dialect_t)99, &sql));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_exec(NULL, q, &rs));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_ast_exec(db, q, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_exec(&closed_db, q, &rs));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_ast_exec(db, &closed_ast, &rs));
    T_ASSERT(ocaml_orm_ast_exec(db, q, &rs) != OCAML_ORM_OK);

    /* Dialect inference across all 7 driver_name variants */
    T_OK(ocaml_orm_ast_new_select("orders", "", &sub));
    {
      const char *orig_drv = db->raw->driver_name;
      for (k = 0; k < 7; k++) {
        db->raw->driver_name = drv_names[k];
        T_OK(ocaml_orm_ast_exec(db, sub, &rs));
        T_OK(ocaml_orm_rs_free(rs));
      }
      db->raw->driver_name = orig_drv;
    }
    T_OK(ocaml_orm_ast_free(sub));
    /* Exercise ast_bind_params bind_decimal==NULL, ast_exec finalize error, and
     * where_exists error */
    {
      c_orm_driver_vtable_t vt_copy = *db->raw->vtable;
      const c_orm_driver_vtable_t *orig_vt = db->raw->vtable;
      c_orm_db_t m_raw;
      c_orm_driver_vtable_t m_vt;
      struct ocaml_orm_db m_db;
      ocaml_orm_ast_t *dq = NULL;

      T_OK(ocaml_orm_ast_new_select("orders", "", &dq));
      T_OK(ocaml_orm_ast_where_cmp_decimal(dq, 0, "amt", ">=", &dec));
      vt_copy.bind_decimal = NULL;
      db->raw->vtable = &vt_copy;
      T_OK(ocaml_orm_ast_exec(db, dq, &rs));
      T_OK(ocaml_orm_rs_free(rs));
      db->raw->vtable = orig_vt;

      memset(&m_raw, 0, sizeof(m_raw));
      memset(&m_vt, 0, sizeof(m_vt));
      m_vt.prepare = sc_mock_prepare;
      m_vt.finalize = sc_mock_finalize;
      m_vt.step = sc_mock_step;
      m_vt.get_column_count = sc_mock_col_cnt;
      m_raw.vtable = &m_vt;
      memset(&m_db, 0, sizeof(m_db));
      m_db.raw = &m_raw;
      m_db.is_open = 1;
      T_OK(ocaml_orm_ast_new_select("orders", "", &sub));
      g_sc_mock_mode = 8;
      T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_ast_exec(&m_db, sub, &rs));
      g_sc_mock_mode = 0;

      dq->q->error = 1;
      T_ASSERT(ocaml_orm_ast_where_exists(dq, 0, sub, 0) != OCAML_ORM_OK);
      T_OK(ocaml_orm_ast_free(sub));
      T_OK(ocaml_orm_ast_free(dq));
    }
    T_OK(ocaml_orm_ast_free(q));
    {
      ocaml_orm_ast_t *dead_a = NULL;
      T_OK(ocaml_orm_calloc(1u, sizeof(*dead_a), (void **)&dead_a));
      T_OK(ocaml_orm_ast_free(dead_a));
    }
    T_OK(ocaml_orm_schema_free(unsealed));
  }
  T_OK(ocaml_orm_schema_free(s));
  T_OK(ocaml_orm_disconnect(db));
  return 0;
}

/**
 * @brief Main test runner for `test_c_schema_crud_ast`.
 * @return 0 on pass, non-zero on failure.
 */
int main(void) {
  if (test_schema_and_crud() != 0) {
    return 1;
  }
  if (test_abstract_module() != 0) {
    return 1;
  }
  if (test_ast_module() != 0) {
    return 1;
  }
  printf("[PASS] test_c_schema_crud_ast\n");
  return 0;
}
