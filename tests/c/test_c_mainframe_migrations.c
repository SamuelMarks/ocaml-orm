/**
 * @file test_c_mainframe_migrations.c
 * @module ocaml_orm_c_tests
 * @brief Exhaustive ISO C89 unit tests for `ocaml_orm_mainframe.c` (38-digit
 * decimals, COMP-3, Zoned, COMP, EBCDIC, UTF-16, Copybooks) and
 * `ocaml_orm_migrations.c` (migrations, DDL JSON parser, schema diff, sharding,
 * UUID v4, and ODBC/Db2 helpers).
 */

/* clang-format off */
#include "test_c_common.h"
/* clang-format on */

/**
 * @brief Writes text `content` into file `path`.
 * @param[in] path Destination file path.
 * @param[in] content NUL-terminated file contents.
 * @return 0 on success, 1 on failure.
 */
static int write_text_file(const char *path, const char *content) {
  FILE *fp = fopen(path, "wb");
  size_t len = strlen(content);
  if (!fp) {
    return 1;
  }
  if (len > 0u && fwrite(content, 1u, len, fp) != len) {
    fclose(fp);
    return 1;
  }
  fclose(fp);
  return 0;
}

/**
 * @brief Exercises 38-digit decimals, COMP-3, Zoned Decimal, COMP, EBCDIC, and
 * UTF-16 transcoders.
 * @return 0 on success, 1 on failure.
 */
static int test_decimal_and_ebcdic(void) {
  ocaml_orm_decimal_pod_t a;
  ocaml_orm_decimal_pod_t b;
  ocaml_orm_decimal_pod_t r;
  ocaml_orm_decimal_pod_t z;
  char *str = NULL;
  int64_t i64v = 0;
  int32_t cmp = 0;
  uint8_t *buf = NULL;
  size_t len = 0u;
  int cp;

  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_dec_from_str(NULL, &a));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_dec_from_str("1", NULL));
  T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX, ocaml_orm_dec_from_str("abc", &a));
  T_OK(ocaml_orm_dec_from_str("12345678901234567890.25", &a));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_dec_to_str(NULL, &str));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_dec_to_str(&a, NULL));
  T_OK(ocaml_orm_dec_to_str(&a, &str));
  T_ASSERT(strcmp(str, "12345678901234567890.25") == 0);
  T_OK(ocaml_orm_free_ptr(str));

  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_dec_from_i64(1, NULL));
  T_OK(ocaml_orm_dec_from_i64(-25, &b));
  T_OK(ocaml_orm_dec_from_str("2.5", &z));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_dec_to_i64(NULL, OCAML_ORM_ROUND_TRUNCATE, &i64v));
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_dec_to_i64(&z, OCAML_ORM_ROUND_TRUNCATE, NULL));
  T_ERR(OCAML_ORM_ERROR_DECIMAL_OVERFLOW,
        ocaml_orm_dec_to_i64(&a, OCAML_ORM_ROUND_TRUNCATE, &i64v));
  T_OK(ocaml_orm_dec_to_i64(&z, OCAML_ORM_ROUND_TRUNCATE, &i64v));
  T_ASSERT(i64v == 2);
  T_OK(ocaml_orm_dec_to_i64(&z, OCAML_ORM_ROUND_HALF_UP, &i64v));
  T_ASSERT(i64v == 3);
  T_OK(ocaml_orm_dec_to_i64(&z, OCAML_ORM_ROUND_HALF_EVEN, &i64v));
  T_ASSERT(i64v == 2);
  T_ERR(OCAML_ORM_ERROR_DECIMAL_INEXACT,
        ocaml_orm_dec_to_i64(&z, OCAML_ORM_ROUND_ERROR_IF_INEXACT, &i64v));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_dec_to_i64(&z, (ocaml_orm_round_mode_t)99, &i64v));

  {
    ocaml_orm_decimal_pod_t bad_p;
    ocaml_orm_decimal_pod_t max_d;
    static const uint8_t bad_c3[2] = {0xFFu, 0xFFu};
    static const uint8_t bad_zn[2] = {0x00u, 0x00u};
    static const uint8_t bad_u16[2] = {0xD8u, 0x00u};
    memset(&bad_p, 0, sizeof(bad_p));
    bad_p.is_nan = 1;
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX, ocaml_orm_dec_to_str(&bad_p, &str));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
          ocaml_orm_dec_to_i64(&bad_p, OCAML_ORM_ROUND_TRUNCATE, &i64v));

    T_OK(ocaml_orm_dec_from_str("99999999999999999999999999999999999999",
                                &max_d));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_dec_add(NULL, &b, &r));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_dec_add(&a, NULL, &r));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_dec_add(&a, &b, NULL));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX, ocaml_orm_dec_add(&bad_p, &b, &r));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX, ocaml_orm_dec_add(&a, &bad_p, &r));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_OVERFLOW,
          ocaml_orm_dec_add(&max_d, &max_d, &r));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_dec_sub(NULL, &b, &r));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_dec_sub(&a, NULL, &r));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_dec_sub(&a, &b, NULL));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX, ocaml_orm_dec_sub(&bad_p, &b, &r));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX, ocaml_orm_dec_sub(&a, &bad_p, &r));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_OVERFLOW, ocaml_orm_dec_sub(&max_d, &b, &r));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_mul(NULL, &b, 2, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_mul(&a, NULL, 2, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_mul(&a, &b, 2, OCAML_ORM_ROUND_HALF_UP, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_mul(&a, &b, -1, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_mul(&a, &b, 39, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_mul(&a, &b, 2, (ocaml_orm_round_mode_t)99, &r));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
          ocaml_orm_dec_mul(&bad_p, &b, 2, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
          ocaml_orm_dec_mul(&a, &bad_p, 2, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_OVERFLOW,
          ocaml_orm_dec_mul(&max_d, &max_d, 0, OCAML_ORM_ROUND_HALF_UP, &r));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_div(NULL, &b, 2, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_div(&a, NULL, 2, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_div(&a, &b, 2, OCAML_ORM_ROUND_HALF_UP, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_div(&a, &b, -1, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_div(&a, &b, 39, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_div(&a, &b, 2, (ocaml_orm_round_mode_t)99, &r));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
          ocaml_orm_dec_div(&bad_p, &b, 2, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
          ocaml_orm_dec_div(&a, &bad_p, 2, OCAML_ORM_ROUND_HALF_UP, &r));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_dec_cmp(NULL, &b, &cmp));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_dec_cmp(&a, NULL, &cmp));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_dec_cmp(&a, &b, NULL));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX, ocaml_orm_dec_cmp(&bad_p, &b, &cmp));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX, ocaml_orm_dec_cmp(&a, &bad_p, &cmp));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_rescale(NULL, 10, 2, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_rescale(&a, 10, 2, OCAML_ORM_ROUND_HALF_UP, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_rescale(&a, 0, 0, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_rescale(&a, 39, 0, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_rescale(&a, 10, -1, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_rescale(&a, 4, 5, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_rescale(&a, 10, 2, (ocaml_orm_round_mode_t)99, &r));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
          ocaml_orm_dec_rescale(&bad_p, 10, 2, OCAML_ORM_ROUND_HALF_UP, &r));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_OVERFLOW,
          ocaml_orm_dec_rescale(&a, 4, 0, OCAML_ORM_ROUND_HALF_UP, &r));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_to_comp3(NULL, 4, 2, 1, &buf, &len));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_to_comp3(&a, 4, 2, 1, NULL, &len));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_to_comp3(&a, 4, 2, 1, &buf, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_to_comp3(&a, -1, 2, 1, &buf, &len));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_to_comp3(&a, 2, -1, 1, &buf, &len));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_to_comp3(&a, 0, 0, 1, &buf, &len));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_to_comp3(&a, 38, 1, 1, &buf, &len));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
          ocaml_orm_dec_to_comp3(&bad_p, 4, 2, 1, &buf, &len));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_OVERFLOW,
          ocaml_orm_dec_to_comp3(&a, 2, 0, 1, &buf, &len));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_from_comp3(NULL, 2u, 0, &r));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_from_comp3(bad_c3, 2u, 0, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_from_comp3(bad_c3, 2u, -1, &r));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_from_comp3(bad_c3, 2u, 39, &r));
    T_ASSERT(ocaml_orm_dec_from_comp3(bad_c3, 2u, 0, &r) != OCAML_ORM_OK);

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_to_zoned(NULL, 4, 2, 1, 0, 0, 1, &buf, &len));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_to_zoned(&a, 4, 2, 1, 0, 0, 1, NULL, &len));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_to_zoned(&a, 4, 2, 1, 0, 0, 1, &buf, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_to_zoned(&a, -1, 2, 1, 0, 0, 1, &buf, &len));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_to_zoned(&a, 2, -1, 1, 0, 0, 1, &buf, &len));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_to_zoned(&a, 0, 0, 1, 0, 0, 1, &buf, &len));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_to_zoned(&a, 38, 1, 1, 0, 0, 1, &buf, &len));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_SYNTAX,
          ocaml_orm_dec_to_zoned(&bad_p, 4, 2, 1, 0, 0, 1, &buf, &len));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_OVERFLOW,
          ocaml_orm_dec_to_zoned(&a, 2, 0, 1, 0, 0, 1, &buf, &len));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_from_zoned(NULL, 2u, 0, 1, 0, 0, 1, &r));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_dec_from_zoned(bad_zn, 2u, 0, 1, 0, 0, 1, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_from_zoned(bad_zn, 2u, -1, 1, 0, 0, 1, &r));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_dec_from_zoned(bad_zn, 2u, 39, 1, 0, 0, 1, &r));
    T_ASSERT(ocaml_orm_dec_from_zoned(bad_zn, 2u, 0, 1, 0, 0, 1, &r) !=
             OCAML_ORM_OK);

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_i64_to_comp(1, 2u, 1, NULL, &len));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_i64_to_comp(1, 2u, 1, &buf, NULL));
    T_OK(ocaml_orm_i64_to_comp(1, 2u, 1, &buf, &len));
    T_OK(ocaml_orm_free_ptr(buf));
    T_OK(ocaml_orm_i64_to_comp(1, 8u, 1, &buf, &len));
    T_OK(ocaml_orm_free_ptr(buf));
    T_ERR(OCAML_ORM_ERROR_DECIMAL_OVERFLOW,
          ocaml_orm_i64_to_comp(999999, 2u, 1, &buf, &len));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_i64_from_comp(NULL, 2u, 1, 1, &i64v));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_i64_from_comp(bad_c3, 2u, 1, 1, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_i64_from_comp(bad_c3, 3u, 1, 1, &i64v));

    /* EBCDIC / PIC X / UTF-16 NULL, empty, codepage, and invalid UTF-8/16 */
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ebcdic_to_utf8(OCAML_ORM_CP_IBM037, NULL, 2u, &str));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_ebcdic_to_utf8(OCAML_ORM_CP_IBM037, bad_c3, 2u, NULL));
    T_ERR(OCAML_ORM_ERROR_CODEPAGE,
          ocaml_orm_ebcdic_to_utf8((ocaml_orm_codepage_t)99, bad_c3, 2u, &str));
    T_OK(ocaml_orm_ebcdic_to_utf8(OCAML_ORM_CP_IBM037, NULL, 0u, &str));
    T_OK(ocaml_orm_free_ptr(str));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_utf8_to_ebcdic(OCAML_ORM_CP_IBM037, NULL, 2u, &buf, &len));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_utf8_to_ebcdic(OCAML_ORM_CP_IBM037, "A", 1u, NULL, &len));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_utf8_to_ebcdic(OCAML_ORM_CP_IBM037, "A", 1u, &buf, NULL));
    T_OK(ocaml_orm_utf8_to_ebcdic(OCAML_ORM_CP_IBM037, NULL, 0u, &buf, &len));
    T_OK(ocaml_orm_free_ptr(buf));
    T_ASSERT(ocaml_orm_utf8_to_ebcdic(OCAML_ORM_CP_IBM037, "\xFF\xFF", 2u, &buf,
                                      &len) != OCAML_ORM_OK);

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_format_alpha(NULL, 4u, OCAML_ORM_CP_IBM037, 0, 0, &buf,
                                 &len));
    T_ERR(
        OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_format_alpha("A", 4u, OCAML_ORM_CP_IBM037, 0, 0, NULL, &len));
    T_ERR(
        OCAML_ORM_ERROR_NULL_POINTER,
        ocaml_orm_format_alpha("A", 4u, OCAML_ORM_CP_IBM037, 0, 0, &buf, NULL));
    T_ERR(
        OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_format_alpha("A", 0u, OCAML_ORM_CP_IBM037, 0, 0, &buf, &len));
    T_ERR(OCAML_ORM_ERROR_CODEPAGE,
          ocaml_orm_format_alpha("A", 4u, (ocaml_orm_codepage_t)99, 0, 0, &buf,
                                 &len));
    T_ASSERT(ocaml_orm_format_alpha("TOOLONG", 2u, OCAML_ORM_CP_IBM037, 0, 0,
                                    &buf, &len) != OCAML_ORM_OK);

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_extract_alpha(NULL, 4u, OCAML_ORM_CP_IBM037, 1, &str));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_extract_alpha(bad_c3, 2u, OCAML_ORM_CP_IBM037, 1, NULL));
    T_ERR(
        OCAML_ORM_ERROR_CODEPAGE,
        ocaml_orm_extract_alpha(bad_c3, 2u, (ocaml_orm_codepage_t)99, 1, &str));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_utf8_to_utf16(NULL, 2u, 1, &buf, &len));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_utf8_to_utf16("A", 1u, 1, NULL, &len));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_utf8_to_utf16("A", 1u, 1, &buf, NULL));
    T_OK(ocaml_orm_utf8_to_utf16(NULL, 0u, 1, &buf, &len));
    T_OK(ocaml_orm_free_ptr(buf));
    T_ASSERT(ocaml_orm_utf8_to_utf16("\xFF\xFF", 2u, 1, &buf, &len) !=
             OCAML_ORM_OK);

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_utf16_to_utf8(NULL, 2u, 1, &str));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_utf16_to_utf8(bad_u16, 2u, 1, NULL));
    T_OK(ocaml_orm_utf16_to_utf8(NULL, 0u, 1, &str));
    T_OK(ocaml_orm_free_ptr(str));
    T_ASSERT(ocaml_orm_utf16_to_utf8(bad_u16, 2u, 1, &str) != OCAML_ORM_OK);
  }

  T_OK(ocaml_orm_dec_add(&a, &b, &r));
  T_OK(ocaml_orm_dec_sub(&a, &b, &r));
  T_OK(ocaml_orm_dec_mul(&z, &b, 4, OCAML_ORM_ROUND_HALF_EVEN, &r));
  T_OK(ocaml_orm_dec_div(&b, &z, 4, OCAML_ORM_ROUND_HALF_UP, &r));
  T_OK(ocaml_orm_dec_from_i64(0, &z));
  T_ERR(OCAML_ORM_ERROR_DECIMAL_OVERFLOW,
        ocaml_orm_dec_div(&a, &z, 2, OCAML_ORM_ROUND_HALF_UP, &r));
  T_OK(ocaml_orm_dec_cmp(&b, &a, &cmp));
  T_ASSERT(cmp < 0);
  T_OK(ocaml_orm_dec_rescale(&a, 30, 1, OCAML_ORM_ROUND_HALF_UP, &r));

  /* COMP-3, Zoned, and COMP */
  T_OK(ocaml_orm_dec_from_str("-123.45", &a));
  T_OK(ocaml_orm_dec_to_comp3(&a, 5, 2, 1, &buf, &len));
  T_OK(ocaml_orm_dec_from_comp3(buf, len, 2, &r));
  T_OK(ocaml_orm_dec_cmp(&a, &r, &cmp));
  T_ASSERT(cmp == 0);
  T_OK(ocaml_orm_free_ptr(buf));

  T_OK(ocaml_orm_dec_to_zoned(&a, 5, 2, 1, 0, 0, 1, &buf, &len));
  T_OK(ocaml_orm_dec_from_zoned(buf, len, 2, 1, 0, 0, 1, &r));
  T_OK(ocaml_orm_dec_cmp(&a, &r, &cmp));
  T_ASSERT(cmp == 0);
  T_OK(ocaml_orm_free_ptr(buf));

  T_OK(ocaml_orm_dec_to_zoned(&a, 5, 2, 1, 1, 1, 0, &buf, &len));
  T_OK(ocaml_orm_dec_from_zoned(buf, len, 2, 1, 1, 1, 0, &r));
  T_OK(ocaml_orm_free_ptr(buf));

  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_i64_to_comp(42, 3u, 1, &buf, &len));
  T_OK(ocaml_orm_i64_to_comp(-12345, 4u, 1, &buf, &len));
  T_OK(ocaml_orm_i64_from_comp(buf, 4u, 1, 1, &i64v));
  T_ASSERT(i64v == -12345);
  T_OK(ocaml_orm_free_ptr(buf));

  /* EBCDIC codepages & PIC X formatting */
  for (cp = 0; cp <= (int)OCAML_ORM_CP_IBM1140; cp++) {
    T_OK(ocaml_orm_utf8_to_ebcdic((ocaml_orm_codepage_t)cp, "HELLO-01", 8u,
                                  &buf, &len));
    T_OK(ocaml_orm_ebcdic_to_utf8((ocaml_orm_codepage_t)cp, buf, len, &str));
    T_ASSERT(strcmp(str, "HELLO-01") == 0);
    T_OK(ocaml_orm_free_ptr(buf));
    T_OK(ocaml_orm_free_ptr(str));
  }
  T_ERR(
      OCAML_ORM_ERROR_CODEPAGE,
      ocaml_orm_utf8_to_ebcdic((ocaml_orm_codepage_t)99, "A", 1u, &buf, &len));

  T_OK(
      ocaml_orm_format_alpha("ABC", 6u, OCAML_ORM_CP_IBM037, 0, 0, &buf, &len));
  T_ASSERT(len == 6u && buf[5] == 0x40u);
  T_OK(ocaml_orm_extract_alpha(buf, 6u, OCAML_ORM_CP_IBM037, 1, &str));
  T_ASSERT(strcmp(str, "ABC") == 0);
  T_OK(ocaml_orm_free_ptr(buf));
  T_OK(ocaml_orm_free_ptr(str));

  /* UTF-16BE & UTF-16LE */
  T_OK(ocaml_orm_utf8_to_utf16("DB2", 3u, 1, &buf, &len));
  T_ASSERT(len == 6u);
  T_OK(ocaml_orm_utf16_to_utf8(buf, len, 1, &str));
  T_ASSERT(strcmp(str, "DB2") == 0);
  T_OK(ocaml_orm_free_ptr(buf));
  T_OK(ocaml_orm_free_ptr(str));

  T_OK(ocaml_orm_utf8_to_utf16("DB2", 3u, 0, &buf, &len));
  T_OK(ocaml_orm_utf16_to_utf8(buf, len, 0, &str));
  T_ASSERT(strcmp(str, "DB2") == 0);
  T_OK(ocaml_orm_free_ptr(str));
  T_ERR(OCAML_ORM_ERROR_CODEPAGE, ocaml_orm_utf16_to_utf8(buf, 3u, 0, &str));
  T_ASSERT(str == NULL);
  T_OK(ocaml_orm_free_ptr(buf));

  return 0;
}

/**
 * @brief Exercises COBOL Copybook parsing, level-88 validation, wire packing,
 * DDL generation, and SQL CRUD.
 * @return 0 on success, 1 on failure.
 */
static int test_copybook_and_crud(void) {
  static const char *cpy_src = "01 ACCT-REC.\n"
                               "   05 ACCT-ID PIC 9(9) COMP.\n"
                               "   05 ACCT-STATUS PIC X(1).\n"
                               "      88 STATUS-OPEN VALUE 'O'.\n"
                               "      88 STATUS-CLOSED VALUE 'C'.\n"
                               "   05 ACCT-BAL PIC S9(7)V99 COMP-3.\n";
  static const char *cpy_str_pk = "01 CODE-REC.\n"
                                  "   05 CODE-KEY PIC X(4).\n"
                                  "   05 CODE-VAL PIC 9(4) COMP.\n";
  ocaml_orm_copybook_t *cpy = NULL;
  ocaml_orm_copybook_t *cpy_file = NULL;
  ocaml_orm_copybook_t *cpy2 = NULL;
  ocaml_orm_cpy_info_t info;
  ocaml_orm_col_info_t finfo;
  ocaml_orm_db_t *db = NULL;
  char *ddl = NULL;
  char *gen_cpy = NULL;
  char *unpacked = NULL;
  uint8_t *wire = NULL;
  size_t wlen = 0u;
  uint8_t *wire_out = NULL;
  size_t wlen_out = 0u;
  const char *tmp_cpy = "test_tmp_acct.cpy";

  T_ASSERT(write_text_file(tmp_cpy, cpy_src) == 0);
  T_OK(ocaml_orm_cpy_parse_file(tmp_cpy, OCAML_ORM_CPY_FREE, &cpy_file));
  remove(tmp_cpy);
  T_OK(ocaml_orm_cpy_free(cpy_file));

  T_OK(ocaml_orm_cpy_parse_str(cpy_src, OCAML_ORM_CPY_FREE, &cpy));
  T_OK(ocaml_orm_cpy_get_info(cpy, &info));
  T_ASSERT(info.field_count == 3u && info.total_byte_size > 0u);
  T_OK(ocaml_orm_cpy_get_field_info(cpy, 0u, &finfo));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE,
        ocaml_orm_cpy_get_field_info(cpy, 99u, &finfo));

  T_OK(ocaml_orm_cpy_emit_ddl(cpy, OCAML_ORM_DIALECT_DB2, &ddl));
  T_ASSERT(ddl != NULL);
  T_OK(ocaml_orm_sql_to_cpy(ddl, OCAML_ORM_CPY_FREE, 1, &gen_cpy));
  T_ASSERT(gen_cpy != NULL);
  T_OK(ocaml_orm_free_ptr(gen_cpy));
  T_OK(ocaml_orm_free_ptr(ddl));

  T_OK(ocaml_orm_cpy_validate_88(
      cpy, "{\"acct_id\":101,\"acct_status\":\"O\",\"acct_bal\":\"50.25\"}"));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_cpy_validate_88(
            cpy,
            "{\"acct_id\":101,\"acct_status\":\"Z\",\"acct_bal\":\"50.25\"}"));

  T_OK(ocaml_orm_cpy_pack_wire(
      cpy, "{\"acct_id\":101,\"acct_status\":\"O\",\"acct_bal\":\"50.25\"}",
      OCAML_ORM_CP_IBM037, 1, &wire, &wlen));
  T_OK(ocaml_orm_cpy_unpack_wire(cpy, wire, wlen, OCAML_ORM_CP_IBM037, 1,
                                 &unpacked));
  T_ASSERT(strstr(unpacked, "101") != NULL);
  T_OK(ocaml_orm_free_ptr(unpacked));

  /* Copybook-backed SQL CRUD (int32 PK & string PK) */
  T_OK(ocaml_orm_connect("sqlite://:memory:", &db));
  T_OK(ocaml_orm_cpy_crud_create_table(db, cpy, OCAML_ORM_DIALECT_SQLITE));
  T_OK(ocaml_orm_cpy_crud_insert(db, cpy, wire, wlen, OCAML_ORM_CP_IBM037, 1));
  T_OK(ocaml_orm_cpy_crud_upsert(db, cpy, wire, wlen, OCAML_ORM_CP_IBM037, 1));
  T_OK(ocaml_orm_cpy_crud_update(db, cpy, wire, wlen, OCAML_ORM_CP_IBM037, 1));
  T_OK(ocaml_orm_cpy_crud_find_i32(db, cpy, 101, OCAML_ORM_CP_IBM037, 1,
                                   &wire_out, &wlen_out));
  T_ASSERT(wlen_out == wlen);
  T_OK(ocaml_orm_free_ptr(wire_out));
  T_OK(ocaml_orm_cpy_crud_delete_i32(db, cpy, 101));
  T_OK(ocaml_orm_free_ptr(wire));

  T_OK(ocaml_orm_cpy_parse_str(cpy_str_pk, OCAML_ORM_CPY_FREE, &cpy2));
  T_OK(ocaml_orm_cpy_crud_create_table(db, cpy2, OCAML_ORM_DIALECT_SQLITE));
  T_OK(ocaml_orm_cpy_pack_wire(cpy2, "{\"code_key\":\"ABCD\",\"code_val\":7}",
                               OCAML_ORM_CP_IBM037, 1, &wire, &wlen));
  T_OK(ocaml_orm_cpy_crud_insert(db, cpy2, wire, wlen, OCAML_ORM_CP_IBM037, 1));
  T_OK(ocaml_orm_cpy_crud_find_str(db, cpy2, "ABCD", OCAML_ORM_CP_IBM037, 1,
                                   &wire_out, &wlen_out));
  T_OK(ocaml_orm_free_ptr(wire_out));
  T_OK(ocaml_orm_free_ptr(wire));

  T_OK(ocaml_orm_cpy_free(cpy2));
  T_OK(ocaml_orm_cpy_free(cpy));
  {
    /* Exercise rich COBOL AST types, EXEC SQL PK, standalone 77, filler-only,
     * AUTO/FIXED formats, long names, and all NULL/closed/bad-wire guards. */
    struct ocaml_orm_copybook closed_cpy;
    struct ocaml_orm_db closed_db;
    ocaml_orm_copybook_t *rich_c = NULL;
    ocaml_orm_copybook_t *s77_c = NULL;
    static const uint8_t bad_wire[1] = {0xFFu};
    static const char *rich_src = "EXEC SQL DECLARE R_T TABLE\n"
                                  "  (SUB_ID BIGINT NOT NULL,\n"
                                  "   RAW_B CHAR(4) FOR BIT DATA,\n"
                                  "   PRIMARY KEY (SUB_ID))\n"
                                  "END-EXEC.\n"
                                  "01 R-REC.\n"
                                  "   05 FILLER PIC X(2).\n"
                                  "   05 GRP.\n"
                                  "      10 SUB-ID PIC 9(12) COMP.\n"
                                  "   05 RA PIC X(4).\n"
                                  "   05 RB REDEFINES RA PIC 9(4).\n"
                                  "   05 AR PIC X(2) OCCURS 2 TIMES.\n"
                                  "   05 F1 COMP-1.\n"
                                  "   05 F2 COMP-2.\n"
                                  "   05 RAW-B PIC X(4).\n"
                                  "   05 VC.\n"
                                  "      49 VC-L PIC S9(4) COMP.\n"
                                  "      49 VC-T PIC X(8).\n"
                                  "   66 RN RENAMES RA.\n"
                                  "77 SD PIC 9(18)V99.\n";
    static const char *only77_src = "01 EMPTY-GRP.\n"
                                    "   05 FILLER PIC X(2).\n"
                                    "77 S77-KEY PIC 9(4) COMP.\n";
    static const char *filler_only_src = "01 FILL-ONLY.\n"
                                         "   05 FILLER PIC X(4).\n";

    memset(&closed_cpy, 0, sizeof(closed_cpy));
    memset(&closed_db, 0, sizeof(closed_db));

    T_OK(ocaml_orm_cpy_parse_str(rich_src, OCAML_ORM_CPY_AUTO, &rich_c));
    T_OK(ocaml_orm_cpy_free(rich_c));

    T_OK(ocaml_orm_cpy_parse_str(only77_src, OCAML_ORM_CPY_FREE, &s77_c));
    T_OK(ocaml_orm_cpy_free(s77_c));

    /* Cover cpy_fill_col_info >18 int digits & integer COMP-3 +
     * nested/66/redefines/occurs/varchar PK scan */
    {
      ocaml_orm_copybook_t *edge_c = NULL;
      static const char *edge_pk_src =
          "01 EDGE-PK-REC.\n"
          "   05 FILLER PIC X(2).\n"
          "   05 SKIP-ARR PIC X(2) OCCURS 2 TIMES.\n"
          "   05 GRP-EMPTY.\n"
          "      10 FILLER PIC X(2).\n"
          "   05 GRP-NESTED.\n"
          "      10 NESTED-ID PIC 9(4) COMP.\n"
          "   05 BIG-INT20 PIC 9(20).\n"
          "   05 PACKED-I5 PIC S9(5) COMP-3.\n";
      static const char *vc_pk_src = "01 VC-PK-REC.\n"
                                     "   05 VC-PK.\n"
                                     "      49 VC-PK-L PIC S9(4) COMP.\n"
                                     "      49 VC-PK-T PIC X(8).\n";
      static const char *r66_pk_src = "01 R66-REC.\n"
                                      "   05 GRP1.\n"
                                      "      10 FILLER PIC X(2).\n"
                                      "   66 RN1 RENAMES GRP1.\n"
                                      "   05 GRP2 REDEFINES GRP1.\n"
                                      "      10 FILLER PIC X(2).\n"
                                      "   05 REAL-PK PIC 9(4).\n";
      T_OK(ocaml_orm_cpy_parse_str(edge_pk_src, OCAML_ORM_CPY_FREE, &edge_c));
      T_OK(ocaml_orm_cpy_free(edge_c));
      T_OK(ocaml_orm_cpy_parse_str(vc_pk_src, OCAML_ORM_CPY_FREE, &edge_c));
      T_OK(ocaml_orm_cpy_free(edge_c));
      T_OK(ocaml_orm_cpy_parse_str(r66_pk_src, OCAML_ORM_CPY_FREE, &edge_c));
      T_OK(ocaml_orm_cpy_free(edge_c));
    }

    T_ERR(
        OCAML_ORM_ERROR_COPYBOOK_SYNTAX,
        ocaml_orm_cpy_parse_str(filler_only_src, OCAML_ORM_CPY_FREE, &rich_c));
    T_ERR(OCAML_ORM_ERROR_COPYBOOK_SYNTAX,
          ocaml_orm_cpy_parse_str("NOT VALID COBOL", OCAML_ORM_CPY_FIXED,
                                  &rich_c));

    /* Long record name >= 128 bytes to hit mf_copy_bounded truncation */
    {
      c_orm_cobol_record_t fake_rec;
      c_orm_cobol_field_t fake_fld;
      struct ocaml_orm_schema dummy_s;
      struct ocaml_orm_copybook fake_cpy;
      char long_nm[140];
      char t_nm[2];
      char c_nm[2];
      char cb_nm[2];
      memset(long_nm, 'A', sizeof(long_nm) - 1u);
      long_nm[sizeof(long_nm) - 1u] = '\0';
      t_nm[0] = 'T';
      t_nm[1] = '\0';
      c_nm[0] = 'c';
      c_nm[1] = '\0';
      cb_nm[0] = 'C';
      cb_nm[1] = '\0';
      memset(&fake_rec, 0, sizeof(fake_rec));
      memset(&fake_fld, 0, sizeof(fake_fld));
      memset(&dummy_s, 0, sizeof(dummy_s));
      memset(&fake_cpy, 0, sizeof(fake_cpy));
      fake_rec.record_name = long_nm;
      fake_rec.sql_table_name = t_nm;
      fake_rec.fields = &fake_fld;
      fake_rec.num_fields = 1u;
      fake_rec.total_byte_size = 4u;
      fake_fld.c_name = c_nm;
      fake_fld.cobol_name = cb_nm;
      fake_fld.total_byte_size = 4u;
      fake_cpy.rec = &fake_rec;
      fake_cpy.synth_schema = &dummy_s;
      fake_cpy.is_open = 1;
      T_OK(ocaml_orm_cpy_get_info(&fake_cpy, &info));
      T_ASSERT(strlen(info.record_name) == sizeof(info.record_name) - 1u);
    }

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_parse_file(NULL, OCAML_ORM_CPY_FREE, &rich_c));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_parse_file("x.cpy", OCAML_ORM_CPY_FREE, NULL));
    T_ERR(
        OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_cpy_parse_file("x.cpy", (ocaml_orm_cpy_format_t)99, &rich_c));
    T_ASSERT(ocaml_orm_cpy_parse_file("/no/such/file.cpy", OCAML_ORM_CPY_FREE,
                                      &rich_c) != OCAML_ORM_OK);

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_parse_str(NULL, OCAML_ORM_CPY_FREE, &rich_c));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_parse_str(cpy_src, OCAML_ORM_CPY_FREE, NULL));
    T_ERR(
        OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_cpy_parse_str(cpy_src, (ocaml_orm_cpy_format_t)99, &rich_c));

    T_OK(ocaml_orm_cpy_parse_str(cpy_src, OCAML_ORM_CPY_FREE, &rich_c));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_cpy_get_info(NULL, &info));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_cpy_get_info(rich_c, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_cpy_get_field_info(&closed_cpy, 0u, &finfo));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_get_field_info(rich_c, 0u, NULL));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_emit_ddl(rich_c, OCAML_ORM_DIALECT_SQLITE, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_cpy_emit_ddl(&closed_cpy, OCAML_ORM_DIALECT_SQLITE, &ddl));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_cpy_emit_ddl(rich_c, (ocaml_orm_dialect_t)99, &ddl));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_sql_to_cpy(NULL, OCAML_ORM_CPY_FREE, 0, &gen_cpy));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_sql_to_cpy("CREATE TABLE t(x INT);", OCAML_ORM_CPY_FREE, 0,
                               NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_sql_to_cpy("CREATE TABLE t(x INT);",
                               (ocaml_orm_cpy_format_t)99, 0, &gen_cpy));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_validate_88(rich_c, NULL));
    T_ASSERT(ocaml_orm_cpy_validate_88(rich_c, "NOT JSON") != OCAML_ORM_OK);

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_pack_wire(rich_c, NULL, OCAML_ORM_CP_IBM037, 1, &wire,
                                  &wlen));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_pack_wire(rich_c, "{}", OCAML_ORM_CP_IBM037, 1, NULL,
                                  &wlen));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_pack_wire(rich_c, "{}", OCAML_ORM_CP_IBM037, 1, &wire,
                                  NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_cpy_pack_wire(&closed_cpy, "{}", OCAML_ORM_CP_IBM037, 1,
                                  &wire, &wlen));
    T_ERR(OCAML_ORM_ERROR_CODEPAGE,
          ocaml_orm_cpy_pack_wire(rich_c, "{}", (ocaml_orm_codepage_t)99, 1,
                                  &wire, &wlen));
    T_ASSERT(ocaml_orm_cpy_pack_wire(rich_c, "NOT JSON", OCAML_ORM_CP_IBM037, 1,
                                     &wire, &wlen) != OCAML_ORM_OK);
    T_ASSERT(ocaml_orm_cpy_pack_wire(rich_c, "{\"acct_bal\":\"bad\"}",
                                     OCAML_ORM_CP_IBM037, 1, &wire,
                                     &wlen) != OCAML_ORM_OK);

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_unpack_wire(rich_c, NULL, 1u, OCAML_ORM_CP_IBM037, 1,
                                    &unpacked));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_unpack_wire(rich_c, bad_wire, 1u, OCAML_ORM_CP_IBM037,
                                    1, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_cpy_unpack_wire(&closed_cpy, bad_wire, 1u,
                                    OCAML_ORM_CP_IBM037, 1, &unpacked));
    T_ERR(OCAML_ORM_ERROR_CODEPAGE,
          ocaml_orm_cpy_unpack_wire(rich_c, bad_wire, 1u,
                                    (ocaml_orm_codepage_t)99, 1, &unpacked));
    T_ASSERT(ocaml_orm_cpy_unpack_wire(rich_c, bad_wire, 1u,
                                       OCAML_ORM_CP_IBM037, 1,
                                       &unpacked) != OCAML_ORM_OK);

    /* Copybook CRUD error guards */
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_cpy_crud_create_table(db, &closed_cpy,
                                          OCAML_ORM_DIALECT_SQLITE));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_cpy_crud_create_table(db, rich_c, (ocaml_orm_dialect_t)99));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_cpy_crud_insert(db, &closed_cpy, bad_wire, 1u,
                                    OCAML_ORM_CP_IBM037, 1));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_crud_insert(db, rich_c, NULL, 1u, OCAML_ORM_CP_IBM037,
                                    1));
    T_ERR(OCAML_ORM_ERROR_CODEPAGE,
          ocaml_orm_cpy_crud_insert(db, rich_c, bad_wire, 1u,
                                    (ocaml_orm_codepage_t)99, 1));
    T_ASSERT(ocaml_orm_cpy_crud_insert(db, rich_c, bad_wire, 1u,
                                       OCAML_ORM_CP_IBM037, 1) != OCAML_ORM_OK);

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_cpy_crud_upsert(db, &closed_cpy, bad_wire, 1u,
                                    OCAML_ORM_CP_IBM037, 1));
    T_ASSERT(ocaml_orm_cpy_crud_upsert(db, rich_c, bad_wire, 1u,
                                       OCAML_ORM_CP_IBM037, 1) != OCAML_ORM_OK);

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_crud_find_i32(db, rich_c, 1, OCAML_ORM_CP_IBM037, 1,
                                      NULL, &wlen_out));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_crud_find_i32(db, rich_c, 1, OCAML_ORM_CP_IBM037, 1,
                                      &wire_out, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_cpy_crud_find_i32(db, &closed_cpy, 1, OCAML_ORM_CP_IBM037,
                                      1, &wire_out, &wlen_out));
    T_ERR(OCAML_ORM_ERROR_NOT_FOUND,
          ocaml_orm_cpy_crud_find_i32(db, rich_c, 9999, OCAML_ORM_CP_IBM037, 1,
                                      &wire_out, &wlen_out));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_crud_find_str(db, rich_c, NULL, OCAML_ORM_CP_IBM037, 1,
                                      &wire_out, &wlen_out));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_crud_find_str(db, rich_c, "X", OCAML_ORM_CP_IBM037, 1,
                                      NULL, &wlen_out));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_cpy_crud_find_str(db, rich_c, "X", OCAML_ORM_CP_IBM037, 1,
                                      &wire_out, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_cpy_crud_find_str(db, &closed_cpy, "X", OCAML_ORM_CP_IBM037,
                                      1, &wire_out, &wlen_out));
    T_ERR(OCAML_ORM_ERROR_NOT_FOUND,
          ocaml_orm_cpy_crud_find_str(db, rich_c, "NOPE", OCAML_ORM_CP_IBM037,
                                      1, &wire_out, &wlen_out));

    /* Test cpy_pack_from_row_buf bad codepage & overflow via find_i32 */
    T_OK(ocaml_orm_cpy_pack_wire(
        rich_c, "{\"acct_id\":55,\"acct_status\":\"O\",\"acct_bal\":\"1.00\"}",
        OCAML_ORM_CP_IBM037, 1, &wire, &wlen));
    T_OK(ocaml_orm_cpy_crud_insert(db, rich_c, wire, wlen, OCAML_ORM_CP_IBM037,
                                   1));
    T_ERR(OCAML_ORM_ERROR_CODEPAGE,
          ocaml_orm_cpy_crud_find_i32(db, rich_c, 55, (ocaml_orm_codepage_t)99,
                                      1, &wire_out, &wlen_out));
    T_OK(ocaml_orm_exec_raw(
        db,
        "UPDATE ACCT_REC SET acct_bal = '9999999999.99' WHERE acct_id = 55;"));
    T_ASSERT(ocaml_orm_cpy_crud_find_i32(db, rich_c, 55, OCAML_ORM_CP_IBM037, 1,
                                         &wire_out, &wlen_out) != OCAML_ORM_OK);
    T_OK(ocaml_orm_free_ptr(wire));

    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_cpy_crud_update(db, &closed_cpy, bad_wire, 1u,
                                    OCAML_ORM_CP_IBM037, 1));
    T_ASSERT(ocaml_orm_cpy_crud_update(db, rich_c, bad_wire, 1u,
                                       OCAML_ORM_CP_IBM037, 1) != OCAML_ORM_OK);
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_cpy_crud_delete_i32(db, &closed_cpy, 1));

    T_OK(ocaml_orm_cpy_free(rich_c));
    {
      ocaml_orm_copybook_t *empty_h = NULL;
      T_OK(ocaml_orm_calloc(1u, sizeof(*empty_h), (void **)&empty_h));
      T_OK(ocaml_orm_cpy_free(empty_h));
    }
  }
  T_OK(ocaml_orm_disconnect(db));
  return 0;
}

/**
 * @brief Exercises migrations, SQL DDL JSON parser, schema diff, sharding,
 * UUID v4, and ODBC/Db2 helpers.
 * @return 0 on success, 1 on failure.
 */
static int test_migrations_sharding_enterprise(void) {
  ocaml_orm_db_t *db1 = NULL;
  ocaml_orm_db_t *db2 = NULL;
  ocaml_orm_migration_t *mig = NULL;
  ocaml_orm_schema_t *s_old = NULL;
  ocaml_orm_schema_t *s_new = NULL;
  ocaml_orm_shard_t *sh = NULL;
  ocaml_orm_rs_t *rs = NULL;
  int32_t applied = 0;
  int valid = 0;
  char *ver = NULL;
  int32_t ver_cnt = 0;
  char *json = NULL;
  char *up_sql = NULL;
  char *down_sql = NULL;
  char *idx_sql = NULL;
  char *uuid = NULL;
  char *sqlstate = NULL;
  size_t sidx = 0u;
  size_t rows = 0u;
  int32_t cidx = 0;
  int iso;

  T_ASSERT(test_mkdir_clean("test_mig_dir") == 0);
  T_ASSERT(write_text_file("test_mig_dir/2026010101_init.up.sql",
                           "CREATE TABLE m_t (id INTEGER PRIMARY KEY);") == 0);
  T_ASSERT(write_text_file("test_mig_dir/2026010101_init.down.sql",
                           "DROP TABLE m_t;") == 0);

  T_OK(ocaml_orm_connect("sqlite://:memory:", &db1));
  T_OK(ocaml_orm_mig_init(db1, "test_mig_dir", &mig));
  T_OK(ocaml_orm_mig_version(mig, &ver, &ver_cnt));
  T_ASSERT(ver_cnt == 0 && strcmp(ver, "") == 0);
  T_OK(ocaml_orm_free_ptr(ver));

  T_OK(ocaml_orm_mig_up(mig, 1, &applied));
  T_ASSERT(applied == 1);
  T_OK(ocaml_orm_mig_up(mig, 0, &applied));
  T_ASSERT(applied == 1);
  T_OK(ocaml_orm_mig_verify(mig, &valid));
  T_ASSERT(valid == 1);
  T_OK(ocaml_orm_mig_version(mig, &ver, &ver_cnt));
  T_ASSERT(ver_cnt == 1);
  T_OK(ocaml_orm_free_ptr(ver));

  /* Tamper detection */
  T_ASSERT(write_text_file("test_mig_dir/2026010101_init.up.sql",
                           "CREATE TABLE m_t (id INT, x INT);") == 0);
  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_mig_verify(mig, &valid));
  T_ASSERT(valid == 0);

  T_OK(ocaml_orm_inspect_table(db1, "m_t", &rs));
  T_OK(ocaml_orm_rs_free(rs));

  T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_mig_down(mig, 0u, 0));
  T_OK(ocaml_orm_mig_down(mig, 1u, 1));
  T_OK(ocaml_orm_mig_down(mig, 1u, 0));
  T_OK(ocaml_orm_mig_free(mig));
  T_ASSERT(test_rmdir_rf("test_mig_dir") == 0);

  /* SQL DDL JSON parser & schema diff + index DDL */
  T_ERR(OCAML_ORM_ERROR_PARSE, ocaml_orm_sql_parse_ddl_json("", &json));
  T_OK(ocaml_orm_sql_parse_ddl_json(
      "CREATE TABLE p (id INT PRIMARY KEY, name VARCHAR(32) NOT NULL);\n"
      "CREATE TABLE c (id BIGINT, pid INT, amt DECIMAL(10,2), flag BOOLEAN, "
      "raw BLOB, score DOUBLE, PRIMARY KEY (id), FOREIGN KEY (pid) REFERENCES "
      "p(id));",
      &json));
  T_ASSERT(strstr(json, "\"DECIMAL\"") != NULL &&
           strstr(json, "\"fk_table\":\"p\"") != NULL);
  T_OK(ocaml_orm_free_ptr(json));

  T_OK(ocaml_orm_schema_new("diff_t", &s_old));
  T_OK(ocaml_orm_schema_add_col(s_old, "id", OCAML_ORM_COL_INT32, 1, 0, 0, 0, 0,
                                &cidx));
  T_OK(ocaml_orm_schema_seal(s_old));
  T_OK(ocaml_orm_schema_new("diff_t", &s_new));
  T_OK(ocaml_orm_schema_add_col(s_new, "id", OCAML_ORM_COL_INT32, 1, 0, 0, 0, 0,
                                &cidx));
  T_OK(ocaml_orm_schema_add_col(s_new, "extra", OCAML_ORM_COL_TEXT, 0, 0, 1, 0,
                                0, &cidx));
  T_OK(ocaml_orm_schema_seal(s_new));
  T_OK(ocaml_orm_schema_diff_sql(s_old, s_new, OCAML_ORM_DIALECT_POSTGRES,
                                 &up_sql, &down_sql));
  T_OK(ocaml_orm_free_ptr(up_sql));
  T_OK(ocaml_orm_free_ptr(down_sql));
  T_OK(ocaml_orm_schema_free(s_old));
  T_OK(ocaml_orm_schema_free(s_new));

  T_OK(ocaml_orm_emit_create_index_sql("t", "idx_t", "col", 1, &idx_sql));
  T_OK(ocaml_orm_free_ptr(idx_sql));
  T_OK(ocaml_orm_emit_drop_index_sql("idx_t", &idx_sql));
  T_OK(ocaml_orm_free_ptr(idx_sql));

  /* Sharding & scatter-gather */
  T_OK(ocaml_orm_connect("sqlite://:memory:", &db2));
  T_OK(ocaml_orm_exec_raw(
      db1, "CREATE TABLE sh_t (v INT); INSERT INTO sh_t VALUES (10);"));
  T_OK(ocaml_orm_exec_raw(
      db2, "CREATE TABLE sh_t (v INT); INSERT INTO sh_t VALUES (20);"));
  T_OK(ocaml_orm_shard_create(2u, &sh));
  T_OK(ocaml_orm_shard_add_node(sh, 0u, db1));
  T_OK(ocaml_orm_shard_add_node(sh, 1u, db2));
  T_ERR(OCAML_ORM_ERROR_OUT_OF_RANGE, ocaml_orm_shard_add_node(sh, 2u, db1));
  T_OK(ocaml_orm_shard_route_str(sh, "tenant-a", &sidx));
  T_ASSERT(sidx < 2u);
  T_OK(ocaml_orm_shard_route_i64(sh, 42, &sidx));
  T_ASSERT(sidx < 2u);
  T_OK(ocaml_orm_shard_scatter_gather_sql(sh, "SELECT v FROM sh_t;", &rs));
  T_OK(ocaml_orm_rs_row_count(rs, &rows));
  T_ASSERT(rows == 2u);
  T_OK(ocaml_orm_rs_free(rs));
  T_OK(ocaml_orm_shard_free(sh));

  /* UUID v4 + ODBC/Db2 helpers + full migrations/inspect/sharding edge cases */
  T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_uuid_v4(NULL));
  T_OK(ocaml_orm_uuid_v4(&uuid));
  T_ASSERT(strlen(uuid) == 36u && uuid[14] == '4');
  T_OK(ocaml_orm_free_ptr(uuid));
  {
    extern const char *c_orm_mock_urandom_path;
    c_orm_mock_urandom_path = "/no/such/urandom";
    T_ERR(OCAML_ORM_ERROR_CRYPTO, ocaml_orm_uuid_v4(&uuid));
    c_orm_mock_urandom_path = NULL;
  }

  {
    struct ocaml_orm_db closed_db;
    struct ocaml_orm_migration closed_mig;
    struct ocaml_orm_shard closed_sh;
    ocaml_orm_schema_t *unsealed = NULL;
    static const char *drv_names[7] = {
        "postgres", "postgresql", "mysql", "mariadb", "db2", "odbc", NULL};
    int k;

    memset(&closed_db, 0, sizeof(closed_db));
    memset(&closed_mig, 0, sizeof(closed_mig));
    memset(&closed_sh, 0, sizeof(closed_sh));

    /* Migrations NULL / closed / missing file / SQL error guards */
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_mig_init(NULL, "d", &mig));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_mig_init(db1, NULL, &mig));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_mig_init(db1, "d", NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_mig_init(&closed_db, "d", &mig));
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_mig_init(db1, "", &mig));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_mig_up(NULL, 0, NULL));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_mig_up(NULL, 0, &applied));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_mig_up(&closed_mig, 0, &applied));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_mig_down(NULL, 1u, 0));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_mig_verify(NULL, NULL));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_mig_verify(NULL, &valid));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_mig_verify(&closed_mig, &valid));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_mig_version(NULL, NULL, &ver_cnt));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_mig_version(NULL, &ver, NULL));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_mig_version(NULL, &ver, &ver_cnt));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_mig_version(&closed_mig, &ver, &ver_cnt));

    /* Migration dry-run when already applied (n_disk == before) & missing file
     * verify */
    T_ASSERT(test_mkdir_clean("test_mig_2") == 0);
    T_ASSERT(write_text_file("test_mig_2/2026020101_a.up.sql",
                             "CREATE TABLE m2_a (id INT);") == 0);
    T_ASSERT(write_text_file("test_mig_2/2026020102_b.up.sql",
                             "CREATE TABLE m2_b (id INT);") == 0);
    T_OK(ocaml_orm_mig_init(db1, "test_mig_2", &mig));
    T_OK(ocaml_orm_mig_up(mig, 0, &applied));
    T_OK(ocaml_orm_mig_up(mig, 1, &applied)); /* n_disk == before -> 0 */
    T_ASSERT(applied == 0);
    remove(
        "test_mig_2/2026020102_b.up.sql"); /* applied file missing on disk! */
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_mig_verify(mig, &valid));
    /* Bad SQL migration failure & missing dir failure */
    T_ASSERT(write_text_file("test_mig_2/2026020103_bad.up.sql",
                             "INVALID SQL;") == 0);
    T_ASSERT(ocaml_orm_mig_up(mig, 0, &applied) != OCAML_ORM_OK);
    T_ASSERT(test_rmdir_rf("test_mig_2") == 0);
    T_ASSERT(ocaml_orm_mig_up(mig, 1, &applied) != OCAML_ORM_OK);
    T_ASSERT(ocaml_orm_mig_verify(mig, &valid) != OCAML_ORM_OK);
    /* Drop schema_migrations table so mig_count_applied / get_applied fails */
    T_OK(ocaml_orm_exec_raw(db1, "DROP TABLE _c_orm_migrations;"));
    T_ASSERT(ocaml_orm_mig_up(mig, 0, &applied) != OCAML_ORM_OK);
    T_ASSERT(ocaml_orm_mig_verify(mig, &valid) != OCAML_ORM_OK);
    T_ASSERT(ocaml_orm_mig_version(mig, &ver, &ver_cnt) != OCAML_ORM_OK);
    T_OK(ocaml_orm_mig_free(mig));

    /* inspect_table NULL / closed / dialect branches */
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_inspect_table(NULL, "t", &rs));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_inspect_table(db1, NULL, &rs));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_inspect_table(db1, "t", NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_inspect_table(&closed_db, "t", &rs));
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_inspect_table(db1, "", &rs));
    {
      const char *orig_drv = db1->raw->driver_name;
      for (k = 0; k < 7; k++) {
        db1->raw->driver_name = drv_names[k];
        (void)ocaml_orm_inspect_table(db1, "sh_t", &rs);
        (void)ocaml_orm_rs_free(rs);
        rs = NULL;
      }
      db1->raw->driver_name = orig_drv;
    }

    /* DDL JSON parser: FOR BIT DATA, inline REFERENCES, JSON quote/control
     * escape */
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_sql_parse_ddl_json(NULL, &json));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_sql_parse_ddl_json("CREATE TABLE x(i INT);", NULL));
    T_ERR(OCAML_ORM_ERROR_PARSE,
          ocaml_orm_sql_parse_ddl_json("SELECT 1;", &json));
    T_OK(ocaml_orm_sql_parse_ddl_json("CREATE TABLE \"t\x01\"\"\\1\" ("
                                      "id INT REFERENCES p(id), "
                                      "id2 INT REFERENCES p, "
                                      "id3 INT GENERATED ALWAYS AS IDENTITY, "
                                      "u INT UNIQUE, "
                                      "raw CHAR(4) FOR BIT DATA, "
                                      "v VARCHAR(16), "
                                      "PRIMARY KEY (id, id2), "
                                      "UNIQUE (v), "
                                      "FOREIGN KEY (v) REFERENCES p);",
                                      &json));
    T_ASSERT(strstr(json, "\"BLOB\"") != NULL);
    T_ASSERT(strstr(json, "\"identity\":true") != NULL);
    T_OK(ocaml_orm_free_ptr(json));

    /* Schema diff & index DDL NULL/unsealed/validation guards */
    T_OK(ocaml_orm_schema_new("u", &unsealed));
    T_OK(ocaml_orm_schema_new("s", &s_old));
    T_OK(ocaml_orm_schema_add_col(s_old, "id", OCAML_ORM_COL_INT32, 1, 0, 0, 0,
                                  0, &cidx));
    T_OK(ocaml_orm_schema_seal(s_old));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_diff_sql(NULL, s_old, OCAML_ORM_DIALECT_SQLITE,
                                    &up_sql, &down_sql));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_diff_sql(s_old, NULL, OCAML_ORM_DIALECT_SQLITE,
                                    &up_sql, &down_sql));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_diff_sql(s_old, s_old, OCAML_ORM_DIALECT_SQLITE,
                                    NULL, &down_sql));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_schema_diff_sql(s_old, s_old, OCAML_ORM_DIALECT_SQLITE,
                                    &up_sql, NULL));
    T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
          ocaml_orm_schema_diff_sql(unsealed, s_old, OCAML_ORM_DIALECT_SQLITE,
                                    &up_sql, &down_sql));
    T_ERR(OCAML_ORM_ERROR_INVALID_HANDLE,
          ocaml_orm_schema_diff_sql(s_old, unsealed, OCAML_ORM_DIALECT_SQLITE,
                                    &up_sql, &down_sql));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_schema_diff_sql(s_old, s_old, (ocaml_orm_dialect_t)99,
                                    &up_sql, &down_sql));
    T_OK(ocaml_orm_schema_free(s_old));
    T_OK(ocaml_orm_schema_free(unsealed));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_emit_create_index_sql(NULL, "i", "c", 0, &idx_sql));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_emit_create_index_sql("t", NULL, "c", 0, &idx_sql));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_emit_create_index_sql("t", "i", NULL, 0, &idx_sql));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_emit_create_index_sql("t", "i", "c", 0, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_emit_create_index_sql("", "i", "c", 0, &idx_sql));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_emit_create_index_sql("t", "", "c", 0, &idx_sql));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_emit_create_index_sql("t", "i", "", 0, &idx_sql));
    T_OK(ocaml_orm_emit_create_index_sql("t", "i", "c", 0, &idx_sql));
    T_OK(ocaml_orm_free_ptr(idx_sql));

    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_emit_drop_index_sql(NULL, &idx_sql));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_emit_drop_index_sql("i", NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_emit_drop_index_sql("", &idx_sql));

    /* Sharding NULL / empty-slot / bad-SQL / closed guards */
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_shard_create(2u, NULL));
    T_ERR(OCAML_ORM_ERROR_VALIDATION, ocaml_orm_shard_create(0u, &sh));
    T_OK(ocaml_orm_shard_create(2u, &sh));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_shard_add_node(NULL, 0u, db1));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_shard_add_node(sh, 0u, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_shard_add_node(sh, 0u, &closed_db));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_shard_route_str(sh, NULL, &sidx));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_shard_route_str(sh, "k", NULL));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_shard_route_str(NULL, "k", &sidx));
    /* Route when shard slots are empty (unassigned node) */
    T_ASSERT(ocaml_orm_shard_route_str(sh, "k", &sidx) != OCAML_ORM_OK);
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_shard_route_i64(sh, 1, NULL));

    T_OK(ocaml_orm_shard_add_node(sh, 0u, db1)); /* slot 1 stays NULL! */
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_shard_scatter_gather_sql(sh, NULL, &rs));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_shard_scatter_gather_sql(sh, "SELECT 1", NULL));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_shard_scatter_gather_sql(NULL, "SELECT 1", &rs));
    T_ERR(OCAML_ORM_ERROR_VALIDATION,
          ocaml_orm_shard_scatter_gather_sql(sh, "", &rs));
    T_OK(ocaml_orm_shard_scatter_gather_sql(sh, "SELECT v FROM sh_t;", &rs));
    T_OK(ocaml_orm_rs_free(rs));
    T_ASSERT(ocaml_orm_shard_scatter_gather_sql(sh, "BAD SQL;", &rs) !=
             OCAML_ORM_OK);
    /* Force routed != shard->nodes[i] across all slots to cover NOT_FOUND tail
     */
    T_OK(ocaml_orm_shard_add_node(sh, 1u, db1));
    sh->nodes[0] = NULL;
    sh->nodes[1] = NULL;
    T_ERR(OCAML_ORM_ERROR_NOT_FOUND, ocaml_orm_shard_route_str(sh, "k", &sidx));
    T_OK(ocaml_orm_shard_free(sh));
    {
      ocaml_orm_shard_t *dead_sh = NULL;
      T_OK(ocaml_orm_calloc(1u, sizeof(*dead_sh), (void **)&dead_sh));
      T_OK(ocaml_orm_shard_free(dead_sh));
    }

    /* ODBC / Db2 NULL and closed handle guards */
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_odbc_get_sqlstate(NULL, &sqlstate));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_odbc_get_sqlstate(db1, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_odbc_get_sqlstate(&closed_db, &sqlstate));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_odbc_set_isolation(NULL, OCAML_ORM_ISOLATION_CS));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_odbc_set_isolation(&closed_db, OCAML_ORM_ISOLATION_CS));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_db2_set_client_info(NULL, "u", "w", "a", "c"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_db2_set_client_info(db1, NULL, "w", "a", "c"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_db2_set_client_info(db1, "u", NULL, "a", "c"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_db2_set_client_info(db1, "u", "w", NULL, "c"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_db2_set_client_info(db1, "u", "w", "a", NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_db2_set_client_info(&closed_db, "u", "w", "a", "c"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_db2_set_schema(NULL, "S"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER, ocaml_orm_db2_set_schema(db1, NULL));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_db2_set_schema(&closed_db, "S"));
    T_ERR(OCAML_ORM_ERROR_NULL_POINTER,
          ocaml_orm_db2_set_isolation(NULL, OCAML_ORM_ISOLATION_CS));
    T_ERR(OCAML_ORM_ERROR_CLOSED_HANDLE,
          ocaml_orm_db2_set_isolation(&closed_db, OCAML_ORM_ISOLATION_CS));
  }

  T_OK(ocaml_orm_odbc_get_sqlstate(db1, &sqlstate));
  T_ASSERT(strcmp(sqlstate, "00000") == 0);
  T_OK(ocaml_orm_free_ptr(sqlstate));
  {
    /* Exercise ocaml_orm_odbc_get_sqlstate when c_orm_odbc_get_sqlstate ==
     * C_ORM_OK */
    struct mock_odbc_conn {
      unsigned long magic;
      const void *api;
      void *henv;
      void *hdbc;
      int prefer_wide;
      int base_autocommit;
      int in_tx;
      char last_sqlstate[6];
      int32_t last_native_error;
      char last_error[512];
      char last_trace[1024];
    } m_odbc;
    c_orm_db_t m_raw;
    struct ocaml_orm_db m_db;
    memset(&m_odbc, 0, sizeof(m_odbc));
    m_odbc.magic = 0x4F444243UL;
    memcpy(m_odbc.last_sqlstate, "23505", 6u);
    memset(&m_raw, 0, sizeof(m_raw));
    m_raw.driver_data = &m_odbc;
    memset(&m_db, 0, sizeof(m_db));
    m_db.raw = &m_raw;
    m_db.is_open = 1;
    T_OK(ocaml_orm_odbc_get_sqlstate(&m_db, &sqlstate));
    T_ASSERT(strcmp(sqlstate, "23505") == 0);
    T_OK(ocaml_orm_free_ptr(sqlstate));
  }

  for (iso = 0; iso <= (int)OCAML_ORM_ISOLATION_RR; iso++) {
    (void)ocaml_orm_odbc_set_isolation(db1, (ocaml_orm_isolation_t)iso);
    (void)ocaml_orm_db2_set_isolation(db1, (ocaml_orm_isolation_t)iso);
  }
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_odbc_set_isolation(db1, (ocaml_orm_isolation_t)99));
  T_ERR(OCAML_ORM_ERROR_VALIDATION,
        ocaml_orm_db2_set_isolation(db1, (ocaml_orm_isolation_t)99));
  (void)ocaml_orm_db2_set_client_info(db1, "u", "w", "a", "c");
  (void)ocaml_orm_db2_set_client_info(db1, "", "", "", "");
  (void)ocaml_orm_db2_set_schema(db1, "MYLIB");

  T_OK(ocaml_orm_disconnect(db2));
  T_OK(ocaml_orm_disconnect(db1));
  return 0;
}

/**
 * @brief Main test runner for `test_c_mainframe_migrations`.
 * @return 0 on pass, non-zero on failure.
 */
int main(void) {
  if (test_decimal_and_ebcdic() != 0) {
    return 1;
  }
  if (test_copybook_and_crud() != 0) {
    return 1;
  }
  if (test_migrations_sharding_enterprise() != 0) {
    return 1;
  }
  printf("[PASS] test_c_mainframe_migrations\n");
  return 0;
}
