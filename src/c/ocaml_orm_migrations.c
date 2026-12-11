/**
 * @file ocaml_orm_migrations.c
 * @module ocaml_orm_migrations
 * @brief Schema migration UP/DOWN/verify runner, live table introspection, SQL
 * DDL JSON AST exporter, schema diffing, hash-routed database sharding, UUID
 * v4 generation, and enterprise ODBC / IBM Db2 session controls.
 */

/* clang-format off */
#include "ocaml_orm_internal.h"
#include "c_orm_string_builder.h"
#include <stdio.h>
#include <string.h>
/* clang-format on */

/* ==========================================================================
 * 9.1 Schema Migrations (`ocaml_orm_mig_*`)
 * ========================================================================== */

/**
 * @brief Validates an active `ocaml_orm_migration_t` handle.
 * @param[in] mig Migration runner handle.
 * @return OCAML_ORM_OK on success, or NULL/closed error.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
mig_check(const ocaml_orm_migration_t *mig) {
  if (!mig) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!mig->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Initializes a migration runner scanning SQL migration scripts in
 * `dir_path` and ensuring the tracking table exists on `db`.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] dir_path Filesystem directory containing migration SQL files.
 * @param[out] out_mig Receives migration runner handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_mig_init(
    ocaml_orm_db_t *db, const char *dir_path, ocaml_orm_migration_t **out_mig) {
  ocaml_orm_migration_t *m = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!db || !dir_path || !out_mig) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_mig = NULL;
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (dir_path[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  crc = c_orm_migration_init_table(db->raw);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  rc = ocaml_orm_calloc(1u, sizeof(*m), (void **)&m);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_strdup(dir_path, &m->dir_path);
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(m);
    (void)frc;
    return rc;
  }
  m->db_raw = db->raw;
  m->is_open = 1;
  *out_mig = m;
  return OCAML_ORM_OK;
}

/**
 * @brief Queries the count of currently applied migrations on `db_raw`.
 * @param[in] db_raw Active `c_orm_db_t`.
 * @param[out] out_count Receives applied migration count.
 * @return `C_ORM_OK` on success, or error code.
 */
static OCAML_ORM_NO_DISCARD c_orm_error_t mig_count_applied(c_orm_db_t *db_raw,
                                                            size_t *out_count) {
  c_orm_migration_t *applied = NULL;
  size_t count = 0u;
  c_orm_error_t crc = c_orm_migration_get_applied(db_raw, &applied, &count);
  if (crc != C_ORM_OK) {
    return crc;
  }
  *out_count = count;
  return c_orm_migration_free_array(applied, count);
}

/**
 * @brief Applies pending UP migrations from `mig`'s directory.
 * @blocking
 * @param[in] mig Active migration runner handle.
 * @param[in] dry_run Non-zero to validate/log without mutating `db`.
 * @param[out] out_applied Receives count of newly applied migrations.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_mig_up(
    ocaml_orm_migration_t *mig, int dry_run, int32_t *out_applied) {
  c_orm_migration_options_t opts;
  size_t before = 0u;
  size_t after = 0u;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = mig_check(mig);

  if (!out_applied) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_applied = 0;
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = mig_count_applied(mig->db_raw, &before);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  if (dry_run) {
    c_orm_migration_t *disk = NULL;
    size_t n_disk = 0u;
    crc = c_orm_migration_load_dir(mig->dir_path, &disk, &n_disk);
    if (crc != C_ORM_OK) {
      return ocaml_orm_map_err(crc);
    }
    memset(&opts, 0, sizeof(opts));
    opts.dry_run = 1;
    crc = c_orm_migrate_all(mig->db_raw, disk, n_disk, &opts);
    if (crc == C_ORM_OK) {
      *out_applied = (n_disk > before) ? (int32_t)(n_disk - before) : 0;
    }
    {
      c_orm_error_t fcrc = c_orm_migration_free_array(disk, n_disk);
      (void)fcrc;
    }
    return ocaml_orm_map_err(crc);
  }

  memset(&opts, 0, sizeof(opts));
  opts.dry_run = 0;
  crc = c_orm_migrate_up(mig->db_raw, mig->dir_path, &opts);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  crc = mig_count_applied(mig->db_raw, &after);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  *out_applied = (int32_t)(after - before);
  return OCAML_ORM_OK;
}

/**
 * @brief Rolls back the last `steps` applied migrations using DOWN scripts.
 * @blocking
 * @param[in] mig Active migration runner handle.
 * @param[in] steps Number of migrations to roll back (`>= 1`).
 * @param[in] dry_run Non-zero to validate without mutating `db`.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_mig_down(ocaml_orm_migration_t *mig, size_t steps, int dry_run) {
  c_orm_migration_options_t opts;
  ocaml_orm_error_t rc = mig_check(mig);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (steps == 0u) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  memset(&opts, 0, sizeof(opts));
  opts.dry_run = dry_run ? 1 : 0;
  return ocaml_orm_map_err(
      c_orm_migrate_down(mig->db_raw, mig->dir_path, steps, &opts));
}

/**
 * @brief Verifies SHA-256 checksums of all applied migrations against on-disk
 * files in `mig`'s directory.
 * @blocking
 * @param[in] mig Active migration runner handle.
 * @param[out] out_valid Receives non-zero if all checksums match, `0` if
 * tampered/missing.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_VALIDATION` on tamper.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_mig_verify(ocaml_orm_migration_t *mig, int *out_valid) {
  c_orm_migration_t *applied = NULL;
  size_t n_app = 0u;
  c_orm_migration_t *disk = NULL;
  size_t n_disk = 0u;
  size_t i;
  size_t j;
  int all_ok = 1;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = mig_check(mig);

  if (!out_valid) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_valid = 0;
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_migration_get_applied(mig->db_raw, &applied, &n_app);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  crc = c_orm_migration_load_dir(mig->dir_path, &disk, &n_disk);
  if (crc != C_ORM_OK) {
    c_orm_error_t fcrc = c_orm_migration_free_array(applied, n_app);
    (void)fcrc;
    return ocaml_orm_map_err(crc);
  }
  for (i = 0; i < n_app; i++) {
    int found = 0;
    for (j = 0; j < n_disk; j++) {
      if (strcmp(applied[i].version, disk[j].version) == 0) {
        found = 1;
        if (strcmp(applied[i].hash, disk[j].hash) != 0) {
          all_ok = 0;
        }
        break;
      }
    }
    if (!found) {
      all_ok = 0;
    }
  }
  {
    c_orm_error_t fcrc = c_orm_migration_free_array(applied, n_app);
    fcrc = c_orm_migration_free_array(disk, n_disk);
    (void)fcrc;
  }
  *out_valid = all_ok;
  return all_ok ? OCAML_ORM_OK : OCAML_ORM_ERROR_VALIDATION;
}

/**
 * @brief Queries the latest applied migration version string and total applied
 * count.
 * @blocking
 * @param[in] mig Active migration runner handle.
 * @param[out] out_version Receives heap-allocated version string (`""` if
 * none).
 * @param[out] out_applied_count Receives number of applied migrations.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_mig_version(ocaml_orm_migration_t *mig, char **out_version,
                      int32_t *out_applied_count) {
  c_orm_migration_t *applied = NULL;
  size_t n_app = 0u;
  const char *ver = "";
  c_orm_error_t crc;
  ocaml_orm_error_t rc = mig_check(mig);

  if (!out_version || !out_applied_count) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_version = NULL;
  *out_applied_count = 0;
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_migration_get_applied(mig->db_raw, &applied, &n_app);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  if (n_app > 0u) {
    ver = applied[n_app - 1u].version;
  }
  rc = ocaml_orm_strdup(ver, out_version);
  *out_applied_count = (int32_t)n_app;
  {
    c_orm_error_t fcrc = c_orm_migration_free_array(applied, n_app);
    (void)fcrc;
  }
  return rc;
}

/**
 * @brief Releases a migration runner handle.
 * @param[in] mig Migration runner handle to free.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_mig_free(ocaml_orm_migration_t *mig) {
  ocaml_orm_error_t rc = OCAML_ORM_OK;
  if (!mig) {
    return OCAML_ORM_OK;
  }
  mig->is_open = 0;
  mig->db_raw = NULL;
  rc = ocaml_orm_free_ptr(mig->dir_path);
  rc = ocaml_orm_free_ptr(mig);
  return rc;
}

/* ==========================================================================
 * 9.2 Live Table Introspection, SQL DDL JSON Parser & Schema Diffing
 * ========================================================================== */

/**
 * @brief Introspects live columns of `table_name` on `db` into a dynamic result
 * set.
 * @blocking
 * @param[in] db Active database connection handle.
 * @param[in] table_name Target SQL table name to inspect.
 * @param[out] out_rs Receives dynamic result-set describing columns.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_inspect_table(
    ocaml_orm_db_t *db, const char *table_name, ocaml_orm_rs_t **out_rs) {
  c_to_sql_dialect_t ddl_d = C_TO_SQL_DIALECT_SQLITE;
  char *query_sql = NULL;
  const char *drv;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!db || !table_name || !out_rs) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_rs = NULL;
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (table_name[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  drv = db->raw->driver_name ? db->raw->driver_name : "";
  if (strcmp(drv, "postgres") == 0 || strcmp(drv, "postgresql") == 0) {
    ddl_d = C_TO_SQL_DIALECT_POSTGRESQL;
  } else if (strcmp(drv, "mysql") == 0 || strcmp(drv, "mariadb") == 0) {
    ddl_d = C_TO_SQL_DIALECT_MYSQL;
  } else if (strcmp(drv, "db2") == 0) {
    ddl_d = C_TO_SQL_DIALECT_DB2;
  } else if (strcmp(drv, "odbc") == 0) {
    ddl_d = C_TO_SQL_DIALECT_ODBC;
  }
  crc = cdd_c_get_schema_inspection_query(ddl_d, table_name, &query_sql);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  rc = ocaml_orm_query_abstract(db, query_sql, out_rs);
  (void)ocaml_orm_free_ptr(query_sql);
  return rc;
}

/**
 * @brief Maps `enum SqlDataType` to a canonical string tag for JSON export.
 * @param[in] dt Parsed SQL data type enum.
 * @param[in] is_bit Non-zero if `FOR BIT DATA` specified.
 * @param[out] out_tag Receives static NUL-terminated type name.
 * @return OCAML_ORM_OK.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ddl_sql_type_tag(enum SqlDataType dt, int is_bit, const char **out_tag) {
  if (is_bit) {
    *out_tag = "BLOB";
    return OCAML_ORM_OK;
  }
  switch (dt) {
  case SQL_TYPE_SMALLINT:
  case SQL_TYPE_INT:
    *out_tag = "INT32";
    break;
  case SQL_TYPE_BIGINT:
    *out_tag = "INT64";
    break;
  case SQL_TYPE_FLOAT:
  case SQL_TYPE_DOUBLE:
  case SQL_TYPE_DECFLOAT:
    *out_tag = "FLOAT64";
    break;
  case SQL_TYPE_DECIMAL:
  case SQL_TYPE_NUMERIC:
    *out_tag = "DECIMAL";
    break;
  case SQL_TYPE_BOOLEAN:
    *out_tag = "BOOL";
    break;
  case SQL_TYPE_BLOB:
  case SQL_TYPE_BINARY:
  case SQL_TYPE_VARBINARY:
    *out_tag = "BLOB";
    break;
  default:
    *out_tag = "TEXT";
    break;
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Appends a JSON-escaped quoted string `"..."` to `sb`.
 * @param[in] sb Destination string builder.
 * @param[in] s Raw UTF-8 string (or NULL for `""`).
 * @return `C_ORM_OK` on success, or `C_ORM_ERROR_MEMORY`.
 */
static OCAML_ORM_NO_DISCARD c_orm_error_t
ddl_append_json_str(c_orm_string_builder_t *sb, const char *s) {
  const char *p = s;
  c_orm_error_t crc = c_orm_string_builder_append(sb, "\"");
  while (crc == C_ORM_OK && *p != '\0') {
    char ch[3];
    if (*p == '"' || *p == '\\') {
      ch[0] = '\\';
      ch[1] = *p;
      ch[2] = '\0';
    } else if ((unsigned char)*p < 0x20u) {
      ch[0] = ' ';
      ch[1] = '\0';
    } else {
      ch[0] = *p;
      ch[1] = '\0';
    }
    crc = c_orm_string_builder_append(sb, ch);
    p++;
  }
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, "\"");
  }
  return crc;
}

/**
 * @brief Appends a JSON key prefix followed by a JSON-escaped string value.
 * @param[in] sb Destination string builder.
 * @param[in] prefix Raw JSON key prefix (e.g. `",\"type\":"`).
 * @param[in] val Raw string value to quote and escape.
 * @return `C_ORM_OK` on success, or `C_ORM_ERROR_MEMORY`.
 */
static OCAML_ORM_NO_DISCARD c_orm_error_t ddl_append_kv_str(
    c_orm_string_builder_t *sb, const char *prefix, const char *val) {
  c_orm_error_t crc = c_orm_string_builder_append(sb, prefix);
  if (crc == C_ORM_OK) {
    crc = ddl_append_json_str(sb, val);
  }
  return crc;
}

/**
 * @brief Appends a signed 32-bit integer to `sb` in decimal.
 * @param[in] sb Destination string builder.
 * @param[in] val Integer value.
 * @return `C_ORM_OK` on success.
 */
static OCAML_ORM_NO_DISCARD c_orm_error_t
ddl_append_json_int(c_orm_string_builder_t *sb, int val) {
  char num[32];
  c_orm_decimal_t d;
  (void)c_orm_decimal_from_int64((int64_t)val, &d);
  (void)c_orm_decimal_to_str(&d, num, sizeof(num), NULL);
  return c_orm_string_builder_append(sb, num);
}

/**
 * @brief Parses SQL `CREATE TABLE` DDL statements using `c-orm`'s SQL parser
 * and returns a structured JSON array describing tables, columns, types, PKs,
 * nullability, precision/scale, and foreign keys (for `Codegen.sql_to_ocaml`).
 * @param[in] sql_ddl NUL-terminated SQL DDL text.
 * @param[out] out_json Receives heap-allocated JSON metadata string.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_PARSE`.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_sql_parse_ddl_json(const char *sql_ddl, char **out_json) {
  struct sql_table_t *tables = NULL;
  size_t n_tables = 0u;
  c_orm_string_builder_t *sb = NULL;
  size_t t;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = OCAML_ORM_OK;

  if (!sql_ddl || !out_json) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_json = NULL;
  if (sql_ddl[0] == '\0') {
    return OCAML_ORM_ERROR_PARSE;
  }
  crc = parse_sql_ddl(sql_ddl, &tables, &n_tables);
  if (crc != C_ORM_OK || n_tables == 0u) {
    (void)ocaml_orm_free_ptr(tables);
    return crc == C_ORM_ERROR_MEMORY ? OCAML_ORM_ERROR_MEMORY
                                     : OCAML_ORM_ERROR_PARSE;
  }

  crc = c_orm_string_builder_init(&sb);
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, "[");
  }
  for (t = 0; crc == C_ORM_OK && t < n_tables; t++) {
    const struct sql_table_t *tbl = &tables[t];
    size_t c;
    crc = c_orm_string_builder_append(sb,
                                      t > 0u ? ",{\"table\":" : "{\"table\":");
    if (crc == C_ORM_OK) {
      crc = ddl_append_json_str(sb, tbl->name);
    }
    if (crc == C_ORM_OK) {
      crc = c_orm_string_builder_append(sb, ",\"columns\":[");
    }
    for (c = 0; crc == C_ORM_OK && c < tbl->n_columns; c++) {
      const struct sql_column_t *col = &tbl->columns[c];
      const char *type_tag = "TEXT";
      int is_pk = 0;
      int is_nn = 0;
      const char *fk_tbl = "";
      const char *fk_col = "";
      size_t k;

      rc = ddl_sql_type_tag(col->type, col->is_for_bit_data, &type_tag);
      (void)rc;
      for (k = 0; k < col->n_constraints; k++) {
        if (col->constraints[k].type == SQL_CONSTRAINT_PRIMARY_KEY) {
          is_pk = 1;
          is_nn = 1;
        } else if (col->constraints[k].type == SQL_CONSTRAINT_NOT_NULL) {
          is_nn = 1;
        } else if (col->constraints[k].type == SQL_CONSTRAINT_FOREIGN_KEY) {
          fk_tbl = col->constraints[k].reference_table;
          if (col->constraints[k].reference_column) {
            fk_col = col->constraints[k].reference_column;
          }
        }
      }
      for (k = 0; k < tbl->n_table_constraints; k++) {
        const struct sql_constraint_t *tc = &tbl->table_constraints[k];
        if (tc->type == SQL_CONSTRAINT_PRIMARY_KEY) {
          size_t ci;
          for (ci = 0; ci < tc->n_columns; ci++) {
            if (strcmp(tc->columns[ci], col->name) == 0) {
              is_pk = 1;
              is_nn = 1;
            }
          }
        } else if (tc->type == SQL_CONSTRAINT_FOREIGN_KEY &&
                   strcmp(tc->column_name, col->name) == 0) {
          fk_tbl = tc->reference_table;
          if (tc->reference_column) {
            fk_col = tc->reference_column;
          }
        }
      }

      crc = ddl_append_kv_str(sb,
                              c > 0u ? ",{\"name\":" : "{\"name\":", col->name);
      if (crc == C_ORM_OK) {
        crc = ddl_append_kv_str(sb, ",\"type\":", type_tag);
      }
      if (crc == C_ORM_OK) {
        crc = c_orm_string_builder_append(sb, is_pk ? ",\"pk\":true"
                                                    : ",\"pk\":false");
      }
      if (crc == C_ORM_OK) {
        crc = c_orm_string_builder_append(sb, col->is_identity
                                                  ? ",\"identity\":true"
                                                  : ",\"identity\":false");
      }
      if (crc == C_ORM_OK) {
        crc = c_orm_string_builder_append(sb, (!is_nn) ? ",\"nullable\":true"
                                                       : ",\"nullable\":false");
      }
      if (crc == C_ORM_OK) {
        crc = c_orm_string_builder_append(sb, ",\"precision\":");
      }
      if (crc == C_ORM_OK) {
        crc = ddl_append_json_int(sb, col->length > 0 ? col->length : 0);
      }
      if (crc == C_ORM_OK) {
        crc = c_orm_string_builder_append(sb, ",\"scale\":");
      }
      if (crc == C_ORM_OK) {
        crc = ddl_append_json_int(sb, col->scale > 0 ? col->scale : 0);
      }
      if (crc == C_ORM_OK) {
        crc = ddl_append_kv_str(sb, ",\"fk_table\":", fk_tbl);
      }
      if (crc == C_ORM_OK) {
        crc = ddl_append_kv_str(sb, ",\"fk_col\":", fk_col);
      }
      if (crc == C_ORM_OK) {
        crc = c_orm_string_builder_append(sb, "}");
      }
    }
    if (crc == C_ORM_OK) {
      crc = c_orm_string_builder_append(sb, "]}");
    }
  }
  if (crc == C_ORM_OK) {
    crc = c_orm_string_builder_append(sb, "]");
  }
  if (crc == C_ORM_OK) {
    const char *raw_s = NULL;
    (void)c_orm_string_builder_get(sb, &raw_s);
    rc = ocaml_orm_strdup(raw_s, out_json);
  }
  {
    size_t k;
    c_orm_error_t fcrc = c_orm_string_builder_free(sb);
    for (k = 0; k < n_tables; k++) {
      fcrc = sql_table_free(&tables[k]);
    }
    (void)fcrc;
    {
      ocaml_orm_error_t frc = ocaml_orm_free_ptr(tables);
      (void)frc;
    }
  }
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return rc;
}

/**
 * @brief Computes UP and DOWN SQL migration scripts between `old_schema` and
 * `new_schema` via `cdd_c_meta_diff_to_sql`.
 * @param[in] old_schema Sealed baseline schema handle.
 * @param[in] new_schema Sealed target schema handle.
 * @param[in] dialect Target SQL DDL dialect.
 * @param[out] out_up_sql Receives heap-allocated UP SQL script.
 * @param[out] out_down_sql Receives heap-allocated DOWN SQL script.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_schema_diff_sql(const ocaml_orm_schema_t *old_schema,
                          const ocaml_orm_schema_t *new_schema,
                          ocaml_orm_dialect_t dialect, char **out_up_sql,
                          char **out_down_sql) {
  c_to_sql_dialect_t ddl_d = C_TO_SQL_DIALECT_SQLITE;
  cdd_c_meta_t *old_m = NULL;
  cdd_c_meta_t *new_m = NULL;
  cdd_c_meta_diff_t diff;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;

  if (!old_schema || !new_schema || !out_up_sql || !out_down_sql) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_up_sql = NULL;
  *out_down_sql = NULL;
  if (!old_schema->is_sealed || !new_schema->is_sealed) {
    return OCAML_ORM_ERROR_INVALID_HANDLE;
  }
  rc = ocaml_orm_to_ddl_dialect(dialect, &ddl_d);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  memset(&diff, 0, sizeof(diff));
  crc = c_orm_table_meta_to_cdd_meta(&old_schema->meta, &old_m);
  if (crc == C_ORM_OK) {
    crc = c_orm_table_meta_to_cdd_meta(&new_schema->meta, &new_m);
  }
  if (crc == C_ORM_OK) {
    crc = cdd_c_meta_diff(old_m, new_m, &diff);
  }
  if (crc == C_ORM_OK) {
    crc = cdd_c_meta_diff_to_sql(new_schema->table_name, &diff, ddl_d,
                                 out_up_sql, out_down_sql);
  }
  {
    c_orm_error_t fcrc = cdd_c_meta_diff_free(&diff);
    fcrc = c_orm_free_cdd_meta(old_m);
    fcrc = c_orm_free_cdd_meta(new_m);
    (void)fcrc;
  }
  return ocaml_orm_map_err(crc);
}

/**
 * @brief Emits a `CREATE [UNIQUE] INDEX` SQL statement.
 * @param[in] table_name Target table name.
 * @param[in] index_name Index identifier.
 * @param[in] column_name Indexed column name.
 * @param[in] is_unique Non-zero for `UNIQUE INDEX`.
 * @param[out] out_sql Receives heap-allocated SQL string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_emit_create_index_sql(const char *table_name, const char *index_name,
                                const char *column_name, int is_unique,
                                char **out_sql) {
  if (!table_name || !index_name || !column_name || !out_sql) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_sql = NULL;
  if (table_name[0] == '\0' || index_name[0] == '\0' ||
      column_name[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  return ocaml_orm_map_err(cdd_c_emit_create_index(
      table_name, index_name, column_name, is_unique ? 1 : 0, out_sql));
}

/**
 * @brief Emits a `DROP INDEX` SQL statement.
 * @param[in] index_name Index identifier.
 * @param[out] out_sql Receives heap-allocated SQL string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_emit_drop_index_sql(const char *index_name, char **out_sql) {
  if (!index_name || !out_sql) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_sql = NULL;
  if (index_name[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  return ocaml_orm_map_err(cdd_c_emit_drop_index(index_name, out_sql));
}

/* ==========================================================================
 * 9.3 Hash-Routed Database Sharding & Scatter-Gather
 * ========================================================================== */

/**
 * @brief Validates an active `ocaml_orm_shard_t` handle.
 * @param[in] shard Shard manager handle.
 * @return OCAML_ORM_OK on success, or NULL/closed error.
 */
static OCAML_ORM_NO_DISCARD ocaml_orm_error_t
shard_check(const ocaml_orm_shard_t *shard) {
  if (!shard) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!shard->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  return OCAML_ORM_OK;
}

/**
 * @brief Creates a hash-routed database shard manager with `num_shards` slots.
 * @param[in] num_shards Total shard slots (`>= 1`).
 * @param[out] out_shard Receives shard manager handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_shard_create(size_t num_shards, ocaml_orm_shard_t **out_shard) {
  ocaml_orm_shard_t *s = NULL;
  c_orm_error_t crc;
  ocaml_orm_error_t rc;
  if (!out_shard) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_shard = NULL;
  if (num_shards == 0u) {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = ocaml_orm_calloc(1u, sizeof(*s), (void **)&s);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_calloc(num_shards, sizeof(c_orm_db_t *), (void **)&s->nodes);
  if (rc != OCAML_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(s);
    (void)frc;
    return rc;
  }
  crc = c_orm_shard_manager_init(num_shards, &s->raw);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr((void *)s->nodes);
    frc = ocaml_orm_free_ptr(s);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  s->num_shards = num_shards;
  s->is_open = 1;
  *out_shard = s;
  return OCAML_ORM_OK;
}

/**
 * @brief Binds database connection `node_db` to 0-based `shard_idx`.
 * @param[in] shard Active shard manager handle.
 * @param[in] shard_idx 0-based shard slot (`0 .. num_shards - 1`).
 * @param[in] node_db Live database connection handle for that shard.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_shard_add_node(ocaml_orm_shard_t *shard, size_t shard_idx,
                         ocaml_orm_db_t *node_db) {
  ocaml_orm_error_t rc = shard_check(shard);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (!node_db) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!node_db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  if (shard_idx >= shard->num_shards) {
    return OCAML_ORM_ERROR_OUT_OF_RANGE;
  }
  (void)c_orm_shard_manager_add_node(shard->raw, shard_idx, node_db->raw);
  shard->nodes[shard_idx] = node_db->raw;
  return OCAML_ORM_OK;
}

/**
 * @brief Computes deterministic shard slot index for a string routing key via
 * `c_orm_shard_route_hash`.
 * @param[in] shard Active shard manager handle.
 * @param[in] key_str NUL-terminated routing key.
 * @param[out] out_shard_idx Receives selected 0-based shard index.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_shard_route_str(ocaml_orm_shard_t *shard, const char *key_str,
                          size_t *out_shard_idx) {
  c_orm_db_t *routed = NULL;
  size_t i;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = shard_check(shard);
  if (!key_str || !out_shard_idx) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_shard_idx = 0u;
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = c_orm_shard_route_hash(shard->raw, key_str, &routed);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  for (i = 0; i < shard->num_shards; i++) {
    if (shard->nodes[i] == routed) {
      *out_shard_idx = i;
      return OCAML_ORM_OK;
    }
  }
  return OCAML_ORM_ERROR_NOT_FOUND;
}

/**
 * @brief Computes deterministic shard slot index for a 64-bit integer key.
 * @param[in] shard Active shard manager handle.
 * @param[in] key_i64 Signed 64-bit routing key.
 * @param[out] out_shard_idx Receives selected 0-based shard index.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_shard_route_i64(ocaml_orm_shard_t *shard, int64_t key_i64,
                          size_t *out_shard_idx) {
  c_orm_decimal_t d;
  char key_buf[32];
  if (!out_shard_idx) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  (void)c_orm_decimal_from_int64(key_i64, &d);
  (void)c_orm_decimal_to_str(&d, key_buf, sizeof(key_buf), NULL);
  return ocaml_orm_shard_route_str(shard, key_buf, out_shard_idx);
}

/**
 * @brief Executes `sql` across all configured shards and merges all returned
 * rows into a single dynamic result set.
 * @blocking
 * @param[in] shard Active shard manager handle.
 * @param[in] sql SELECT query to scatter-gather across shards.
 * @param[out] out_rs Receives merged dynamic result-set handle.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_shard_scatter_gather_sql(ocaml_orm_shard_t *shard, const char *sql,
                                   ocaml_orm_rs_t **out_rs) {
  ocaml_orm_rs_t *merged = NULL;
  size_t i;
  c_orm_error_t crc;
  ocaml_orm_error_t rc = shard_check(shard);

  if (!sql || !out_rs) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_rs = NULL;
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  if (sql[0] == '\0') {
    return OCAML_ORM_ERROR_VALIDATION;
  }
  rc = ocaml_orm_calloc(1u, sizeof(*merged), (void **)&merged);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  crc = cdd_c_abstract_struct_array_init(&merged->arr, 8u);
  if (crc != C_ORM_OK) {
    ocaml_orm_error_t frc = ocaml_orm_free_ptr(merged);
    (void)frc;
    return ocaml_orm_map_err(crc);
  }
  merged->is_open = 1;

  for (i = 0; i < shard->num_shards; i++) {
    cdd_c_abstract_struct_array_t part;
    size_t r;
    if (!shard->nodes[i]) {
      continue;
    }
    memset(&part, 0, sizeof(part));
    crc = c_orm_find_all_abstract(shard->nodes[i], sql, &part);
    if (crc != C_ORM_OK) {
      c_orm_error_t pcrc = c_orm_abstract_free(&part);
      ocaml_orm_error_t frc = ocaml_orm_rs_free(merged);
      (void)pcrc;
      (void)frc;
      return ocaml_orm_map_err(crc);
    }
    for (r = 0; r < part.count; r++) {
      cdd_c_abstract_struct_t copy_row;
      memset(&copy_row, 0, sizeof(copy_row));
      crc = cdd_c_abstract_struct_deep_copy(&copy_row, &part.items[r]);
      if (crc == C_ORM_OK) {
        crc = cdd_c_abstract_struct_array_append(&merged->arr, &copy_row);
      }
      if (crc != C_ORM_OK) {
        c_orm_error_t fcrc = cdd_c_abstract_struct_free(&copy_row);
        fcrc = c_orm_abstract_free(&part);
        (void)fcrc;
        {
          ocaml_orm_error_t frc = ocaml_orm_rs_free(merged);
          (void)frc;
        }
        return ocaml_orm_map_err(crc);
      }
    }
    {
      c_orm_error_t fcrc = c_orm_abstract_free(&part);
      (void)fcrc;
    }
  }
  *out_rs = merged;
  return OCAML_ORM_OK;
}

/**
 * @brief Releases a shard manager handle (without closing caller-owned node
 * connections).
 * @param[in] shard Shard manager handle to free.
 * @return OCAML_ORM_OK on success.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_shard_free(ocaml_orm_shard_t *shard) {
  ocaml_orm_error_t rc = OCAML_ORM_OK;
  if (!shard) {
    return OCAML_ORM_OK;
  }
  if (shard->is_open) {
    (void)c_orm_shard_manager_free(shard->raw);
    shard->raw = NULL;
    shard->is_open = 0;
  }
  rc = ocaml_orm_free_ptr((void *)shard->nodes);
  rc = ocaml_orm_free_ptr(shard);
  return rc;
}

/* ==========================================================================
 * 9.4 CSPRNG UUID v4 & Enterprise ODBC / IBM Db2 Session Controls
 * ========================================================================== */

/**
 * @brief Generates a cryptographically random RFC 4122 UUID v4 string.
 * @param[out] out_uuid Receives heap-allocated 36-character UUID v4 string.
 * @return OCAML_ORM_OK on success, or CSPRNG error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_uuid_v4(char **out_uuid) {
  char buf[37];
  c_orm_error_t crc;
  if (!out_uuid) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_uuid = NULL;
  crc = c_orm_uuid_v4(buf);
  if (crc != C_ORM_OK) {
    return ocaml_orm_map_err(crc);
  }
  return ocaml_orm_strdup(buf, out_uuid);
}

/**
 * @brief Retrieves the 5-character ANSI SQLSTATE on an ODBC or Db2 connection
 * (`"00000"` when none or non-ODBC).
 * @param[in] db Active database connection handle.
 * @param[out] out_sqlstate Receives heap-allocated 5-char SQLSTATE string.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_odbc_get_sqlstate(ocaml_orm_db_t *db, char **out_sqlstate) {
  char state[6];
  c_orm_error_t crc;
  if (!db || !out_sqlstate) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  *out_sqlstate = NULL;
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  crc = c_orm_odbc_get_sqlstate(db->raw, state);
  return ocaml_orm_strdup(crc == C_ORM_OK ? state : "00000", out_sqlstate);
}

/**
 * @brief Sets the transaction isolation level on an ODBC connection.
 * @blocking
 * @param[in] db Active ODBC/Db2 connection handle.
 * @param[in] iso Desired transaction isolation level.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_odbc_set_isolation(ocaml_orm_db_t *db, ocaml_orm_isolation_t iso) {
  unsigned long mask = 0UL;
  if (!db) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  switch (iso) {
  case OCAML_ORM_ISOLATION_UR:
    mask = C_ORM_SQL_TXN_READ_UNCOMMITTED;
    break;
  case OCAML_ORM_ISOLATION_CS:
    mask = C_ORM_SQL_TXN_READ_COMMITTED;
    break;
  case OCAML_ORM_ISOLATION_RS:
    mask = C_ORM_SQL_TXN_REPEATABLE_READ;
    break;
  case OCAML_ORM_ISOLATION_RR:
    mask = C_ORM_SQL_TXN_SERIALIZABLE;
    break;
  default:
    return OCAML_ORM_ERROR_VALIDATION;
  }
  return ocaml_orm_map_err(c_orm_odbc_set_isolation(db->raw, mask));
}

/**
 * @brief Configures IBM Db2 Workload Manager (WLM) client registers.
 * @blocking
 * @param[in] db Active Db2 connection handle.
 * @param[in] userid `CLIENT USERID` register (or `""`).
 * @param[in] wrkstn `CLIENT WRKSTNNAME` register (or `""`).
 * @param[in] applname `CLIENT APPLNAME` register (or `""`).
 * @param[in] acctstr `CLIENT ACCTNG` register (or `""`).
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_db2_set_client_info(ocaml_orm_db_t *db, const char *userid,
                              const char *wrkstn, const char *applname,
                              const char *acctstr) {
  if (!db || !userid || !wrkstn || !applname || !acctstr) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  return ocaml_orm_map_err(c_orm_db2_set_client_info(
      db->raw, userid[0] ? userid : NULL, wrkstn[0] ? wrkstn : NULL,
      applname[0] ? applname : NULL, acctstr[0] ? acctstr : NULL));
}

/**
 * @brief Sets `CURRENT SCHEMA` on an IBM Db2 connection.
 * @blocking
 * @param[in] db Active Db2 connection handle.
 * @param[in] schema_name Target schema identifier.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_db2_set_schema(ocaml_orm_db_t *db, const char *schema_name) {
  if (!db || !schema_name) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  return ocaml_orm_map_err(c_orm_db2_set_current_schema(db->raw, schema_name));
}

/**
 * @brief Sets the IBM Db2 isolation level (`UR`, `CS`, `RS`, `RR`) on `db`.
 * @blocking
 * @param[in] db Active Db2 connection handle.
 * @param[in] iso Desired Db2 isolation level.
 * @return OCAML_ORM_OK on success, or error code.
 */
OCAML_ORM_EXPORT OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_db2_set_isolation(ocaml_orm_db_t *db, ocaml_orm_isolation_t iso) {
  c_orm_db2_isolation_t level;
  if (!db) {
    return OCAML_ORM_ERROR_NULL_POINTER;
  }
  if (!db->is_open) {
    return OCAML_ORM_ERROR_CLOSED_HANDLE;
  }
  switch (iso) {
  case OCAML_ORM_ISOLATION_UR:
    level = C_ORM_DB2_ISOLATION_UR;
    break;
  case OCAML_ORM_ISOLATION_CS:
    level = C_ORM_DB2_ISOLATION_CS;
    break;
  case OCAML_ORM_ISOLATION_RS:
    level = C_ORM_DB2_ISOLATION_RS;
    break;
  case OCAML_ORM_ISOLATION_RR:
    level = C_ORM_DB2_ISOLATION_RR;
    break;
  default:
    return OCAML_ORM_ERROR_VALIDATION;
  }
  return ocaml_orm_map_err(c_orm_db2_set_isolation(db->raw, level));
}
