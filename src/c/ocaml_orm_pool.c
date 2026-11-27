/**
 * @file ocaml_orm_pool.c
 * @module ocaml_orm_pool
 * @brief Thread- and OCaml 5 Multicore `Domain`-safe connection pool wrapper.
 */

/* clang-format off */
#include "ocaml_orm_internal.h"
#include <string.h>
/* clang-format on */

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
                      int32_t timeout_ms, ocaml_orm_pool_t **out_pool) {
  ocaml_orm_pool_t *p = NULL;
  c_orm_pool_t *raw = NULL;
  ocaml_orm_error_t rc;
  c_orm_error_t crc;

  if (!url || !out_pool) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_pool = NULL;
  if (url[0] == '\0' || min_conns < 0 || max_conns < 1 ||
      min_conns > max_conns || timeout_ms < 0) {
    return OCAML_ORM_ERROR_VALIDATION;
  }

  rc = ocaml_orm_calloc(1u, sizeof(ocaml_orm_pool_t), (void **)&p);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }

  crc = c_orm_pool_init(url, (int)min_conns, (int)max_conns, (int)timeout_ms,
                        &raw);
  if (crc != C_ORM_OK) {
    (void)ocaml_orm_free_ptr(p);
    return ocaml_orm_map_err(crc);
  }

  p->raw = raw;
  p->max_conns = max_conns;
  p->is_open = 1;
  *out_pool = p;
  return OCAML_ORM_OK;
}

/**
 * @brief Acquires an exclusive connection handle from `pool`.
 * @blocking
 * @param[in] pool Active connection pool handle.
 * @param[out] out_db Receives borrowed database connection handle.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_TIMEOUT` on exhaustion.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_pool_acquire(ocaml_orm_pool_t *pool, ocaml_orm_db_t **out_db) {
  ocaml_orm_db_t *wrap = NULL;
  c_orm_db_t *raw_db = NULL;
  ocaml_orm_error_t rc;
  c_orm_error_t crc;

  if (!pool) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!pool->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!out_db) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_db = NULL;

  rc = ocaml_orm_calloc(1u, sizeof(ocaml_orm_db_t), (void **)&wrap);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }

  crc = c_orm_pool_acquire(pool->raw, &raw_db);
  if (crc != C_ORM_OK) {
    (void)ocaml_orm_free_ptr(wrap);
    return ocaml_orm_map_err(crc);
  }

  wrap->raw = raw_db;
  wrap->imap = NULL;
  wrap->tz_name_buf[0] = '\0';
  wrap->is_open = 1;
  wrap->is_pooled = 1;
  *out_db = wrap;
  return OCAML_ORM_OK;
}

/**
 * @brief Returns a previously acquired connection handle back to `pool`.
 * @blocking
 * @param[in] pool Active connection pool handle.
 * @param[in] db Borrowed connection handle to release.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_pool_release(ocaml_orm_pool_t *pool, ocaml_orm_db_t *db) {
  c_orm_db_t *raw_db;
  c_orm_error_t crc;

  if (!pool || !db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!pool->is_open || !db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!db->is_pooled) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  raw_db = db->raw;
  db->raw = NULL;
  db->is_open = 0;
  db->is_pooled = 2;
  crc = c_orm_pool_release(pool->raw, raw_db);
  return ocaml_orm_map_err(crc);
}

/**
 * @brief Captures live pool telemetry statistics.
 * @param[in] pool Active connection pool handle.
 * @param[out] out_stats Receives telemetry snapshot POD struct.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_pool_telemetry(ocaml_orm_pool_t *pool,
                         ocaml_orm_pool_stats_t *out_stats) {
  c_orm_pool_telemetry_t tel;

  if (!pool) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!pool->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!out_stats) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  memset(&tel, 0, sizeof(tel));
  (void)c_orm_pool_get_telemetry(pool->raw, &tel);
  out_stats->active_conns = (uint32_t)tel.active_connections;
  out_stats->idle_conns = (uint32_t)tel.idle_connections;
  out_stats->max_conns = (uint32_t)pool->max_conns;
  out_stats->total_wait_ms = (int64_t)tel.average_wait_time_ms;
  out_stats->slow_query_count = (int64_t)tel.slow_queries_logged;
  return OCAML_ORM_OK;
}

/**
 * @brief Destroys a connection pool and closes all idle connections.
 * @blocking
 * @param[in] pool Connection pool handle to destroy.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_pool_destroy(ocaml_orm_pool_t *pool) {
  c_orm_error_t crc = C_ORM_OK;
  if (!pool) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (pool->is_open) {
    crc = c_orm_pool_destroy(pool->raw);
  }
  pool->raw = NULL;
  pool->is_open = 0;
  (void)ocaml_orm_free_ptr(pool);
  return ocaml_orm_map_err(crc);
}
