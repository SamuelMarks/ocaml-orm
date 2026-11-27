/**
 * @file test_c_common.h
 * @module ocaml_orm_c_tests
 * @brief Minimal strict ISO C89 assertion macros shared by C89 test suites.
 */

#ifndef OCAML_ORM_TEST_C_COMMON_H
#define OCAML_ORM_TEST_C_COMMON_H

/* clang-format off */
#include "ocaml_orm_internal.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* clang-format on */

/** @brief Asserts boolean condition `cond`, printing file and line on failure. */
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

#endif /* OCAML_ORM_TEST_C_COMMON_H */
