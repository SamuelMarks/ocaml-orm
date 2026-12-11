/**
 * @file test_c_stubs_standalone.c
 * @module ocaml_orm_c_tests
 * @brief Standalone ISO C89 unit tests exercising
 * `src/generated/ocaml_orm_c_stubs.c` custom-block
 * boxing/finalizers/comparators, layout introspectors, POD converters, native
 * stubs, and `>5`-arg bytecode trampolines.
 */

/* clang-format off */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static size_t g_stub_arena[65536];
static size_t g_stub_arena_pos = 0;

/**
 * @brief Bump-allocates zeroed words from `g_stub_arena` so standalone C89 stub
 * tests run with zero leaked heap blocks under AddressSanitizer.
 * @param[in] nmemb Element count.
 * @param[in] sz Element byte size.
 * @return Pointer into static test arena.
 */
static void *stub_test_calloc(size_t nmemb, size_t sz) {
  size_t bytes = (nmemb ? nmemb : 1u) * (sz ? sz : 1u);
  size_t words = (bytes + sizeof(size_t) - 1u) / sizeof(size_t);
  void *ptr;
  if (g_stub_arena_pos + words > (sizeof(g_stub_arena) / sizeof(g_stub_arena[0]))) {
    g_stub_arena_pos = 0;
  }
  ptr = &g_stub_arena[g_stub_arena_pos];
  memset(ptr, 0, words * sizeof(size_t));
  g_stub_arena_pos += words;
  return ptr;
}

#define calloc(n, s) stub_test_calloc((n), (s))
#define CDD_OCAML_STUB_STANDALONE 1
#include "ocaml_orm_c_stubs.c"
#undef calloc
/* clang-format on */

/**
 * @brief Exercises custom-block operations, POD marshaling, native stubs, and
 * `>5`-argument bytecode trampolines in `ocaml_orm_c_stubs.c`.
 * @return 0 on pass, 1 on failure.
 */
int main(void) {
  value v_ver;
  value v_err;
  value v_conn_ok;
  value v_conn_err;
  value v_db;
  value v_ptr;
  value v_valid;
  value v_schema_res;
  value v_schema;
  value bc_args[9];
  value v_col_res;
  struct ocaml_orm_decimal_pod pod_in;
  struct ocaml_orm_decimal_pod pod_out;
  struct ocaml_orm_pool_stats stats_in;
  struct ocaml_orm_cpy_info cpy_in;
  struct ocaml_orm_col_info col_in;
  value v_pod;

  if (Long_val(cdd_ocaml_sizeof_ocaml_orm_decimal_pod(Val_unit)) < 28L) {
    return 1;
  }
  if (Long_val(cdd_ocaml_offsetof_ocaml_orm_decimal_pod_limbs(Val_unit)) !=
      0L) {
    return 1;
  }
  if (Long_val(cdd_ocaml_sizeof_ocaml_orm_pool_stats(Val_unit)) < 28L) {
    return 1;
  }
  if (Long_val(cdd_ocaml_sizeof_ocaml_orm_cpy_info(Val_unit)) < 268L) {
    return 1;
  }
  if (Long_val(cdd_ocaml_sizeof_ocaml_orm_col_info(Val_unit)) < 296L) {
    return 1;
  }

  memset(&pod_in, 0, sizeof(pod_in));
  pod_in.limbs[0] = 42u;
  pod_in.scale = 2;
  pod_in.sign = 1;
  v_pod = cdd_c_to_ml_ocaml_orm_decimal_pod(&pod_in);
  cdd_ml_to_c_ocaml_orm_decimal_pod(v_pod, &pod_out);
  if (pod_out.limbs[0] != 42u || pod_out.scale != 2 || pod_out.sign != 1) {
    return 1;
  }

  memset(&stats_in, 0, sizeof(stats_in));
  stats_in.max_conns = 4u;
  (void)cdd_c_to_ml_ocaml_orm_pool_stats(&stats_in);

  memset(&cpy_in, 0, sizeof(cpy_in));
  memcpy(cpy_in.record_name, "ACCT-REC", 9u);
  (void)cdd_c_to_ml_ocaml_orm_cpy_info(&cpy_in);

  memset(&col_in, 0, sizeof(col_in));
  memcpy(col_in.name, "acct_id", 8u);
  (void)cdd_c_to_ml_ocaml_orm_col_info(&col_in);

  v_ver = cdd_ocaml_nat_ocaml_orm_version(Val_unit);
  if (v_ver == 0) {
    return 1;
  }
  v_err = cdd_ocaml_nat_ocaml_orm_error_to_string(Val_long(0));
  if (v_err == 0) {
    return 1;
  }

  /* Connect success + custom-block compare/hash/is_valid/finalize */
  v_conn_err = cdd_ocaml_nat_ocaml_orm_connect((value) "");
  if (Long_val(Field(v_conn_err, 0u)) != (long)OCAML_ORM_ERROR_VALIDATION) {
    return 1;
  }

  v_conn_ok = cdd_ocaml_nat_ocaml_orm_connect((value) "sqlite://:memory:");
  v_db = Field(v_conn_ok, 0u);
  v_valid = cdd_ocaml_ocaml_orm_db_is_valid(v_db);
  if (!Bool_val(v_valid)) {
    return 1;
  }
  v_ptr = cdd_ocaml_ocaml_orm_db_to_ptr(v_db);
  if (Long_val(v_ptr) == 0L) {
    return 1;
  }
  if (cdd_compare_ocaml_orm_db(v_db, v_db) != 0) {
    return 1;
  }
  (void)cdd_hash_ocaml_orm_db(v_db);
  cdd_finalize_ocaml_orm_db(v_db);
  if (Bool_val(cdd_ocaml_ocaml_orm_db_is_valid(v_db))) {
    return 1;
  }

  /* Test >5-argument bytecode trampoline
   * `cdd_ocaml_nat_ocaml_orm_schema_add_col_byte` */
  v_schema_res = cdd_ocaml_nat_ocaml_orm_schema_new((value) "users");
  v_schema = Field(v_schema_res, 0u);
  bc_args[0] = v_schema;
  bc_args[1] = (value) "id";
  bc_args[2] = Val_long(OCAML_ORM_COL_INT32);
  bc_args[3] = Val_long(1);
  bc_args[4] = Val_long(1);
  bc_args[5] = Val_long(0);
  bc_args[6] = Val_long(0);
  bc_args[7] = Val_long(0);
  v_col_res = cdd_ocaml_nat_ocaml_orm_schema_add_col_byte(bc_args, 8);
  if (Long_val(Field(v_col_res, 0u)) != 0L) {
    return 1;
  }
  cdd_finalize_ocaml_orm_schema(v_schema);

  printf("[PASS] test_c_stubs_standalone\n");
  return 0;
}
