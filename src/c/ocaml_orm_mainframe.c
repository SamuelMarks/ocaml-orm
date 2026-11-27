/**
 * @file ocaml_orm_mainframe.c
 * @module ocaml_orm_mainframe
 * @brief 38-digit fixed-point decimal arithmetic, COBOL `COMP-3` / Zoned /
 * `COMP` binary codecs, EBCDIC & UTF-16 `GRAPHIC` transcoders, and COBOL
 * Copybook (`.cpy` / `DCLGEN`) AST, wire pack/unpack, DDL, and SQL CRUD.
 */

/* clang-format off */
#include "ocaml_orm_internal.h"
#include <string.h>
/* clang-format on */

/**
 * @brief Maps `ocaml_orm_round_mode_t` to `c_orm_round_mode_t`.
 * @param[in] mode Facade rounding mode.
 * @param[out] out_mode Receives `c_orm_round_mode_t`.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_VALIDATION`.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
mf_map_round(ocaml_orm_round_mode_t mode, c_orm_round_mode_t *out_mode) {
  switch (mode) {
  case OCAML_ORM_ROUND_TRUNCATE:
    *out_mode = C_ORM_ROUND_TRUNCATE;
    return OCAML_ORM_OK;
  case OCAML_ORM_ROUND_HALF_UP:
    *out_mode = C_ORM_ROUND_HALF_UP;
    return OCAML_ORM_OK;
  case OCAML_ORM_ROUND_HALF_EVEN:
    *out_mode = C_ORM_ROUND_HALF_EVEN;
    return OCAML_ORM_OK;
  case OCAML_ORM_ROUND_ERROR_IF_INEXACT:
    *out_mode = C_ORM_ROUND_ERROR_IF_INEXACT;
    return OCAML_ORM_OK;
  default:
    return OCAML_ORM_ERROR_VALIDATION;
  }
}

/**
 * @brief Maps `ocaml_orm_codepage_t` to `c_orm_codepage_t`.
 * @param[in] cp Facade codepage enum.
 * @param[out] out_cp Receives `c_orm_codepage_t`.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_CODEPAGE`.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
mf_map_cp(ocaml_orm_codepage_t cp, c_orm_codepage_t *out_cp) {
  switch (cp) {
  case OCAML_ORM_CP_UTF8:
    *out_cp = C_ORM_CP_UTF8;
    return OCAML_ORM_OK;
  case OCAML_ORM_CP_ASCII:
    *out_cp = C_ORM_CP_ASCII;
    return OCAML_ORM_OK;
  case OCAML_ORM_CP_IBM037:
    *out_cp = C_ORM_CP_IBM037;
    return OCAML_ORM_OK;
  case OCAML_ORM_CP_IBM1047:
    *out_cp = C_ORM_CP_IBM1047;
    return OCAML_ORM_OK;
  case OCAML_ORM_CP_IBM500:
    *out_cp = C_ORM_CP_IBM500;
    return OCAML_ORM_OK;
  case OCAML_ORM_CP_IBM1140:
    *out_cp = C_ORM_CP_IBM1140;
    return OCAML_ORM_OK;
  default:
    return OCAML_ORM_ERROR_CODEPAGE;
  }
}

/**
 * @brief Maps `ocaml_orm_cpy_format_t` to `c_orm_cobol_format_t`.
 * @param[in] fmt Facade copybook column format.
 * @param[out] out_fmt Receives `c_orm_cobol_format_t`.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_VALIDATION`.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
mf_map_cpy_fmt(ocaml_orm_cpy_format_t fmt, c_orm_cobol_format_t *out_fmt) {
  switch (fmt) {
  case OCAML_ORM_CPY_AUTO:
    *out_fmt = C_ORM_COBOL_FORMAT_AUTO;
    return OCAML_ORM_OK;
  case OCAML_ORM_CPY_FIXED:
    *out_fmt = C_ORM_COBOL_FORMAT_FIXED;
    return OCAML_ORM_OK;
  case OCAML_ORM_CPY_FREE:
    *out_fmt = C_ORM_COBOL_FORMAT_FREE;
    return OCAML_ORM_OK;
  default:
    return OCAML_ORM_ERROR_VALIDATION;
  }
}

/**
 * @brief Copies a NUL-terminated string bounded into a fixed `dst[cap]` buffer.
 * @param[out] dst Destination char array.
 * @param[in] cap Total capacity of `dst`.
 * @param[in] src Source string (or NULL).
 * @return OCAML_ORM_OK.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t mf_copy_bounded(char *dst,
                                                              size_t cap,
                                                              const char *src) {
  size_t len = strlen(src);
  if (len >= cap) {
    len = cap - 1u;
  }
  memcpy(dst, src, len);
  dst[len] = '\0';
  return OCAML_ORM_OK;
}

/* ==========================================================================
 * 8.1 38-Digit Fixed-Point Decimal Arithmetic & COBOL Numeric Codecs
 * ========================================================================== */

/**
 * @brief Parses an ASCII base-10 or scientific string into a 38-digit POD
 * decimal.
 * @param[in] str NUL-terminated decimal string.
 * @param[out] out_dec Receives parsed POD decimal.
 * @return OCAML_ORM_OK on success, or decimal syntax/overflow error.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_dec_from_str(const char *str, ocaml_orm_decimal_pod_t *out_dec) {
  c_orm_decimal_t d;
  c_orm_error_t crc;
  if (!str || !out_dec) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  crc = c_orm_decimal_from_str(str, &d);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ocaml_orm_c_dec_to_pod(&d, out_dec);
}

/**
 * @brief Formats a POD decimal into its canonical base-10 string.
 * @param[in] dec Source POD decimal.
 * @param[out] out_str Receives heap-allocated canonical string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_dec_to_str(const ocaml_orm_decimal_pod_t *dec, char **out_str) {
  c_orm_decimal_t d;
  char tmp[64];
  ocaml_orm_error_t rc;
  if (!dec || !out_str) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_str = NULL;
  rc = ocaml_orm_pod_to_c_dec(dec, &d);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  (void)c_orm_decimal_to_str(&d, tmp, sizeof(tmp), NULL);
  return ocaml_orm_strdup(tmp, out_str);
}

/**
 * @brief Converts a signed 64-bit integer into a scale-0 POD decimal.
 * @param[in] val Signed 64-bit integer.
 * @param[out] out_dec Receives POD decimal.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_dec_from_i64(int64_t val, ocaml_orm_decimal_pod_t *out_dec) {
  c_orm_decimal_t d;
  if (!out_dec) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  (void)c_orm_decimal_from_int64(val, &d);
  return ocaml_orm_c_dec_to_pod(&d, out_dec);
}

/**
 * @brief Converts a POD decimal to a signed 64-bit integer under `mode`.
 * @param[in] dec Source POD decimal.
 * @param[in] mode Rounding mode for fractional digits.
 * @param[out] out_val Receives rounded 64-bit integer.
 * @return OCAML_ORM_OK on success, or overflow/inexact error.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_dec_to_i64(const ocaml_orm_decimal_pod_t *dec,
                     ocaml_orm_round_mode_t mode, int64_t *out_val) {
  c_orm_decimal_t d;
  c_orm_round_mode_t cm = C_ORM_ROUND_TRUNCATE;
  c_orm_int64_t tmp = 0;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!dec || !out_val) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = mf_map_round(mode, &cm);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_pod_to_c_dec(dec, &d);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_decimal_to_int64(&d, cm, &tmp);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  *out_val = (int64_t)tmp;
  return OCAML_ORM_OK;
}

/**
 * @brief Computes exact fixed-point sum `a + b`.
 * @param[in] a Left addend.
 * @param[in] b Right addend.
 * @param[out] out_res Receives `a + b`.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_DECIMAL_OVERFLOW`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_dec_add(
    const ocaml_orm_decimal_pod_t *a, const ocaml_orm_decimal_pod_t *b,
    ocaml_orm_decimal_pod_t *out_res) {
  c_orm_decimal_t da;
  c_orm_decimal_t db;
  c_orm_decimal_t dr;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!a || !b || !out_res) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = ocaml_orm_pod_to_c_dec(a, &da);
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_pod_to_c_dec(b, &db);
  }
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_decimal_add(&da, &db, &dr);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ocaml_orm_c_dec_to_pod(&dr, out_res);
}

/**
 * @brief Computes exact fixed-point difference `a - b`.
 * @param[in] a Minuend.
 * @param[in] b Subtrahend.
 * @param[out] out_res Receives `a - b`.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_DECIMAL_OVERFLOW`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_dec_sub(
    const ocaml_orm_decimal_pod_t *a, const ocaml_orm_decimal_pod_t *b,
    ocaml_orm_decimal_pod_t *out_res) {
  c_orm_decimal_t da;
  c_orm_decimal_t db;
  c_orm_decimal_t dr;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!a || !b || !out_res) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = ocaml_orm_pod_to_c_dec(a, &da);
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_pod_to_c_dec(b, &db);
  }
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_decimal_sub(&da, &db, &dr);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ocaml_orm_c_dec_to_pod(&dr, out_res);
}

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
    ocaml_orm_decimal_pod_t *out_res) {
  c_orm_decimal_t da;
  c_orm_decimal_t db;
  c_orm_decimal_t dr;
  c_orm_round_mode_t cm = C_ORM_ROUND_TRUNCATE;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!a || !b || !out_res) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (max_scale < 0 || max_scale > 38) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = mf_map_round(mode, &cm);
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_pod_to_c_dec(a, &da);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_pod_to_c_dec(b, &db);
  }
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_decimal_mul(&da, &db, (unsigned char)max_scale, cm, &dr);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ocaml_orm_c_dec_to_pod(&dr, out_res);
}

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
    ocaml_orm_decimal_pod_t *out_res) {
  c_orm_decimal_t da;
  c_orm_decimal_t db;
  c_orm_decimal_t dr;
  c_orm_round_mode_t cm = C_ORM_ROUND_TRUNCATE;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!a || !b || !out_res) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (result_scale < 0 || result_scale > 38) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = mf_map_round(mode, &cm);
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_pod_to_c_dec(a, &da);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_pod_to_c_dec(b, &db);
  }
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_decimal_div(&da, &db, (unsigned char)result_scale, cm, &dr);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ocaml_orm_c_dec_to_pod(&dr, out_res);
}

/**
 * @brief Numerically compares two POD decimals (`-1`, `0`, or `1`).
 * @param[in] a Left decimal.
 * @param[in] b Right decimal.
 * @param[out] out_cmp Receives `-1`, `0`, or `1`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_dec_cmp(const ocaml_orm_decimal_pod_t *a,
                  const ocaml_orm_decimal_pod_t *b, int32_t *out_cmp) {
  c_orm_decimal_t da;
  c_orm_decimal_t db;
  int cmp = 0;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!a || !b || !out_cmp) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = ocaml_orm_pod_to_c_dec(a, &da);
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_pod_to_c_dec(b, &db);
  }
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  (void)crc;
  (void)c_orm_decimal_cmp(&da, &db, &cmp);
  *out_cmp = (int32_t)cmp;
  return OCAML_ORM_OK;
}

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
    ocaml_orm_round_mode_t mode, ocaml_orm_decimal_pod_t *out_res) {
  c_orm_decimal_t d;
  c_orm_decimal_t dr;
  c_orm_round_mode_t cm = C_ORM_ROUND_TRUNCATE;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!dec || !out_res) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (precision < 1 || precision > 38 || scale < 0 || scale > precision) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = mf_map_round(mode, &cm);
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_pod_to_c_dec(dec, &d);
  }
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_decimal_rescale(&d, (unsigned char)precision,
                              (unsigned char)scale, cm, &dr);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ocaml_orm_c_dec_to_pod(&dr, out_res);
}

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
    int is_signed, uint8_t **out_buf, size_t *out_len) {
  c_orm_decimal_t d;
  size_t byte_len = 0u;
  uint8_t *buf = NULL;
  size_t written = 0u;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!dec || !out_buf || !out_len) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  *out_len = 0u;
  if (int_digits < 0 || frac_digits < 0 || (int_digits + frac_digits) < 1 ||
      (int_digits + frac_digits) > 38) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = ocaml_orm_pod_to_c_dec(dec, &d);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  (void)c_orm_decimal_comp3_byte_len((unsigned char)(int_digits + frac_digits),
                                     &byte_len);
  rc = ocaml_orm_alloc(byte_len, (void **)&buf);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_decimal_to_comp3(&d, (unsigned char)int_digits,
                               (unsigned char)frac_digits, is_signed, buf,
                               byte_len, &written);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(buf);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  *out_buf = buf;
  *out_len = written;
  return OCAML_ORM_OK;
}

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
                         ocaml_orm_decimal_pod_t *out_dec) {
  c_orm_decimal_t d;
  c_orm_error_t crc;
  if (!buf || !out_dec) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (frac_digits < 0 || frac_digits > 38) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  crc = c_orm_decimal_from_comp3(buf, len, (unsigned char)frac_digits, &d);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ocaml_orm_c_dec_to_pod(&d, out_dec);
}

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
    uint8_t **out_buf, size_t *out_len) {
  c_orm_decimal_t d;
  size_t cap;
  uint8_t *buf = NULL;
  size_t written = 0u;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!dec || !out_buf || !out_len) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  *out_len = 0u;
  if (int_digits < 0 || frac_digits < 0 || (int_digits + frac_digits) < 1 ||
      (int_digits + frac_digits) > 38) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = ocaml_orm_pod_to_c_dec(dec, &d);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  cap = (size_t)(int_digits + frac_digits) + (sign_separate ? 1u : 0u);
  rc = ocaml_orm_alloc(cap, (void **)&buf);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_decimal_to_zoned(
      &d, (unsigned char)int_digits, (unsigned char)frac_digits, is_signed,
      sign_leading, sign_separate, use_ebcdic, buf, cap, &written);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(buf);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  *out_buf = buf;
  *out_len = written;
  return OCAML_ORM_OK;
}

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
                         int use_ebcdic, ocaml_orm_decimal_pod_t *out_dec) {
  c_orm_decimal_t d;
  c_orm_error_t crc;
  if (!buf || !out_dec) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (frac_digits < 0 || frac_digits > 38) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  crc =
      c_orm_decimal_from_zoned(buf, len, (unsigned char)frac_digits, is_signed,
                               sign_leading, sign_separate, use_ebcdic, &d);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ocaml_orm_c_dec_to_pod(&d, out_dec);
}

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
                      uint8_t **out_buf, size_t *out_len) {
  uint8_t *buf = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!out_buf || !out_len) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  *out_len = 0u;
  if (byte_width != 2u && byte_width != 4u && byte_width != 8u) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = ocaml_orm_alloc(byte_width, (void **)&buf);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_int64_to_cobol_comp(val, byte_width, big_endian, buf, byte_width);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(buf);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  *out_buf = buf;
  *out_len = byte_width;
  return OCAML_ORM_OK;
}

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
                        int big_endian, int64_t *out_val) {
  c_orm_int64_t tmp = 0;
  c_orm_error_t crc;
  if (!buf || !out_val) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  crc =
      c_orm_int64_from_cobol_comp(buf, byte_width, is_signed, big_endian, &tmp);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  *out_val = (int64_t)tmp;
  return OCAML_ORM_OK;
}

/* ==========================================================================
 * 8.2 EBCDIC, Fixed-Width `PIC X`, and UTF-16 `GRAPHIC` Transcoders
 * ========================================================================== */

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
                         size_t len, char **out_utf8) {
  c_orm_codepage_t ccp = C_ORM_CP_UTF8;
  size_t cap;
  char *buf = NULL;
  ocaml_orm_error_t rc;
  if (!out_utf8) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!src && len > 0u) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_utf8 = NULL;
  rc = mf_map_cp(cp, &ccp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  cap = len * 4u + 1u;
  rc = ocaml_orm_alloc(cap, (void **)&buf);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  (void)c_orm_ebcdic_to_utf8(ccp, src ? src : (const uint8_t *)"", len, buf,
                             cap, NULL);
  *out_utf8 = buf;
  return OCAML_ORM_OK;
}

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
                         uint8_t **out_buf, size_t *out_len) {
  c_orm_codepage_t ccp = C_ORM_CP_UTF8;
  size_t cap;
  uint8_t *buf = NULL;
  size_t written = 0u;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!out_buf || !out_len) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!utf8 && len > 0u) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  *out_len = 0u;
  rc = mf_map_cp(cp, &ccp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  cap = len > 0u ? len : 1u;
  rc = ocaml_orm_alloc(cap, (void **)&buf);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_utf8_to_ebcdic(ccp, utf8 ? utf8 : "", len, buf, cap, &written);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(buf);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  *out_buf = buf;
  *out_len = written;
  return OCAML_ORM_OK;
}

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
    int justify_right, uint8_t **out_buf, size_t *out_len) {
  c_orm_codepage_t ccp = C_ORM_CP_UTF8;
  uint8_t *buf = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!utf8 || !out_buf || !out_len) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  *out_len = 0u;
  if (width == 0u) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = mf_map_cp(cp, &ccp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_alloc(width, (void **)&buf);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_cobol_format_alpha(utf8, width, ccp, allow_truncate,
                                 justify_right, buf, width);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(buf);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  *out_buf = buf;
  *out_len = width;
  return OCAML_ORM_OK;
}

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
    int trim_spaces, char **out_utf8) {
  c_orm_codepage_t ccp = C_ORM_CP_UTF8;
  size_t cap;
  char *buf = NULL;
  ocaml_orm_error_t rc;
  if (!raw_buf || !out_utf8) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_utf8 = NULL;
  rc = mf_map_cp(cp, &ccp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  cap = width * 4u + 1u;
  rc = ocaml_orm_alloc(cap, (void **)&buf);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  (void)c_orm_cobol_extract_alpha(raw_buf, width, ccp, trim_spaces, buf, cap,
                                  NULL);
  *out_utf8 = buf;
  return OCAML_ORM_OK;
}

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
                        uint8_t **out_buf, size_t *out_len) {
  size_t unit_cap = len + 1u;
  unsigned short *u16 = NULL;
  uint8_t *bytes = NULL;
  size_t units = 0u;
  size_t i;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!out_buf || !out_len) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!utf8 && len > 0u) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  *out_len = 0u;
  rc = ocaml_orm_alloc(unit_cap * sizeof(unsigned short), (void **)&u16);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  /* Request host-endian code units (`big_endian = 0`) and serialize explicit
   * LE/BE bytes portably across all host architectures. */
  crc = c_orm_utf8_to_utf16(utf8 ? utf8 : "", len, 0, u16, unit_cap, &units);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(u16);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  rc = ocaml_orm_alloc(units > 0u ? (units * 2u) : 1u, (void **)&bytes);
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(u16);
    (void)frc;
    return rc;
  }
  for (i = 0; i < units; i++) {
    unsigned short w = u16[i];
    if (big_endian) {
      bytes[i * 2u + 0u] = (uint8_t)((w >> 8) & 0xFFu);
      bytes[i * 2u + 1u] = (uint8_t)(w & 0xFFu);
    } else {
      bytes[i * 2u + 0u] = (uint8_t)(w & 0xFFu);
      bytes[i * 2u + 1u] = (uint8_t)((w >> 8) & 0xFFu);
    }
  }
  {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(u16);
    (void)frc;
  }
  *out_buf = bytes;
  *out_len = units * 2u;
  return OCAML_ORM_OK;
}

/**
 * @brief Decodes UTF-16LE or UTF-16BE (`GRAPHIC` CCSID 1200) bytes into UTF-8.
 * @param[in] raw_u16 Source UTF-16 byte buffer (even byte length).
 * @param[in] byte_len Byte length of `raw_u16`.
 * @param[in] big_endian Non-zero for UTF-16BE, `0` for UTF-16LE.
 * @param[out] out_utf8 Receives heap-allocated UTF-8 string.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_CODEPAGE`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_utf16_to_utf8(
    const uint8_t *raw_u16, size_t byte_len, int big_endian, char **out_utf8) {
  size_t units;
  unsigned short *u16 = NULL;
  char *utf8 = NULL;
  size_t utf8_cap;
  size_t i;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!out_utf8) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!raw_u16 && byte_len > 0u) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_utf8 = NULL;
  if ((byte_len % 2u) != 0u) {
    return OCAML_ORM_ERROR_CODEPAGE;
  }
  units = byte_len / 2u;
  rc = ocaml_orm_alloc((units > 0u ? units : 1u) * sizeof(unsigned short),
                       (void **)&u16);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  for (i = 0; i < units; i++) {
    if (big_endian) {
      u16[i] = (unsigned short)(((unsigned short)raw_u16[i * 2u] << 8) |
                                (unsigned short)raw_u16[i * 2u + 1u]);
    } else {
      u16[i] = (unsigned short)((unsigned short)raw_u16[i * 2u] |
                                ((unsigned short)raw_u16[i * 2u + 1u] << 8));
    }
  }
  utf8_cap = units * 3u + 1u;
  rc = ocaml_orm_alloc(utf8_cap, (void **)&utf8);
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(u16);
    (void)frc;
    return rc;
  }
  crc = c_orm_utf16_to_utf8(u16, units, 0, utf8, utf8_cap, NULL);
  {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(u16);
    (void)frc;
  }
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(utf8);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  *out_utf8 = utf8;
  return OCAML_ORM_OK;
}

/* ==========================================================================
 * 8.3 COBOL Copybook (`.cpy` / `DCLGEN`) AST, Wire Pack/Unpack & SQL CRUD
 * ========================================================================== */

/**
 * @brief Classifies an elementary or `DCLGEN` `VARCHAR` COBOL field into an
 * `ocaml_orm_col_info_t` descriptor.
 * @param[in] f COBOL AST field node.
 * @param[out] out_info Receives populated column/field descriptor.
 * @return OCAML_ORM_OK.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t cpy_fill_col_info(
    const c_orm_cobol_field_t *f, ocaml_orm_col_info_t *out_info) {
  ocaml_orm_error_t rc;
  memset(out_info, 0, sizeof(*out_info));
  rc = mf_copy_bounded(out_info->name, sizeof(out_info->name), f->c_name);
  rc = mf_copy_bounded(out_info->cobol_name, sizeof(out_info->cobol_name),
                       f->cobol_name);
  (void)rc;
  out_info->usage = (int32_t)f->usage;
  out_info->byte_offset = (int32_t)f->byte_offset;
  out_info->byte_size = (int32_t)f->total_byte_size;
  out_info->precision = (int32_t)f->total_digits;
  out_info->scale = (int32_t)f->frac_digits;
  out_info->is_signed = f->is_signed ? 1 : 0;
  out_info->is_nullable = (f->has_sql_decl && f->sql_not_null) ? 0 : 1;
  out_info->is_pk = f->sql_is_pk ? 1 : 0;
  out_info->condition_cnt = (int32_t)f->num_conditions;

  if (f->is_dclgen_varchar) {
    out_info->col_type = (int32_t)OCAML_ORM_COL_TEXT;
  } else if (f->usage == C_ORM_COBOL_USAGE_COMP_1 ||
             f->usage == C_ORM_COBOL_USAGE_COMP_2) {
    out_info->col_type = (int32_t)OCAML_ORM_COL_FLOAT64;
  } else if (f->pic_category == C_ORM_COBOL_PIC_NUMERIC) {
    if (f->frac_digits > 0u || f->total_digits > 18u ||
        f->usage == C_ORM_COBOL_USAGE_COMP_3) {
      out_info->col_type = (int32_t)OCAML_ORM_COL_DECIMAL;
    } else if (f->total_digits <= 9u) {
      out_info->col_type = (int32_t)OCAML_ORM_COL_INT32;
    } else {
      out_info->col_type = (int32_t)OCAML_ORM_COL_INT64;
    }
  } else if (f->sql_for_bit_data) {
    out_info->col_type = (int32_t)OCAML_ORM_COL_BLOB;
  } else {
    out_info->col_type = (int32_t)OCAML_ORM_COL_TEXT;
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Recursively counts and collects non-filler, non-redefining leaf or
 * `DCLGEN` `VARCHAR` fields from `fields[0..count-1]`.
 * @param[in] fields Sibling COBOL field array.
 * @param[in] count Number of siblings.
 * @param[in,out] out_list Optional destination array (NULL on counting pass).
 * @param[in,out] io_idx Current write index / accumulator.
 * @return OCAML_ORM_OK.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
cpy_collect_leaves(const c_orm_cobol_field_t *fields, size_t count,
                   ocaml_orm_col_info_t *out_list, size_t *io_idx) {
  size_t i;
  for (i = 0; i < count; i++) {
    const c_orm_cobol_field_t *f = &fields[i];
    if (f->is_filler || f->level == 66 || f->redefines_name != NULL ||
        f->has_occurs) {
      continue;
    }
    if (f->is_dclgen_varchar || f->num_children == 0u) {
      if (out_list) {
        (void)cpy_fill_col_info(f, &out_list[*io_idx]);
      }
      (*io_idx)++;
    } else {
      (void)cpy_collect_leaves(f->children, f->num_children, out_list, io_idx);
    }
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Marks the first non-filler, non-redefining leaf field in `fields` as
 * `sql_is_pk = 1` when a Copybook lacks an explicit `EXEC SQL` primary key.
 * @param[in,out] fields Mutable sibling COBOL field array.
 * @param[in] count Number of siblings.
 * @param[out] out_marked Receives 1 once a primary key leaf has been marked.
 * @return OCAML_ORM_OK.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t cpy_mark_first_leaf_pk(
    c_orm_cobol_field_t *fields, size_t count, int *out_marked) {
  size_t i;
  *out_marked = 0;
  for (i = 0u; i < count; i++) {
    c_orm_cobol_field_t *f = &fields[i];
    if (f->is_filler || f->level == 66 || f->redefines_name != NULL ||
        f->has_occurs) {
      continue;
    }
    if (f->is_dclgen_varchar || f->num_children == 0u) {
      f->sql_is_pk = 1;
      f->sql_not_null = 1;
      *out_marked = 1;
      return OCAML_ORM_OK;
    }
    (void)cpy_mark_first_leaf_pk(f->children, f->num_children, out_marked);
    if (*out_marked) {
      return OCAML_ORM_OK;
    }
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Wraps a parsed `c_orm_cobol_record_t` into an `ocaml_orm_copybook_t`
 * with flattened field metadata and a sealed `ocaml_orm_schema_t` for CRUD.
 * @param[in] rec Newly parsed `c_orm_cobol_record_t` (ownership transferred).
 * @param[out] out_cpy Receives initialized Copybook handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
cpy_wrap_record(c_orm_cobol_record_t *rec, ocaml_orm_copybook_t **out_cpy) {
  ocaml_orm_copybook_t *cpy = NULL;
  size_t n_leaves = 0u;
  size_t idx = 0u;
  int has_pk = 0;
  size_t i;
  const char *tbl_name;
  ocaml_orm_error_t rc;

  rc = ocaml_orm_calloc(1u, sizeof(*cpy), (void **)&cpy);
  if (rc != OCAML_ORM_OK) {
    (void)c_orm_copybook_record_free(rec);
    return rc;
  }
  cpy->rec = rec;
  cpy->is_open = 1;

  (void)cpy_collect_leaves(rec->fields, rec->num_fields, NULL, &n_leaves);
  if (rec->num_standalone_fields > 0u) {
    (void)cpy_collect_leaves(rec->standalone_fields, rec->num_standalone_fields,
                             NULL, &n_leaves);
  }
  if (n_leaves == 0u) {
    (void)ocaml_orm_cpy_free(cpy);
    return OCAML_ORM_ERROR_COPYBOOK_SYNTAX;
  }

  rc = ocaml_orm_calloc(n_leaves, sizeof(ocaml_orm_col_info_t),
                        (void **)&cpy->leaf_fields);
  if (rc != OCAML_ORM_OK) {
    (void)ocaml_orm_cpy_free(cpy);
    return rc;
  }
  cpy->num_leaf_fields = n_leaves;

  idx = 0u;
  (void)cpy_collect_leaves(rec->fields, rec->num_fields, cpy->leaf_fields,
                           &idx);
  if (rec->num_standalone_fields > 0u) {
    (void)cpy_collect_leaves(rec->standalone_fields, rec->num_standalone_fields,
                             cpy->leaf_fields, &idx);
  }
  for (i = 0; i < n_leaves; i++) {
    if (cpy->leaf_fields[i].is_pk) {
      has_pk = 1;
      break;
    }
  }
  if (!has_pk) {
    int marked = 0;
    cpy->leaf_fields[0].is_pk = 1;
    cpy->leaf_fields[0].is_nullable = 0;
    (void)cpy_mark_first_leaf_pk(rec->fields, rec->num_fields, &marked);
    if (!marked) {
      (void)cpy_mark_first_leaf_pk(rec->standalone_fields,
                                   rec->num_standalone_fields, &marked);
    }
  }

  tbl_name = rec->sql_table_name;
  rc = ocaml_orm_schema_new(tbl_name, &cpy->synth_schema);
  for (i = 0; rc == OCAML_ORM_OK && i < n_leaves; i++) {
    const ocaml_orm_col_info_t *fi = &cpy->leaf_fields[i];
    int32_t col_idx = 0;
    rc = ocaml_orm_schema_add_col(cpy->synth_schema, fi->name,
                                  (ocaml_orm_col_type_t)fi->col_type, fi->is_pk,
                                  0, fi->is_pk ? 0 : fi->is_nullable,
                                  fi->precision, fi->scale, &col_idx);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_seal(cpy->synth_schema);
  }
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_cpy_free(cpy);
    (void)frc;
    return rc;
  }

  *out_cpy = cpy;
  return OCAML_ORM_OK;
}

/**
 * @brief Validates an active `ocaml_orm_copybook_t` handle.
 * @param[in] cpy Copybook handle.
 * @return OCAML_ORM_OK on success, or NULL/closed error.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
cpy_check(const ocaml_orm_copybook_t *cpy) {
  if (!cpy) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!cpy->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  return OCAML_ORM_OK;
}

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
                         ocaml_orm_copybook_t **out_cpy) {
  c_orm_cobol_format_t cfmt = C_ORM_COBOL_FORMAT_AUTO;
  c_orm_cobol_record_t *rec = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!path || !out_cpy) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_cpy = NULL;
  rc = mf_map_cpy_fmt(fmt, &cfmt);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_copybook_parse_file(path, cfmt, NULL, 0u, &rec);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return cpy_wrap_record(rec, out_cpy);
}

/**
 * @brief Parses a COBOL Copybook (`.cpy` / `DCLGEN`) source string.
 * @param[in] src NUL-terminated Copybook source text.
 * @param[in] fmt Column layout format (`AUTO`, `FIXED`, `FREE`).
 * @param[out] out_cpy Receives parsed Copybook handle.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_COPYBOOK_SYNTAX`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_parse_str(const char *src, ocaml_orm_cpy_format_t fmt,
                        ocaml_orm_copybook_t **out_cpy) {
  c_orm_cobol_format_t cfmt = C_ORM_COBOL_FORMAT_AUTO;
  c_orm_cobol_record_t *rec = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!src || !out_cpy) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_cpy = NULL;
  rc = mf_map_cpy_fmt(fmt, &cfmt);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_copybook_parse_string(src, cfmt, NULL, 0u, &rec);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return cpy_wrap_record(rec, out_cpy);
}

/**
 * @brief Retrieves summary metadata for `cpy`.
 * @param[in] cpy Parsed Copybook handle.
 * @param[out] out_info Receives `ocaml_orm_cpy_info_t` POD summary.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_cpy_get_info(
    const ocaml_orm_copybook_t *cpy, ocaml_orm_cpy_info_t *out_info) {
  ocaml_orm_error_t rc = cpy_check(cpy);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!out_info) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  memset(out_info, 0, sizeof(*out_info));
  rc = mf_copy_bounded(out_info->record_name, sizeof(out_info->record_name),
                       cpy->rec->record_name);
  rc = mf_copy_bounded(out_info->sql_table_name,
                       sizeof(out_info->sql_table_name),
                       cpy->rec->sql_table_name);
  out_info->total_byte_size = (uint32_t)cpy->rec->total_byte_size;
  out_info->field_count = (uint32_t)cpy->num_leaf_fields;
  out_info->has_exec_sql = cpy->rec->has_exec_sql_declare ? 1 : 0;
  return rc;
}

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
                             ocaml_orm_col_info_t *out_field) {
  ocaml_orm_error_t rc = cpy_check(cpy);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!out_field) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (field_idx >= cpy->num_leaf_fields) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  *out_field = cpy->leaf_fields[field_idx];
  return OCAML_ORM_OK;
}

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
                       ocaml_orm_dialect_t dialect, char **out_sql) {
  c_to_sql_dialect_t ddl_d = C_TO_SQL_DIALECT_SQLITE;
  ocaml_orm_error_t rc = cpy_check(cpy);
  if (!out_sql) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_sql = NULL;
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_to_ddl_dialect(dialect, &ddl_d);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(
      c_orm_copybook_emit_sql_ddl(cpy->rec, ddl_d, out_sql));
}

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
                     int emit_dclgen, char **out_cpy_src) {
  c_orm_cobol_format_t cfmt = C_ORM_COBOL_FORMAT_FIXED;
  ocaml_orm_error_t rc;
  if (!sql_ddl || !out_cpy_src) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_cpy_src = NULL;
  rc = mf_map_cpy_fmt(fmt, &cfmt);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_map_err(
      c_orm_sql_to_copybook_emit(sql_ddl, cfmt, emit_dclgen, out_cpy_src));
}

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
                          const char *json_row) {
  ocaml_orm_row_buf_t *rb = NULL;
  ocaml_orm_error_t rc = cpy_check(cpy);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!json_row) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = ocaml_orm_schema_from_json(cpy->synth_schema, json_row, &rb);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_map_err(
      c_orm_copybook_validate_88(cpy->rec, &cpy->synth_schema->meta, rb->data));
  {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(rb);
    (void)frc;
  }
  return rc;
}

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
                        uint8_t **out_wire, size_t *out_len) {
  c_orm_codepage_t ccp = C_ORM_CP_IBM037;
  cdd_c_abstract_struct_t abs_row;
  uint8_t *wire = NULL;
  size_t cap;
  size_t rec_len = 0u;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = cpy_check(cpy);

  if (!json_row || !out_wire || !out_len) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_wire = NULL;
  *out_len = 0u;
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = mf_map_cp(cp, &ccp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  memset(&abs_row, 0, sizeof(abs_row));
  crc = c_orm_abstract_from_json(json_row, &abs_row);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  cap = cpy->rec->total_byte_size;
  rc = ocaml_orm_alloc(cap, (void **)&wire);
  if (rc != OCAML_ORM_OK) {
    c_orm_error_t fcrc = cdd_c_abstract_struct_free(&abs_row);
    (void)fcrc;
    return rc;
  }
  crc = c_orm_copybook_pack_abstract(cpy->rec, &abs_row, ccp, big_endian, wire,
                                     cap, &rec_len);
  {
    c_orm_error_t fcrc = cdd_c_abstract_struct_free(&abs_row);
    (void)fcrc;
  }
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(wire);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  *out_wire = wire;
  *out_len = rec_len;
  return OCAML_ORM_OK;
}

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
                          int big_endian, char **out_json) {
  c_orm_codepage_t ccp = C_ORM_CP_IBM037;
  cdd_c_abstract_struct_t abs_row;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = cpy_check(cpy);

  if (!wire || !out_json) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_json = NULL;
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = mf_map_cp(cp, &ccp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  memset(&abs_row, 0, sizeof(abs_row));
  crc = c_orm_copybook_unpack_abstract(cpy->rec, wire, wire_len, ccp,
                                       big_endian, &abs_row);
  if (crc != C_ORM_OK) {
    c_orm_error_t fcrc = cdd_c_abstract_struct_free(&abs_row);
    (void)fcrc;
    return ocaml_orm_map_err(crc);
  }
  crc = c_orm_abstract_to_json(&abs_row, out_json);
  {
    c_orm_error_t fcrc = cdd_c_abstract_struct_free(&abs_row);
    (void)fcrc;
  }
  return ocaml_orm_map_err(crc);
}

/**
 * @brief Unpacks `wire` into a 1-row `ocaml_orm_row_buf_t` of
 * `cpy->synth_schema` and validates level-`88` conditions.
 * @param[in] cpy Parsed Copybook handle.
 * @param[in] wire Source wire bytes.
 * @param[in] wire_len Byte length of `wire`.
 * @param[in] cp Wire character codepage.
 * @param[in] big_endian Non-zero for big-endian `COMP` / `GRAPHIC`.
 * @param[out] out_rb Receives unpacked 1-row buffer.
 * @return OCAML_ORM_OK on success, or error code.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t cpy_unpack_to_row_buf(
    const ocaml_orm_copybook_t *cpy, const uint8_t *wire, size_t wire_len,
    ocaml_orm_codepage_t cp, int big_endian, ocaml_orm_row_buf_t **out_rb) {
  c_orm_codepage_t ccp = C_ORM_CP_IBM037;
  ocaml_orm_row_buf_t *rb = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!wire) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = mf_map_cp(cp, &ccp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_row_buf_new(cpy->synth_schema, 1u, &rb);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_copybook_unpack_struct(cpy->rec, &cpy->synth_schema->meta, wire,
                                     wire_len, ccp, big_endian, rb->data);
  if (crc == C_ORM_OK) {
    crc = c_orm_copybook_validate_88(cpy->rec, &cpy->synth_schema->meta,
                                     rb->data);
  }
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(rb);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  *out_rb = rb;
  return OCAML_ORM_OK;
}

/**
 * @brief Packs row `0` of `rb` into a heap-allocated COBOL wire buffer.
 * @param[in] cpy Parsed Copybook handle.
 * @param[in] rb Hydrated 1-row buffer.
 * @param[in] cp Target wire character codepage.
 * @param[in] big_endian Non-zero for big-endian `COMP` / `GRAPHIC`.
 * @param[out] out_wire Receives heap-allocated wire bytes.
 * @param[out] out_len Receives wire byte length.
 * @return OCAML_ORM_OK on success, or error code.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
cpy_pack_from_row_buf(const ocaml_orm_copybook_t *cpy,
                      const ocaml_orm_row_buf_t *rb, ocaml_orm_codepage_t cp,
                      int big_endian, uint8_t **out_wire, size_t *out_len) {
  c_orm_codepage_t ccp = C_ORM_CP_IBM037;
  size_t cap;
  uint8_t *wire = NULL;
  size_t rec_len = 0u;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = mf_map_cp(cp, &ccp);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  cap = cpy->rec->total_byte_size;
  rc = ocaml_orm_alloc(cap, (void **)&wire);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_copybook_pack_struct(cpy->rec, &cpy->synth_schema->meta, rb->data,
                                   ccp, big_endian, wire, cap, &rec_len);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(wire);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  *out_wire = wire;
  *out_len = rec_len;
  return OCAML_ORM_OK;
}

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
                                ocaml_orm_dialect_t dialect) {
  char *ddl = NULL;
  ocaml_orm_error_t rc = cpy_check(cpy);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_cpy_emit_ddl(cpy, dialect, &ddl);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_exec_raw(db, ddl);
  (void)ocaml_orm_free_ptr(ddl);
  return rc;
}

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
                          ocaml_orm_codepage_t cp, int big_endian) {
  ocaml_orm_row_buf_t *rb = NULL;
  ocaml_orm_error_t rc = cpy_check(cpy);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = cpy_unpack_to_row_buf(cpy, wire, wire_len, cp, big_endian, &rb);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_schema_insert(db, cpy->synth_schema, rb);
  {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(rb);
    (void)frc;
  }
  return rc;
}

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
                          ocaml_orm_codepage_t cp, int big_endian) {
  ocaml_orm_row_buf_t *rb = NULL;
  ocaml_orm_error_t rc = cpy_check(cpy);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = cpy_unpack_to_row_buf(cpy, wire, wire_len, cp, big_endian, &rb);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_schema_upsert(db, cpy->synth_schema, rb);
  {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(rb);
    (void)frc;
  }
  return rc;
}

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
                            uint8_t **out_wire, size_t *out_len) {
  ocaml_orm_row_buf_t *rb = NULL;
  ocaml_orm_error_t rc;
  if (!out_wire || !out_len) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_wire = NULL;
  *out_len = 0u;
  rc = cpy_check(cpy);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_schema_find_by_i32(db, cpy->synth_schema, pk, &rb);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = cpy_pack_from_row_buf(cpy, rb, cp, big_endian, out_wire, out_len);
  {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(rb);
    (void)frc;
  }
  return rc;
}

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
                            size_t *out_len) {
  ocaml_orm_row_buf_t *rb = NULL;
  ocaml_orm_error_t rc;
  if (!pk || !out_wire || !out_len) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_wire = NULL;
  *out_len = 0u;
  rc = cpy_check(cpy);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_schema_find_by_str(db, cpy->synth_schema, pk, &rb);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = cpy_pack_from_row_buf(cpy, rb, cp, big_endian, out_wire, out_len);
  {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(rb);
    (void)frc;
  }
  return rc;
}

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
                          ocaml_orm_codepage_t cp, int big_endian) {
  ocaml_orm_row_buf_t *rb = NULL;
  ocaml_orm_error_t rc = cpy_check(cpy);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = cpy_unpack_to_row_buf(cpy, wire, wire_len, cp, big_endian, &rb);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_schema_update(db, cpy->synth_schema, rb);
  {
    ocaml_orm_error_t frc = ocaml_orm_row_buf_free(rb);
    (void)frc;
  }
  return rc;
}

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
                              const ocaml_orm_copybook_t *cpy, int32_t pk) {
  ocaml_orm_error_t rc = cpy_check(cpy);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  return ocaml_orm_schema_delete_by_i32(db, cpy->synth_schema, pk);
}

/**
 * @brief Releases a parsed COBOL Copybook handle and its synthesized metadata.
 * @param[in] cpy Copybook handle to release.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_cpy_free(ocaml_orm_copybook_t *cpy) {
  ocaml_orm_error_t rc = OCAML_ORM_OK;
  if (!cpy) {
    return OCAML_ORM_OK;
  }
  if (cpy->rec) {
    (void)c_orm_copybook_record_free(cpy->rec);
    cpy->rec = NULL;
  }
  if (cpy->synth_schema) {
    rc = ocaml_orm_schema_free(cpy->synth_schema);
    cpy->synth_schema = NULL;
  }
  rc = ocaml_orm_free_ptr(cpy->leaf_fields);
  cpy->is_open = 0;
  rc = ocaml_orm_free_ptr(cpy);
  return rc;
}
