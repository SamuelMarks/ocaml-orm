/**
 * @file ocaml_orm_error.h
 * @module ocaml_orm_error
 * @brief Unified strongly-typed error enumeration and status translation
 * primitives for the ocaml-orm C89 FFI facade.
 */

#ifndef OCAML_ORM_ERROR_H
#define OCAML_ORM_ERROR_H

/* clang-format off */
#include "ocaml_orm_export.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * @brief Exhaustive error status codes returned by all ocaml-orm C89 FFI
 * entrypoints (codes 0..31 align 1:1 with `c_orm_error_t`).
 */
typedef enum ocaml_orm_error {
  /** Operation succeeded */
  OCAML_ORM_OK = 0,
  /** Out-of-memory allocation failure */
  OCAML_ORM_ERROR_MEMORY = 1,
  /** Database connection failure */
  OCAML_ORM_ERROR_CONNECTION = 2,
  /** SQL execution or syntax error */
  OCAML_ORM_ERROR_SQL = 3,
  /** Parameter binding error */
  OCAML_ORM_ERROR_BIND = 4,
  /** Cursor or statement step error */
  OCAML_ORM_ERROR_STEP = 5,
  /** Column or parameter type mismatch */
  OCAML_ORM_ERROR_TYPE_MISMATCH = 6,
  /** Target row or resource not found */
  OCAML_ORM_ERROR_NOT_FOUND = 7,
  /** Feature unsupported by driver */
  OCAML_ORM_ERROR_NOT_IMPLEMENTED = 8,
  /** Unclassified internal error */
  OCAML_ORM_ERROR_UNKNOWN = 9,
  /** Record TTL has expired */
  OCAML_ORM_ERROR_EXPIRED = 10,
  /** Argument or model validation error */
  OCAML_ORM_ERROR_VALIDATION = 11,
  /** Recursion limit exceeded */
  OCAML_ORM_ERROR_RECURSION = 12,
  /** Mutation attempted on read-only view */
  OCAML_ORM_ERROR_READ_ONLY = 13,
  /** Unexpected NULL pointer argument */
  OCAML_ORM_ERROR_NULL_POINTER = 14,
  /** Filesystem or stream I/O failure */
  OCAML_ORM_ERROR_IO = 15,
  /** SQL, JSON, or format parse error */
  OCAML_ORM_ERROR_PARSE = 16,
  /** Numeric or buffer capacity overflow */
  OCAML_ORM_ERROR_OVERFLOW = 17,
  /** Cyclic schema or relation graph */
  OCAML_ORM_ERROR_CYCLE = 18,
  /** Lock contention or busy timeout */
  OCAML_ORM_ERROR_BUSY = 19,
  /** Field encryption or CSPRNG failure */
  OCAML_ORM_ERROR_CRYPTO = 20,
  /** Unique, FK, or check constraint violation */
  OCAML_ORM_ERROR_CONSTRAINT = 21,
  /** Dynamic client driver failed to load */
  OCAML_ORM_ERROR_DRIVER_LOAD = 22,
  /** ODBC or Db2 CLI diagnostic failure */
  OCAML_ORM_ERROR_ODBC_DIAG = 23,
  /** Pool or query execution timeout */
  OCAML_ORM_ERROR_TIMEOUT = 24,
  /** Transaction deadlock or serialization failure */
  OCAML_ORM_ERROR_DEADLOCK = 25,
  /** Disallowed string or numeric truncation */
  OCAML_ORM_ERROR_TRUNCATION = 26,
  /** Invalid decimal string or BCD nybble */
  OCAML_ORM_ERROR_DECIMAL_SYNTAX = 27,
  /** Decimal precision exceeded or div-by-zero */
  OCAML_ORM_ERROR_DECIMAL_OVERFLOW = 28,
  /** Non-zero digits lost in exact rounding */
  OCAML_ORM_ERROR_DECIMAL_INEXACT = 29,
  /** Invalid UTF-8/UTF-16/EBCDIC sequence */
  OCAML_ORM_ERROR_CODEPAGE = 30,
  /** COBOL Copybook (.cpy) syntax error */
  OCAML_ORM_ERROR_COPYBOOK_SYNTAX = 31,
  /** Operation on already-closed handle */
  OCAML_ORM_ERROR_CLOSED_HANDLE = 32,
  /** Null or unsealed handle passed */
  OCAML_ORM_ERROR_INVALID_HANDLE = 33,
  /** Caller output buffer too small */
  OCAML_ORM_ERROR_BUFFER_TOO_SMALL = 34,
  /** Row buffer/schema mismatch */
  OCAML_ORM_ERROR_SCHEMA_MISMATCH = 35,
  /** Column, row, or shard index out of range */
  OCAML_ORM_ERROR_OUT_OF_RANGE = 36
} ocaml_orm_error_t;

/**
 * @brief Resolves an `ocaml_orm_error_t` status code to a static human-readable
 * string.
 * @param[in] err Error code to describe.
 * @param[out] out_str Receives pointer to static NUL-terminated description.
 * @return OCAML_ORM_OK on success, or OCAML_ORM_ERROR_NULL_POINTER if `out_str`
 * is NULL.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_error_to_string(ocaml_orm_error_t err, const char **out_str);

/**
 * @brief Translates a raw `c-orm` integer status code into `ocaml_orm_error_t`.
 * @param[in] c_orm_rc Raw integer error code from `c-orm`.
 * @param[out] out_err Receives mapped `ocaml_orm_error_t` code.
 * @return OCAML_ORM_OK on success, or OCAML_ORM_ERROR_NULL_POINTER if `out_err`
 * is NULL.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_error_from_c_orm(int c_orm_rc, ocaml_orm_error_t *out_err);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* OCAML_ORM_ERROR_H */
