/**
 * @file ocaml_orm_stmt.c
 * @module ocaml_orm_stmt
 * @brief Prepared and LRU-cached SQL statements, positional parameter binders,
 * and typed column readers (including zero-copy `Bigarray` BLOBs and 38-digit
 * decimals).
 */

/* clang-format off */
#include "ocaml_orm_internal.h"
#include <string.h>
/* clang-format on */

/**
 * @brief Validates an active statement handle and parent vtable.
 * @param[in] stmt Statement handle.
 * @return OCAML_ORM_OK when open and valid, or error code.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
stmt_check_open(const ocaml_orm_stmt_t *stmt) {
  if (!stmt) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!stmt->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Prepares a parameterized SQL statement on `db`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] sql Parameterized SQL query string.
 * @param[out] out_stmt Receives prepared statement handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_stmt_prepare(
    ocaml_orm_db_t *db, const char *sql, ocaml_orm_stmt_t **out_stmt) {
  ocaml_orm_stmt_t *st = NULL;
  c_orm_query_t *q = NULL;
  ocaml_orm_error_t rc;
  c_orm_error_t crc;

  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!sql || !out_stmt) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_stmt = NULL;

  rc = ocaml_orm_calloc(1u, sizeof(ocaml_orm_stmt_t), (void **)&st);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = db->raw->vtable->prepare(db->raw, sql, &q);
  if (crc != C_ORM_OK) {
    (void)ocaml_orm_free_ptr(st);
    return ocaml_orm_map_err(crc);
  }
  st->db_raw = db->raw;
  st->raw = q;
  st->is_cached = 0;
  st->is_open = 1;
  *out_stmt = st;
  return OCAML_ORM_OK;
}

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
                              ocaml_orm_stmt_t **out_stmt) {
  ocaml_orm_stmt_t *st = NULL;
  c_orm_query_t *q = NULL;
  ocaml_orm_error_t rc;
  c_orm_error_t crc;

  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!sql || !out_stmt) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_stmt = NULL;

  rc = ocaml_orm_calloc(1u, sizeof(ocaml_orm_stmt_t), (void **)&st);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_prepare_cached(db->raw, sql, &q);
  if (crc != C_ORM_OK) {
    (void)ocaml_orm_free_ptr(st);
    return ocaml_orm_map_err(crc);
  }
  st->db_raw = db->raw;
  st->raw = q;
  st->is_cached = 1;
  st->is_open = 1;
  *out_stmt = st;
  return OCAML_ORM_OK;
}

/**
 * @brief Advances `stmt` by one row.
 * @blocking
 * @param[in] stmt Active statement handle.
 * @param[out] out_has_row Receives non-zero if a row is ready, 0 on EOF.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_step(ocaml_orm_stmt_t *stmt, int *out_has_row) {
  ocaml_orm_error_t rc = stmt_check_open(stmt);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!out_has_row) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  return ocaml_orm_map_err(stmt->db_raw->vtable->step(stmt->raw, out_has_row));
}

/**
 * @brief Resets `stmt` for re-binding and re-execution.
 * @param[in] stmt Active statement handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_reset(ocaml_orm_stmt_t *stmt) {
  ocaml_orm_error_t rc = stmt_check_open(stmt);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(stmt->db_raw->vtable->reset(stmt->raw));
}

/**
 * @brief Finalizes (or returns to LRU cache) a prepared statement handle.
 * @param[in] stmt Statement handle to close.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_finalize(ocaml_orm_stmt_t *stmt) {
  c_orm_error_t crc = C_ORM_OK;
  if (!stmt) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (stmt->is_open) {
    if (stmt->is_cached) {
      crc = c_orm_finalize_cached(stmt->db_raw, stmt->raw);
    } else {
      crc = stmt->db_raw->vtable->finalize(stmt->raw);
    }
  }
  stmt->raw = NULL;
  stmt->db_raw = NULL;
  stmt->is_open = 0;
  (void)ocaml_orm_free_ptr(stmt);
  return ocaml_orm_map_err(crc);
}

/**
 * @brief Binds SQL `NULL` at 1-based parameter `idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] idx 1-based parameter index.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_bind_null(ocaml_orm_stmt_t *stmt, int32_t idx) {
  ocaml_orm_error_t rc = stmt_check_open(stmt);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (idx < 1) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  return ocaml_orm_map_err(
      stmt->db_raw->vtable->bind_null(stmt->raw, (int)idx));
}

/**
 * @brief Binds a boolean value at 1-based parameter `idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] idx 1-based parameter index.
 * @param[in] val Boolean value (non-zero for true).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_bind_bool(ocaml_orm_stmt_t *stmt, int32_t idx, int val) {
  return ocaml_orm_stmt_bind_i32(stmt, idx, val != 0 ? 1 : 0);
}

/**
 * @brief Binds a 32-bit signed integer at 1-based parameter `idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] idx 1-based parameter index.
 * @param[in] val Signed 32-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_bind_i32(ocaml_orm_stmt_t *stmt, int32_t idx, int32_t val) {
  ocaml_orm_error_t rc = stmt_check_open(stmt);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (idx < 1) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  return ocaml_orm_map_err(
      stmt->db_raw->vtable->bind_int32(stmt->raw, (int)idx, val));
}

/**
 * @brief Binds a 64-bit signed integer at 1-based parameter `idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] idx 1-based parameter index.
 * @param[in] val Signed 64-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_bind_i64(ocaml_orm_stmt_t *stmt, int32_t idx, int64_t val) {
  ocaml_orm_error_t rc = stmt_check_open(stmt);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (idx < 1) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  return ocaml_orm_map_err(
      stmt->db_raw->vtable->bind_int64(stmt->raw, (int)idx, val));
}

/**
 * @brief Binds an IEEE-754 double at 1-based parameter `idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] idx 1-based parameter index.
 * @param[in] val Double-precision float.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_bind_f64(ocaml_orm_stmt_t *stmt, int32_t idx, double val) {
  ocaml_orm_error_t rc = stmt_check_open(stmt);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (idx < 1) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  return ocaml_orm_map_err(
      stmt->db_raw->vtable->bind_double(stmt->raw, (int)idx, val));
}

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
                         size_t len) {
  char *tmp = NULL;
  ocaml_orm_error_t rc = stmt_check_open(stmt);
  c_orm_error_t crc;
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (idx < 1) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  if (!text) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = ocaml_orm_alloc(len + 1u, (void **)&tmp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (len > 0u) {
    memcpy(tmp, text, len);
  }
  tmp[len] = '\0';
  crc = stmt->db_raw->vtable->bind_string(stmt->raw, (int)idx, tmp);
  (void)ocaml_orm_free_ptr(tmp);
  return ocaml_orm_map_err(crc);
}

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
                         const uint8_t *data, size_t len) {
  static const uint8_t k_empty_byte = 0;
  ocaml_orm_error_t rc = stmt_check_open(stmt);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (idx < 1) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  if (!data && len > 0u) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  return ocaml_orm_map_err(stmt->db_raw->vtable->bind_blob(
      stmt->raw, (int)idx,
      data ? (const void *)data : (const void *)&k_empty_byte, len));
}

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
                            const ocaml_orm_bigbytes_t *data, size_t len) {
  return ocaml_orm_stmt_bind_blob(stmt, idx, (const uint8_t *)data, len);
}

/**
 * @brief Binds an exact 38-digit decimal value at 1-based parameter `idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] idx 1-based parameter index.
 * @param[in] dec Source POD decimal pointer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_bind_decimal(ocaml_orm_stmt_t *stmt, int32_t idx,
                            const ocaml_orm_decimal_pod_t *dec) {
  c_orm_decimal_t cdec;
  ocaml_orm_error_t rc = stmt_check_open(stmt);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (idx < 1) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  rc = ocaml_orm_pod_to_c_dec(dec, &cdec);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (stmt->db_raw->vtable->bind_decimal) {
    return ocaml_orm_map_err(
        stmt->db_raw->vtable->bind_decimal(stmt->raw, (int)idx, &cdec));
  }
  {
    char dbuf[64];
    size_t dlen = 0;
    (void)c_orm_decimal_to_str(&cdec, dbuf, sizeof(dbuf), &dlen);
    return ocaml_orm_map_err(
        stmt->db_raw->vtable->bind_string(stmt->raw, (int)idx, dbuf));
  }
}

/**
 * @brief Queries the number of result columns on `stmt`.
 * @param[in] stmt Active statement handle.
 * @param[out] out_count Receives column count.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_col_count(ocaml_orm_stmt_t *stmt, int32_t *out_count) {
  int cnt = 0;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = stmt_check_open(stmt);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!out_count) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  crc = stmt->db_raw->vtable->get_column_count(stmt->raw, &cnt);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  *out_count = (int32_t)cnt;
  return OCAML_ORM_OK;
}

/**
 * @brief Queries the 0-based result column name on `stmt`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_name Receives borrowed NUL-terminated column name.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_stmt_col_name(
    ocaml_orm_stmt_t *stmt, int32_t col_idx, const char **out_name) {
  int cnt = 0;
  const char *nm = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = stmt_check_open(stmt);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!out_name) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  crc = stmt->db_raw->vtable->get_column_count(stmt->raw, &cnt);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  if (col_idx < 0 || col_idx >= (int32_t)cnt) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  crc = stmt->db_raw->vtable->get_column_name(stmt->raw, (int)col_idx, &nm);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  *out_name = nm ? nm : "";
  return OCAML_ORM_OK;
}

/**
 * @brief Checks whether 0-based result column `col_idx` is SQL `NULL`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_is_null Receives non-zero if `NULL`, 0 otherwise.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_col_is_null(ocaml_orm_stmt_t *stmt, int32_t col_idx,
                           int *out_is_null) {
  int cnt = 0;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = stmt_check_open(stmt);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!out_is_null) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  crc = stmt->db_raw->vtable->get_column_count(stmt->raw, &cnt);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  if (col_idx < 0 || col_idx >= (int32_t)cnt) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  return ocaml_orm_map_err(
      stmt->db_raw->vtable->is_null(stmt->raw, (int)col_idx, out_is_null));
}

/**
 * @brief Reads a boolean value from 0-based column `col_idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives boolean flag.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_col_bool(ocaml_orm_stmt_t *stmt, int32_t col_idx, int *out_val) {
  int32_t v = 0;
  ocaml_orm_error_t rc;
  if (!out_val) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = ocaml_orm_stmt_col_i32(stmt, col_idx, &v);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  *out_val = (v != 0) ? 1 : 0;
  return OCAML_ORM_OK;
}

/**
 * @brief Reads a 32-bit signed integer from 0-based column `col_idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives 32-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_stmt_col_i32(
    ocaml_orm_stmt_t *stmt, int32_t col_idx, int32_t *out_val) {
  int is_null = 0;
  ocaml_orm_error_t rc;
  if (!out_val) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = ocaml_orm_stmt_col_is_null(stmt, col_idx, &is_null);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (is_null) {
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  }
  return ocaml_orm_map_err(
      stmt->db_raw->vtable->get_int32(stmt->raw, (int)col_idx, out_val));
}

/**
 * @brief Reads a 64-bit signed integer from 0-based column `col_idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives 64-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_stmt_col_i64(
    ocaml_orm_stmt_t *stmt, int32_t col_idx, int64_t *out_val) {
  int is_null = 0;
  ocaml_orm_error_t rc;
  if (!out_val) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = ocaml_orm_stmt_col_is_null(stmt, col_idx, &is_null);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (is_null) {
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  }
  return ocaml_orm_map_err(
      stmt->db_raw->vtable->get_int64(stmt->raw, (int)col_idx, out_val));
}

/**
 * @brief Reads an IEEE-754 double from 0-based column `col_idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives double value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_stmt_col_f64(
    ocaml_orm_stmt_t *stmt, int32_t col_idx, double *out_val) {
  int is_null = 0;
  ocaml_orm_error_t rc;
  if (!out_val) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = ocaml_orm_stmt_col_is_null(stmt, col_idx, &is_null);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (is_null) {
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  }
  return ocaml_orm_map_err(
      stmt->db_raw->vtable->get_double(stmt->raw, (int)col_idx, out_val));
}

/**
 * @brief Reads a UTF-8 text column at 0-based `col_idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_text Receives borrowed NUL-terminated string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_stmt_col_text(
    ocaml_orm_stmt_t *stmt, int32_t col_idx, const char **out_text) {
  int is_null = 0;
  const char *s = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!out_text) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = ocaml_orm_stmt_col_is_null(stmt, col_idx, &is_null);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (is_null) {
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  }
  crc = stmt->db_raw->vtable->get_string(stmt->raw, (int)col_idx, &s);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  *out_text = s ? s : "";
  return OCAML_ORM_OK;
}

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
                        uint8_t **out_buf, size_t *out_len) {
  int is_null = 0;
  const void *raw_b = NULL;
  size_t raw_n = 0;
  uint8_t *copy = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!out_buf || !out_len) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  *out_len = 0;
  rc = ocaml_orm_stmt_col_is_null(stmt, col_idx, &is_null);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (is_null) {
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  }
  crc = stmt->db_raw->vtable->get_blob(stmt->raw, (int)col_idx, &raw_b, &raw_n);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  rc = ocaml_orm_alloc(raw_n > 0u ? raw_n : 1u, (void **)&copy);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (raw_n > 0u) {
    memcpy(copy, raw_b, raw_n);
  }
  *out_buf = copy;
  *out_len = raw_n;
  return OCAML_ORM_OK;
}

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
                                size_t *out_len) {
  int is_null = 0;
  const void *raw_b = NULL;
  size_t raw_n = 0;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!out_len) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_len = 0;
  rc = ocaml_orm_stmt_col_is_null(stmt, col_idx, &is_null);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (is_null) {
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  }
  crc = stmt->db_raw->vtable->get_blob(stmt->raw, (int)col_idx, &raw_b, &raw_n);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  *out_len = raw_n;
  if (raw_n > cap) {
    return OCAML_ORM_ERROR_BUFFER_TOO_SMALL;
  }
  if (raw_n > 0u) {
    if (!dst) {
      return OCAML_ORM_ERROR_NULL_POINTER;
    }
    memcpy(dst, raw_b, raw_n);
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Reads an exact 38-digit decimal from 0-based column `col_idx`.
 * @param[in] stmt Active statement handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_dec Receives decoded POD decimal value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_stmt_col_decimal(ocaml_orm_stmt_t *stmt, int32_t col_idx,
                           ocaml_orm_decimal_pod_t *out_dec) {
  int is_null = 0;
  c_orm_decimal_t cdec;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!out_dec) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = ocaml_orm_stmt_col_is_null(stmt, col_idx, &is_null);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (is_null) {
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  }
  if (stmt->db_raw->vtable->get_decimal) {
    crc = stmt->db_raw->vtable->get_decimal(stmt->raw, (int)col_idx, &cdec);
  } else {
    const char *s = NULL;
    crc = stmt->db_raw->vtable->get_string(stmt->raw, (int)col_idx, &s);
    if (crc == C_ORM_OK) {
      crc = c_orm_decimal_from_str(s ? s : "0", &cdec);
    }
  }
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ocaml_orm_c_dec_to_pod(&cdec, out_dec);
}
