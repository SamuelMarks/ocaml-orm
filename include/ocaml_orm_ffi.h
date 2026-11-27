/**
 * @file ocaml_orm_ffi.h
 * @module ocaml_orm_ffi
 * @brief Complete strongly-typed C89 FFI facade exporting `c-orm` to OCaml 5.5
 * via `cdd-c`.
 */

#ifndef OCAML_ORM_FFI_H
#define OCAML_ORM_FFI_H

/* clang-format off */
#include "ocaml_orm_export.h"
#include "ocaml_orm_error.h"
#include "ocaml_orm_types.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* ==========================================================================
 * 0. Deterministic OOM Fault Injection & Library Version
 * ========================================================================== */

/**
 * @brief Schedules a deterministic allocation failure on the `step`-th future
 * allocation (`<= 0` disables fault injection).
 * @param[in] step 1-based allocation countdown step.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_test_set_fail_alloc_at(int32_t step);

/**
 * @brief Resets custom fault-injection allocators and returns active live
 * allocation count.
 * @param[out] out_live_allocs Receives number of unfreed test allocations.
 * @return OCAML_ORM_OK on success, or OCAML_ORM_ERROR_NULL_POINTER.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_test_reset_alloc(int64_t *out_live_allocs);

/**
 * @brief Queries the static semantic version string of `ocaml-orm`.
 * @param[out] out_ver Receives static NUL-terminated version string.
 * @return OCAML_ORM_OK on success, or OCAML_ORM_ERROR_NULL_POINTER.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_version(const char **out_ver);

/* ==========================================================================
 * 1. Database Connections, Session Caching & Telemetry (`ocaml_orm_db.c`)
 * ========================================================================== */

/**
 * @brief Connects to any `c-orm` backend (`sqlite://`, `memory://`,
 * `postgres://`, `mysql://`, `odbc://`, `db2://`).
 * @blocking
 * @param[in] url Connection URL or SQLite path.
 * @param[out] out_db Receives connected database handle.
 * @return OCAML_ORM_OK on success, or connection/driver error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_connect(const char *url, ocaml_orm_db_t **out_db);

/**
 * @brief Closes a database connection handle idempotently.
 * @blocking
 * @param[in] db Database connection handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_disconnect(ocaml_orm_db_t *db);

/**
 * @brief Checks whether a database handle is open and active.
 * @param[in] db Database connection handle.
 * @param[out] out_open Receives non-zero if open, 0 if closed.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_db_is_open(const ocaml_orm_db_t *db, int *out_open);

/**
 * @brief Executes one or more raw SQL statements returning no result rows.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] sql NUL-terminated SQL script.
 * @return OCAML_ORM_OK on success, or SQL error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_exec_raw(ocaml_orm_db_t *db, const char *sql);

/**
 * @brief Retrieves the last auto-generated row identifier on `db`.
 * @param[in] db Active database connection handle.
 * @param[out] out_rowid Receives 64-bit last insert rowid.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_last_insert_rowid(ocaml_orm_db_t *db, int64_t *out_rowid);

/**
 * @brief Escapes a string literal according to the active driver's quoting
 * rules.
 * @param[in] db Active database connection handle.
 * @param[in] raw_str Input string to escape.
 * @param[out] out_escaped Receives heap-allocated escaped string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_escape_string(
    ocaml_orm_db_t *db, const char *raw_str, char **out_escaped);

/**
 * @brief Retrieves the most recent driver diagnostic message on `db`.
 * @param[in] db Database connection handle.
 * @param[out] out_err Receives borrowed NUL-terminated error message.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_last_error(ocaml_orm_db_t *db, const char **out_err);

/**
 * @brief Retrieves the contextual error trace stack on `db`.
 * @param[in] db Database connection handle.
 * @param[out] out_trace Receives borrowed NUL-terminated trace string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_last_trace(ocaml_orm_db_t *db, const char **out_trace);

/**
 * @brief Enables prepared-statement LRU caching on `db`.
 * @param[in] db Active database connection handle.
 * @param[in] max_entries Maximum cached statement count (`>= 1`).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_enable_stmt_cache(ocaml_orm_db_t *db, size_t max_entries);

/**
 * @brief Disables prepared-statement caching and evicts cached statements.
 * @param[in] db Active database connection handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_disable_stmt_cache(ocaml_orm_db_t *db);

/**
 * @brief Initializes and attaches a session-level identity map on `db`.
 * @param[in] db Active database connection handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_session_enable_identity_map(ocaml_orm_db_t *db);

/**
 * @brief Clears and resets any attached session identity map on `db`.
 * @param[in] db Active database connection handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_session_sync(ocaml_orm_db_t *db);

/**
 * @brief Configures session UTC offset in minutes and optional IANA zone name.
 * @param[in] db Active database connection handle.
 * @param[in] offset_minutes Signed offset from UTC in minutes.
 * @param[in] tz_name Optional IANA timezone identifier (empty for none).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_set_timezone(
    ocaml_orm_db_t *db, int32_t offset_minutes, const char *tz_name);

/**
 * @brief Queries the configured session UTC offset and IANA zone name.
 * @param[in] db Active database connection handle.
 * @param[out] out_offset_minutes Receives UTC offset in minutes.
 * @param[out] out_tz_name Receives borrowed timezone name string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_get_timezone(const ocaml_orm_db_t *db, int32_t *out_offset_minutes,
                       const char **out_tz_name);

/**
 * @brief Sets the slow-query logging threshold in milliseconds (`0` disables).
 * @param[in] db Active database connection handle.
 * @param[in] threshold_ms Slow query threshold in milliseconds.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_set_slow_query_ms(ocaml_orm_db_t *db, int32_t threshold_ms);

/* ==========================================================================
 * 2. Thread & Multicore-Domain Connection Pool (`ocaml_orm_pool.c`)
 * ========================================================================== */

/**
 * @brief Initializes a thread- and OCaml 5 `Domain`-safe connection pool.
 * @blocking
 * @param[in] url Connection URL string.
 * @param[in] min_conns Minimum idle connections (`>= 0`).
 * @param[in] max_conns Maximum total connections (`>= 1`).
 * @param[in] timeout_ms Acquire wait timeout in milliseconds (`>= 0`).
 * @param[out] out_pool Receives initialized pool handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_pool_create(const char *url, int32_t min_conns, int32_t max_conns,
                      int32_t timeout_ms, ocaml_orm_pool_t **out_pool);

/**
 * @brief Acquires an exclusive connection handle from `pool`.
 * @blocking
 * @param[in] pool Active connection pool handle.
 * @param[out] out_db Receives borrowed database connection handle.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_TIMEOUT` on exhaustion.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_pool_acquire(ocaml_orm_pool_t *pool, ocaml_orm_db_t **out_db);

/**
 * @brief Returns a previously acquired connection handle back to `pool`.
 * @blocking
 * @param[in] pool Active connection pool handle.
 * @param[in] db Borrowed connection handle to release.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_pool_release(ocaml_orm_pool_t *pool, ocaml_orm_db_t *db);

/**
 * @brief Captures live pool telemetry statistics.
 * @param[in] pool Active connection pool handle.
 * @param[out] out_stats Receives telemetry snapshot POD struct.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_pool_telemetry(ocaml_orm_pool_t *pool,
                         ocaml_orm_pool_stats_t *out_stats);

/**
 * @brief Destroys a connection pool and closes all idle connections.
 * @blocking
 * @param[in] pool Connection pool handle to destroy.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_pool_destroy(ocaml_orm_pool_t *pool);

/* ==========================================================================
 * 3. Transactions & Savepoints (`ocaml_orm_tx.c`)
 * ========================================================================== */

/**
 * @brief Begins a database transaction on `db`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_tx_begin(ocaml_orm_db_t *db);

/**
 * @brief Commits the active database transaction on `db`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_tx_commit(ocaml_orm_db_t *db);

/**
 * @brief Rolls back the active database transaction on `db`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_tx_rollback(ocaml_orm_db_t *db);

/**
 * @brief Creates a named savepoint within an active transaction.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] name Savepoint identifier.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_tx_savepoint(ocaml_orm_db_t *db, const char *name);

/**
 * @brief Releases a named savepoint within an active transaction.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] name Savepoint identifier.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_tx_release_savepoint(ocaml_orm_db_t *db, const char *name);

/**
 * @brief Rolls back to a named savepoint within an active transaction.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] name Savepoint identifier.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_tx_rollback_to_savepoint(ocaml_orm_db_t *db, const char *name);

/* ==========================================================================
 * 4. Prepared / Cached Statements (`ocaml_orm_stmt.c`)
 * ========================================================================== */

/**
 * @brief Prepares a parameterized SQL statement on `db`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] sql Parameterized SQL query string.
 * @param[out] out_stmt Receives prepared statement handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_stmt_prepare(
    ocaml_orm_db_t *db, const char *sql, ocaml_orm_stmt_t **out_stmt);

/**
 * @brief Prepares a SQL statement pulling from `db`'s LRU statement cache when
 * enabled.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] sql Parameterized SQL query string.
 * @param[out] out_stmt Receives cached statement handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_prepare_cached(ocaml_orm_db_t *db, const char *sql,
                              ocaml_orm_stmt_t **out_stmt);

/**
 * @brief Advances `stmt` by one row.
 * @blocking
 * @param[in] stmt Active statement handle.
 * @param[out] out_has_row Receives non-zero if a row is ready, 0 on EOF.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_step(ocaml_orm_stmt_t *stmt, int *out_has_row);

/**
 * @brief Resets `stmt` for re-binding and re-execution.
 * @param[in] stmt Active statement handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_reset(ocaml_orm_stmt_t *stmt);

/**
 * @brief Finalizes (or returns to LRU cache) a prepared statement handle.
 * @param[in] stmt Statement handle to close.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_finalize(ocaml_orm_stmt_t *stmt);

/**
 * @brief Binds SQL `NULL` at 1-based parameter `idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] idx 1-based parameter index.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_bind_null(ocaml_orm_stmt_t *stmt, int32_t idx);

/**
 * @brief Binds a boolean value at 1-based parameter `idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] idx 1-based parameter index.
 * @param[in] val Boolean value (non-zero for true).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_bind_bool(ocaml_orm_stmt_t *stmt, int32_t idx, int val);

/**
 * @brief Binds a 32-bit signed integer at 1-based parameter `idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] idx 1-based parameter index.
 * @param[in] val Signed 32-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_bind_i32(ocaml_orm_stmt_t *stmt, int32_t idx, int32_t val);

/**
 * @brief Binds a 64-bit signed integer at 1-based parameter `idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] idx 1-based parameter index.
 * @param[in] val Signed 64-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_bind_i64(ocaml_orm_stmt_t *stmt, int32_t idx, int64_t val);

/**
 * @brief Binds an IEEE-754 double at 1-based parameter `idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] idx 1-based parameter index.
 * @param[in] val Double-precision float.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_bind_f64(ocaml_orm_stmt_t *stmt, int32_t idx, double val);

/**
 * @brief Binds a UTF-8 string slice of explicit `len` bytes at 1-based `idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] idx 1-based parameter index.
 * @param[in] text UTF-8 string pointer.
 * @param[in] len Byte length of `text`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_bind_text(ocaml_orm_stmt_t *stmt, int32_t idx, const char *text,
                         size_t len);

/**
 * @brief Binds a binary byte buffer at 1-based parameter `idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] idx 1-based parameter index.
 * @param[in] data Byte buffer pointer.
 * @param[in] len Byte length of `data`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_bind_blob(ocaml_orm_stmt_t *stmt, int32_t idx,
                         const uint8_t *data, size_t len);

/**
 * @brief Binds an out-of-heap OCaml `Bigarray` byte buffer with zero copying at
 * 1-based parameter `idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] idx 1-based parameter index.
 * @param[in] data Bigarray data pointer.
 * @param[in] len Byte length to bind from `data`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_bind_bigblob(ocaml_orm_stmt_t *stmt, int32_t idx,
                            const ocaml_orm_bigbytes_t *data, size_t len);

/**
 * @brief Binds an exact 38-digit decimal value at 1-based parameter `idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] idx 1-based parameter index.
 * @param[in] dec Source POD decimal pointer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_bind_decimal(ocaml_orm_stmt_t *stmt, int32_t idx,
                            const ocaml_orm_decimal_pod_t *dec);

/**
 * @brief Queries the number of result columns on `stmt`.
 * @param[in] stmt Active statement handle.
 * @param[out] out_count Receives column count.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_col_count(ocaml_orm_stmt_t *stmt, int32_t *out_count);

/**
 * @brief Queries the 0-based result column name on `stmt`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_name Receives borrowed NUL-terminated column name.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_stmt_col_name(
    ocaml_orm_stmt_t *stmt, int32_t col_idx, const char **out_name);

/**
 * @brief Checks whether 0-based result column `col_idx` is SQL `NULL`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_is_null Receives non-zero if `NULL`, 0 otherwise.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_col_is_null(ocaml_orm_stmt_t *stmt, int32_t col_idx,
                           int *out_is_null);

/**
 * @brief Reads a boolean value from 0-based column `col_idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives boolean flag.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_col_bool(ocaml_orm_stmt_t *stmt, int32_t col_idx, int *out_val);

/**
 * @brief Reads a 32-bit signed integer from 0-based column `col_idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives 32-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_stmt_col_i32(
    ocaml_orm_stmt_t *stmt, int32_t col_idx, int32_t *out_val);

/**
 * @brief Reads a 64-bit signed integer from 0-based column `col_idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives 64-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_stmt_col_i64(
    ocaml_orm_stmt_t *stmt, int32_t col_idx, int64_t *out_val);

/**
 * @brief Reads an IEEE-754 double from 0-based column `col_idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives double value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_stmt_col_f64(
    ocaml_orm_stmt_t *stmt, int32_t col_idx, double *out_val);

/**
 * @brief Reads a UTF-8 text column at 0-based `col_idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_text Receives borrowed NUL-terminated string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_stmt_col_text(
    ocaml_orm_stmt_t *stmt, int32_t col_idx, const char **out_text);

/**
 * @brief Reads a binary BLOB column at 0-based `col_idx` into a heap byte
 * buffer.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_buf Receives heap-allocated byte buffer.
 * @param[out] out_len Receives byte count.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_col_blob(ocaml_orm_stmt_t *stmt, int32_t col_idx,
                        uint8_t **out_buf, size_t *out_len);

/**
 * @brief Queries the byte length of a BLOB column at 0-based `col_idx` and
 * copies it directly into a caller-allocated `Bigarray` buffer when `cap`
 * suffices.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[in] dst Destination Bigarray buffer.
 * @param[in] cap Capacity of `dst` in bytes.
 * @param[out] out_len Receives total BLOB byte length.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_BUFFER_TOO_SMALL`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_col_bigblob_into(ocaml_orm_stmt_t *stmt, int32_t col_idx,
                                ocaml_orm_bigbytes_t *dst, size_t cap,
                                size_t *out_len);

/**
 * @brief Reads an exact 38-digit decimal from 0-based column `col_idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_dec Receives decoded POD decimal value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_col_decimal(ocaml_orm_stmt_t *stmt, int32_t col_idx,
                           ocaml_orm_decimal_pod_t *out_dec);

/* ==========================================================================
 * 5. Dynamic `c_orm_table_meta_t` Schema & Row CRUD (`ocaml_orm_schema_crud.c`)
 * ========================================================================== */

/**
 * @brief Allocates a mutable ORM table schema builder for `table_name`.
 * @param[in] table_name SQL table identifier.
 * @param[out] out_schema Receives unsealed schema builder handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_new(const char *table_name, ocaml_orm_schema_t **out_schema);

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
                         int32_t scale, int32_t *out_col_idx);

/**
 * @brief Designates `col_idx` as the optimistic concurrency version column.
 * @param[in] schema Unsealed schema handle.
 * @param[in] col_idx 0-based integer column index.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_set_version_col(ocaml_orm_schema_t *schema, int32_t col_idx);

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
                              const char *join_foreign_col);

/**
 * @brief Seals `schema`, computing aligned C struct offsets and query
 * templates.
 * @param[in] schema Schema handle to seal.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_seal(ocaml_orm_schema_t *schema);

/**
 * @brief Frees a schema handle and all owned metadata strings/templates.
 * @param[in] schema Schema handle to release.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_free(ocaml_orm_schema_t *schema);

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
                      ocaml_orm_row_buf_t **out_buf);

/**
 * @brief Queries the active row count stored inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[out] out_count Receives active row count.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_count(const ocaml_orm_row_buf_t *buf, size_t *out_count);

/**
 * @brief Frees a row buffer and all nested column/relation heap allocations.
 * @param[in] buf Row buffer handle to release.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_free(ocaml_orm_row_buf_t *buf);

/**
 * @brief Marks `(row_idx, col_idx)` as SQL `NULL` inside `buf`.
 * @param[in] buf Row buffer handle.
 * @param[in] row_idx 0-based row slot index.
 * @param[in] col_idx 0-based column index.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_row_buf_set_null(ocaml_orm_row_buf_t *buf, size_t row_idx,
                           int32_t col_idx);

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
                           int32_t col_idx, int val);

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
                          int32_t col_idx, int32_t val);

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
                          int32_t col_idx, int64_t val);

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
                          int32_t col_idx, double val);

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
                           int32_t col_idx, const char *text);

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
                           int32_t col_idx, const uint8_t *data, size_t len);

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
                              const ocaml_orm_decimal_pod_t *dec);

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
                          int32_t col_idx, int *out_is_null);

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
                           int32_t col_idx, int *out_val);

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
                          int32_t col_idx, int32_t *out_val);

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
                          int32_t col_idx, int64_t *out_val);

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
                          int32_t col_idx, double *out_val);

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
                           int32_t col_idx, const char **out_text);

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
                           int32_t col_idx, uint8_t **out_buf, size_t *out_len);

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
                              ocaml_orm_decimal_pod_t *out_dec);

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
                                       char **out_sql);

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
                              ocaml_orm_dialect_t dialect);

/**
 * @brief Validates row `0` in `row_buf` against `schema` NOT NULL and precision
 * rules.
 * @param[in] schema Sealed schema handle.
 * @param[in] row_buf Single-row buffer handle.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_VALIDATION`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_validate(const ocaml_orm_schema_t *schema,
                          const ocaml_orm_row_buf_t *row_buf);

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
                        const ocaml_orm_row_buf_t *row_buf);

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
                              size_t chunk_size);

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
                      const ocaml_orm_row_buf_t *row_buf);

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
                        const ocaml_orm_row_buf_t *row_buf);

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
                              size_t chunk_size);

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
                             ocaml_orm_row_buf_t **out_buf);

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
                             ocaml_orm_row_buf_t **out_buf);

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
                                 ocaml_orm_row_buf_t **out_buf);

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
                                   ocaml_orm_row_buf_t **out_buf);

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
                                     int32_t pk, ocaml_orm_row_buf_t **out_buf);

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
                                     ocaml_orm_row_buf_t **out_buf);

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
                            int *out_exists);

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
                            int *out_exists);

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
                          ocaml_orm_row_buf_t **out_buf);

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
                           ocaml_orm_iter_t **out_iter);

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
                           size_t *out_fetched);

/**
 * @brief Closes and releases a streaming batch iterator handle.
 * @param[in] iter Batch iterator handle to close.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_iter_close(ocaml_orm_iter_t *iter);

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
                        const ocaml_orm_row_buf_t *row_buf);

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
                                const char *cols_csv);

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
                                   const ocaml_orm_row_buf_t *row_buf);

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
                              size_t chunk_size);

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
                                     const ocaml_orm_row_buf_t *row_buf);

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
                               const ocaml_orm_schema_t *schema, int32_t pk);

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
                               const char *pk);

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
                                     const ocaml_orm_row_buf_t *key_buf);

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
                              size_t chunk_size);

/**
 * @brief Deletes all rows from `schema`'s table via `c_orm_delete_all`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] schema Sealed schema handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_delete_all(ocaml_orm_db_t *db,
                            const ocaml_orm_schema_t *schema);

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
ocaml_orm_schema_find_with_relation_i32(ocaml_orm_db_t *db,
                                        const ocaml_orm_schema_t *schema,
                                        int32_t pk, const char *rel_name,
                                        ocaml_orm_row_buf_t **out_parent_buf,
                                        ocaml_orm_row_buf_t **out_children_buf);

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
                                     ocaml_orm_row_buf_t **out_children_buf);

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
                         char **out_json);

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
                           const char *json_str, ocaml_orm_row_buf_t **out_buf);

/* ==========================================================================
 * 6. Dynamic Schema-Less Queries & JSON (`ocaml_orm_abstract.c`)
 * ========================================================================== */

/**
 * @brief Executes an arbitrary SQL SELECT query into a dynamic schema-less
 * result set (`c_orm_find_all_abstract`).
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] sql Raw SQL query string.
 * @param[out] out_rs Receives dynamic result-set handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_query_abstract(ocaml_orm_db_t *db, const char *sql,
                         ocaml_orm_rs_t **out_rs);

/**
 * @brief Queries the number of rows in dynamic result set `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[out] out_rows Receives row count.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_row_count(const ocaml_orm_rs_t *rs, size_t *out_rows);

/**
 * @brief Queries the number of columns on row `row_idx` (or `0` when non-empty)
 * in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[out] out_cols Receives column count.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_rs_col_count(
    const ocaml_orm_rs_t *rs, size_t row_idx, size_t *out_cols);

/**
 * @brief Queries the column name at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_name Receives borrowed NUL-terminated column key.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_col_name(const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx,
                      const char **out_name);

/**
 * @brief Queries the variant column type at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_type Receives `ocaml_orm_col_type_t` code.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_col_type(const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx,
                      ocaml_orm_col_type_t *out_type);

/**
 * @brief Checks whether `(row_idx, col_idx)` is `NULL` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_is_null Receives non-zero if `NULL`, 0 otherwise.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_rs_is_null(
    const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx, int *out_is_null);

/**
 * @brief Reads boolean value at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives boolean flag.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_rs_get_bool(
    const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx, int *out_val);

/**
 * @brief Reads 32-bit integer value at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives 32-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_rs_get_i32(
    const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx, int32_t *out_val);

/**
 * @brief Reads 64-bit integer value at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives 64-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_rs_get_i64(
    const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx, int64_t *out_val);

/**
 * @brief Reads double value at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives double value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_rs_get_f64(
    const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx, double *out_val);

/**
 * @brief Reads UTF-8 string value at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_text Receives borrowed NUL-terminated string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_get_text(const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx,
                      const char **out_text);

/**
 * @brief Reads binary BLOB value at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_buf Receives heap-allocated byte copy.
 * @param[out] out_len Receives byte count.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_get_blob(const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx,
                      uint8_t **out_buf, size_t *out_len);

/**
 * @brief Reads exact 38-digit decimal value at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_dec Receives POD decimal value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_get_decimal(const ocaml_orm_rs_t *rs, size_t row_idx,
                         size_t col_idx, ocaml_orm_decimal_pod_t *out_dec);

/**
 * @brief Serializes dynamic result set `rs` to a JSON array string.
 * @param[in] rs Dynamic result-set handle.
 * @param[out] out_json Receives heap-allocated JSON string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_to_json(const ocaml_orm_rs_t *rs, char **out_json);

/**
 * @brief Deserializes a JSON object or single-row payload into a 1-row dynamic
 * result set.
 * @param[in] json_str NUL-terminated JSON object string.
 * @param[out] out_rs Receives dynamic result-set handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_from_json(const char *json_str, ocaml_orm_rs_t **out_rs);

/**
 * @brief Frees a dynamic result-set handle.
 * @param[in] rs Dynamic result-set handle to release.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_free(ocaml_orm_rs_t *rs);

/* ==========================================================================
 * 7. Arena-Backed Fluent SQL AST (`ocaml_orm_ast.c`)
 * ========================================================================== */

/**
 * @brief Creates a new `SELECT` AST query builder for `table_name`.
 * @param[in] table_name Source SQL table name (or `""` for CTE/subquery).
 * @param[in] alias Optional table alias (`""` if none).
 * @param[out] out_ast Receives AST handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_new_select(const char *table_name, const char *alias,
                         ocaml_orm_ast_t **out_ast);

/**
 * @brief Creates a new `INSERT INTO` AST query builder for `table_name`.
 * @param[in] table_name Target SQL table name.
 * @param[out] out_ast Receives AST handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_new_insert(const char *table_name, ocaml_orm_ast_t **out_ast);

/**
 * @brief Creates a new `UPDATE` AST query builder for `table_name`.
 * @param[in] table_name Target SQL table name.
 * @param[out] out_ast Receives AST handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_new_update(const char *table_name, ocaml_orm_ast_t **out_ast);

/**
 * @brief Creates a new `DELETE FROM` AST query builder for `table_name`.
 * @param[in] table_name Target SQL table name.
 * @param[out] out_ast Receives AST handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_new_delete(const char *table_name, ocaml_orm_ast_t **out_ast);

/**
 * @brief Creates an upsert (`ON CONFLICT` / `ON DUPLICATE KEY` / `MERGE INTO`)
 * AST builder for sealed `schema`.
 * @param[in] schema Sealed schema handle describing PK and columns.
 * @param[out] out_ast Receives AST handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_new_upsert(const ocaml_orm_schema_t *schema,
                         ocaml_orm_ast_t **out_ast);

/**
 * @brief Enables `SELECT DISTINCT` on `ast`.
 * @param[in] ast Active AST handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_set_distinct(ocaml_orm_ast_t *ast);

/**
 * @brief Sets or appends projection column(s) on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] col_expr Column identifier or comma-separated projection list.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_add_column(ocaml_orm_ast_t *ast, const char *col_expr);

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
                           const char *arg_expr, const char *alias);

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
                           const char *target_type, const char *alias);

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
                             const char *alias);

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
    const char *val_str, int is_string_lit);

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
                                const ocaml_orm_decimal_pod_t *dec);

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
                                const char *col, int64_t low, int64_t high);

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
                            int is_not);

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
                           const char *csv_values);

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
                           const ocaml_orm_ast_t *subquery, int is_not);

/**
 * @brief Adds a raw SQL `WHERE` predicate expression on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] is_or Non-zero to combine with `OR`, `0` for `AND`.
 * @param[in] raw_pred Raw SQL boolean expression.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_where_raw(ocaml_orm_ast_t *ast, int is_or, const char *raw_pred);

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
    const char *on_left, const char *on_right);

/**
 * @brief Sets the `GROUP BY` column list on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] cols_csv Comma-separated grouping column list.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_add_group_by(ocaml_orm_ast_t *ast, const char *cols_csv);

/**
 * @brief Sets the `HAVING` predicate expression on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] having_sql Raw SQL `HAVING` condition.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_set_having(ocaml_orm_ast_t *ast, const char *having_sql);

/**
 * @brief Appends an `ORDER BY column [ASC|DESC]` clause on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] col Sort column expression.
 * @param[in] is_desc Non-zero for `DESC`, `0` for `ASC`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_add_order_by(ocaml_orm_ast_t *ast, const char *col, int is_desc);

/**
 * @brief Sets `LIMIT` and/or `OFFSET` (`< 0` leaves unset) on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] limit_rows Maximum rows (`>= 0` to apply, `< 0` to skip).
 * @param[in] offset_rows Offset rows (`>= 0` to apply, `< 0` to skip).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_set_limit_offset(ocaml_orm_ast_t *ast, int64_t limit_rows,
                               int64_t offset_rows);

/**
 * @brief Prepends a `WITH alias AS (cte_query)` Common Table Expression on
 * `ast`.
 * @param[in] ast Active outer AST handle.
 * @param[in] alias CTE identifier.
 * @param[in] cte_query CTE query AST handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_ast_add_cte(
    ocaml_orm_ast_t *ast, const char *alias, const ocaml_orm_ast_t *cte_query);

/**
 * @brief Appends a `UNION` or `UNION ALL` branch query on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] other_query Branch AST query handle.
 * @param[in] is_all Non-zero for `UNION ALL`, `0` for `UNION`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_ast_add_union(
    ocaml_orm_ast_t *ast, const ocaml_orm_ast_t *other_query, int is_all);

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
                     int is_string_lit);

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
                             const ocaml_orm_decimal_pod_t *dec);

/**
 * @brief Enables row-level locking (`FOR UPDATE` / `FOR FETCH ONLY`) on `ast`.
 * @param[in] ast Active `SELECT` AST handle.
 * @param[in] read_only Non-zero for `FOR FETCH ONLY`, `0` for `FOR UPDATE`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_set_for_update(ocaml_orm_ast_t *ast, int read_only);

/**
 * @brief Sets an IBM Db2 query-level isolation clause (`WITH
 * UR`/`CS`/`RS`/`RR`) on `ast`.
 * @param[in] ast Active AST handle.
 * @param[in] iso Db2 isolation level.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_set_db2_isolation(ocaml_orm_ast_t *ast,
                                ocaml_orm_isolation_t iso);

/**
 * @brief Appends a `RETURNING` (or Db2 `SELECT ... FROM FINAL TABLE`) clause on
 * `ast`.
 * @param[in] ast Active DML AST handle.
 * @param[in] cols_csv Comma-separated returning columns (or `"*"`).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_add_returning(ocaml_orm_ast_t *ast, const char *cols_csv);

/**
 * @brief Renders `ast` into a dialect-specific SQL string (inlining bound
 * literals safely or emitting dialect SQL).
 * @param[in] ast Active AST handle.
 * @param[in] dialect Target SQL dialect.
 * @param[out] out_sql Receives heap-allocated SQL string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_ast_to_sql(
    ocaml_orm_ast_t *ast, ocaml_orm_dialect_t dialect, char **out_sql);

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
    ocaml_orm_db_t *db, ocaml_orm_ast_t *ast, ocaml_orm_rs_t **out_rs);

/**
 * @brief Releases an AST query handle and its arena memory.
 * @param[in] ast AST handle to free.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ast_free(ocaml_orm_ast_t *ast);

/* ==========================================================================
 * 8. 38-Digit Decimal, COMP-3, Zoned, EBCDIC & Copybook
 * (`ocaml_orm_mainframe.c`)
 * ========================================================================== */

/**
 * @brief Parses an ASCII base-10 or scientific string into a 38-digit POD
 * decimal.
 * @param[in] str NUL-terminated decimal string.
 * @param[out] out_dec Receives parsed POD decimal.
 * @return OCAML_ORM_OK on success, or decimal syntax/overflow error.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_dec_from_str(const char *str, ocaml_orm_decimal_pod_t *out_dec);

/**
 * @brief Formats a POD decimal into its canonical base-10 string.
 * @param[in] dec Source POD decimal.
 * @param[out] out_str Receives heap-allocated canonical string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_dec_to_str(const ocaml_orm_decimal_pod_t *dec, char **out_str);

/**
 * @brief Converts a signed 64-bit integer into a scale-0 POD decimal.
 * @param[in] val Signed 64-bit integer.
 * @param[out] out_dec Receives POD decimal.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_dec_from_i64(int64_t val, ocaml_orm_decimal_pod_t *out_dec);

/**
 * @brief Converts a POD decimal to a signed 64-bit integer under `mode`.
 * @param[in] dec Source POD decimal.
 * @param[in] mode Rounding mode for fractional digits.
 * @param[out] out_val Receives rounded 64-bit integer.
 * @return OCAML_ORM_OK on success, or overflow/inexact error.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_dec_to_i64(const ocaml_orm_decimal_pod_t *dec,
                     ocaml_orm_round_mode_t mode, int64_t *out_val);

/**
 * @brief Computes exact fixed-point sum `a + b`.
 * @param[in] a Left addend.
 * @param[in] b Right addend.
 * @param[out] out_res Receives `a + b`.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_DECIMAL_OVERFLOW`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_dec_add(
    const ocaml_orm_decimal_pod_t *a, const ocaml_orm_decimal_pod_t *b,
    ocaml_orm_decimal_pod_t *out_res);

/**
 * @brief Computes exact fixed-point difference `a - b`.
 * @param[in] a Minuend.
 * @param[in] b Subtrahend.
 * @param[out] out_res Receives `a - b`.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_DECIMAL_OVERFLOW`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_dec_sub(
    const ocaml_orm_decimal_pod_t *a, const ocaml_orm_decimal_pod_t *b,
    ocaml_orm_decimal_pod_t *out_res);

/**
 * @brief Computes fixed-point product `a * b` bounded to `max_scale`.
 * @param[in] a Multiplicand.
 * @param[in] b Multiplier.
 * @param[in] max_scale Maximum retained fractional scale (`0..38`).
 * @param[in] mode Rounding mode when scale is reduced.
 * @param[out] out_res Receives product.
 * @return OCAML_ORM_OK on success, or overflow/inexact error.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_dec_mul(
    const ocaml_orm_decimal_pod_t *a, const ocaml_orm_decimal_pod_t *b,
    int32_t max_scale, ocaml_orm_round_mode_t mode,
    ocaml_orm_decimal_pod_t *out_res);

/**
 * @brief Computes fixed-point quotient `a / b` rounded to `result_scale`.
 * @param[in] a Dividend.
 * @param[in] b Divisor.
 * @param[in] result_scale Target fractional scale (`0..38`).
 * @param[in] mode Rounding mode applied to remainder.
 * @param[out] out_res Receives quotient.
 * @return OCAML_ORM_OK on success, or overflow/div-by-zero/inexact error.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_dec_div(
    const ocaml_orm_decimal_pod_t *a, const ocaml_orm_decimal_pod_t *b,
    int32_t result_scale, ocaml_orm_round_mode_t mode,
    ocaml_orm_decimal_pod_t *out_res);

/**
 * @brief Numerically compares two POD decimals (`-1`, `0`, or `1`).
 * @param[in] a Left decimal.
 * @param[in] b Right decimal.
 * @param[out] out_cmp Receives `-1`, `0`, or `1`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_dec_cmp(const ocaml_orm_decimal_pod_t *a,
                  const ocaml_orm_decimal_pod_t *b, int32_t *out_cmp);

/**
 * @brief Rescales `dec` to `(precision, scale)` using `mode`.
 * @param[in] dec Source POD decimal.
 * @param[in] precision Maximum total digits (`1..38`).
 * @param[in] scale Target fractional digits (`0..precision`).
 * @param[in] mode Rounding mode.
 * @param[out] out_res Receives rescaled POD decimal.
 * @return OCAML_ORM_OK on success, or overflow/inexact/validation error.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_dec_rescale(
    const ocaml_orm_decimal_pod_t *dec, int32_t precision, int32_t scale,
    ocaml_orm_round_mode_t mode, ocaml_orm_decimal_pod_t *out_res);

/**
 * @brief Packs a POD decimal into COBOL `COMP-3` (`PACKED-DECIMAL`) bytes.
 * @param[in] dec Source POD decimal.
 * @param[in] int_digits Integer `PIC 9` digit count (`0..38`).
 * @param[in] frac_digits Fractional `PIC V9` digit count (`0..38`).
 * @param[in] is_signed Non-zero for signed `PIC S9`.
 * @param[out] out_buf Receives heap-allocated `COMP-3` bytes.
 * @param[out] out_len Receives byte count.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_dec_to_comp3(
    const ocaml_orm_decimal_pod_t *dec, int32_t int_digits, int32_t frac_digits,
    int is_signed, uint8_t **out_buf, size_t *out_len);

/**
 * @brief Unpacks COBOL `COMP-3` (`PACKED-DECIMAL`) bytes into a POD decimal.
 * @param[in] buf Source `COMP-3` byte buffer.
 * @param[in] len Byte length of `buf`.
 * @param[in] frac_digits Implied fractional digits (`0..38`).
 * @param[out] out_dec Receives unpacked POD decimal.
 * @return OCAML_ORM_OK on success, or syntax/overflow error.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_dec_from_comp3(const uint8_t *buf, size_t len, int32_t frac_digits,
                         ocaml_orm_decimal_pod_t *out_dec);

/**
 * @brief Packs a POD decimal into COBOL Zoned Decimal (`USAGE DISPLAY`) bytes.
 * @param[in] dec Source POD decimal.
 * @param[in] int_digits Integer `PIC 9` digit count (`0..38`).
 * @param[in] frac_digits Fractional `PIC V9` digit count (`0..38`).
 * @param[in] is_signed Non-zero for signed `PIC S9`.
 * @param[in] sign_leading Non-zero if `SIGN IS LEADING`.
 * @param[in] sign_separate Non-zero if `SEPARATE CHARACTER`.
 * @param[in] use_ebcdic Non-zero for EBCDIC zone nybbles, `0` for ASCII.
 * @param[out] out_buf Receives heap-allocated zoned-decimal bytes.
 * @param[out] out_len Receives byte count.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_dec_to_zoned(
    const ocaml_orm_decimal_pod_t *dec, int32_t int_digits, int32_t frac_digits,
    int is_signed, int sign_leading, int sign_separate, int use_ebcdic,
    uint8_t **out_buf, size_t *out_len);

/**
 * @brief Unpacks COBOL Zoned Decimal (`USAGE DISPLAY`) bytes into a POD
 * decimal.
 * @param[in] buf Source zoned-decimal byte buffer.
 * @param[in] len Byte length of `buf`.
 * @param[in] frac_digits Implied fractional digits (`0..38`).
 * @param[in] is_signed Non-zero if signed `PIC S9`.
 * @param[in] sign_leading Non-zero if `SIGN IS LEADING`.
 * @param[in] sign_separate Non-zero if `SEPARATE CHARACTER`.
 * @param[in] use_ebcdic Non-zero for EBCDIC zone nybbles, `0` for ASCII.
 * @param[out] out_dec Receives unpacked POD decimal.
 * @return OCAML_ORM_OK on success, or syntax/overflow error.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_dec_from_zoned(const uint8_t *buf, size_t len, int32_t frac_digits,
                         int is_signed, int sign_leading, int sign_separate,
                         int use_ebcdic, ocaml_orm_decimal_pod_t *out_dec);

/**
 * @brief Encodes a 64-bit integer into a 2-, 4-, or 8-byte COBOL `COMP` /
 * `COMP-5` buffer.
 * @param[in] val Signed 64-bit integer.
 * @param[in] byte_width Target width (`2`, `4`, or `8`).
 * @param[in] big_endian Non-zero for big-endian mainframe `COMP`, `0` for
 * `COMP-5`.
 * @param[out] out_buf Receives heap-allocated binary buffer.
 * @param[out] out_len Receives byte count (`byte_width`).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_i64_to_comp(int64_t val, size_t byte_width, int big_endian,
                      uint8_t **out_buf, size_t *out_len);

/**
 * @brief Decodes a 2-, 4-, or 8-byte COBOL `COMP` / `COMP-5` buffer into
 * `int64_t`.
 * @param[in] buf Source binary buffer.
 * @param[in] byte_width Width in bytes (`2`, `4`, or `8`).
 * @param[in] is_signed Non-zero for two's-complement signed, `0` for unsigned.
 * @param[in] big_endian Non-zero for big-endian `COMP`, `0` for `COMP-5`.
 * @param[out] out_val Receives decoded 64-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_i64_from_comp(const uint8_t *buf, size_t byte_width, int is_signed,
                        int big_endian, int64_t *out_val);

/**
 * @brief Transcodes single-byte EBCDIC/ASCII bytes into a NUL-terminated UTF-8
 * string.
 * @param[in] cp Source character codepage.
 * @param[in] src Source byte buffer.
 * @param[in] len Byte length of `src`.
 * @param[out] out_utf8 Receives heap-allocated UTF-8 string.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_CODEPAGE`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_ebcdic_to_utf8(ocaml_orm_codepage_t cp, const uint8_t *src,
                         size_t len, char **out_utf8);

/**
 * @brief Transcodes a UTF-8 string into single-byte EBCDIC/ASCII bytes.
 * @param[in] cp Target character codepage.
 * @param[in] utf8 Source UTF-8 string.
 * @param[in] len Byte length of `utf8`.
 * @param[out] out_buf Receives heap-allocated encoded bytes.
 * @param[out] out_len Receives encoded byte count.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_CODEPAGE`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_utf8_to_ebcdic(ocaml_orm_codepage_t cp, const char *utf8, size_t len,
                         uint8_t **out_buf, size_t *out_len);

/**
 * @brief Formats a UTF-8 string into a fixed-width space-padded COBOL `PIC X`
 * byte field (`0x40` pad in EBCDIC, `0x20` in ASCII/UTF-8).
 * @param[in] utf8 Source NUL-terminated UTF-8 string.
 * @param[in] width Fixed target byte width (`>= 1`).
 * @param[in] cp Target character codepage.
 * @param[in] allow_truncate Non-zero to truncate excess characters.
 * @param[in] justify_right Non-zero for `JUSTIFIED RIGHT` leading spaces.
 * @param[out] out_buf Receives heap-allocated fixed-width byte buffer.
 * @param[out] out_len Receives byte count (`width`).
 * @return OCAML_ORM_OK on success, or truncation/codepage error.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_format_alpha(
    const char *utf8, size_t width, ocaml_orm_codepage_t cp, int allow_truncate,
    int justify_right, uint8_t **out_buf, size_t *out_len);

/**
 * @brief Extracts a fixed-width COBOL `PIC X` byte field into a UTF-8 string.
 * @param[in] raw_buf Source fixed-width byte buffer.
 * @param[in] width Byte width of `raw_buf`.
 * @param[in] cp Source character codepage.
 * @param[in] trim_spaces Non-zero to strip trailing codepage spaces.
 * @param[out] out_utf8 Receives heap-allocated UTF-8 string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_extract_alpha(
    const uint8_t *raw_buf, size_t width, ocaml_orm_codepage_t cp,
    int trim_spaces, char **out_utf8);

/**
 * @brief Encodes UTF-8 text into UTF-16LE or UTF-16BE (`GRAPHIC` CCSID 1200)
 * bytes.
 * @param[in] utf8 Source UTF-8 text.
 * @param[in] len Byte length of `utf8`.
 * @param[in] big_endian Non-zero for UTF-16BE, `0` for UTF-16LE.
 * @param[out] out_buf Receives heap-allocated UTF-16 bytes (`2 * units`).
 * @param[out] out_len Receives byte count.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_CODEPAGE`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_utf8_to_utf16(const char *utf8, size_t len, int big_endian,
                        uint8_t **out_buf, size_t *out_len);

/**
 * @brief Decodes UTF-16LE or UTF-16BE (`GRAPHIC` CCSID 1200) bytes into UTF-8.
 * @param[in] raw_u16 Source UTF-16 byte buffer (even byte length).
 * @param[in] byte_len Byte length of `raw_u16`.
 * @param[in] big_endian Non-zero for UTF-16BE, `0` for UTF-16LE.
 * @param[out] out_utf8 Receives heap-allocated UTF-8 string.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_CODEPAGE`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_utf16_to_utf8(
    const uint8_t *raw_u16, size_t byte_len, int big_endian, char **out_utf8);

/**
 * @brief Parses a COBOL Copybook (`.cpy`) file from disk.
 * @blocking
 * @param[in] path Path to `.cpy` file.
 * @param[in] fmt Column layout format (`AUTO`, `FIXED`, `FREE`).
 * @param[out] out_cpy Receives parsed Copybook handle (with synthesized ORM
 * metadata).
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_COPYBOOK_SYNTAX` / I/O
 * error.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_parse_file(const char *path, ocaml_orm_cpy_format_t fmt,
                         ocaml_orm_copybook_t **out_cpy);

/**
 * @brief Parses a COBOL Copybook (`.cpy` / `DCLGEN`) source string.
 * @param[in] src NUL-terminated Copybook source text.
 * @param[in] fmt Column layout format (`AUTO`, `FIXED`, `FREE`).
 * @param[out] out_cpy Receives parsed Copybook handle.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_COPYBOOK_SYNTAX`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_parse_str(const char *src, ocaml_orm_cpy_format_t fmt,
                        ocaml_orm_copybook_t **out_cpy);

/**
 * @brief Retrieves summary metadata for `cpy`.
 * @param[in] cpy Parsed Copybook handle.
 * @param[out] out_info Receives `ocaml_orm_cpy_info_t` POD summary.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_cpy_get_info(
    const ocaml_orm_copybook_t *cpy, ocaml_orm_cpy_info_t *out_info);

/**
 * @brief Retrieves metadata for 0-based flattened elementary field `field_idx`
 * in `cpy`.
 * @param[in] cpy Parsed Copybook handle.
 * @param[in] field_idx 0-based elementary field index.
 * @param[out] out_field Receives `ocaml_orm_col_info_t` POD descriptor.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_OUT_OF_RANGE`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_get_field_info(const ocaml_orm_copybook_t *cpy, size_t field_idx,
                             ocaml_orm_col_info_t *out_field);

/**
 * @brief Emits dialect-specific SQL `CREATE TABLE` DDL (including level-`88`
 * `CHECK` constraints) from `cpy`.
 * @param[in] cpy Parsed Copybook handle.
 * @param[in] dialect Target SQL DDL dialect.
 * @param[out] out_sql Receives heap-allocated SQL DDL string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_emit_ddl(const ocaml_orm_copybook_t *cpy,
                       ocaml_orm_dialect_t dialect, char **out_sql);

/**
 * @brief Generates a COBOL Copybook (`.cpy` or Db2 `DCLGEN`) from SQL `CREATE
 * TABLE` DDL.
 * @param[in] sql_ddl NUL-terminated SQL DDL text.
 * @param[in] fmt Target COBOL column format (`FIXED` or `FREE`).
 * @param[in] emit_dclgen Non-zero to emit IBM Db2 `DCLGEN` wrapper structures.
 * @param[out] out_cpy_src Receives heap-allocated `.cpy` source text.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_sql_to_cpy(const char *sql_ddl, ocaml_orm_cpy_format_t fmt,
                     int emit_dclgen, char **out_cpy_src);

/**
 * @brief Validates a JSON field-map record against all level-`88` condition
 * domains on `cpy`.
 * @param[in] cpy Parsed Copybook handle.
 * @param[in] json_row JSON object representing field values.
 * @return OCAML_ORM_OK when all level-`88` constraints hold, or
 * `OCAML_ORM_ERROR_VALIDATION`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_validate_88(const ocaml_orm_copybook_t *cpy,
                          const char *json_row);

/**
 * @brief Packs a JSON field-map record into a binary mainframe COBOL wire
 * buffer (`COMP-3`, `COMP`, Zoned, `EBCDIC`, `GRAPHIC`).
 * @param[in] cpy Parsed Copybook handle.
 * @param[in] json_row JSON object mapping field names to values.
 * @param[in] cp Target wire character codepage.
 * @param[in] big_endian Non-zero for mainframe big-endian `COMP` / `GRAPHIC`.
 * @param[out] out_wire Receives heap-allocated binary wire record.
 * @param[out] out_len Receives packed byte length.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_pack_wire(const ocaml_orm_copybook_t *cpy, const char *json_row,
                        ocaml_orm_codepage_t cp, int big_endian,
                        uint8_t **out_wire, size_t *out_len);

/**
 * @brief Unpacks a binary mainframe COBOL wire buffer into a JSON field-map
 * object.
 * @param[in] cpy Parsed Copybook handle.
 * @param[in] wire Source raw COBOL wire record bytes.
 * @param[in] wire_len Byte length of `wire`.
 * @param[in] cp Source wire character codepage.
 * @param[in] big_endian Non-zero for mainframe big-endian `COMP` / `GRAPHIC`.
 * @param[out] out_json Receives heap-allocated JSON object string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_unpack_wire(const ocaml_orm_copybook_t *cpy, const uint8_t *wire,
                          size_t wire_len, ocaml_orm_codepage_t cp,
                          int big_endian, char **out_json);

/**
 * @brief Creates the SQL table corresponding to `cpy` on `db`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] cpy Parsed Copybook handle.
 * @param[in] dialect Target SQL DDL dialect.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_crud_create_table(ocaml_orm_db_t *db,
                                const ocaml_orm_copybook_t *cpy,
                                ocaml_orm_dialect_t dialect);

/**
 * @brief Unpacks a binary COBOL wire record, validates level-`88` domains, and
 * inserts it into `db`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] cpy Parsed Copybook handle.
 * @param[in] wire Binary COBOL wire record bytes.
 * @param[in] wire_len Byte length of `wire`.
 * @param[in] cp Wire character codepage.
 * @param[in] big_endian Non-zero for big-endian `COMP` / `GRAPHIC`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_crud_insert(ocaml_orm_db_t *db, const ocaml_orm_copybook_t *cpy,
                          const uint8_t *wire, size_t wire_len,
                          ocaml_orm_codepage_t cp, int big_endian);

/**
 * @brief Unpacks a binary COBOL wire record and upserts it into `db`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] cpy Parsed Copybook handle.
 * @param[in] wire Binary COBOL wire record bytes.
 * @param[in] wire_len Byte length of `wire`.
 * @param[in] cp Wire character codepage.
 * @param[in] big_endian Non-zero for big-endian `COMP` / `GRAPHIC`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_crud_upsert(ocaml_orm_db_t *db, const ocaml_orm_copybook_t *cpy,
                          const uint8_t *wire, size_t wire_len,
                          ocaml_orm_codepage_t cp, int big_endian);

/**
 * @brief Fetches a SQL row by 32-bit integer PK and packs it directly into a
 * binary COBOL wire record.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] cpy Parsed Copybook handle.
 * @param[in] pk 32-bit integer primary key.
 * @param[in] cp Target wire character codepage.
 * @param[in] big_endian Non-zero for big-endian `COMP` / `GRAPHIC`.
 * @param[out] out_wire Receives heap-allocated COBOL wire bytes.
 * @param[out] out_len Receives wire byte length.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_NOT_FOUND`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_crud_find_i32(ocaml_orm_db_t *db, const ocaml_orm_copybook_t *cpy,
                            int32_t pk, ocaml_orm_codepage_t cp, int big_endian,
                            uint8_t **out_wire, size_t *out_len);

/**
 * @brief Fetches a SQL row by string PK and packs it directly into a binary
 * COBOL wire record.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] cpy Parsed Copybook handle.
 * @param[in] pk String primary key.
 * @param[in] cp Target wire character codepage.
 * @param[in] big_endian Non-zero for big-endian `COMP` / `GRAPHIC`.
 * @param[out] out_wire Receives heap-allocated COBOL wire bytes.
 * @param[out] out_len Receives wire byte length.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_NOT_FOUND`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_crud_find_str(ocaml_orm_db_t *db, const ocaml_orm_copybook_t *cpy,
                            const char *pk, ocaml_orm_codepage_t cp,
                            int big_endian, uint8_t **out_wire,
                            size_t *out_len);

/**
 * @brief Unpacks a binary COBOL wire record and updates the matching SQL row on
 * `db`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] cpy Parsed Copybook handle.
 * @param[in] wire Binary COBOL wire record bytes.
 * @param[in] wire_len Byte length of `wire`.
 * @param[in] cp Wire character codepage.
 * @param[in] big_endian Non-zero for big-endian `COMP` / `GRAPHIC`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_crud_update(ocaml_orm_db_t *db, const ocaml_orm_copybook_t *cpy,
                          const uint8_t *wire, size_t wire_len,
                          ocaml_orm_codepage_t cp, int big_endian);

/**
 * @brief Deletes a SQL row by 32-bit integer PK using `cpy`'s table metadata.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] cpy Parsed Copybook handle.
 * @param[in] pk 32-bit integer primary key.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_crud_delete_i32(ocaml_orm_db_t *db,
                              const ocaml_orm_copybook_t *cpy, int32_t pk);

/**
 * @brief Releases a parsed COBOL Copybook handle and its synthesized metadata.
 * @param[in] cpy Copybook handle to release.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_free(ocaml_orm_copybook_t *cpy);

/* ==========================================================================
 * 9. Migrations, Schema Diff, SQL DDL Introspection, Sharding, UUID & Db2/ODBC
 *    (`ocaml_orm_migrations.c`)
 * ========================================================================== */

/**
 * @brief Initializes a migration runner scanning SQL migration scripts in
 * `dir_path` and ensuring the tracking table exists on `db`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] dir_path Filesystem directory containing migration SQL files.
 * @param[out] out_mig Receives migration runner handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_mig_init(
    ocaml_orm_db_t *db, const char *dir_path, ocaml_orm_migration_t **out_mig);

/**
 * @brief Applies pending UP migrations from `mig`'s directory.
 * @blocking
 * @param[in] mig Active migration runner handle.
 * @param[in] dry_run Non-zero to validate/log without mutating `db`.
 * @param[out] out_applied Receives count of newly applied migrations.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_mig_up(ocaml_orm_migration_t *mig, int dry_run, int32_t *out_applied);

/**
 * @brief Rolls back the last `steps` applied migrations using DOWN scripts.
 * @blocking
 * @param[in] mig Active migration runner handle.
 * @param[in] steps Number of migrations to roll back (`>= 1`).
 * @param[in] dry_run Non-zero to validate without mutating `db`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_mig_down(ocaml_orm_migration_t *mig, size_t steps, int dry_run);

/**
 * @brief Verifies SHA-256 checksums of all applied migrations against on-disk
 * files in `mig`'s directory.
 * @blocking
 * @param[in] mig Active migration runner handle.
 * @param[out] out_valid Receives non-zero if all checksums match, `0` if
 * tampered/missing.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_VALIDATION` on tamper.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_mig_verify(ocaml_orm_migration_t *mig, int *out_valid);

/**
 * @brief Queries the latest applied migration version string and total applied
 * count.
 * @blocking
 * @param[in] mig Active migration runner handle.
 * @param[out] out_version Receives heap-allocated version string (`""` if
 * none).
 * @param[out] out_applied_count Receives number of applied migrations.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_mig_version(
    ocaml_orm_migration_t *mig, char **out_version, int32_t *out_applied_count);

/**
 * @brief Releases a migration runner handle.
 * @param[in] mig Migration runner handle to free.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_mig_free(ocaml_orm_migration_t *mig);

/**
 * @brief Introspects live columns of `table_name` on `db` into a dynamic result
 * set.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] table_name Target SQL table name to inspect.
 * @param[out] out_rs Receives dynamic result-set describing columns.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_inspect_table(
    ocaml_orm_db_t *db, const char *table_name, ocaml_orm_rs_t **out_rs);

/**
 * @brief Parses SQL `CREATE TABLE` DDL statements using `c-orm`'s SQL parser
 * and returns a structured JSON array describing tables, columns, types, PKs,
 * nullability, precision/scale, and foreign keys (for `Codegen.sql_to_ocaml`).
 * @param[in] sql_ddl NUL-terminated SQL DDL text.
 * @param[out] out_json Receives heap-allocated JSON metadata string.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_PARSE`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_sql_parse_ddl_json(const char *sql_ddl, char **out_json);

/**
 * @brief Computes UP and DOWN SQL migration scripts between `old_schema` and
 * `new_schema` via `cdd_c_meta_diff_to_sql`.
 * @param[in] old_schema Sealed baseline schema handle.
 * @param[in] new_schema Sealed target schema handle.
 * @param[in] dialect Target SQL DDL dialect.
 * @param[out] out_up_sql Receives heap-allocated UP SQL script.
 * @param[out] out_down_sql Receives heap-allocated DOWN SQL script.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_diff_sql(const ocaml_orm_schema_t *old_schema,
                          const ocaml_orm_schema_t *new_schema,
                          ocaml_orm_dialect_t dialect, char **out_up_sql,
                          char **out_down_sql);

/**
 * @brief Emits a `CREATE [UNIQUE] INDEX` SQL statement.
 * @param[in] table_name Target table name.
 * @param[in] index_name Index identifier.
 * @param[in] column_name Indexed column name.
 * @param[in] is_unique Non-zero for `UNIQUE INDEX`.
 * @param[out] out_sql Receives heap-allocated SQL string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_emit_create_index_sql(const char *table_name, const char *index_name,
                                const char *column_name, int is_unique,
                                char **out_sql);

/**
 * @brief Emits a `DROP INDEX` SQL statement.
 * @param[in] index_name Index identifier.
 * @param[out] out_sql Receives heap-allocated SQL string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_emit_drop_index_sql(const char *index_name, char **out_sql);

/**
 * @brief Creates a hash-routed database shard manager with `num_shards` slots.
 * @param[in] num_shards Total shard slots (`>= 1`).
 * @param[out] out_shard Receives shard manager handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_shard_create(size_t num_shards, ocaml_orm_shard_t **out_shard);

/**
 * @brief Binds database connection `node_db` to 0-based `shard_idx`.
 * @param[in] shard Active shard manager handle.
 * @param[in] shard_idx 0-based shard slot (`0 .. num_shards - 1`).
 * @param[in] node_db Live database connection handle for that shard.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_shard_add_node(ocaml_orm_shard_t *shard, size_t shard_idx,
                         ocaml_orm_db_t *node_db);

/**
 * @brief Computes deterministic shard slot index for a 64-bit integer key.
 * @param[in] shard Active shard manager handle.
 * @param[in] key_i64 Signed 64-bit routing key.
 * @param[out] out_shard_idx Receives selected 0-based shard index.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_shard_route_i64(ocaml_orm_shard_t *shard, int64_t key_i64,
                          size_t *out_shard_idx);

/**
 * @brief Computes deterministic shard slot index for a string routing key via
 * `c_orm_shard_route_hash`.
 * @param[in] shard Active shard manager handle.
 * @param[in] key_str NUL-terminated routing key.
 * @param[out] out_shard_idx Receives selected 0-based shard index.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_shard_route_str(ocaml_orm_shard_t *shard, const char *key_str,
                          size_t *out_shard_idx);

/**
 * @brief Executes `sql` across all configured shards and merges all returned
 * rows into a single dynamic result set.
 * @blocking
 * @param[in] shard Active shard manager handle.
 * @param[in] sql SELECT query to scatter-gather across shards.
 * @param[out] out_rs Receives merged dynamic result-set handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_shard_scatter_gather_sql(ocaml_orm_shard_t *shard, const char *sql,
                                   ocaml_orm_rs_t **out_rs);

/**
 * @brief Releases a shard manager handle (without closing caller-owned node
 * connections).
 * @param[in] shard Shard manager handle to free.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_shard_free(ocaml_orm_shard_t *shard);

/**
 * @brief Generates a cryptographically random RFC 4122 UUID v4 string.
 * @param[out] out_uuid Receives heap-allocated 36-character UUID v4 string.
 * @return OCAML_ORM_OK on success, or CSPRNG error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_uuid_v4(char **out_uuid);

/**
 * @brief Retrieves the 5-character ANSI SQLSTATE on an ODBC or Db2 connection
 * (`"00000"` when none or non-ODBC).
 * @param[in] db Active database connection handle.
 * @param[out] out_sqlstate Receives heap-allocated 5-char SQLSTATE string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_odbc_get_sqlstate(ocaml_orm_db_t *db, char **out_sqlstate);

/**
 * @brief Sets the transaction isolation level on an ODBC connection.
 * @blocking
 * @param[in] db Active ODBC/Db2 connection handle.
 * @param[in] iso Desired transaction isolation level.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_odbc_set_isolation(ocaml_orm_db_t *db, ocaml_orm_isolation_t iso);

/**
 * @brief Configures IBM Db2 Workload Manager (WLM) client registers.
 * @blocking
 * @param[in] db Active Db2 connection handle.
 * @param[in] userid `CLIENT USERID` register (or `""`).
 * @param[in] wrkstn `CLIENT WRKSTNNAME` register (or `""`).
 * @param[in] applname `CLIENT APPLNAME` register (or `""`).
 * @param[in] acctstr `CLIENT ACCTNG` register (or `""`).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_db2_set_client_info(ocaml_orm_db_t *db, const char *userid,
                              const char *wrkstn, const char *applname,
                              const char *acctstr);

/**
 * @brief Sets `CURRENT SCHEMA` on an IBM Db2 connection.
 * @blocking
 * @param[in] db Active Db2 connection handle.
 * @param[in] schema_name Target schema identifier.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_db2_set_schema(ocaml_orm_db_t *db, const char *schema_name);

/**
 * @brief Sets the IBM Db2 isolation level (`UR`, `CS`, `RS`, `RR`) on `db`.
 * @blocking
 * @param[in] db Active Db2 connection handle.
 * @param[in] iso Desired Db2 isolation level.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_db2_set_isolation(ocaml_orm_db_t *db, ocaml_orm_isolation_t iso);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* OCAML_ORM_FFI_H */
