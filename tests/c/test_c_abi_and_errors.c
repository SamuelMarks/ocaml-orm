/**
 * @file test_c_abi_and_errors.c
 * @module ocaml_orm_c_tests
 * @brief Strict ISO C89 tests for error enum parity, allocator/conversion
 * helpers, POD struct layouts, and NULL/closed/invalid handle guards.
 */

/* clang-format off */
#include "test_c_common.h"
#include <stddef.h>
/* clang-format on */

/**
 * @brief Verifies 1:1 error enum alignment with `c_orm_error_t` and string
 * descriptions.
 * @return 0 on success, 1 on failure.
 */
static int test_error_codes_and_strings(void) {
  int i;
  const char *msg = NULL;
  const char *ver = NULL;
  ocaml_orm_error_t mapped = OCAML_ORM_OK;

  T_ASSERT((int)OCAML_ORM_OK == (int)C_ORM_OK);
  T_ASSERT((int)OCAML_ORM_ERROR_MEMORY == (int)C_ORM_ERROR_MEMORY);
  T_ASSERT((int)OCAML_ORM_ERROR_CONNECTION == (int)C_ORM_ERROR_CONNECTION);
  T_ASSERT((int)OCAML_ORM_ERROR_SQL == (int)C_ORM_ERROR_SQL);
  T_ASSERT((int)OCAML_ORM_ERROR_BIND == (int)C_ORM_ERROR_BIND);
  T_ASSERT((int)OCAML_ORM_ERROR_STEP == (int)C_ORM_ERROR_STEP);
  T_ASSERT((int)OCAML_ORM_ERROR_TYPE_MISMATCH ==
           (int)C_ORM_ERROR_TYPE_MISMATCH);
  T_ASSERT((int)OCAML_ORM_ERROR_NOT_FOUND == (int)C_ORM_ERROR_NOT_FOUND);
  T_ASSERT((int)OCAML_ORM_ERROR_NOT_IMPLEMENTED ==
           (int)C_ORM_ERROR_NOT_IMPLEMENTED);
  T_ASSERT((int)OCAML_ORM_ERROR_UNKNOWN == (int)C_ORM_ERROR_UNKNOWN);
  T_ASSERT((int)OCAML_ORM_ERROR_EXPIRED == (int)C_ORM_ERROR_EXPIRED);
  T_ASSERT((int)OCAML_ORM_ERROR_VALIDATION == (int)C_ORM_ERROR_VALIDATION);
  T_ASSERT((int)OCAML_ORM_ERROR_RECURSION == (int)C_ORM_ERROR_RECURSION);
  T_ASSERT((int)OCAML_ORM_ERROR_READ_ONLY == (int)C_ORM_ERROR_READ_ONLY);
  T_ASSERT((int)OCAML_ORM_ERROR_NULL_POINTER == (int)C_ORM_ERROR_NULL_POINTER);
  T_ASSERT((int)OCAML_ORM_ERROR_IO == (int)C_ORM_ERROR_IO);
  T_ASSERT((int)OCAML_ORM_ERROR_PARSE == (int)C_ORM_ERROR_PARSE);
  T_ASSERT((int)OCAML_ORM_ERROR_OVERFLOW == (int)C_ORM_ERROR_OVERFLOW);
  T_ASSERT((int)OCAML_ORM_ERROR_CYCLE == (int)C_ORM_ERROR_CYCLE);
  T_ASSERT((int)OCAML_ORM_ERROR_BUSY == (int)C_ORM_ERROR_BUSY);
  T_ASSERT((int)OCAML_ORM_ERROR_CRYPTO == (int)C_ORM_ERROR_CRYPTO);
  T_ASSERT((int)OCAML_ORM_ERROR_CONSTRAINT == (int)C_ORM_ERROR_CONSTRAINT);
  T_ASSERT((int)OCAML_ORM_ERROR_DRIVER_LOAD == (int)C_ORM_ERROR_DRIVER_LOAD);
  T_ASSERT((int)OCAML_ORM_ERROR_ODBC_DIAG == (int)C_ORM_ERROR_ODBC_DIAG);
  T_ASSERT((int)OCAML_ORM_ERROR_TIMEOUT == (int)C_ORM_ERROR_TIMEOUT);
  T_ASSERT((int)OCAML_ORM_ERROR_DEADLOCK == (int)C_ORM_ERROR_DEADLOCK);
  T_ASSERT((int)OCAML_ORM_ERROR_TRUNCATION == (int)C_ORM_ERROR_TRUNCATION);
  T_ASSERT((int)OCAML_ORM_ERROR_DECIMAL_SYNTAX ==
           (int)C_ORM_ERROR_DECIMAL_SYNTAX);
  T_ASSERT((int)OCAML_ORM_ERROR_DECIMAL_OVERFLOW ==
           (int)C_ORM_ERROR_DECIMAL_OVERFLOW);
  T_ASSERT((int)OCAML_ORM_ERROR_DECIMAL_INEXACT ==
           (int)C_ORM_ERROR_DECIMAL_INEXACT);
  T_ASSERT((int)OCAML_ORM_ERROR_CODEPAGE == (int)C_ORM_ERROR_CODEPAGE);
  T_ASSERT((int)OCAML_ORM_ERROR_COPYBOOK_SYNTAX ==
           (int)C_ORM_ERROR_COPYBOOK_SYNTAX);
  T_ASSERT((int)OCAML_ORM_ERROR_CLOSED_HANDLE == 32);
  T_ASSERT((int)OCAML_ORM_ERROR_INVALID_HANDLE == 33);
  T_ASSERT((int)OCAML_ORM_ERROR_BUFFER_TOO_SMALL == 34);
  T_ASSERT((int)OCAML_ORM_ERROR_SCHEMA_MISMATCH == 35);
  T_ASSERT((int)OCAML_ORM_ERROR_OUT_OF_RANGE == 36);

  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_error_to_string(OCAML_ORM_OK, NULL));
  for (i = 0; i <= (int)OCAML_ORM_ERROR_OUT_OF_RANGE; i++) {
    msg = NULL;
    T_OK(ocaml_orm_error_to_string((ocaml_orm_error_t)i, &msg));
    T_ASSERT(msg != NULL && msg[0] != '\0');
  }
  T_OK(ocaml_orm_error_to_string((ocaml_orm_error_t)999, &msg));
  T_ASSERT(strcmp(msg, "Unknown ocaml-orm error") == 0);
  T_OK(ocaml_orm_error_to_string((ocaml_orm_error_t)(-5), &msg));
  T_ASSERT(strcmp(msg, "Unknown ocaml-orm error") == 0);

  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_error_from_c_orm(0, NULL));
  for (i = 0; i <= (int)OCAML_ORM_ERROR_OUT_OF_RANGE; i++) {
    T_OK(ocaml_orm_error_from_c_orm(i, &mapped));
    T_ASSERT((int)mapped == i);
  }
  T_OK(ocaml_orm_error_from_c_orm(-1, &mapped));
  T_ASSERT(mapped == OCAML_ORM_ERROR_UNKNOWN);
  T_OK(ocaml_orm_error_from_c_orm(500, &mapped));
  T_ASSERT(mapped == OCAML_ORM_ERROR_UNKNOWN);

  T_ASSERT(ocaml_orm_map_err(C_ORM_OK) == OCAML_ORM_OK);
  T_ASSERT(ocaml_orm_map_err((c_orm_error_t)999) == OCAML_ORM_ERROR_UNKNOWN);
  T_ASSERT(ocaml_orm_map_err((c_orm_error_t)(-1)) == OCAML_ORM_ERROR_UNKNOWN);

  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_version(NULL));
  T_OK(ocaml_orm_version(&ver));
  T_ASSERT(strcmp(ver, "0.1.0") == 0);

  return 0;
}

/**
 * @brief Verifies internal allocator, decimal POD, dialect mappers, and POD
 * struct layouts.
 * @return 0 on success, 1 on failure.
 */
static int test_alloc_pod_and_dialects(void) {
  void *p = NULL;
  char *dup = NULL;
  int64_t live = -1;
  ocaml_orm_decimal_pod_t pod;
  ocaml_orm_decimal_pod_t pod_out;
  c_orm_decimal_t cdec;
  c_orm_dialect_t cd = C_ORM_DIALECT_SQLITE;
  c_to_sql_dialect_t dd = C_TO_SQL_DIALECT_SQLITE;

  T_ASSERT(sizeof(ocaml_orm_decimal_pod_t) >= 28u);
  T_ASSERT(offsetof(ocaml_orm_decimal_pod_t, limbs) == 0u);
  T_ASSERT(sizeof(ocaml_orm_pool_stats_t) >= 28u);
  T_ASSERT(sizeof(ocaml_orm_cpy_info_t) >= 268u);
  T_ASSERT(sizeof(ocaml_orm_col_info_t) >= 296u);

  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_test_reset_alloc(NULL));
  T_OK(ocaml_orm_test_set_fail_alloc_at(0));
  T_OK(ocaml_orm_test_reset_alloc(&live));

  /* Exercise fault_malloc, fault_realloc, and fault_free branches (countdown >
   * 0, == 0, == 0 after trigger) */
  T_OK(ocaml_orm_test_set_fail_alloc_at(1));
  T_ERR(OCAML_ORM_ERROR_MEMORY, ocaml_orm_alloc(8u, &p));
  T_OK(ocaml_orm_alloc(8u, &p)); /* countdown == 0 while hook still installed */
  T_OK(ocaml_orm_free_ptr(p));
  (void)c_orm_system_free(NULL); /* ptr == NULL inside fault_free */
  T_OK(ocaml_orm_test_reset_alloc(&live));
  T_ASSERT(live == 0);

  T_OK(ocaml_orm_test_set_fail_alloc_at(1));
  T_ERR(OCAML_ORM_ERROR_MEMORY, ocaml_orm_realloc(NULL, 8u, &p));
  T_OK(ocaml_orm_realloc(NULL, 8u,
                         &p)); /* countdown == 0 inside fault_realloc */
  T_OK(ocaml_orm_test_set_fail_alloc_at(2));
  T_OK(ocaml_orm_realloc(p, 16u,
                         &p)); /* countdown 2 -> 1 (!fail, ptr != NULL) */
  T_OK(ocaml_orm_free_ptr(p));
  T_OK(ocaml_orm_test_reset_alloc(&live));
  T_ASSERT(live == 0);

  T_OK(ocaml_orm_alloc(0u, &p));
  T_ASSERT(p != NULL);
  T_OK(ocaml_orm_realloc(p, 0u, &p));
  T_OK(ocaml_orm_realloc(p, 64u, &p));
  T_OK(ocaml_orm_free_ptr(p));
  T_OK(ocaml_orm_free_ptr(NULL));

  T_OK(ocaml_orm_calloc(0u, 0u, &p));
  T_OK(ocaml_orm_free_ptr(p));
  T_OK(ocaml_orm_realloc(NULL, 16u, &p));
  T_OK(ocaml_orm_free_ptr(p));

  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_strdup("hi", NULL));
  T_OK(ocaml_orm_strdup(NULL, &dup));
  T_ASSERT(strcmp(dup, "") == 0);
  T_OK(ocaml_orm_free_ptr(dup));
  T_OK(ocaml_orm_strdup("ocaml-orm", &dup));
  T_ASSERT(strcmp(dup, "ocaml-orm") == 0);
  T_OK(ocaml_orm_free_ptr(dup));

  memset(&pod, 0, sizeof(pod));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_pod_to_c_dec(NULL, &cdec));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_pod_to_c_dec(&pod, NULL));
  pod.is_nan = 1;
  T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX, ocaml_orm_pod_to_c_dec(&pod, &cdec));
  pod.is_nan = 0;
  pod.scale = -1;
  T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX, ocaml_orm_pod_to_c_dec(&pod, &cdec));
  pod.scale = 39;
  T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX, ocaml_orm_pod_to_c_dec(&pod, &cdec));
  pod.scale = 2;
  pod.sign = 1;
  pod.limbs[0] = 12345u;
  T_OK(ocaml_orm_pod_to_c_dec(&pod, &cdec));

  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_c_dec_to_pod(NULL, &pod_out));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_c_dec_to_pod(&cdec, NULL));
  T_OK(ocaml_orm_c_dec_to_pod(&cdec, &pod_out));
  T_ASSERT(pod_out.limbs[0] == 12345u && pod_out.scale == 2 &&
           pod_out.sign == 1);
  cdec.scale = 99u;
  T_ASSERT(ocaml_orm_c_dec_to_pod(&cdec, &pod_out) != OCAML_ORM_OK);

  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_to_c_dialect(OCAML_ORM_DIALECT_SQLITE, NULL));
  T_OK(ocaml_orm_to_c_dialect(OCAML_ORM_DIALECT_SQLITE, &cd));
  T_OK(ocaml_orm_to_c_dialect(OCAML_ORM_DIALECT_MEMORY, &cd));
  T_OK(ocaml_orm_to_c_dialect(OCAML_ORM_DIALECT_POSTGRES, &cd));
  T_OK(ocaml_orm_to_c_dialect(OCAML_ORM_DIALECT_MYSQL, &cd));
  T_OK(ocaml_orm_to_c_dialect(OCAML_ORM_DIALECT_DB2, &cd));
  T_OK(ocaml_orm_to_c_dialect(OCAML_ORM_DIALECT_ODBC, &cd));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_to_c_dialect((ocaml_orm_dialect_t)99, &cd));

  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_to_ddl_dialect(OCAML_ORM_DIALECT_SQLITE, NULL));
  T_OK(ocaml_orm_to_ddl_dialect(OCAML_ORM_DIALECT_SQLITE, &dd));
  T_OK(ocaml_orm_to_ddl_dialect(OCAML_ORM_DIALECT_MEMORY, &dd));
  T_OK(ocaml_orm_to_ddl_dialect(OCAML_ORM_DIALECT_POSTGRES, &dd));
  T_OK(ocaml_orm_to_ddl_dialect(OCAML_ORM_DIALECT_MYSQL, &dd));
  T_OK(ocaml_orm_to_ddl_dialect(OCAML_ORM_DIALECT_DB2, &dd));
  T_OK(ocaml_orm_to_ddl_dialect(OCAML_ORM_DIALECT_ODBC, &dd));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_to_ddl_dialect((ocaml_orm_dialect_t)99, &dd));

  return 0;
}

/**
 * @brief Verifies NULL and closed handle guards across all opaque handle types.
 * @return 0 on success, 1 on failure.
 */
static int test_handle_guards(void) {
  struct ocaml_orm_db closed_db;
  struct ocaml_orm_pool closed_pool;
  struct ocaml_orm_stmt closed_stmt;
  struct ocaml_orm_iter closed_iter;
  struct ocaml_orm_rs closed_rs;
  struct ocaml_orm_ast closed_ast;
  struct ocaml_orm_copybook closed_cpy;
  struct ocaml_orm_migration closed_mig;
  struct ocaml_orm_shard closed_shard;
  int b = 0;
  size_t sz = 0;
  ocaml_orm_row_buf_t *rb_dummy = NULL;

  memset(&closed_db, 0, sizeof(closed_db));
  memset(&closed_pool, 0, sizeof(closed_pool));
  memset(&closed_stmt, 0, sizeof(closed_stmt));
  memset(&closed_iter, 0, sizeof(closed_iter));
  memset(&closed_rs, 0, sizeof(closed_rs));
  memset(&closed_ast, 0, sizeof(closed_ast));
  memset(&closed_cpy, 0, sizeof(closed_cpy));
  memset(&closed_mig, 0, sizeof(closed_mig));
  memset(&closed_shard, 0, sizeof(closed_shard));

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_disconnect(NULL));
  T_OK(ocaml_orm_disconnect(&closed_db));
  T_OK(ocaml_orm_db_is_open(NULL, &b));
  T_ASSERT(b == 0);
  T_OK(ocaml_orm_db_is_open(&closed_db, &b));
  T_ASSERT(b == 0);

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_pool_destroy(NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_pool_telemetry(&closed_pool, NULL));

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_stmt_finalize(NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE, ocaml_orm_stmt_step(&closed_stmt, &b));

  T_OK(ocaml_orm_schema_free(NULL));
  T_OK(ocaml_orm_row_buf_free(NULL));
  T_OK(ocaml_orm_schema_iter_close(NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_schema_iter_next(&closed_iter, &rb_dummy, &sz));

  T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE, ocaml_orm_rs_free(NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE, ocaml_orm_rs_row_count(&closed_rs, &sz));

  T_OK(ocaml_orm_ast_free(NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE, ocaml_orm_ast_set_distinct(&closed_ast));

  T_OK(ocaml_orm_cpy_free(NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_cpy_validate_88(&closed_cpy, "{}"));

  T_OK(ocaml_orm_mig_free(NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE, ocaml_orm_mig_down(&closed_mig, 1u, 0));

  T_OK(ocaml_orm_shard_free(NULL));
  T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
        ocaml_orm_shard_add_node(&closed_shard, 0u, &closed_db));

  return 0;
}

/**
 * @brief Main test runner for `test_c_abi_and_errors`.
 * @return 0 on pass, non-zero on failure.
 */
int main(void) {
  if (test_error_codes_and_strings() != 0) {
    return 1;
  }
  if (test_alloc_pod_and_dialects() != 0) {
    return 1;
  }
  if (test_handle_guards() != 0) {
    return 1;
  }
  printf("[PASS] test_c_abi_and_errors\n");
  return 0;
}
