/**
 * @file ocaml_orm_tx.c
 * @module ocaml_orm_tx
 * @brief Database transactions and nested savepoint operations.
 */

/* clang-format off */
#include "ocaml_orm_internal.h"
/* clang-format on */

/**
 * @brief Begins a database transaction on `db`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_tx_begin(ocaml_orm_db_t *db) {
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  return ocaml_orm_map_err(c_orm_transaction_begin(db->raw));
}

/**
 * @brief Commits the active database transaction on `db`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_tx_commit(ocaml_orm_db_t *db) {
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  return ocaml_orm_map_err(c_orm_transaction_commit(db->raw));
}

/**
 * @brief Rolls back the active database transaction on `db`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_tx_rollback(ocaml_orm_db_t *db) {
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  return ocaml_orm_map_err(c_orm_transaction_rollback(db->raw));
}

/**
 * @brief Creates a named savepoint within an active transaction.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] name Savepoint identifier.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_tx_savepoint(ocaml_orm_db_t *db, const char *name) {
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!name) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (name[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  return ocaml_orm_map_err(c_orm_savepoint_create(db->raw, name));
}

/**
 * @brief Releases a named savepoint within an active transaction.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] name Savepoint identifier.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_tx_release_savepoint(ocaml_orm_db_t *db, const char *name) {
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!name) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (name[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  return ocaml_orm_map_err(c_orm_savepoint_release(db->raw, name));
}

/**
 * @brief Rolls back to a named savepoint within an active transaction.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] name Savepoint identifier.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_tx_rollback_to_savepoint(ocaml_orm_db_t *db, const char *name) {
  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!name) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (name[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  return ocaml_orm_map_err(c_orm_savepoint_rollback(db->raw, name));
}
