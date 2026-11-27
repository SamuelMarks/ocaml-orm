/**
 * @file ocaml_orm_alloc.c
 * @module ocaml_orm_alloc
 * @brief Memory allocation routing, deterministic OOM fault injection, error
 * code mapping, and decimal/dialect conversion helpers.
 */

/* clang-format off */
#include "ocaml_orm_internal.h"
#include <stdlib.h>
#include <string.h>
/* clang-format on */

/** @brief Countdown until simulated OOM (`<= 0` when inactive). */
static int32_t g_fail_alloc_countdown = 0;

/** @brief Live test allocation counter when fault-injector hooks are active. */
static int64_t g_live_test_allocs = 0;

/**
 * @brief Custom fault-injecting `malloc` hook registered with `c-orm`.
 * @param[in] size Requested byte count.
 * @param[out] out_ptr Receives allocated block or NULL on simulated OOM.
 * @return `C_ORM_OK` or `C_ORM_ERROR_MEMORY`.
 */
static OCAML_ORM_NO_DISCARD c_orm_error_t
ocaml_orm_fault_malloc(size_t size, void **out_ptr) {
  int fail = 0;
  void *p;
  if (g_fail_alloc_countdown > 0) {
    g_fail_alloc_countdown--;
    fail = (g_fail_alloc_countdown == 0) ? 1 : 0;
  }
  p = fail ? NULL : malloc(size);
  *out_ptr = p;
  if (!p) {
    return C_ORM_ERROR_MEMORY;
  }
  g_live_test_allocs++;
  return C_ORM_OK;
}

/**
 * @brief Custom fault-injecting `realloc` hook registered with `c-orm`.
 * @param[in] ptr Existing block or NULL.
 * @param[in] size New byte count.
 * @param[out] out_ptr Receives reallocated block or NULL on simulated OOM.
 * @return `C_ORM_OK` or `C_ORM_ERROR_MEMORY`.
 */
static OCAML_ORM_NO_DISCARD c_orm_error_t
ocaml_orm_fault_realloc(void *ptr, size_t size, void **out_ptr) {
  int fail = 0;
  void *p;
  if (g_fail_alloc_countdown > 0) {
    g_fail_alloc_countdown--;
    fail = (g_fail_alloc_countdown == 0) ? 1 : 0;
  }
  p = fail ? NULL : realloc(ptr, size);
  *out_ptr = p;
  if (!p) {
    return C_ORM_ERROR_MEMORY;
  }
  if (!ptr) {
    g_live_test_allocs++;
  }
  return C_ORM_OK;
}

/**
 * @brief Custom `free` hook tracking live allocation count.
 * @param[in] ptr Block to free or NULL.
 * @return `C_ORM_OK`.
 */
static OCAML_ORM_NO_DISCARD c_orm_error_t ocaml_orm_fault_free(void *ptr) {
  if (ptr) {
    g_live_test_allocs--;
    free(ptr);
  }
  return C_ORM_OK;
}

/**
 * @brief Schedules a deterministic allocation failure on the `step`-th future
 * allocation (`<= 0` disables fault injection).
 * @param[in] step 1-based allocation countdown step.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_test_set_fail_alloc_at(int32_t step) {
  g_fail_alloc_countdown = step;
#ifdef C_ORM_TEST_ALLOCATOR
  if (step > 0) {
    c_orm_error_t rc = c_orm_set_allocators(
        ocaml_orm_fault_malloc, ocaml_orm_fault_realloc, ocaml_orm_fault_free);
    return ocaml_orm_map_err(rc);
  }
  return ocaml_orm_map_err(c_orm_reset_allocators());
#else
  return OCAML_ORM_OK;
#endif
}

/**
 * @brief Queries remaining fault-injection countdown steps (`0` if fault
 * fired).
 * @param[out] out_rem Receives remaining `g_fail_alloc_countdown`.
 * @return OCAML_ORM_OK.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_test_countdown_remaining(int32_t *out_rem) {
  *out_rem = g_fail_alloc_countdown;
  return OCAML_ORM_OK;
}

/**
 * @brief Resets custom fault-injection allocators and returns active live
 * allocation count.
 * @param[out] out_live_allocs Receives number of unfreed test allocations.
 * @return OCAML_ORM_OK on success, or OCAML_ORM_ERROR_NULL_POINTER.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_test_reset_alloc(int64_t *out_live_allocs) {
  if (!out_live_allocs) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  g_fail_alloc_countdown = 0;
  *out_live_allocs = g_live_test_allocs;
  g_live_test_allocs = 0;
#ifdef C_ORM_TEST_ALLOCATOR
  return ocaml_orm_map_err(c_orm_reset_allocators());
#else
  return OCAML_ORM_OK;
#endif
}

/**
 * @brief Queries the static semantic version string of `ocaml-orm`.
 * @param[out] out_ver Receives static NUL-terminated version string.
 * @return OCAML_ORM_OK on success, or OCAML_ORM_ERROR_NULL_POINTER.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_version(const char **out_ver) {
  if (!out_ver) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_ver = "0.1.0";
  return OCAML_ORM_OK;
}

/**
 * @brief Resolves an `ocaml_orm_error_t` status code to a static human-readable
 * string.
 * @param[in] err Error code to describe.
 * @param[out] out_str Receives pointer to static NUL-terminated description.
 * @return OCAML_ORM_OK on success, or OCAML_ORM_ERROR_NULL_POINTER if `out_str`
 * is NULL.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_error_to_string(ocaml_orm_error_t err, const char **out_str) {
  if (!out_str) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if ((int)err >= 0 && (int)err <= (int)OCAML_ORM_ERROR_COPYBOOK_SYNTAX) {
    return ocaml_orm_map_err(
        c_orm_error_to_string((c_orm_error_t)err, out_str));
  }
  switch (err) {
  case OCAML_ORM_ERROR_CLOSED_HANDLE:
    *out_str = "Handle has already been closed";
    break;
  case OCAML_ORM_ERROR_INVALID_HANDLE:
    *out_str = "Invalid or unsealed handle";
    break;
  case OCAML_ORM_ERROR_BUFFER_TOO_SMALL:
    *out_str = "Destination buffer capacity too small";
    break;
  case OCAML_ORM_ERROR_SCHEMA_MISMATCH:
    *out_str = "Row buffer does not match schema definition";
    break;
  case OCAML_ORM_ERROR_OUT_OF_RANGE:
    *out_str = "Index or argument is out of valid range";
    break;
  default:
    *out_str = "Unknown ocaml-orm error";
    break;
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Translates a raw `c-orm` integer status code into `ocaml_orm_error_t`.
 * @param[in] c_orm_rc Raw integer error code from `c-orm`.
 * @param[out] out_err Receives mapped `ocaml_orm_error_t` code.
 * @return OCAML_ORM_OK on success, or OCAML_ORM_ERROR_NULL_POINTER if `out_err`
 * is NULL.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_error_from_c_orm(int c_orm_rc, ocaml_orm_error_t *out_err) {
  if (!out_err) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (c_orm_rc >= 0 && c_orm_rc <= (int)OCAML_ORM_ERROR_OUT_OF_RANGE) {
    *out_err = (ocaml_orm_error_t)c_orm_rc;
  } else {
    *out_err = OCAML_ORM_ERROR_UNKNOWN;
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Converts a `c_orm_error_t` directly to `ocaml_orm_error_t`.
 * @param[in] rc `c-orm` error code.
 * @return Mapped `ocaml_orm_error_t`.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_map_err(c_orm_error_t rc) {
  if ((int)rc >= 0 && (int)rc <= (int)OCAML_ORM_ERROR_COPYBOOK_SYNTAX) {
    return (ocaml_orm_error_t)rc;
  }
  return OCAML_ORM_ERROR_UNKNOWN;
}

/**
 * @brief Allocates `size` bytes via `c_orm_system_malloc`.
 * @param[in] size Byte count (`>= 1`).
 * @param[out] out_ptr Receives allocated pointer.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_MEMORY`.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_alloc(size_t size,
                                                       void **out_ptr) {
#ifndef C_ORM_TEST_ALLOCATOR
  if (g_fail_alloc_countdown > 0) {
    g_fail_alloc_countdown--;
    if (g_fail_alloc_countdown == 0) {
      *out_ptr = NULL;
      return OCAML_ORM_ERROR_MEMORY;
    }
  }
#endif
  return ocaml_orm_map_err(c_orm_system_malloc(size > 0 ? size : 1u, out_ptr));
}

/**
 * @brief Zero-allocates `nmemb * size` bytes via `c_orm_system_calloc`.
 * @param[in] nmemb Element count.
 * @param[in] size Element byte size.
 * @param[out] out_ptr Receives zeroed pointer.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_MEMORY`.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_calloc(size_t nmemb,
                                                        size_t size,
                                                        void **out_ptr) {
#ifndef C_ORM_TEST_ALLOCATOR
  if (g_fail_alloc_countdown > 0) {
    g_fail_alloc_countdown--;
    if (g_fail_alloc_countdown == 0) {
      *out_ptr = NULL;
      return OCAML_ORM_ERROR_MEMORY;
    }
  }
#endif
  return ocaml_orm_map_err(c_orm_system_calloc(nmemb > 0 ? nmemb : 1u,
                                               size > 0 ? size : 1u, out_ptr));
}

/**
 * @brief Reallocates `ptr` to `size` bytes via `c_orm_system_realloc`.
 * @param[in] ptr Existing allocation or NULL.
 * @param[in] size New byte size.
 * @param[out] out_ptr Receives reallocated pointer.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_MEMORY`.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_realloc(void *ptr, size_t size,
                                                         void **out_ptr) {
#ifndef C_ORM_TEST_ALLOCATOR
  if (g_fail_alloc_countdown > 0) {
    g_fail_alloc_countdown--;
    if (g_fail_alloc_countdown == 0) {
      *out_ptr = NULL;
      return OCAML_ORM_ERROR_MEMORY;
    }
  }
#endif
  return ocaml_orm_map_err(
      c_orm_system_realloc(ptr, size > 0 ? size : 1u, out_ptr));
}

/**
 * @brief Frees a pointer previously allocated via `ocaml_orm_alloc` / `c-orm`.
 * @param[in] ptr Heap pointer or NULL.
 * @return OCAML_ORM_OK.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_free_ptr(void *ptr) {
  if (!ptr) {
    return OCAML_ORM_OK;
  }
  return ocaml_orm_map_err(c_orm_system_free(ptr));
}

/**
 * @brief Duplicates a NUL-terminated C string via `ocaml_orm_alloc`.
 * @param[in] s Source string (treated as `""` if NULL).
 * @param[out] out_dup Receives heap-allocated copy.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_MEMORY`.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_strdup(const char *s,
                                                        char **out_dup) {
  const char *src = s ? s : "";
  size_t len = strlen(src);
  char *buf = NULL;
  ocaml_orm_error_t rc;

  if (!out_dup) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_dup = NULL;
  rc = ocaml_orm_alloc(len + 1u, (void **)&buf);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  memcpy(buf, src, len + 1u);
  *out_dup = buf;
  return OCAML_ORM_OK;
}

/**
 * @brief Converts a POD `ocaml_orm_decimal_pod_t` into `c_orm_decimal_t`.
 * @param[in] pod Source POD decimal.
 * @param[out] out_dec Destination `c-orm` decimal.
 * @return OCAML_ORM_OK on success, or validation/overflow error.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_pod_to_c_dec(
    const ocaml_orm_decimal_pod_t *pod, c_orm_decimal_t *out_dec) {
  unsigned char val16[16];
  size_t i;
  unsigned char odbc_sign;

  if (!pod || !out_dec) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (pod->is_nan != 0 || pod->scale < 0 || pod->scale > 38) {
    return OCAML_ORM_ERROR_DECIMAL_SYNTAX;
  }
  for (i = 0; i < 4u; i++) {
    uint32_t w = pod->limbs[i];
    val16[i * 4u + 0u] = (unsigned char)(w & 0xFFu);
    val16[i * 4u + 1u] = (unsigned char)((w >> 8) & 0xFFu);
    val16[i * 4u + 2u] = (unsigned char)((w >> 16) & 0xFFu);
    val16[i * 4u + 3u] = (unsigned char)((w >> 24) & 0xFFu);
  }
  odbc_sign = (unsigned char)(pod->sign != 0 ? 0u : 1u);
  return ocaml_orm_map_err(c_orm_decimal_from_odbc_numeric(
      val16, 38u, (signed char)pod->scale, odbc_sign, out_dec));
}

/**
 * @brief Converts a `c_orm_decimal_t` into POD `ocaml_orm_decimal_pod_t`.
 * @param[in] dec Source `c-orm` decimal.
 * @param[out] out_pod Destination POD decimal.
 * @return OCAML_ORM_OK on success, or overflow error.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_c_dec_to_pod(
    const c_orm_decimal_t *dec, ocaml_orm_decimal_pod_t *out_pod) {
  unsigned char val16[16];
  unsigned char prec = 0;
  signed char sc = 0;
  unsigned char odbc_sign = 1;
  size_t i;
  c_orm_error_t rc;

  if (!dec || !out_pod) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  memset(out_pod, 0, sizeof(*out_pod));
  rc = c_orm_decimal_to_odbc_numeric(dec, val16, &prec, &sc, &odbc_sign);
  if (rc != C_ORM_OK) {
    return ocaml_orm_map_err(rc);
  }
  for (i = 0; i < 4u; i++) {
    out_pod->limbs[i] = ((uint32_t)val16[i * 4u + 0u]) |
                        (((uint32_t)val16[i * 4u + 1u]) << 8) |
                        (((uint32_t)val16[i * 4u + 2u]) << 16) |
                        (((uint32_t)val16[i * 4u + 3u]) << 24);
  }
  out_pod->scale = (int32_t)sc;
  out_pod->sign = (odbc_sign == 0u) ? 1 : 0;
  out_pod->is_nan = 0;
  return OCAML_ORM_OK;
}

/**
 * @brief Maps `ocaml_orm_dialect_t` to `c_orm_dialect_t`.
 * @param[in] d Facade dialect enum.
 * @param[out] out_d Receives `c_orm_dialect_t`.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_VALIDATION`.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_to_c_dialect(ocaml_orm_dialect_t d, c_orm_dialect_t *out_d) {
  if (!out_d) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  switch (d) {
  case OCAML_ORM_DIALECT_SQLITE:
  case OCAML_ORM_DIALECT_MEMORY:
    *out_d = C_ORM_DIALECT_SQLITE;
    return OCAML_ORM_OK;
  case OCAML_ORM_DIALECT_POSTGRES:
    *out_d = C_ORM_DIALECT_POSTGRES;
    return OCAML_ORM_OK;
  case OCAML_ORM_DIALECT_MYSQL:
    *out_d = C_ORM_DIALECT_MYSQL;
    return OCAML_ORM_OK;
  case OCAML_ORM_DIALECT_DB2:
    *out_d = C_ORM_DIALECT_DB2;
    return OCAML_ORM_OK;
  case OCAML_ORM_DIALECT_ODBC:
    *out_d = C_ORM_DIALECT_ODBC;
    return OCAML_ORM_OK;
  default:
    return OCAML_ORM_ERROR_VALIDATION;
  }
}

/**
 * @brief Maps `ocaml_orm_dialect_t` to `c_to_sql_dialect_t`.
 * @param[in] d Facade dialect enum.
 * @param[out] out_d Receives `c_to_sql_dialect_t`.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_VALIDATION`.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_to_ddl_dialect(ocaml_orm_dialect_t d, c_to_sql_dialect_t *out_d) {
  if (!out_d) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  switch (d) {
  case OCAML_ORM_DIALECT_SQLITE:
  case OCAML_ORM_DIALECT_MEMORY:
    *out_d = C_TO_SQL_DIALECT_SQLITE;
    return OCAML_ORM_OK;
  case OCAML_ORM_DIALECT_POSTGRES:
    *out_d = C_TO_SQL_DIALECT_POSTGRESQL;
    return OCAML_ORM_OK;
  case OCAML_ORM_DIALECT_MYSQL:
    *out_d = C_TO_SQL_DIALECT_MYSQL;
    return OCAML_ORM_OK;
  case OCAML_ORM_DIALECT_DB2:
    *out_d = C_TO_SQL_DIALECT_DB2;
    return OCAML_ORM_OK;
  case OCAML_ORM_DIALECT_ODBC:
    *out_d = C_TO_SQL_DIALECT_ODBC;
    return OCAML_ORM_OK;
  default:
    return OCAML_ORM_ERROR_VALIDATION;
  }
}
