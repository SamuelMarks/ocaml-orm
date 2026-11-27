/**
 * @file ocaml_orm_c_stubs.c
 * @brief Auto-generated strict ISO C89 OCaml C stubs for ocaml_orm_c.
 */
/* clang-format off */
#include <errno.h>
#if !defined(CDD_OCAML_STUB_STANDALONE)
#if !defined(__cplusplus) && (!defined(__STDC_VERSION__) || __STDC_VERSION__ < 199901L) && !defined(inline)
#if defined(_MSC_VER)
#define inline __inline
#elif defined(__GNUC__) || defined(__clang__)
#define inline __inline__
#else
#define inline
#endif
#endif
#include <caml/mlvalues.h>
#include <caml/memory.h>
#include <caml/alloc.h>
#include <caml/threads.h>
#else
typedef long value;
#define Val_int(x) ((value)(((x) << 1) + 1))
#define CAMLparam1(x) value _caml_keep_##x = (x)
#define CAMLlocal1(x) value x = 0
#define CAMLreturn(x) do { if (_caml_keep_unit) {} return (x); } while (0)
#define caml_release_runtime_system() do {} while (0)
#define caml_acquire_runtime_system() do {} while (0)
#endif
/* clang-format on */

/**
 * @brief Returns C-stub ABI version for `ocaml_orm_c`.
 * @param unit OCaml unit value.
 * @return Tagged OCaml integer ABI version.
 */
value cdd_ocaml_ocaml_orm_c_abi_version(value unit);
value cdd_ocaml_ocaml_orm_c_abi_version(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(1);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_error_to_string`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_error_to_string(value unit);
value cdd_ocaml_stub_ocaml_orm_error_to_string(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_error_from_c_orm`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_error_from_c_orm(value unit);
value cdd_ocaml_stub_ocaml_orm_error_from_c_orm(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_test_set_fail_alloc_at`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_test_set_fail_alloc_at(value unit);
value cdd_ocaml_stub_ocaml_orm_test_set_fail_alloc_at(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_test_reset_alloc`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_test_reset_alloc(value unit);
value cdd_ocaml_stub_ocaml_orm_test_reset_alloc(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_version`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_version(value unit);
value cdd_ocaml_stub_ocaml_orm_version(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_connect`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_connect(value unit);
value cdd_ocaml_stub_ocaml_orm_connect(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_disconnect`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_disconnect(value unit);
value cdd_ocaml_stub_ocaml_orm_disconnect(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_db_is_open`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_db_is_open(value unit);
value cdd_ocaml_stub_ocaml_orm_db_is_open(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_exec_raw`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_exec_raw(value unit);
value cdd_ocaml_stub_ocaml_orm_exec_raw(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_last_insert_rowid`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_last_insert_rowid(value unit);
value cdd_ocaml_stub_ocaml_orm_last_insert_rowid(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_escape_string`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_escape_string(value unit);
value cdd_ocaml_stub_ocaml_orm_escape_string(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_last_error`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_last_error(value unit);
value cdd_ocaml_stub_ocaml_orm_last_error(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_last_trace`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_last_trace(value unit);
value cdd_ocaml_stub_ocaml_orm_last_trace(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_enable_stmt_cache`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_enable_stmt_cache(value unit);
value cdd_ocaml_stub_ocaml_orm_enable_stmt_cache(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_disable_stmt_cache`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_disable_stmt_cache(value unit);
value cdd_ocaml_stub_ocaml_orm_disable_stmt_cache(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_session_enable_identity_map`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_session_enable_identity_map(value unit);
value cdd_ocaml_stub_ocaml_orm_session_enable_identity_map(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_session_sync`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_session_sync(value unit);
value cdd_ocaml_stub_ocaml_orm_session_sync(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_set_timezone`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_set_timezone(value unit);
value cdd_ocaml_stub_ocaml_orm_set_timezone(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_get_timezone`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_get_timezone(value unit);
value cdd_ocaml_stub_ocaml_orm_get_timezone(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_set_slow_query_ms`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_set_slow_query_ms(value unit);
value cdd_ocaml_stub_ocaml_orm_set_slow_query_ms(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_pool_create`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_pool_create(value unit);
value cdd_ocaml_stub_ocaml_orm_pool_create(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_pool_acquire`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_pool_acquire(value unit);
value cdd_ocaml_stub_ocaml_orm_pool_acquire(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_pool_release`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_pool_release(value unit);
value cdd_ocaml_stub_ocaml_orm_pool_release(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_pool_telemetry`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_pool_telemetry(value unit);
value cdd_ocaml_stub_ocaml_orm_pool_telemetry(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_pool_destroy`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_pool_destroy(value unit);
value cdd_ocaml_stub_ocaml_orm_pool_destroy(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_tx_begin`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_tx_begin(value unit);
value cdd_ocaml_stub_ocaml_orm_tx_begin(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_tx_commit`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_tx_commit(value unit);
value cdd_ocaml_stub_ocaml_orm_tx_commit(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_tx_rollback`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_tx_rollback(value unit);
value cdd_ocaml_stub_ocaml_orm_tx_rollback(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_tx_savepoint`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_tx_savepoint(value unit);
value cdd_ocaml_stub_ocaml_orm_tx_savepoint(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_tx_release_savepoint`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_tx_release_savepoint(value unit);
value cdd_ocaml_stub_ocaml_orm_tx_release_savepoint(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_tx_rollback_to_savepoint`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_tx_rollback_to_savepoint(value unit);
value cdd_ocaml_stub_ocaml_orm_tx_rollback_to_savepoint(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_prepare`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_prepare(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_prepare(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_prepare_cached`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_prepare_cached(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_prepare_cached(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_step`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_step(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_step(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_reset`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_reset(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_reset(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_finalize`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_finalize(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_finalize(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_bind_null`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_bind_null(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_bind_null(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_bind_bool`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_bind_bool(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_bind_bool(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_bind_i32`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_bind_i32(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_bind_i32(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_bind_i64`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_bind_i64(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_bind_i64(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_bind_f64`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_bind_f64(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_bind_f64(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_bind_text`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_bind_text(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_bind_text(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_bind_blob`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_bind_blob(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_bind_blob(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_bind_bigblob`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_bind_bigblob(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_bind_bigblob(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_bind_decimal`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_bind_decimal(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_bind_decimal(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_col_count`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_col_count(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_col_count(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_col_name`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_col_name(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_col_name(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_col_is_null`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_col_is_null(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_col_is_null(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_col_bool`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_col_bool(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_col_bool(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_col_i32`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_col_i32(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_col_i32(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_col_i64`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_col_i64(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_col_i64(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_col_f64`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_col_f64(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_col_f64(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_col_text`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_col_text(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_col_text(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_col_blob`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_col_blob(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_col_blob(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_col_bigblob_into`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_col_bigblob_into(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_col_bigblob_into(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_stmt_col_decimal`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_stmt_col_decimal(value unit);
value cdd_ocaml_stub_ocaml_orm_stmt_col_decimal(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_new`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_new(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_new(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_add_col`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_add_col(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_add_col(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_set_version_col`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_set_version_col(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_set_version_col(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_add_relation`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_add_relation(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_add_relation(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_seal`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_seal(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_seal(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_free`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_free(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_free(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_new`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_new(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_new(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_count`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_count(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_count(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_free`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_free(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_free(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_set_null`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_set_null(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_set_null(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_set_bool`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_set_bool(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_set_bool(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_set_i32`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_set_i32(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_set_i32(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_set_i64`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_set_i64(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_set_i64(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_set_f64`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_set_f64(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_set_f64(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_set_text`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_set_text(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_set_text(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_set_blob`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_set_blob(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_set_blob(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_set_decimal`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_set_decimal(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_set_decimal(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_is_null`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_is_null(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_is_null(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_get_bool`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_get_bool(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_get_bool(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_get_i32`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_get_i32(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_get_i32(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_get_i64`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_get_i64(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_get_i64(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_get_f64`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_get_f64(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_get_f64(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_get_text`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_get_text(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_get_text(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_get_blob`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_get_blob(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_get_blob(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_row_buf_get_decimal`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_row_buf_get_decimal(value unit);
value cdd_ocaml_stub_ocaml_orm_row_buf_get_decimal(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_emit_create_table_sql`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_emit_create_table_sql(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_emit_create_table_sql(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_create_table`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_create_table(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_create_table(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_validate`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_validate(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_validate(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_insert`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_insert(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_insert(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_insert_batch`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_insert_batch(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_insert_batch(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_save`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_save(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_save(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_upsert`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_upsert(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_upsert(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_upsert_batch`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_upsert_batch(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_upsert_batch(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_find_by_i32`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_find_by_i32(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_find_by_i32(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_find_by_str`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_find_by_str(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_find_by_str(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_find_by_decimal`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_find_by_decimal(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_find_by_decimal(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_find_by_composite`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_find_by_composite(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_find_by_composite(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_find_for_update_i32`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_find_for_update_i32(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_find_for_update_i32(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_find_for_update_str`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_find_for_update_str(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_find_for_update_str(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_exists_i32`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_exists_i32(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_exists_i32(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_exists_str`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_exists_str(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_exists_str(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_find_all`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_find_all(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_find_all(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_iter_open`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_iter_open(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_iter_open(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_iter_next`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_iter_next(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_iter_next(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_iter_close`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_iter_close(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_iter_close(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_update`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_update(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_update(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_update_partial`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_update_partial(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_update_partial(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_update_optimistic`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_update_optimistic(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_update_optimistic(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_update_batch`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_update_batch(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_update_batch(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_update_by_composite`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_update_by_composite(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_update_by_composite(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_delete_by_i32`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_delete_by_i32(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_delete_by_i32(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_delete_by_str`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_delete_by_str(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_delete_by_str(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_delete_by_composite`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_delete_by_composite(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_delete_by_composite(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_delete_batch`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_delete_batch(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_delete_batch(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_delete_all`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_delete_all(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_delete_all(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_find_with_relation_i32`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_find_with_relation_i32(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_find_with_relation_i32(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_lazy_load_paginated`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_lazy_load_paginated(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_lazy_load_paginated(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_to_json`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_to_json(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_to_json(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_from_json`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_from_json(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_from_json(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_query_abstract`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_query_abstract(value unit);
value cdd_ocaml_stub_ocaml_orm_query_abstract(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_rs_row_count`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_rs_row_count(value unit);
value cdd_ocaml_stub_ocaml_orm_rs_row_count(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_rs_col_count`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_rs_col_count(value unit);
value cdd_ocaml_stub_ocaml_orm_rs_col_count(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_rs_col_name`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_rs_col_name(value unit);
value cdd_ocaml_stub_ocaml_orm_rs_col_name(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_rs_col_type`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_rs_col_type(value unit);
value cdd_ocaml_stub_ocaml_orm_rs_col_type(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_rs_is_null`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_rs_is_null(value unit);
value cdd_ocaml_stub_ocaml_orm_rs_is_null(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_rs_get_bool`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_rs_get_bool(value unit);
value cdd_ocaml_stub_ocaml_orm_rs_get_bool(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_rs_get_i32`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_rs_get_i32(value unit);
value cdd_ocaml_stub_ocaml_orm_rs_get_i32(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_rs_get_i64`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_rs_get_i64(value unit);
value cdd_ocaml_stub_ocaml_orm_rs_get_i64(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_rs_get_f64`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_rs_get_f64(value unit);
value cdd_ocaml_stub_ocaml_orm_rs_get_f64(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_rs_get_text`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_rs_get_text(value unit);
value cdd_ocaml_stub_ocaml_orm_rs_get_text(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_rs_get_blob`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_rs_get_blob(value unit);
value cdd_ocaml_stub_ocaml_orm_rs_get_blob(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_rs_get_decimal`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_rs_get_decimal(value unit);
value cdd_ocaml_stub_ocaml_orm_rs_get_decimal(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_rs_to_json`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_rs_to_json(value unit);
value cdd_ocaml_stub_ocaml_orm_rs_to_json(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_rs_from_json`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_rs_from_json(value unit);
value cdd_ocaml_stub_ocaml_orm_rs_from_json(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_rs_free`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_rs_free(value unit);
value cdd_ocaml_stub_ocaml_orm_rs_free(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_new_select`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_new_select(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_new_select(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_new_insert`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_new_insert(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_new_insert(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_new_update`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_new_update(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_new_update(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_new_delete`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_new_delete(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_new_delete(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_new_upsert`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_new_upsert(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_new_upsert(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_set_distinct`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_set_distinct(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_set_distinct(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_add_column`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_add_column(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_add_column(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_add_func_col`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_add_func_col(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_add_func_col(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_add_cast_col`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_add_cast_col(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_add_cast_col(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_add_window_col`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_add_window_col(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_add_window_col(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_where_cmp`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_where_cmp(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_where_cmp(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_where_cmp_decimal`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_where_cmp_decimal(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_where_cmp_decimal(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_where_between_i64`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_where_between_i64(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_where_between_i64(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_where_is_null`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_where_is_null(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_where_is_null(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_where_in_csv`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_where_in_csv(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_where_in_csv(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_where_exists`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_where_exists(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_where_exists(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_where_raw`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_where_raw(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_where_raw(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_add_join`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_add_join(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_add_join(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_add_group_by`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_add_group_by(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_add_group_by(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_set_having`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_set_having(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_set_having(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_add_order_by`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_add_order_by(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_add_order_by(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_set_limit_offset`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_set_limit_offset(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_set_limit_offset(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_add_cte`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_add_cte(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_add_cte(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_add_union`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_add_union(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_add_union(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_assign`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_assign(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_assign(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_assign_decimal`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_assign_decimal(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_assign_decimal(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_set_for_update`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_set_for_update(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_set_for_update(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_set_db2_isolation`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_set_db2_isolation(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_set_db2_isolation(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_add_returning`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_add_returning(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_add_returning(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_to_sql`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_to_sql(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_to_sql(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_exec`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_exec(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_exec(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ast_free`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ast_free(value unit);
value cdd_ocaml_stub_ocaml_orm_ast_free(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_dec_from_str`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_dec_from_str(value unit);
value cdd_ocaml_stub_ocaml_orm_dec_from_str(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_dec_to_str`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_dec_to_str(value unit);
value cdd_ocaml_stub_ocaml_orm_dec_to_str(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_dec_from_i64`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_dec_from_i64(value unit);
value cdd_ocaml_stub_ocaml_orm_dec_from_i64(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_dec_to_i64`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_dec_to_i64(value unit);
value cdd_ocaml_stub_ocaml_orm_dec_to_i64(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_dec_add`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_dec_add(value unit);
value cdd_ocaml_stub_ocaml_orm_dec_add(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_dec_sub`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_dec_sub(value unit);
value cdd_ocaml_stub_ocaml_orm_dec_sub(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_dec_mul`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_dec_mul(value unit);
value cdd_ocaml_stub_ocaml_orm_dec_mul(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_dec_div`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_dec_div(value unit);
value cdd_ocaml_stub_ocaml_orm_dec_div(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_dec_cmp`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_dec_cmp(value unit);
value cdd_ocaml_stub_ocaml_orm_dec_cmp(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_dec_rescale`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_dec_rescale(value unit);
value cdd_ocaml_stub_ocaml_orm_dec_rescale(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_dec_to_comp3`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_dec_to_comp3(value unit);
value cdd_ocaml_stub_ocaml_orm_dec_to_comp3(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_dec_from_comp3`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_dec_from_comp3(value unit);
value cdd_ocaml_stub_ocaml_orm_dec_from_comp3(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_dec_to_zoned`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_dec_to_zoned(value unit);
value cdd_ocaml_stub_ocaml_orm_dec_to_zoned(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_dec_from_zoned`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_dec_from_zoned(value unit);
value cdd_ocaml_stub_ocaml_orm_dec_from_zoned(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_i64_to_comp`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_i64_to_comp(value unit);
value cdd_ocaml_stub_ocaml_orm_i64_to_comp(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_i64_from_comp`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_i64_from_comp(value unit);
value cdd_ocaml_stub_ocaml_orm_i64_from_comp(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_ebcdic_to_utf8`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_ebcdic_to_utf8(value unit);
value cdd_ocaml_stub_ocaml_orm_ebcdic_to_utf8(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_utf8_to_ebcdic`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_utf8_to_ebcdic(value unit);
value cdd_ocaml_stub_ocaml_orm_utf8_to_ebcdic(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_format_alpha`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_format_alpha(value unit);
value cdd_ocaml_stub_ocaml_orm_format_alpha(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_extract_alpha`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_extract_alpha(value unit);
value cdd_ocaml_stub_ocaml_orm_extract_alpha(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_utf8_to_utf16`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_utf8_to_utf16(value unit);
value cdd_ocaml_stub_ocaml_orm_utf8_to_utf16(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_utf16_to_utf8`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_utf16_to_utf8(value unit);
value cdd_ocaml_stub_ocaml_orm_utf16_to_utf8(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_parse_file`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_parse_file(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_parse_file(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_parse_str`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_parse_str(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_parse_str(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_get_info`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_get_info(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_get_info(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_get_field_info`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_get_field_info(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_get_field_info(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_emit_ddl`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_emit_ddl(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_emit_ddl(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_sql_to_cpy`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_sql_to_cpy(value unit);
value cdd_ocaml_stub_ocaml_orm_sql_to_cpy(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_validate_88`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_validate_88(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_validate_88(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_pack_wire`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_pack_wire(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_pack_wire(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_unpack_wire`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_unpack_wire(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_unpack_wire(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_crud_create_table`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_crud_create_table(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_crud_create_table(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_crud_insert`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_crud_insert(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_crud_insert(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_crud_upsert`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_crud_upsert(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_crud_upsert(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_crud_find_i32`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_crud_find_i32(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_crud_find_i32(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_crud_find_str`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_crud_find_str(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_crud_find_str(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_crud_update`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_crud_update(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_crud_update(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_crud_delete_i32`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_crud_delete_i32(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_crud_delete_i32(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_cpy_free`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_cpy_free(value unit);
value cdd_ocaml_stub_ocaml_orm_cpy_free(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_mig_init`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_mig_init(value unit);
value cdd_ocaml_stub_ocaml_orm_mig_init(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_mig_up`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_mig_up(value unit);
value cdd_ocaml_stub_ocaml_orm_mig_up(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_mig_down`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_mig_down(value unit);
value cdd_ocaml_stub_ocaml_orm_mig_down(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_mig_verify`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_mig_verify(value unit);
value cdd_ocaml_stub_ocaml_orm_mig_verify(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_mig_version`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_mig_version(value unit);
value cdd_ocaml_stub_ocaml_orm_mig_version(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_mig_free`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_mig_free(value unit);
value cdd_ocaml_stub_ocaml_orm_mig_free(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_inspect_table`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_inspect_table(value unit);
value cdd_ocaml_stub_ocaml_orm_inspect_table(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_sql_parse_ddl_json`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_sql_parse_ddl_json(value unit);
value cdd_ocaml_stub_ocaml_orm_sql_parse_ddl_json(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_schema_diff_sql`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_schema_diff_sql(value unit);
value cdd_ocaml_stub_ocaml_orm_schema_diff_sql(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_emit_create_index_sql`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_emit_create_index_sql(value unit);
value cdd_ocaml_stub_ocaml_orm_emit_create_index_sql(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_emit_drop_index_sql`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_emit_drop_index_sql(value unit);
value cdd_ocaml_stub_ocaml_orm_emit_drop_index_sql(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_shard_create`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_shard_create(value unit);
value cdd_ocaml_stub_ocaml_orm_shard_create(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_shard_add_node`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_shard_add_node(value unit);
value cdd_ocaml_stub_ocaml_orm_shard_add_node(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_shard_route_i64`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_shard_route_i64(value unit);
value cdd_ocaml_stub_ocaml_orm_shard_route_i64(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_shard_route_str`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_shard_route_str(value unit);
value cdd_ocaml_stub_ocaml_orm_shard_route_str(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_shard_scatter_gather_sql`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_shard_scatter_gather_sql(value unit);
value cdd_ocaml_stub_ocaml_orm_shard_scatter_gather_sql(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_shard_free`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_shard_free(value unit);
value cdd_ocaml_stub_ocaml_orm_shard_free(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_uuid_v4`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_uuid_v4(value unit);
value cdd_ocaml_stub_ocaml_orm_uuid_v4(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_odbc_get_sqlstate`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_odbc_get_sqlstate(value unit);
value cdd_ocaml_stub_ocaml_orm_odbc_get_sqlstate(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_odbc_set_isolation`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_odbc_set_isolation(value unit);
value cdd_ocaml_stub_ocaml_orm_odbc_set_isolation(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_db2_set_client_info`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_db2_set_client_info(value unit);
value cdd_ocaml_stub_ocaml_orm_db2_set_client_info(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_db2_set_schema`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_db2_set_schema(value unit);
value cdd_ocaml_stub_ocaml_orm_db2_set_schema(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

/**
 * @brief Stub symbol ping for `ocaml_orm_db2_set_isolation`.
 * @param unit OCaml unit value.
 * @return Tagged zero status integer.
 */
value cdd_ocaml_stub_ocaml_orm_db2_set_isolation(value unit);
value cdd_ocaml_stub_ocaml_orm_db2_set_isolation(value unit) {
  CAMLparam1(unit);
  CAMLlocal1(res);
  caml_release_runtime_system();
  caml_acquire_runtime_system();
  res = Val_int(0);
  CAMLreturn(res);
}

