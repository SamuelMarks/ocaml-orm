/**
 * @file ocaml_orm_abstract.c
 * @module ocaml_orm_abstract
 * @brief Dynamic schema-less SQL queries, variant cell readers, and JSON
 * serialization/deserialization over `cdd_c_abstract_struct_array_t`.
 */

/* clang-format off */
#include "ocaml_orm_internal.h"
#include <stdlib.h>
#include <string.h>
/* clang-format on */

/**
 * @brief Validates `(rs, row_idx, col_idx)` and returns the cell KV entry.
 * @param[in] rs Result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_kv Receives cell KV pointer.
 * @return OCAML_ORM_OK on success, or handle/range error.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
rs_get_kv(const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx,
          const cdd_c_abstract_struct_kv_t **out_kv) {
  const cdd_c_abstract_struct_t *row;
  if (!rs) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!rs->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (row_idx >= rs->arr.count) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  row = &rs->arr.items[row_idx];
  if (col_idx >= row->count) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  *out_kv = &row->kvs[col_idx];
  return OCAML_ORM_OK;
}

/**
 * @brief Hydrates a single positioned query row into `out_row`, preserving
 * integer, float, string, blob, decimal, and NULL column variants.
 * @param[in] raw_db Underlying `c_orm_db_t` connection.
 * @param[in] query Positioned `c_orm_query_t` cursor.
 * @param[out] out_row Initialized and populated `cdd_c_abstract_struct_t`.
 * @return OCAML_ORM_OK on success, or error code.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
rs_hydrate_row(c_orm_db_t *raw_db, c_orm_query_t *query,
               cdd_c_abstract_struct_t *out_row) {
  int col_count = 0;
  int c;
  c_orm_error_t crc;

  memset(out_row, 0, sizeof(*out_row));
  crc = raw_db->vtable->get_column_count(query, &col_count);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  for (c = 0; c < col_count; c++) {
    const char *col_name = NULL;
    int is_null = 0;
    cdd_c_variant_t var;
    static const unsigned char k_empty_blob = 0u;

    memset(&var, 0, sizeof(var));
    crc = raw_db->vtable->get_column_name(query, c, &col_name);
    if (crc == C_ORM_OK) {
      crc = raw_db->vtable->is_null(query, c, &is_null);
    }
    if (crc != C_ORM_OK) {
      (void)cdd_c_abstract_struct_free(out_row);
      return ocaml_orm_map_err(crc);
    }
    if (is_null) {
      var.type = CDD_C_VARIANT_TYPE_NULL;
    } else {
      int64_t iv = 0;
      double dv = 0.0;
      const char *sv = NULL;
      const void *bv = NULL;
      size_t bn = 0u;

      if (raw_db->vtable->get_int64(query, c, &iv) == C_ORM_OK) {
        var.type = CDD_C_VARIANT_TYPE_INT;
        var.value.i_val = (c_orm_int64_t)iv;
      } else if (raw_db->vtable->get_double(query, c, &dv) == C_ORM_OK) {
        var.type = CDD_C_VARIANT_TYPE_FLOAT;
        var.value.f_val = dv;
      } else if (raw_db->vtable->get_string(query, c, &sv) == C_ORM_OK) {
        const char *safe_s = sv ? sv : "";
        var.type = CDD_C_VARIANT_TYPE_STRING;
        memcpy(&var.value.s_val, &safe_s, sizeof(char *));
      } else if (raw_db->vtable->get_blob &&
                 raw_db->vtable->get_blob(query, c, &bv, &bn) == C_ORM_OK) {
        const unsigned char *safe_b =
            bn > 0u ? (const unsigned char *)bv : &k_empty_blob;
        var.type = CDD_C_VARIANT_TYPE_BLOB;
        memcpy(&var.value.b_val.data, &safe_b, sizeof(unsigned char *));
        var.value.b_val.size = bn > 0u ? bn : 1u;
      } else {
        var.type = CDD_C_VARIANT_TYPE_NULL;
      }
    }
    crc = cdd_c_abstract_set(out_row, col_name ? col_name : "col", &var);
    if (crc != C_ORM_OK) {
      (void)cdd_c_abstract_struct_free(out_row);
      return ocaml_orm_map_err(crc);
    }
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Executes an arbitrary SQL SELECT query into a dynamic schema-less
 * result set (`c_orm_find_all_abstract`).
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] sql Raw SQL query string.
 * @param[out] out_rs Receives dynamic result-set handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_query_abstract(ocaml_orm_db_t *db, const char *sql,
                         ocaml_orm_rs_t **out_rs) {
  ocaml_orm_rs_t *rs = NULL;
  c_orm_query_t *query = NULL;
  int has_row = 0;
  ocaml_orm_error_t rc;
  c_orm_error_t crc;

  if (!db) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!sql || !out_rs) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_rs = NULL;

  rc = ocaml_orm_calloc(1u, sizeof(ocaml_orm_rs_t), (void **)&rs);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_prepare_cached(db->raw, sql, &query);
  if (crc != C_ORM_OK) {
    (void)ocaml_orm_free_ptr(rs);
    return ocaml_orm_map_err(crc);
  }
  for (;;) {
    cdd_c_abstract_struct_t row;
    crc = db->raw->vtable->step(query, &has_row);
    if (crc != C_ORM_OK) {
      rc = ocaml_orm_map_err(crc);
      break;
    }
    if (!has_row) {
      rc = OCAML_ORM_OK;
      break;
    }
    rc = rs_hydrate_row(db->raw, query, &row);
    if (rc != OCAML_ORM_OK) {
      break;
    }
    crc = cdd_c_abstract_struct_array_append(&rs->arr, &row);
    if (crc != C_ORM_OK) {
      (void)cdd_c_abstract_struct_free(&row);
      rc = ocaml_orm_map_err(crc);
      break;
    }
  }
  crc = c_orm_finalize_cached(db->raw, query);
  if (rc == OCAML_ORM_OK && crc != C_ORM_OK) {
    rc = ocaml_orm_map_err(crc);
  }
  if (rc != OCAML_ORM_OK) {
    (void)c_orm_abstract_free(&rs->arr);
    (void)ocaml_orm_free_ptr(rs);
    return rc;
  }
  rs->is_open = 1;
  *out_rs = rs;
  return OCAML_ORM_OK;
}

/**
 * @brief Queries the number of rows in dynamic result set `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[out] out_rows Receives row count.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_row_count(const ocaml_orm_rs_t *rs, size_t *out_rows) {
  if (!rs) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!rs->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!out_rows) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_rows = rs->arr.count;
  return OCAML_ORM_OK;
}

/**
 * @brief Queries the number of columns on row `row_idx` (or `0` when non-empty)
 * in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[out] out_cols Receives column count.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_rs_col_count(
    const ocaml_orm_rs_t *rs, size_t row_idx, size_t *out_cols) {
  if (!rs) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!rs->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!out_cols) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (rs->arr.count == 0u && row_idx == 0u) {
    *out_cols = 0u;
    return OCAML_ORM_OK;
  }
  if (row_idx >= rs->arr.count) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  *out_cols = rs->arr.items[row_idx].count;
  return OCAML_ORM_OK;
}

/**
 * @brief Queries the column name at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_name Receives borrowed NUL-terminated column key.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_col_name(const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx,
                      const char **out_name) {
  const cdd_c_abstract_struct_kv_t *kv = NULL;
  ocaml_orm_error_t rc;
  if (!out_name) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = rs_get_kv(rs, row_idx, col_idx, &kv);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  *out_name = kv->key ? kv->key : "";
  return OCAML_ORM_OK;
}

/**
 * @brief Queries the variant column type at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_type Receives `ocaml_orm_col_type_t` code.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_col_type(const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx,
                      ocaml_orm_col_type_t *out_type) {
  const cdd_c_abstract_struct_kv_t *kv = NULL;
  ocaml_orm_error_t rc;
  if (!out_type) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = rs_get_kv(rs, row_idx, col_idx, &kv);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  switch (kv->value.type) {
  case CDD_C_VARIANT_TYPE_NULL:
    *out_type = OCAML_ORM_COL_NULL;
    break;
  case CDD_C_VARIANT_TYPE_INT:
    *out_type = OCAML_ORM_COL_INT64;
    break;
  case CDD_C_VARIANT_TYPE_FLOAT:
    *out_type = OCAML_ORM_COL_FLOAT64;
    break;
  case CDD_C_VARIANT_TYPE_STRING:
    *out_type = OCAML_ORM_COL_TEXT;
    break;
  case CDD_C_VARIANT_TYPE_BLOB:
    *out_type = OCAML_ORM_COL_BLOB;
    break;
  case CDD_C_VARIANT_TYPE_DECIMAL:
    *out_type = OCAML_ORM_COL_DECIMAL;
    break;
  default:
    *out_type = OCAML_ORM_COL_NULL;
    break;
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Checks whether `(row_idx, col_idx)` is `NULL` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_is_null Receives non-zero if `NULL`, 0 otherwise.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_is_null(const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx,
                     int *out_is_null) {
  const cdd_c_abstract_struct_kv_t *kv = NULL;
  ocaml_orm_error_t rc;
  if (!out_is_null) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = rs_get_kv(rs, row_idx, col_idx, &kv);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  *out_is_null = (kv->value.type == CDD_C_VARIANT_TYPE_NULL) ? 1 : 0;
  return OCAML_ORM_OK;
}

/**
 * @brief Reads boolean value at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives boolean flag.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_rs_get_bool(
    const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx, int *out_val) {
  int64_t v = 0;
  ocaml_orm_error_t rc;
  if (!out_val) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = ocaml_orm_rs_get_i64(rs, row_idx, col_idx, &v);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  *out_val = (v != 0) ? 1 : 0;
  return OCAML_ORM_OK;
}

/**
 * @brief Reads 32-bit integer value at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives 32-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_get_i32(const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx,
                     int32_t *out_val) {
  int64_t v = 0;
  ocaml_orm_error_t rc;
  if (!out_val) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = ocaml_orm_rs_get_i64(rs, row_idx, col_idx, &v);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  *out_val = (int32_t)v;
  return OCAML_ORM_OK;
}

/**
 * @brief Reads 64-bit integer value at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives 64-bit integer.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_get_i64(const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx,
                     int64_t *out_val) {
  const cdd_c_abstract_struct_kv_t *kv = NULL;
  ocaml_orm_error_t rc;
  if (!out_val) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = rs_get_kv(rs, row_idx, col_idx, &kv);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (kv->value.type == CDD_C_VARIANT_TYPE_INT) {
    *out_val = (int64_t)kv->value.value.i_val;
    return OCAML_ORM_OK;
  }
  if (kv->value.type == CDD_C_VARIANT_TYPE_STRING) {
    const char *s = kv->value.value.s_val ? kv->value.value.s_val : "";
    if (s[0] != '\0') {
      char *endp = NULL;
      long parsed = strtol(s, &endp, 10);
      if (*endp == '\0') {
        *out_val = (int64_t)parsed;
        return OCAML_ORM_OK;
      }
    }
  }
  return OCAML_ORM_ERROR_TYPE_MISMATCH;
}

/**
 * @brief Reads double value at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives double value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_rs_get_f64(
    const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx, double *out_val) {
  const cdd_c_abstract_struct_kv_t *kv = NULL;
  ocaml_orm_error_t rc;
  if (!out_val) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = rs_get_kv(rs, row_idx, col_idx, &kv);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (kv->value.type == CDD_C_VARIANT_TYPE_FLOAT) {
    *out_val = kv->value.value.f_val;
    return OCAML_ORM_OK;
  }
  if (kv->value.type == CDD_C_VARIANT_TYPE_INT) {
    *out_val = (double)kv->value.value.i_val;
    return OCAML_ORM_OK;
  }
  return OCAML_ORM_ERROR_TYPE_MISMATCH;
}

/**
 * @brief Reads UTF-8 string value at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_text Receives borrowed NUL-terminated string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_get_text(const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx,
                      const char **out_text) {
  const cdd_c_abstract_struct_kv_t *kv = NULL;
  ocaml_orm_error_t rc;
  if (!out_text) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = rs_get_kv(rs, row_idx, col_idx, &kv);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (kv->value.type != CDD_C_VARIANT_TYPE_STRING) {
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  }
  *out_text = kv->value.value.s_val ? kv->value.value.s_val : "";
  return OCAML_ORM_OK;
}

/**
 * @brief Reads binary BLOB value at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_buf Receives heap-allocated byte copy.
 * @param[out] out_len Receives byte count.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_get_blob(const ocaml_orm_rs_t *rs, size_t row_idx, size_t col_idx,
                      uint8_t **out_buf, size_t *out_len) {
  const cdd_c_abstract_struct_kv_t *kv = NULL;
  uint8_t *copy = NULL;
  size_t n;
  ocaml_orm_error_t rc;
  if (!out_buf || !out_len) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_buf = NULL;
  *out_len = 0;
  rc = rs_get_kv(rs, row_idx, col_idx, &kv);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (kv->value.type != CDD_C_VARIANT_TYPE_BLOB) {
    return OCAML_ORM_ERROR_TYPE_MISMATCH;
  }
  n = kv->value.value.b_val.size;
  rc = ocaml_orm_alloc(n > 0u ? n : 1u, (void **)&copy);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (n > 0u) {
    memcpy(copy, kv->value.value.b_val.data, n);
  }
  *out_buf = copy;
  *out_len = n;
  return OCAML_ORM_OK;
}

/**
 * @brief Reads exact 38-digit decimal value at `(row_idx, col_idx)` in `rs`.
 * @param[in] rs Dynamic result-set handle.
 * @param[in] row_idx 0-based row index.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_dec Receives POD decimal value.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_get_decimal(const ocaml_orm_rs_t *rs, size_t row_idx,
                         size_t col_idx, ocaml_orm_decimal_pod_t *out_dec) {
  const cdd_c_abstract_struct_kv_t *kv = NULL;
  c_orm_decimal_t cdec;
  ocaml_orm_error_t rc;
  if (!out_dec) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  rc = rs_get_kv(rs, row_idx, col_idx, &kv);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (kv->value.type == CDD_C_VARIANT_TYPE_DECIMAL) {
    return ocaml_orm_c_dec_to_pod(&kv->value.value.d_val, out_dec);
  }
  if (kv->value.type == CDD_C_VARIANT_TYPE_STRING) {
    const char *s = kv->value.value.s_val ? kv->value.value.s_val : "";
    c_orm_error_t crc = c_orm_decimal_from_str(s, &cdec);
    if (crc != C_ORM_OK) {
      return ocaml_orm_map_err(crc);
    }
    return ocaml_orm_c_dec_to_pod(&cdec, out_dec);
  }
  if (kv->value.type == CDD_C_VARIANT_TYPE_INT) {
    (void)c_orm_decimal_from_int64(kv->value.value.i_val, &cdec);
    return ocaml_orm_c_dec_to_pod(&cdec, out_dec);
  }
  return OCAML_ORM_ERROR_TYPE_MISMATCH;
}

/**
 * @brief Serializes dynamic result set `rs` to a JSON array string.
 * @param[in] rs Dynamic result-set handle.
 * @param[out] out_json Receives heap-allocated JSON string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_to_json(const ocaml_orm_rs_t *rs, char **out_json) {
  if (!rs) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (!rs->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (!out_json) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_json = NULL;
  return ocaml_orm_map_err(
      cdd_c_abstract_struct_array_to_json(&rs->arr, out_json));
}

/**
 * @brief Deserializes a JSON object or single-row payload into a 1-row dynamic
 * result set.
 * @param[in] json_str NUL-terminated JSON object string.
 * @param[out] out_rs Receives dynamic result-set handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_from_json(const char *json_str, ocaml_orm_rs_t **out_rs) {
  ocaml_orm_rs_t *rs = NULL;
  cdd_c_abstract_struct_t row;
  ocaml_orm_error_t rc;
  c_orm_error_t crc;

  if (!json_str || !out_rs) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_rs = NULL;
  memset(&row, 0, sizeof(row));
  crc = c_orm_abstract_from_json(json_str, &row);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }

  rc = ocaml_orm_calloc(1u, sizeof(ocaml_orm_rs_t), (void **)&rs);
  if (rc != OCAML_ORM_OK) {
    (void)cdd_c_abstract_struct_free(&row);
    return rc;
  }
  crc = cdd_c_abstract_struct_array_append(&rs->arr, &row);
  if (crc != C_ORM_OK) {
    (void)cdd_c_abstract_struct_free(&row);
    (void)ocaml_orm_free_ptr(rs);
    return ocaml_orm_map_err(crc);
  }
  rs->is_open = 1;
  *out_rs = rs;
  return OCAML_ORM_OK;
}

/**
 * @brief Frees a dynamic result-set handle.
 * @param[in] rs Dynamic result-set handle to release.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_rs_free(ocaml_orm_rs_t *rs) {
  if (!rs) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  if (rs->is_open) {
    (void)c_orm_abstract_free(&rs->arr);
  }
  rs->is_open = 0;
  (void)ocaml_orm_free_ptr(rs);
  return OCAML_ORM_OK;
}
