/**
 * @file test_c_db_pool_tx_stmt.c
 * @module ocaml_orm_c_tests
 * @brief Exhaustive ISO C89 unit tests for `ocaml_orm_db.c`,
 * `ocaml_orm_pool.c`, `ocaml_orm_tx.c`, and `ocaml_orm_stmt.c`.
 */

/* clang-format off */
#include "test_c_common.h"
/* clang-format on */

/** @brief Mock driver error/null mode selector for vtable edge-case tests. */
static int g_mock_vt_mode = 0;

static c_orm_error_t mock_get_last_err(c_orm_db_t *db, const char **out_msg) {
  (void)db;
  if (g_mock_vt_mode == 1) {
    return C_ORM_ERROR_SQL;
  }
  *out_msg = NULL;
  return C_ORM_OK;
}

static c_orm_error_t mock_get_last_tr(c_orm_db_t *db, const char **out_tr) {
  (void)db;
  if (g_mock_vt_mode == 1) {
    return C_ORM_ERROR_SQL;
  }
  *out_tr = NULL;
  return C_ORM_OK;
}

static c_orm_error_t mock_prepare(c_orm_db_t *db, const char *sql,
                                  c_orm_query_t **out_q) {
  static int dummy_q = 1;
  (void)db;
  (void)sql;
  *out_q = (c_orm_query_t *)(void *)&dummy_q;
  return C_ORM_OK;
}

static c_orm_error_t mock_finalize(c_orm_query_t *q) {
  (void)q;
  return C_ORM_OK;
}

static c_orm_error_t mock_bind_str(c_orm_query_t *q, int idx, const char *s) {
  (void)q;
  (void)idx;
  (void)s;
  return C_ORM_OK;
}

static c_orm_error_t mock_col_cnt(c_orm_query_t *q, int *out_cnt) {
  (void)q;
  if (g_mock_vt_mode == 2) {
    return C_ORM_ERROR_SQL;
  }
  *out_cnt = 2;
  return C_ORM_OK;
}

static c_orm_error_t mock_col_name(c_orm_query_t *q, int idx,
                                   const char **out_nm) {
  (void)q;
  (void)idx;
  if (g_mock_vt_mode == 3) {
    return C_ORM_ERROR_SQL;
  }
  *out_nm = NULL;
  return C_ORM_OK;
}

static c_orm_error_t mock_is_null(c_orm_query_t *q, int idx, int *out_n) {
  (void)q;
  (void)idx;
  *out_n = 0;
  return C_ORM_OK;
}

static c_orm_error_t mock_get_str(c_orm_query_t *q, int idx,
                                  const char **out_s) {
  (void)q;
  if (g_mock_vt_mode == 4) {
    return C_ORM_ERROR_SQL;
  }
  *out_s = (idx == 0) ? NULL : "12.50";
  return C_ORM_OK;
}

static c_orm_error_t mock_get_blob(c_orm_query_t *q, int idx,
                                   const void **out_b, size_t *out_n) {
  (void)q;
  (void)idx;
  (void)out_b;
  (void)out_n;
  return C_ORM_ERROR_SQL;
}

/**
 * @brief Exercises every function and branch in `ocaml_orm_db.c`.
 * @return 0 on success, 1 on failure.
 */
static int test_db_module(void) {
  ocaml_orm_db_t *db = NULL;
  ocaml_orm_db_t *mdb = NULL;
  struct ocaml_orm_db closed_db;
  c_orm_db_t fake_raw;
  c_orm_driver_vtable_t empty_vt;
  struct ocaml_orm_db fake_db;
  int is_open = 0;
  int64_t rowid = 0;
  char *esc = NULL;
  const char *err = NULL;
  const char *tr = NULL;
  int32_t tz_off = 0;
  const char *tz_name = NULL;

  memset(&closed_db, 0, sizeof(closed_db));
  memset(&fake_raw, 0, sizeof(fake_raw));
  memset(&empty_vt, 0, sizeof(empty_vt));
  fake_raw.vtable = &empty_vt;
  memset(&fake_db, 0, sizeof(fake_db));
  fake_db.raw = &fake_raw;
  fake_db.is_open = 1;

  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_connect(NULL, &db));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_connect("sqlite://:memory:", NULL));
  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_connect("", &db));
  T_ASSERT(ocaml_orm_connect("badscheme://nope", &db) != OCAML_ORM_OK);

  T_OK(ocaml_orm_connect("memory://", &mdb));
  T_OK(ocaml_orm_disconnect(mdb));

  T_OK(ocaml_orm_connect("sqlite://:memory:", &db));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_db_is_open(db, NULL));
  T_OK(ocaml_orm_db_is_open(db, &is_open));
  T_ASSERT(is_open == 1);

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_exec_raw(NULL, "SELECT 1"));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_exec_raw(&closed_db, "SELECT 1"));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_exec_raw(db, NULL));
  T_OK(ocaml_orm_exec_raw(
      db, "CREATE TABLE \"t\" (id INTEGER PRIMARY KEY AUTOINCREMENT, v TEXT); "
          "  \t\r\n ; INSERT INTO t (v) VALUES ('o''ne');  \t\r\n"));
  T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_exec_raw(db, "BAD SQL; SELECT 1;"));
  T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_exec_raw(db, "BAD SQL SYNTAX"));

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
        ocaml_orm_last_insert_rowid(NULL, &rowid));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_last_insert_rowid(&closed_db, &rowid));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_last_insert_rowid(db, NULL));
  T_ERR(OCAML_ORM_ERROR_NOT_IMPLEMENTED,
        ocaml_orm_last_insert_rowid(&fake_db, &rowid));
  T_OK(ocaml_orm_last_insert_rowid(db, &rowid));
  T_ASSERT(rowid == 1);

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
        ocaml_orm_escape_string(NULL, "a", &esc));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_escape_string(&closed_db, "a", &esc));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_escape_string(db, NULL, &esc));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_escape_string(db, "a", NULL));
  T_OK(ocaml_orm_escape_string(db, "O'Reilly", &esc));
  T_ASSERT(esc != NULL && strstr(esc, "''") != NULL);
  T_OK(ocaml_orm_free_ptr(esc));

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_last_error(NULL, &err));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_last_error(db, NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE, ocaml_orm_last_error(&closed_db, &err));
  T_OK(ocaml_orm_last_error(db, &err));
  T_ASSERT(err != NULL);

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_last_trace(NULL, &tr));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_last_trace(db, NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE, ocaml_orm_last_trace(&closed_db, &tr));
  T_OK(ocaml_orm_last_trace(db, &tr));
  T_ASSERT(tr != NULL);

  /* Exercise mock vtable error & NULL message/trace/disconnect branches */
  empty_vt.get_last_error = mock_get_last_err;
  empty_vt.get_last_trace = mock_get_last_tr;
  g_mock_vt_mode = 1;
  T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_last_error(&fake_db, &err));
  T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_last_trace(&fake_db, &tr));
  g_mock_vt_mode = 0;
  T_OK(ocaml_orm_last_error(&fake_db, &err));
  T_ASSERT(strcmp(err, "") == 0);
  T_OK(ocaml_orm_last_trace(&fake_db, &tr));
  T_ASSERT(strcmp(tr, "") == 0);
  {
    ocaml_orm_db_t *heap_fake = NULL;
    T_OK(ocaml_orm_calloc(1u, sizeof(*heap_fake), (void **)&heap_fake));
    heap_fake->raw = &fake_raw;
    heap_fake->is_open = 1;
    T_OK(ocaml_orm_disconnect(heap_fake));
    T_OK(ocaml_orm_calloc(1u, sizeof(*heap_fake), (void **)&heap_fake));
    heap_fake->raw = &fake_raw;
    heap_fake->is_open = 1;
    heap_fake->is_pooled = 1;
    T_OK(ocaml_orm_disconnect(heap_fake));
  }

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_enable_stmt_cache(NULL, 4u));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_enable_stmt_cache(&closed_db, 4u));
  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_enable_stmt_cache(db, 0u));
  T_OK(ocaml_orm_enable_stmt_cache(db, 8u));

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_disable_stmt_cache(NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_disable_stmt_cache(&closed_db));
  T_OK(ocaml_orm_disable_stmt_cache(db));
  T_OK(ocaml_orm_enable_stmt_cache(db, 4u));

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
        ocaml_orm_session_enable_identity_map(NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_session_enable_identity_map(&closed_db));
  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_session_sync(NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE, ocaml_orm_session_sync(&closed_db));
  T_OK(ocaml_orm_session_sync(db));
  T_OK(ocaml_orm_session_enable_identity_map(db));
  T_OK(ocaml_orm_session_enable_identity_map(db));
  T_OK(ocaml_orm_session_sync(db));

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_set_timezone(NULL, 0, ""));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_set_timezone(&closed_db, 0, ""));
  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_set_timezone(db, -1441, ""));
  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_set_timezone(db, 1441, ""));
  T_ERR(OCAML_ORM_ERROR_OVERFLOW,
        ocaml_orm_set_timezone(
            db, 0,
            "Region/Very_Long_Timezone_Identifier_Exceeding_Sixty_Four_Bytes_"
            "Limit"));
  T_OK(ocaml_orm_set_timezone(db, 0, NULL));
  T_OK(ocaml_orm_set_timezone(db, 0, ""));
  T_OK(ocaml_orm_set_timezone(db, 780, "Pacific/Auckland"));

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
        ocaml_orm_get_timezone(NULL, &tz_off, &tz_name));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_get_timezone(&closed_db, &tz_off, &tz_name));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_get_timezone(db, NULL, &tz_name));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_get_timezone(db, &tz_off, NULL));
  T_OK(ocaml_orm_get_timezone(db, &tz_off, &tz_name));
  T_ASSERT(tz_off == 780 && strcmp(tz_name, "Pacific/Auckland") == 0);

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_set_slow_query_ms(NULL, 10));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_set_slow_query_ms(&closed_db, 10));
  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_set_slow_query_ms(db, -1));
  T_OK(ocaml_orm_set_slow_query_ms(db, 25));
  T_OK(ocaml_orm_set_slow_query_ms(db, 0));

  T_OK(ocaml_orm_disconnect(db));
  return 0;
}

/**
 * @brief Exercises every function and branch in `ocaml_orm_pool.c` and
 * `ocaml_orm_tx.c`.
 * @return 0 on success, 1 on failure.
 */
static int test_pool_and_tx(void) {
  ocaml_orm_pool_t *pool = NULL;
  ocaml_orm_db_t *c1 = NULL;
  ocaml_orm_db_t *c2 = NULL;
  ocaml_orm_db_t *standalone = NULL;
  struct ocaml_orm_pool closed_pool;
  struct ocaml_orm_db closed_db;
  ocaml_orm_pool_stats_t stats;

  memset(&closed_pool, 0, sizeof(closed_pool));
  memset(&closed_db, 0, sizeof(closed_db));

  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_pool_create(NULL, 1, 2, 10, &pool));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_pool_create("sqlite://:memory:", 1, 2, 10, NULL));
  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_pool_create("", 1, 2, 10, &pool));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_pool_create("sqlite://:memory:", -1, 2, 10, &pool));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_pool_create("sqlite://:memory:", 0, 0, 10, &pool));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_pool_create("sqlite://:memory:", 3, 2, 10, &pool));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_pool_create("sqlite://:memory:", 1, 2, -1, &pool));
  T_ASSERT(ocaml_orm_pool_create("badscheme://x", 1, 1, 5, &pool) !=
           OCAML_ORM_OK);

  T_OK(ocaml_orm_pool_create("sqlite://:memory:", 1, 1, 5, &pool));
  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_pool_acquire(NULL, &c1));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_pool_acquire(&closed_pool, &c1));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_pool_acquire(pool, NULL));

  T_OK(ocaml_orm_pool_acquire(pool, &c1));
  T_ERR(OCAML_ORM_ERROR_TIMEOUT, ocaml_orm_pool_acquire(pool, &c2));

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_pool_telemetry(NULL, &stats));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_pool_telemetry(pool, NULL));
  T_OK(ocaml_orm_pool_telemetry(pool, &stats));
  T_ASSERT(stats.active_conns == 1u && stats.max_conns == 1u);

  /* Exercise tx & savepoints on pooled connection */
  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_tx_begin(NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE, ocaml_orm_tx_begin(&closed_db));
  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_tx_commit(NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE, ocaml_orm_tx_commit(&closed_db));
  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_tx_rollback(NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE, ocaml_orm_tx_rollback(&closed_db));
  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_tx_savepoint(NULL, "s1"));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_tx_savepoint(&closed_db, "s1"));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_tx_savepoint(c1, NULL));
  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_tx_savepoint(c1, ""));
  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
        ocaml_orm_tx_release_savepoint(NULL, "s1"));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_tx_release_savepoint(&closed_db, "s1"));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_tx_release_savepoint(c1, NULL));
  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_tx_release_savepoint(c1, ""));
  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
        ocaml_orm_tx_rollback_to_savepoint(NULL, "s1"));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_tx_rollback_to_savepoint(&closed_db, "s1"));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_tx_rollback_to_savepoint(c1, NULL));
  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_tx_rollback_to_savepoint(c1, ""));

  T_OK(ocaml_orm_exec_raw(c1, "CREATE TABLE items (id INTEGER PRIMARY KEY);"));
  T_OK(ocaml_orm_tx_begin(c1));
  T_OK(ocaml_orm_exec_raw(c1, "INSERT INTO items VALUES (1);"));
  T_OK(ocaml_orm_tx_savepoint(c1, "sp1"));
  T_OK(ocaml_orm_exec_raw(c1, "INSERT INTO items VALUES (2);"));
  T_OK(ocaml_orm_tx_rollback_to_savepoint(c1, "sp1"));
  T_OK(ocaml_orm_tx_release_savepoint(c1, "sp1"));
  T_OK(ocaml_orm_tx_commit(c1));

  T_OK(ocaml_orm_tx_begin(c1));
  T_OK(ocaml_orm_exec_raw(c1, "INSERT INTO items VALUES (3);"));
  T_OK(ocaml_orm_tx_rollback(c1));

  T_OK(ocaml_orm_connect("sqlite://:memory:", &standalone));
  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_pool_release(NULL, c1));
  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_pool_release(pool, NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_pool_release(&closed_pool, c1));
  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_pool_release(pool, standalone));
  T_OK(ocaml_orm_disconnect(standalone));

  T_OK(ocaml_orm_pool_release(pool, c1));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE, ocaml_orm_pool_release(pool, c1));
  T_OK(ocaml_orm_disconnect(c1));
  T_OK(ocaml_orm_pool_destroy(pool));
  {
    ocaml_orm_pool_t *dead_pool = NULL;
    T_OK(ocaml_orm_calloc(1u, sizeof(*dead_pool), (void **)&dead_pool));
    T_OK(ocaml_orm_pool_destroy(dead_pool));
  }
  return 0;
}

/**
 * @brief Exercises every function and branch in `ocaml_orm_stmt.c`.
 * @return 0 on success, 1 on failure.
 */
static int test_stmt_module(void) {
  ocaml_orm_db_t *db = NULL;
  ocaml_orm_stmt_t *ins = NULL;
  ocaml_orm_stmt_t *sel = NULL;
  struct ocaml_orm_db closed_db;
  struct ocaml_orm_stmt closed_stmt;
  ocaml_orm_decimal_pod_t dec_in;
  ocaml_orm_decimal_pod_t dec_out;
  ocaml_orm_decimal_pod_t bad_dec;
  static const uint8_t raw_blob[4] = {0xDEu, 0xADu, 0xBEu, 0xEFu};
  uint8_t *blob_out = NULL;
  size_t blob_len = 0;
  ocaml_orm_bigbytes_t big_dst[8];
  size_t big_len = 0;
  int has_row = 0;
  int32_t col_cnt = 0;
  const char *col_nm = NULL;
  int is_null = 0;
  int bval = 0;
  int32_t i32v = 0;
  int64_t i64v = 0;
  double f64v = 0.0;
  const char *txt = NULL;

  memset(&closed_db, 0, sizeof(closed_db));
  memset(&closed_stmt, 0, sizeof(closed_stmt));
  memset(&bad_dec, 0, sizeof(bad_dec));
  bad_dec.is_nan = 1;

  T_OK(ocaml_orm_connect("sqlite://:memory:", &db));
  T_OK(ocaml_orm_enable_stmt_cache(db, 8u));
  T_OK(ocaml_orm_exec_raw(
      db, "CREATE TABLE all_types ("
          "n_col INTEGER, b_col INTEGER, i32_col INTEGER, i64_col INTEGER, "
          "f64_col REAL, t_col TEXT, bl_col BLOB, bg_col BLOB, d_col TEXT);"));

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
        ocaml_orm_stmt_prepare(NULL, "SELECT 1", &ins));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_stmt_prepare(&closed_db, "SELECT 1", &ins));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_stmt_prepare(db, NULL, &ins));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_stmt_prepare(db, "SELECT 1", NULL));
  T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_stmt_prepare(db, "INVALID SQL", &ins));

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
        ocaml_orm_stmt_prepare_cached(NULL, "SELECT 1", &sel));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_stmt_prepare_cached(&closed_db, "SELECT 1", &sel));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_stmt_prepare_cached(db, NULL, &sel));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_stmt_prepare_cached(db, "SELECT 1", NULL));
  T_ERR(OCAML_ORM_ERROR_SQL,
        ocaml_orm_stmt_prepare_cached(db, "INVALID SQL", &sel));

  T_OK(ocaml_orm_stmt_prepare(
      db, "INSERT INTO all_types VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?);", &ins));
  T_OK(ocaml_orm_dec_from_str("-98765432109876543210.1234", &dec_in));

  /* Range and NULL guards on binders */
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_stmt_bind_null(&closed_stmt, 1));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_stmt_bind_null(ins, 0));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_stmt_bind_bool(ins, 0, 1));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_stmt_bind_i32(&closed_stmt, 1, 1));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_stmt_bind_i64(&closed_stmt, 1, 1));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_stmt_bind_i64(ins, 0, 1));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_stmt_bind_f64(&closed_stmt, 1, 1.0));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_stmt_bind_f64(ins, 0, 1.0));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_stmt_bind_text(&closed_stmt, 1, "a", 1u));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
        ocaml_orm_stmt_bind_text(ins, 0, "a", 1u));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_stmt_bind_text(ins, 1, NULL, 1u));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_stmt_bind_blob(&closed_stmt, 1, raw_blob, 4u));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
        ocaml_orm_stmt_bind_blob(ins, 0, raw_blob, 4u));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_stmt_bind_blob(ins, 1, NULL, 2u));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_stmt_bind_decimal(&closed_stmt, 1, &dec_in));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
        ocaml_orm_stmt_bind_decimal(ins, 0, &dec_in));
  T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
        ocaml_orm_stmt_bind_decimal(ins, 9, &bad_dec));

  T_OK(ocaml_orm_stmt_bind_null(ins, 1));
  T_OK(ocaml_orm_stmt_bind_bool(ins, 2, 1));
  T_OK(ocaml_orm_stmt_bind_i32(ins, 3, -42));
  T_OK(ocaml_orm_stmt_bind_i64(ins, 4, ((int64_t)9000000) * 1000));
  T_OK(ocaml_orm_stmt_bind_f64(ins, 5, 3.14159));
  T_OK(ocaml_orm_stmt_bind_text(ins, 6, "hello", 5u));
  T_OK(ocaml_orm_stmt_bind_blob(ins, 7, raw_blob, 4u));
  T_OK(ocaml_orm_stmt_bind_bigblob(ins, 8, raw_blob, 4u));
  T_OK(ocaml_orm_stmt_bind_decimal(ins, 9, &dec_in));

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_stmt_step(NULL, &has_row));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_stmt_step(ins, NULL));
  T_OK(ocaml_orm_stmt_step(ins, &has_row));
  T_ASSERT(has_row == 0);
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE, ocaml_orm_stmt_reset(&closed_stmt));
  T_OK(ocaml_orm_stmt_reset(ins));

  /* Insert a second row with empty text and zero-length blob */
  T_OK(ocaml_orm_stmt_bind_null(ins, 1));
  T_OK(ocaml_orm_stmt_bind_bool(ins, 2, 0));
  T_OK(ocaml_orm_stmt_bind_i32(ins, 3, 7));
  T_OK(ocaml_orm_stmt_bind_i64(ins, 4, 8));
  T_OK(ocaml_orm_stmt_bind_f64(ins, 5, 0.0));
  T_OK(ocaml_orm_stmt_bind_text(ins, 6, "", 0u));
  T_OK(ocaml_orm_stmt_bind_blob(ins, 7, NULL, 0u));
  T_OK(ocaml_orm_stmt_bind_blob(ins, 8, NULL, 0u));
  T_OK(ocaml_orm_stmt_bind_text(ins, 9, "not_a_decimal", 13u));
  T_OK(ocaml_orm_stmt_step(ins, &has_row));
  T_OK(ocaml_orm_stmt_finalize(ins));

  T_OK(ocaml_orm_stmt_prepare_cached(db, "SELECT * FROM all_types;", &sel));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_stmt_col_count(&closed_stmt, &col_cnt));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_stmt_col_count(sel, NULL));
  T_OK(ocaml_orm_stmt_col_count(sel, &col_cnt));
  T_ASSERT(col_cnt == 9);

  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_stmt_col_name(&closed_stmt, 0, &col_nm));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_stmt_col_name(sel, 0, NULL));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
        ocaml_orm_stmt_col_name(sel, -1, &col_nm));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_stmt_col_name(sel, 9, &col_nm));
  T_OK(ocaml_orm_stmt_col_name(sel, 0, &col_nm));
  T_ASSERT(strcmp(col_nm, "n_col") == 0);

  T_OK(ocaml_orm_stmt_step(sel, &has_row));
  T_ASSERT(has_row == 1);

  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_stmt_col_is_null(&closed_stmt, 0, &is_null));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_stmt_col_is_null(sel, 0, NULL));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
        ocaml_orm_stmt_col_is_null(sel, -1, &is_null));
  T_OK(ocaml_orm_stmt_col_is_null(sel, 0, &is_null));
  T_ASSERT(is_null == 1);

  /* Reading NULL column 0 through non-nullable readers yields TYPE_MISMATCH */
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_stmt_col_bool(sel, 1, NULL));
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH, ocaml_orm_stmt_col_bool(sel, 0, &bval));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_stmt_col_i32(sel, 2, NULL));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_stmt_col_i32(sel, 99, &i32v));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_stmt_col_i64(sel, 3, NULL));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_stmt_col_i64(sel, 99, &i64v));
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH, ocaml_orm_stmt_col_i64(sel, 0, &i64v));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_stmt_col_f64(sel, 4, NULL));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_stmt_col_f64(sel, 99, &f64v));
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH, ocaml_orm_stmt_col_f64(sel, 0, &f64v));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_stmt_col_text(sel, 5, NULL));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_stmt_col_text(sel, 99, &txt));
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH, ocaml_orm_stmt_col_text(sel, 0, &txt));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_stmt_col_blob(sel, 6, NULL, &blob_len));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_stmt_col_blob(sel, 6, &blob_out, NULL));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
        ocaml_orm_stmt_col_blob(sel, 99, &blob_out, &blob_len));
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
        ocaml_orm_stmt_col_blob(sel, 0, &blob_out, &blob_len));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_stmt_col_bigblob_into(sel, 7, big_dst, 8u, NULL));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
        ocaml_orm_stmt_col_bigblob_into(sel, 99, big_dst, 8u, &big_len));
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
        ocaml_orm_stmt_col_bigblob_into(sel, 0, big_dst, 8u, &big_len));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_stmt_col_decimal(sel, 8, NULL));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
        ocaml_orm_stmt_col_decimal(sel, 99, &dec_out));
  T_ERR(OCAML_ORM_ERROR_TYPE_MISMATCH,
        ocaml_orm_stmt_col_decimal(sel, 0, &dec_out));

  /* Read row 1 values */
  T_OK(ocaml_orm_stmt_col_bool(sel, 1, &bval));
  T_ASSERT(bval == 1);
  T_OK(ocaml_orm_stmt_col_i32(sel, 2, &i32v));
  T_ASSERT(i32v == -42);
  T_OK(ocaml_orm_stmt_col_i64(sel, 3, &i64v));
  T_ASSERT(i64v == ((int64_t)9000000) * 1000);
  T_OK(ocaml_orm_stmt_col_f64(sel, 4, &f64v));
  T_ASSERT(f64v > 3.14 && f64v < 3.15);
  T_OK(ocaml_orm_stmt_col_text(sel, 5, &txt));
  T_ASSERT(strcmp(txt, "hello") == 0);
  T_OK(ocaml_orm_stmt_col_blob(sel, 6, &blob_out, &blob_len));
  T_ASSERT(blob_len == 4u && memcmp(blob_out, raw_blob, 4u) == 0);
  T_OK(ocaml_orm_free_ptr(blob_out));

  T_ERR(OCAML_ORM_ERROR_BUFFER_TOO_SMALL,
        ocaml_orm_stmt_col_bigblob_into(sel, 7, big_dst, 2u, &big_len));
  T_ASSERT(big_len == 4u);
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_stmt_col_bigblob_into(sel, 7, NULL, 8u, &big_len));
  T_OK(ocaml_orm_stmt_col_bigblob_into(sel, 7, big_dst, 8u, &big_len));
  T_ASSERT(big_len == 4u && memcmp(big_dst, raw_blob, 4u) == 0);

  T_OK(ocaml_orm_stmt_col_decimal(sel, 8, &dec_out));
  T_ASSERT(dec_out.sign == 1 && dec_out.scale == 4);

  /* Advance to row 2 (empty blob + invalid decimal string) */
  T_OK(ocaml_orm_stmt_step(sel, &has_row));
  T_ASSERT(has_row == 1);
  T_OK(ocaml_orm_stmt_col_bool(sel, 1, &bval));
  T_ASSERT(bval == 0);
  T_OK(ocaml_orm_stmt_col_blob(sel, 6, &blob_out, &blob_len));
  T_ASSERT(blob_len == 0u);
  T_OK(ocaml_orm_free_ptr(blob_out));
  T_OK(ocaml_orm_stmt_col_bigblob_into(sel, 7, NULL, 0u, &big_len));
  T_ASSERT(big_len == 0u);
  T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
        ocaml_orm_stmt_col_decimal(sel, 8, &dec_out));

  T_OK(ocaml_orm_stmt_finalize(sel));
  {
    ocaml_orm_stmt_t *dead_st = NULL;
    c_orm_db_t m_raw;
    c_orm_driver_vtable_t m_vt;
    struct ocaml_orm_db m_db;
    ocaml_orm_stmt_t *m_st = NULL;

    T_OK(ocaml_orm_calloc(1u, sizeof(*dead_st), (void **)&dead_st));
    T_OK(ocaml_orm_stmt_finalize(dead_st));

    memset(&m_raw, 0, sizeof(m_raw));
    memset(&m_vt, 0, sizeof(m_vt));
    m_vt.prepare = mock_prepare;
    m_vt.finalize = mock_finalize;
    m_vt.bind_string = mock_bind_str;
    m_vt.get_column_count = mock_col_cnt;
    m_vt.get_column_name = mock_col_name;
    m_vt.is_null = mock_is_null;
    m_vt.get_string = mock_get_str;
    m_vt.get_blob = mock_get_blob;
    m_raw.vtable = &m_vt;
    memset(&m_db, 0, sizeof(m_db));
    m_db.raw = &m_raw;
    m_db.is_open = 1;

    T_OK(ocaml_orm_stmt_prepare(&m_db, "SELECT 1", &m_st));
    /* bind_decimal == NULL -> string fallback */
    T_OK(ocaml_orm_stmt_bind_decimal(m_st, 1, &dec_in));
    /* get_column_count error across col_count, col_name, col_is_null */
    g_mock_vt_mode = 2;
    T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_stmt_col_count(m_st, &col_cnt));
    T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_stmt_col_name(m_st, 0, &col_nm));
    T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_stmt_col_is_null(m_st, 0, &is_null));
    /* get_column_name error & NULL name */
    g_mock_vt_mode = 3;
    T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_stmt_col_name(m_st, 0, &col_nm));
    g_mock_vt_mode = 0;
    T_OK(ocaml_orm_stmt_col_name(m_st, 0, &col_nm));
    T_ASSERT(strcmp(col_nm, "") == 0);
    /* get_string error, NULL string, and get_decimal == NULL string fallback */
    g_mock_vt_mode = 4;
    T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_stmt_col_text(m_st, 0, &txt));
    T_ERR(OCAML_ORM_ERROR_SQL, ocaml_orm_stmt_col_decimal(m_st, 0, &dec_out));
    g_mock_vt_mode = 0;
    T_OK(ocaml_orm_stmt_col_text(m_st, 0, &txt));
    T_ASSERT(strcmp(txt, "") == 0);
    T_OK(ocaml_orm_stmt_col_decimal(m_st, 0, &dec_out)); /* s == NULL -> "0" */
    T_OK(ocaml_orm_stmt_col_decimal(m_st, 1, &dec_out)); /* s == "12.50" */
    /* get_blob error on col_blob & col_bigblob_into */
    T_ERR(OCAML_ORM_ERROR_SQL,
          ocaml_orm_stmt_col_blob(m_st, 0, &blob_out, &blob_len));
    T_ERR(OCAML_ORM_ERROR_SQL,
          ocaml_orm_stmt_col_bigblob_into(m_st, 0, big_dst, 8u, &big_len));
    T_OK(ocaml_orm_stmt_finalize(m_st));
  }
  T_OK(ocaml_orm_disconnect(db));
  return 0;
}

/**
 * @brief Main test runner for `test_c_db_pool_tx_stmt`.
 * @return 0 on pass, non-zero on failure.
 */
int main(void) {
  if (test_db_module() != 0) {
    return 1;
  }
  if (test_pool_and_tx() != 0) {
    return 1;
  }
  if (test_stmt_module() != 0) {
    return 1;
  }
  printf("[PASS] test_c_db_pool_tx_stmt\n");
  return 0;
}
