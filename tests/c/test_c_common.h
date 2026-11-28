/**
 * @file test_c_common.h
 * @module ocaml_orm_c_tests
 * @brief Minimal strict ISO C89 assertion and directory helpers shared by C89
 * test suites.
 */

#ifndef OCAML_ORM_TEST_C_COMMON_H
#define OCAML_ORM_TEST_C_COMMON_H

/* clang-format off */
#include "ocaml_orm_internal.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(_WIN32)
#include <direct.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif
/* clang-format on */

/** @brief Asserts boolean condition `cond`, printing file and line on failure.
 */
#define T_ASSERT(cond)                                                         \
  do {                                                                         \
    if (!(cond)) {                                                             \
      fprintf(stderr, "[FAIL] %s:%d: %s\n", __FILE__, __LINE__, #cond);        \
      return 1;                                                                \
    }                                                                          \
  } while (0)

/** @brief Asserts expression `expr` evaluates to `OCAML_ORM_OK`. */
#define T_OK(expr)                                                             \
  do {                                                                         \
    ocaml_orm_error_t _t_rc = (expr);                                          \
    if (_t_rc != OCAML_ORM_OK) {                                               \
      fprintf(stderr, "[FAIL] %s:%d: expected OK, got %d for %s\n", __FILE__,  \
              __LINE__, (int)_t_rc, #expr);                                    \
      return 1;                                                                \
    }                                                                          \
  } while (0)

/** @brief Asserts expression `expr` evaluates to expected error `exp`. */
#define T_ERR(exp, expr)                                                       \
  do {                                                                         \
    ocaml_orm_error_t _t_rc = (expr);                                          \
    if (_t_rc != (exp)) {                                                      \
      fprintf(stderr, "[FAIL] %s:%d: expected %d, got %d for %s\n", __FILE__,  \
              __LINE__, (int)(exp), (int)_t_rc, #expr);                        \
      return 1;                                                                \
    }                                                                          \
  } while (0)

#if defined(__GNUC__) || defined(__clang__)
/** @brief Suppresses `-Wunused-function` for shared header helpers. */
#define TEST_MAYBE_UNUSED __attribute__((unused))
#else
/** @brief Fallback no-op unused-function attribute on MSVC/other C89 compilers.
 */
#define TEST_MAYBE_UNUSED
#endif

/**
 * @brief Recursively deletes temporary test directory `dir` on POSIX and Win32.
 * @param[in] dir Relative directory name without spaces or shell
 * metacharacters.
 * @return `0` on success.
 */
static TEST_MAYBE_UNUSED int test_rmdir_rf(const char *dir) {
  char cmd[256];
  if (!dir || strlen(dir) >= 64u) {
    return 1;
  }
#if defined(_WIN32)
  strcpy(cmd, "if exist \"");
  strcat(cmd, dir);
  strcat(cmd, "\" rmdir /s /q \"");
  strcat(cmd, dir);
  strcat(cmd, "\"");
#else
  strcpy(cmd, "rm -rf \"");
  strcat(cmd, dir);
  strcat(cmd, "\"");
#endif
  return system(cmd);
}

/**
 * @brief Recreates an empty temporary directory `dir` on POSIX and Win32.
 * @param[in] dir Relative directory name without spaces or shell
 * metacharacters.
 * @return `0` on success, non-zero on failure.
 */
static TEST_MAYBE_UNUSED int test_mkdir_clean(const char *dir) {
  (void)test_rmdir_rf(dir);
#if defined(_WIN32)
  return _mkdir(dir);
#else
  return mkdir(dir, 0755);
#endif
}

#endif /* OCAML_ORM_TEST_C_COMMON_H */
