/**
 * @file ocaml_orm_db.c
 * @module ocaml_orm_db
 * @brief Multi-driver database connections, raw SQL execution, statement LRU
 * caching, session identity map, timezone, and telemetry implementation.
 */

/* clang-format off */
#include "ocaml_orm_internal.h"
#include <string.h>
/* clang-format on */

/**
 * @brief Connects to any `c-orm` backend (`sqlite://`, `memory://`,
 * `postgres://`, `mysql://`, `odbc://`, `db2://`).
 * @blocking
 * @param[in] url Connection URL or SQLite path.
 * @param[out] out_db Receives connected database handle.
 * @return OCAML_ORM_OK on success, or connection/driver error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_connect(const char *url, ocaml_orm_db_t **out_db) {
  ocaml_orm_db_t *wrap = NULL;
  c_orm_db_t *raw = NULL;
  ocaml_orm_error_t rc;
  c_orm_error_t crc;

  if (!url || !out_db) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_db = NULL;
  if (url[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }

  rc = ocaml_orm_calloc(1u, sizeof(ocaml_orm_db_t), (void **)&wrap);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }

  crc = c_orm_connect_url(url, &raw);
  if (crc != C_ORM_OK) {
    (void)ocaml_orm_free_ptr(wrap);
    return ocaml_orm_map_err(crc);
  }

  wrap->raw = raw;
  wrap->imap = NULL;
  wrap->tz_name_buf[0] = '\0';
  wrap->is_open = 1;
  wrap->is_pooled = 0;
  *out_db = wrap;
  return OCAML_ORM_OK;
}

/**
 * @brief Closes a database connection handle idempotently.
 * @blocking
 * @param[in] db Database connection handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_disconnect(ocaml_orm_db_t *db) {
  c_orm_error_t crc = C_ORM_OK;
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    if (db->is_pooled == 2) {
      db->is_pooled = 0;
      return ocaml_orm_free_ptr(db);
    }
    return OCAML_ORM_OK;
  }
  if (!db->is_pooled) {
    if (db->imap) {
      db->raw->identity_map = NULL;
      (void)c_orm_identity_map_free(db->imap);
      (void)ocaml_orm_free_ptr(db->imap);
      db->imap = NULL;
    }
    if (db->raw->stmt_cache) {
      (void)c_orm_disable_statement_caching(db->raw);
    }
    if (db->raw->vtable->disconnect) {
      crc = db->raw->vtable->disconnect(db->raw);
    }
  }
  db->raw = NULL;
  db->is_open = 0;
  (void)ocaml_orm_free_ptr(db);
  return ocaml_orm_map_err(crc);
}

/**
 * @brief Checks whether a database handle is open and active.
 * @param[in] db Database connection handle.
 * @param[out] out_open Receives non-zero if open, 0 if closed.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_db_is_open(const ocaml_orm_db_t *db, int *out_open) {
  if (!out_open) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!db) {
    *out_open = 0;
    return OCAML_ORM_OK;
  }
  *out_open = db->is_open ? 1 : 0;
  return OCAML_ORM_OK;
}

/**
 * @brief Executes one or more raw SQL statements returning no result rows.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] sql NUL-terminated SQL script.
 * @return OCAML_ORM_OK on success, or SQL error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_exec_raw(ocaml_orm_db_t *db, const char *sql) {
  char *copy = NULL;
  char *seg;
  size_t i = 0u;
  char quote = '\0';
  ocaml_orm_error_t rc;

  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!sql) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }

  rc = ocaml_orm_strdup(sql, &copy);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  seg = copy;
  for (i = 0u; copy[i] != '\0'; i++) {
    char ch = copy[i];
    if (quote != '\0') {
      if (ch == quote) {
        if (copy[i + 1u] == quote) {
          i++;
        } else {
          quote = '\0';
        }
      }
    } else if (ch == '\'' || ch == '"') {
      quote = ch;
    } else if (ch == ';') {
      copy[i] = '\0';
      while (*seg == ' ' || *seg == '\t' || *seg == '\r' || *seg == '\n') {
        seg++;
      }
      if (*seg != '\0') {
        rc = ocaml_orm_map_err(c_orm_execute_raw(db->raw, seg));
        if (rc != OCAML_ORM_OK) {
          (void)ocaml_orm_free_ptr(copy);
          return rc;
        }
      }
      seg = copy + i + 1u;
    }
  }
  while (*seg == ' ' || *seg == '\t' || *seg == '\r' || *seg == '\n') {
    seg++;
  }
  if (*seg != '\0') {
    rc = ocaml_orm_map_err(c_orm_execute_raw(db->raw, seg));
  }
  (void)ocaml_orm_free_ptr(copy);
  return rc;
}

/**
 * @brief Retrieves the last auto-generated row identifier on `db`.
 * @param[in] db Active database connection handle.
 * @param[out] out_rowid Receives 64-bit last insert rowid.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_last_insert_rowid(ocaml_orm_db_t *db, int64_t *out_rowid) {
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!out_rowid) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!db->raw->vtable->get_last_insert_rowid) {
    return OCAML_ORM_ERROR_NOT_IMPLEMENTED;
  }
  return ocaml_orm_map_err(
      db->raw->vtable->get_last_insert_rowid(db->raw, out_rowid));
}

/**
 * @brief Escapes a string literal according to the active driver's quoting
 * rules.
 * @param[in] db Active database connection handle.
 * @param[in] raw_str Input string to escape.
 * @param[out] out_escaped Receives heap-allocated escaped string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_escape_string(
    ocaml_orm_db_t *db, const char *raw_str, char **out_escaped) {
  size_t cap;
  char *buf = NULL;
  ocaml_orm_error_t rc;

  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!raw_str || !out_escaped) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_escaped = NULL;
  cap = strlen(raw_str) * 2u + 8u;
  rc = ocaml_orm_alloc(cap, (void **)&buf);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  (void)c_orm_escape_string(db->raw, raw_str, buf, cap);
  *out_escaped = buf;
  return OCAML_ORM_OK;
}

/**
 * @brief Retrieves the most recent driver diagnostic message on `db`.
 * @param[in] db Database connection handle.
 * @param[out] out_err Receives borrowed NUL-terminated error message.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_last_error(ocaml_orm_db_t *db, const char **out_err) {
  const char *msg = NULL;
  c_orm_error_t crc;
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!out_err) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!db->is_open) {
    *out_err = "";
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  crc = c_orm_get_last_error_message(db->raw, &msg);
  if (crc != C_ORM_OK) {
    *out_err = "";
    return ocaml_orm_map_err(crc);
  }
  *out_err = msg ? msg : "";
  return OCAML_ORM_OK;
}

/**
 * @brief Retrieves the contextual error trace stack on `db`.
 * @param[in] db Database connection handle.
 * @param[out] out_trace Receives borrowed NUL-terminated trace string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_last_trace(ocaml_orm_db_t *db, const char **out_trace) {
  const char *tr = NULL;
  c_orm_error_t crc;
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!out_trace) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!db->is_open) {
    *out_trace = "";
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  crc = c_orm_get_last_error_trace(db->raw, &tr);
  if (crc != C_ORM_OK) {
    *out_trace = "";
    return ocaml_orm_map_err(crc);
  }
  *out_trace = tr ? tr : "";
  return OCAML_ORM_OK;
}

/**
 * @brief Enables prepared-statement LRU caching on `db`.
 * @param[in] db Active database connection handle.
 * @param[in] max_entries Maximum cached statement count (`>= 1`).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_enable_stmt_cache(ocaml_orm_db_t *db, size_t max_entries) {
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (max_entries == 0u) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  return ocaml_orm_map_err(
      c_orm_enable_statement_caching(db->raw, max_entries));
}

/**
 * @brief Disables prepared-statement caching and evicts cached statements.
 * @param[in] db Active database connection handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_disable_stmt_cache(ocaml_orm_db_t *db) {
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  return ocaml_orm_map_err(c_orm_disable_statement_caching(db->raw));
}

/**
 * @brief Initializes and attaches a session-level identity map on `db`.
 * @param[in] db Active database connection handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_session_enable_identity_map(ocaml_orm_db_t *db) {
  c_orm_identity_map_t *imap = NULL;
  ocaml_orm_error_t rc;

  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (db->imap) {
    return OCAML_ORM_OK;
  }
  rc = ocaml_orm_calloc(1u, sizeof(c_orm_identity_map_t), (void **)&imap);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  (void)c_orm_identity_map_init(imap);
  (void)c_orm_db_attach_identity_map(db->raw, imap);
  db->imap = imap;
  return OCAML_ORM_OK;
}

/**
 * @brief Clears and resets any attached session identity map on `db`.
 * @param[in] db Active database connection handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_session_sync(ocaml_orm_db_t *db) {
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (db->imap) {
    db->raw->identity_map = NULL;
    (void)c_orm_identity_map_free(db->imap);
    (void)c_orm_identity_map_init(db->imap);
    return ocaml_orm_map_err(c_orm_db_attach_identity_map(db->raw, db->imap));
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Configures session UTC offset in minutes and optional IANA zone name.
 * @param[in] db Active database connection handle.
 * @param[in] offset_minutes Signed offset from UTC in minutes.
 * @param[in] tz_name Optional IANA timezone identifier (empty for none).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_set_timezone(
    ocaml_orm_db_t *db, int32_t offset_minutes, const char *tz_name) {
  c_orm_timezone_t tz;
  size_t nlen;
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (offset_minutes < -1440 || offset_minutes > 1440) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  db->tz_name_buf[0] = '\0';
  if (tz_name && tz_name[0] != '\0') {
    nlen = strlen(tz_name);
    if (nlen >= sizeof(db->tz_name_buf)) {
      return OCAML_ORM_ERROR_OVERFLOW;
    }
    memcpy(db->tz_name_buf, tz_name, nlen + 1u);
  }
  tz.offset_minutes = (int)offset_minutes;
  tz.name = db->tz_name_buf[0] != '\0' ? db->tz_name_buf : NULL;
  return ocaml_orm_map_err(c_orm_set_timezone(db->raw, tz));
}

/**
 * @brief Queries the configured session UTC offset and IANA zone name.
 * @param[in] db Active database connection handle.
 * @param[out] out_offset_minutes Receives UTC offset in minutes.
 * @param[out] out_tz_name Receives borrowed timezone name string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_get_timezone(const ocaml_orm_db_t *db, int32_t *out_offset_minutes,
                       const char **out_tz_name) {
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!out_offset_minutes || !out_tz_name) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_offset_minutes = (int32_t)db->raw->timezone.offset_minutes;
  *out_tz_name = db->tz_name_buf;
  return OCAML_ORM_OK;
}

/**
 * @brief Sets the slow-query logging threshold in milliseconds (`0` disables).
 * @param[in] db Active database connection handle.
 * @param[in] threshold_ms Slow query threshold in milliseconds.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_set_slow_query_ms(ocaml_orm_db_t *db, int32_t threshold_ms) {
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (threshold_ms < 0) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  return ocaml_orm_map_err(
      c_orm_set_slow_query_threshold(db->raw, (uint32_t)threshold_ms));
}
