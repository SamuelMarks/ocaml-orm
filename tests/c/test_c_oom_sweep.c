/**
 * @file test_c_oom_sweep.c
 * @module ocaml_orm_c_tests
 * @brief Deterministic OOM fault-injection sweep exercising every
 * allocation-bearing C89 facade entrypoint via
 * `ocaml_orm_test_set_fail_alloc_at` and verifying `OCAML_ORM_ERROR_MEMORY` +
 * zero leaked allocations.
 */

/* clang-format off */
#include "test_c_common.h"
/* clang-format on */

/** @brief Function pointer signature for a self-contained OOM workload. */
typedef ocaml_orm_error_t (*oom_workload_fn)(void);

/**
 * @brief Runs `fn` under `ocaml_orm_test_set_fail_alloc_at(step)` for
 * `step = 1 .. max_steps`, asserting zero leaked test allocations on every
 * simulated OOM exit path until `fn` succeeds.
 * @param[in] name Workload label for failure diagnostics.
 * @param[in] fn Self-contained workload cleaning up all handles it acquires.
 * @param[in] max_steps Maximum allocation steps to sweep.
 * @return 0 on success, 1 on leak or unexpected failure.
 */
static int run_oom_sweep(const char *name, oom_workload_fn fn,
                         int32_t max_steps) {
  int32_t step;
  int saw_oom = 0;
  int saw_ok = 0;

  for (step = 1; step <= max_steps; step++) {
    ocaml_orm_error_t rc;
    int32_t rem = 0;
    int64_t leaked = 0;

    T_OK(ocaml_orm_test_set_fail_alloc_at(step));
    rc = fn();
    T_OK(ocaml_orm_test_countdown_remaining(&rem));
    T_OK(ocaml_orm_test_reset_alloc(&leaked));
    if (leaked != 0) {
      fprintf(stderr, "[OOM LEAK] %s step=%d rc=%d leaked=%ld\n", name,
              (int)step, (int)rc, (long)leaked);
      return 1;
    }
    if (rc == OCAML_ORM_OK && rem > 0) {
      saw_ok = 1;
      break;
    }
    if (rc == OCAML_ORM_ERROR_MEMORY) {
      saw_oom = 1;
    }
  }
  if (!saw_oom || !saw_ok) {
    fprintf(stderr, "[OOM SWEEP INCOMPLETE] %s saw_oom=%d saw_ok=%d\n", name,
            saw_oom, saw_ok);
    return 1;
  }
  return 0;
}

/**
 * @brief Workload 1: DB connection, string escaping, cache, and identity map.
 * @return `OCAML_ORM_OK` or OOM error code.
 */
static ocaml_orm_error_t wl_db_and_session(void) {
  ocaml_orm_db_t *db = NULL;
  ocaml_orm_stmt_t *st1 = NULL;
  ocaml_orm_stmt_t *st2 = NULL;
  uint8_t *blob = NULL;
  size_t blen = 0u;
  int has_row = 0;
  static const uint8_t bdata[2] = {0xAAu, 0xBBu};
  char *esc = NULL;
  ocaml_orm_error_t rc = ocaml_orm_connect("memory://", &db);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_exec_raw(db, "CREATE TABLE t (s TEXT, b BLOB);");
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_escape_string(db, "a'b", &esc);
    (void)ocaml_orm_free_ptr(esc);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_enable_stmt_cache(db, 4u);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_session_enable_identity_map(db);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_stmt_prepare(db, "INSERT INTO t VALUES (?, ?);", &st1);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_stmt_bind_text(st1, 1, "hi", 2u);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_stmt_bind_blob(st1, 2, bdata, 2u);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_stmt_step(st1, &has_row);
  }
  (void)ocaml_orm_stmt_finalize(st1);
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_stmt_prepare_cached(db, "SELECT s, b FROM t;", &st2);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_stmt_step(st2, &has_row);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_stmt_col_blob(st2, 1, &blob, &blen);
    (void)ocaml_orm_free_ptr(blob);
  }
  (void)ocaml_orm_stmt_finalize(st2);
  (void)ocaml_orm_disconnect(db);
  return rc;
}

/**
 * @brief Workload 2: Connection pool init, acquire, release, and destroy.
 * @return `OCAML_ORM_OK` or OOM error code.
 */
static ocaml_orm_error_t wl_pool(void) {
  ocaml_orm_pool_t *pool = NULL;
  ocaml_orm_db_t *c = NULL;
  ocaml_orm_error_t rc = ocaml_orm_pool_create("memory://", 1, 2, 10, &pool);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_pool_acquire(pool, &c);
  if (rc == OCAML_ORM_OK) {
    (void)ocaml_orm_pool_release(pool, c);
    (void)ocaml_orm_disconnect(c);
  }
  (void)ocaml_orm_pool_destroy(pool);
  return rc;
}

/**
 * @brief Workload 3: Schema builder (>8 cols), relation, seal, row_buf, JSON,
 * and schema diff.
 * @return `OCAML_ORM_OK` or OOM error code.
 */
static ocaml_orm_error_t wl_schema_and_row_buf(void) {
  ocaml_orm_db_t *db = NULL;
  ocaml_orm_schema_t *t = NULL;
  ocaml_orm_schema_t *s = NULL;
  ocaml_orm_schema_t *cs = NULL;
  ocaml_orm_row_buf_t *rb = NULL;
  ocaml_orm_row_buf_t *found = NULL;
  ocaml_orm_row_buf_t *pbuf = NULL;
  ocaml_orm_row_buf_t *cbuf = NULL;
  ocaml_orm_iter_t *it = NULL;
  ocaml_orm_decimal_pod_t dec;
  char *ddl = NULL;
  char *up = NULL;
  char *down = NULL;
  char *json = NULL;
  size_t fetched = 0u;
  uint8_t *bout = NULL;
  size_t blen = 0u;
  int32_t idx = 0;
  int i;
  static const uint8_t b[2] = {1u, 2u};
  ocaml_orm_error_t rc = ocaml_orm_dec_from_str("9.25", &dec);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_connect("memory://", &db);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_schema_new("target_t", &t);
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_add_col(t, "id", OCAML_ORM_COL_INT32, 1, 0, 0, 0, 0,
                                  &idx);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_add_col(t, "pid", OCAML_ORM_COL_INT32, 0, 0, 0, 0, 0,
                                  &idx);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_seal(t);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_new("parent_t", &s);
  }
  for (i = 0; rc == OCAML_ORM_OK && i < 9; i++) {
    char cname[32];
    memcpy(cname, "col_long_identifier_", 20u);
    cname[20] = (char)('0' + i);
    cname[21] = '\0';
    rc = ocaml_orm_schema_add_col(
        s, cname, i == 0 ? OCAML_ORM_COL_INT32 : OCAML_ORM_COL_TEXT,
        i == 0 ? 1 : 0, 0, i == 0 ? 0 : 1, 0, 0, &idx);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_add_col(s, "nb", OCAML_ORM_COL_BOOL, 0, 0, 1, 0, 0,
                                  &idx);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_add_col(s, "bl", OCAML_ORM_COL_BLOB, 0, 0, 1, 0, 0,
                                  &idx);
  }
  for (i = 0; rc == OCAML_ORM_OK && i < 5; i++) {
    char rname[16];
    rname[0] = 'r';
    rname[1] = (char)('0' + i);
    rname[2] = '\0';
    rc = ocaml_orm_schema_add_relation(s, rname, OCAML_ORM_REL_ONE_TO_MANY, t,
                                       "col_long_identifier_0", "pid", "jt",
                                       "jl", "jf");
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_seal(s);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_diff_sql(t, s, OCAML_ORM_DIALECT_SQLITE, &up, &down);
    (void)ocaml_orm_free_ptr(up);
    (void)ocaml_orm_free_ptr(down);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_create_table(db, t, OCAML_ORM_DIALECT_SQLITE);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_create_table(db, s, OCAML_ORM_DIALECT_SQLITE);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_row_buf_new(s, 1u, &rb);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_row_buf_set_i32(rb, 0u, 0, 1);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_row_buf_set_text(rb, 0u, 1, "hello");
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_row_buf_set_bool(rb, 0u, 9, 1);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_row_buf_set_blob(rb, 0u, 10, b, 2u);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_row_buf_get_blob(rb, 0u, 10, &bout, &blen);
    (void)ocaml_orm_free_ptr(bout);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_insert(db, s, rb);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_update_partial(db, s, rb, "col_long_identifier_1");
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_find_by_i32(db, s, 1, &found);
    (void)ocaml_orm_row_buf_free(found);
    found = NULL;
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_find_for_update_i32(db, s, 1, &found);
    (void)ocaml_orm_row_buf_free(found);
    found = NULL;
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_find_all(db, s, &found);
    (void)ocaml_orm_row_buf_free(found);
    found = NULL;
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_find_with_relation_i32(db, s, 1, "r0", &pbuf, &cbuf);
    if (rc == OCAML_ORM_OK) {
      (void)ocaml_orm_row_buf_free(cbuf);
      cbuf = NULL;
      rc = ocaml_orm_schema_lazy_load_paginated(db, s, pbuf, "r0", 2u, 0u,
                                                &cbuf);
    }
    (void)ocaml_orm_row_buf_free(cbuf);
    (void)ocaml_orm_row_buf_free(pbuf);
    cbuf = NULL;
    pbuf = NULL;
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_iter_open(db, s, "SELECT * FROM parent_t", 1u, &it);
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_schema_iter_next(it, &found, &fetched);
      (void)ocaml_orm_row_buf_free(found);
      found = NULL;
    }
    (void)ocaml_orm_schema_iter_close(it);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_to_json(s, rb, 0u, &json);
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_schema_from_json(s, json, &found);
      (void)ocaml_orm_row_buf_free(found);
      found = NULL;
    }
    (void)ocaml_orm_free_ptr(json);
  }
  if (rc == OCAML_ORM_OK) {
    ocaml_orm_schema_t *str_s = NULL;
    ocaml_orm_schema_t *dec_s = NULL;
    rc = ocaml_orm_schema_new("str_pk_t", &str_s);
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_schema_add_col(str_s, "k", OCAML_ORM_COL_TEXT, 1, 0, 0, 0,
                                    0, &idx);
    }
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_schema_seal(str_s);
    }
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_schema_create_table(db, str_s, OCAML_ORM_DIALECT_SQLITE);
    }
    if (rc == OCAML_ORM_OK) {
      ocaml_orm_row_buf_t *srb = NULL;
      rc = ocaml_orm_row_buf_new(str_s, 1u, &srb);
      if (rc == OCAML_ORM_OK) {
        rc = ocaml_orm_row_buf_set_text(srb, 0u, 0, "A");
      }
      if (rc == OCAML_ORM_OK) {
        rc = ocaml_orm_schema_insert(db, str_s, srb);
      }
      if (rc == OCAML_ORM_OK) {
        rc = ocaml_orm_schema_find_by_str(db, str_s, "A", &found);
        (void)ocaml_orm_row_buf_free(found);
        found = NULL;
      }
      if (rc == OCAML_ORM_OK) {
        rc = ocaml_orm_schema_find_for_update_str(db, str_s, "A", &found);
        (void)ocaml_orm_row_buf_free(found);
        found = NULL;
      }
      (void)ocaml_orm_row_buf_free(srb);
    }
    (void)ocaml_orm_schema_free(str_s);

    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_schema_new("dec_pk_t", &dec_s);
      if (rc == OCAML_ORM_OK) {
        rc = ocaml_orm_schema_add_col(dec_s, "k", OCAML_ORM_COL_DECIMAL, 1, 0,
                                      0, 10, 2, &idx);
      }
      if (rc == OCAML_ORM_OK) {
        rc = ocaml_orm_schema_seal(dec_s);
      }
      if (rc == OCAML_ORM_OK) {
        rc = ocaml_orm_schema_create_table(db, dec_s, OCAML_ORM_DIALECT_SQLITE);
      }
      if (rc == OCAML_ORM_OK) {
        ocaml_orm_row_buf_t *drb = NULL;
        rc = ocaml_orm_row_buf_new(dec_s, 1u, &drb);
        if (rc == OCAML_ORM_OK) {
          rc = ocaml_orm_row_buf_set_decimal(drb, 0u, 0, &dec);
        }
        if (rc == OCAML_ORM_OK) {
          rc = ocaml_orm_schema_insert(db, dec_s, drb);
        }
        if (rc == OCAML_ORM_OK) {
          rc = ocaml_orm_schema_find_by_decimal(db, dec_s, &dec, &found);
          (void)ocaml_orm_row_buf_free(found);
          found = NULL;
        }
        (void)ocaml_orm_row_buf_free(drb);
      }
      (void)ocaml_orm_schema_free(dec_s);
    }
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_new("comp_t", &cs);
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_schema_add_col(
          cs, "k1_very_long_primary_key_column_identifier_alpha",
          OCAML_ORM_COL_TEXT, 1, 0, 0, 0, 0, &idx);
    }
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_schema_add_col(
          cs, "k2_very_long_primary_key_column_identifier_bravo",
          OCAML_ORM_COL_DECIMAL, 1, 0, 0, 10, 2, &idx);
    }
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_schema_seal(cs);
    }
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_schema_emit_create_table_sql(cs, OCAML_ORM_DIALECT_SQLITE,
                                                  &ddl);
      (void)ocaml_orm_free_ptr(ddl);
    }
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_schema_create_table(db, cs, OCAML_ORM_DIALECT_SQLITE);
    }
    if (rc == OCAML_ORM_OK) {
      ocaml_orm_row_buf_t *crb = NULL;
      rc = ocaml_orm_row_buf_new(cs, 1u, &crb);
      if (rc == OCAML_ORM_OK) {
        rc = ocaml_orm_row_buf_set_text(crb, 0u, 0, "A");
      }
      if (rc == OCAML_ORM_OK) {
        rc = ocaml_orm_row_buf_set_decimal(crb, 0u, 1, &dec);
      }
      if (rc == OCAML_ORM_OK) {
        rc = ocaml_orm_schema_insert(db, cs, crb);
      }
      if (rc == OCAML_ORM_OK) {
        rc = ocaml_orm_schema_find_by_composite(db, cs, crb, &found);
        (void)ocaml_orm_row_buf_free(found);
        found = NULL;
      }
      (void)ocaml_orm_row_buf_free(crb);
    }
    (void)ocaml_orm_schema_free(cs);
  }
  (void)ocaml_orm_row_buf_free(rb);
  (void)ocaml_orm_schema_free(s);
  (void)ocaml_orm_schema_free(t);
  (void)ocaml_orm_disconnect(db);
  return rc;
}

/**
 * @brief Workload 4: AST construction, projections, locking, and SQL rendering.
 * @return `OCAML_ORM_OK` or OOM error code.
 */
static ocaml_orm_error_t wl_ast(void) {
  ocaml_orm_db_t *db = NULL;
  ocaml_orm_schema_t *s = NULL;
  ocaml_orm_ast_t *q = NULL;
  ocaml_orm_ast_t *sub = NULL;
  ocaml_orm_ast_t *ins = NULL;
  ocaml_orm_ast_t *upd = NULL;
  ocaml_orm_ast_t *del = NULL;
  ocaml_orm_ast_t *ups = NULL;
  ocaml_orm_rs_t *rs = NULL;
  ocaml_orm_decimal_pod_t dec;
  int32_t idx = 0;
  char *sql = NULL;
  char big4090[4091];
  char big4090q[4091];
  char alias300[301];
  ocaml_orm_error_t rc = ocaml_orm_dec_from_str("10.5", &dec);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  memset(big4090, 'x', 4090u);
  big4090[4090] = '\0';
  memset(big4090q, 'x', 4090u);
  big4090q[0] = '\'';
  big4090q[4090] = '\0';
  memset(alias300, 'a', 300u);
  alias300[300] = '\0';

  rc = ocaml_orm_connect("memory://", &db);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_schema_new("u_t", &s);
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_add_col(s, "id", OCAML_ORM_COL_INT32, 1, 0, 0, 0, 0,
                                  &idx);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_seal(s);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_schema_create_table(db, s, OCAML_ORM_DIALECT_SQLITE);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_new_insert("u_t", &ins);
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_ast_assign(ins, "id", "1", 0);
    }
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_ast_exec(db, ins, &rs);
      (void)ocaml_orm_rs_free(rs);
      rs = NULL;
    }
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_new_update("u_t", &upd);
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_ast_assign(upd, big4090, big4090q, 1);
    }
    if (rc == OCAML_ORM_OK) {
      void *pad = NULL;
      (void)c_orm_arena_alloc(upd->q->arena, 4088u, &pad);
      rc = ocaml_orm_ast_assign_decimal(upd, "id", &dec);
    }
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_new_delete("u_t", &del);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_new_upsert(s, &ups);
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_ast_to_sql(ups, OCAML_ORM_DIALECT_POSTGRES, &sql);
      (void)ocaml_orm_free_ptr(sql);
      sql = NULL;
    }
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_new_select("u_t", "", &sub);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_new_select(big4090, big4090, &q);
  }
  if (rc == OCAML_ORM_OK) {
    (void)ocaml_orm_ast_free(q);
    q = NULL;
    rc = ocaml_orm_ast_new_select("u_t", "u", &q);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_add_column(q, "u.id");
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_add_func_col(q, "COUNT", alias300, alias300);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_add_cast_col(q, alias300, alias300, alias300);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_add_window_col(q, "ROW_NUMBER()", alias300, alias300,
                                      alias300);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_add_window_col(q, "RANK()", "", "u.id", "rk");
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_add_join(q, "INNER", "u_t", big4090, big4090);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_where_cmp(q, 0, big4090, "=", big4090q, 1);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_where_cmp_decimal(q, 0, big4090, ">=", &dec);
  }
  if (rc == OCAML_ORM_OK) {
    void *pad = NULL;
    (void)c_orm_arena_alloc(q->q->arena, 4096u, &pad);
    rc = ocaml_orm_ast_where_between_i64(q, 0, big4090, 0, 10);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_where_is_null(q, 0, big4090, 1);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_where_in_csv(q, 0, big4090, big4090);
  }
  if (rc == OCAML_ORM_OK) {
    void *pad = NULL;
    (void)c_orm_arena_alloc(q->q->arena, 4096u, &pad);
    rc = ocaml_orm_ast_where_exists(q, 0, sub, 0);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_where_raw(q, 1, big4090);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_add_group_by(q, big4090);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_set_having(q, big4090);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_set_limit_offset(q, 5, 1);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_add_cte(q, big4090, sub);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_add_union(q, sub, 1);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_set_for_update(q, 0);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_ast_to_sql(q, OCAML_ORM_DIALECT_POSTGRES, &sql);
    (void)ocaml_orm_free_ptr(sql);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_query_abstract(db, "SELECT id FROM u_t;", &rs);
    (void)ocaml_orm_rs_free(rs);
    rs = NULL;
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_rs_from_json("{\"id\":1,\"b\":\"hi\"}", &rs);
    if (rc == OCAML_ORM_OK) {
      uint8_t *bb = NULL;
      size_t bn = 0u;
      rs->arr.items[0].kvs[1].value.type = CDD_C_VARIANT_TYPE_BLOB;
      rs->arr.items[0].kvs[1].value.value.b_val.size = 2u;
      rc = ocaml_orm_rs_get_blob(rs, 0u, 1u, &bb, &bn);
      (void)ocaml_orm_free_ptr(bb);
      rs->arr.items[0].kvs[1].value.type = CDD_C_VARIANT_TYPE_STRING;
    }
    (void)ocaml_orm_rs_free(rs);
  }
  (void)ocaml_orm_ast_free(q);
  (void)ocaml_orm_ast_free(sub);
  (void)ocaml_orm_ast_free(ups);
  (void)ocaml_orm_ast_free(del);
  (void)ocaml_orm_ast_free(upd);
  (void)ocaml_orm_ast_free(ins);
  (void)ocaml_orm_schema_free(s);
  (void)ocaml_orm_disconnect(db);
  return rc;
}

/**
 * @brief Workload 5: Mainframe decimal, COMP-3, Zoned, EBCDIC, UTF-16, and
 * Copybook parse/pack/unpack.
 * @return `OCAML_ORM_OK` or OOM error code.
 */
static ocaml_orm_error_t wl_mainframe(void) {
  ocaml_orm_decimal_pod_t d;
  ocaml_orm_copybook_t *cpy = NULL;
  char *s = NULL;
  uint8_t *buf = NULL;
  size_t len = 0u;
  ocaml_orm_error_t rc = ocaml_orm_dec_from_str("42.50", &d);
  if (rc != OCAML_ORM_OK) {
    return rc;
  }
  rc = ocaml_orm_dec_to_str(&d, &s);
  (void)ocaml_orm_free_ptr(s);
  s = NULL;
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_dec_to_comp3(&d, 4, 2, 1, &buf, &len);
    (void)ocaml_orm_free_ptr(buf);
    buf = NULL;
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_dec_to_zoned(&d, 4, 2, 1, 0, 0, 1, &buf, &len);
    (void)ocaml_orm_free_ptr(buf);
    buf = NULL;
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_i64_to_comp(7, 4u, 1, &buf, &len);
    (void)ocaml_orm_free_ptr(buf);
    buf = NULL;
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_utf8_to_ebcdic(OCAML_ORM_CP_IBM037, "AB", 2u, &buf, &len);
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_ebcdic_to_utf8(OCAML_ORM_CP_IBM037, buf, len, &s);
      (void)ocaml_orm_free_ptr(s);
      s = NULL;
    }
    (void)ocaml_orm_free_ptr(buf);
    buf = NULL;
  }
  if (rc == OCAML_ORM_OK) {
    rc =
        ocaml_orm_format_alpha("AB", 4u, OCAML_ORM_CP_IBM037, 0, 0, &buf, &len);
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_extract_alpha(buf, 4u, OCAML_ORM_CP_IBM037, 1, &s);
      (void)ocaml_orm_free_ptr(s);
      s = NULL;
    }
    (void)ocaml_orm_free_ptr(buf);
    buf = NULL;
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_utf8_to_utf16("AB", 2u, 1, &buf, &len);
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_utf16_to_utf8(buf, len, 1, &s);
      (void)ocaml_orm_free_ptr(s);
      s = NULL;
    }
    (void)ocaml_orm_free_ptr(buf);
    buf = NULL;
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_cpy_parse_str(
        "01 R.\n   05 ID PIC 9(4) COMP.\n   05 NM PIC X(4).\n",
        OCAML_ORM_CPY_FREE, &cpy);
  }
  if (rc == OCAML_ORM_OK) {
    ocaml_orm_db_t *db = NULL;
    uint8_t *w2 = NULL;
    size_t l2 = 0u;
    rc = ocaml_orm_cpy_pack_wire(cpy, "{\"id\":1,\"nm\":\"XY\"}",
                                 OCAML_ORM_CP_IBM037, 1, &buf, &len);
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_cpy_unpack_wire(cpy, buf, len, OCAML_ORM_CP_IBM037, 1, &s);
      (void)ocaml_orm_free_ptr(s);
    }
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_connect("memory://", &db);
    }
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_cpy_crud_create_table(db, cpy, OCAML_ORM_DIALECT_SQLITE);
    }
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_cpy_crud_insert(db, cpy, buf, len, OCAML_ORM_CP_IBM037, 1);
    }
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_cpy_crud_find_i32(db, cpy, 1, OCAML_ORM_CP_IBM037, 1, &w2,
                                       &l2);
      (void)ocaml_orm_free_ptr(w2);
    }
    (void)ocaml_orm_disconnect(db);
    (void)ocaml_orm_free_ptr(buf);
  }
  (void)ocaml_orm_cpy_free(cpy);
  return rc;
}

/**
 * @brief Workload 6: DDL JSON parser, shard manager, and UUID v4.
 * @return `OCAML_ORM_OK` or OOM error code.
 */
static ocaml_orm_error_t wl_ddl_shard_uuid(void) {
  ocaml_orm_db_t *db = NULL;
  ocaml_orm_migration_t *mig = NULL;
  ocaml_orm_rs_t *rs = NULL;
  char *json = NULL;
  char *uuid = NULL;
  char *ver = NULL;
  int32_t cnt = 0;
  int valid = 0;
  ocaml_orm_shard_t *sh = NULL;
  ocaml_orm_error_t rc = ocaml_orm_sql_parse_ddl_json(
      "CREATE TABLE "
      "\"table_alpha_with_a_seventy_character_identifier_for_sb_realloc_test\" "
      "(id_primary_key_column_alpha_seventy_characters_long INT PRIMARY KEY, "
      "s_varchar_column_bravo_seventy_characters_long VARCHAR(8) NOT NULL);\n"
      "CREATE TABLE "
      "\"table_bravo_with_a_seventy_character_identifier_for_sb_realloc_test\" "
      "(id INT, tid INT REFERENCES t(id), PRIMARY KEY (id));",
      &json);
  (void)ocaml_orm_free_ptr(json);
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_connect("memory://", &db);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_exec_raw(
        db, "CREATE TABLE sh_x (v INT); INSERT INTO sh_x VALUES (1),(2),(3),"
            "(4),(5),(6),(7),(8),(9);");
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_inspect_table(db, "sh_x", &rs);
    (void)ocaml_orm_rs_free(rs);
    rs = NULL;
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_mig_init(db, "oom_mig_dir", &mig);
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_mig_up(mig, 1, &cnt);
    }
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_mig_up(mig, 0, &cnt);
    }
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_mig_verify(mig, &valid);
    }
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_mig_version(mig, &ver, &cnt);
      (void)ocaml_orm_free_ptr(ver);
    }
    (void)ocaml_orm_mig_free(mig);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_shard_create(2u, &sh);
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_shard_add_node(sh, 0u, db);
    }
    if (rc == OCAML_ORM_OK) {
      rc = ocaml_orm_shard_scatter_gather_sql(sh, "SELECT v FROM sh_x;", &rs);
      (void)ocaml_orm_rs_free(rs);
    }
    (void)ocaml_orm_shard_free(sh);
  }
  if (rc == OCAML_ORM_OK) {
    rc = ocaml_orm_uuid_v4(&uuid);
    (void)ocaml_orm_free_ptr(uuid);
  }
  (void)ocaml_orm_disconnect(db);
  return rc;
}

/**
 * @brief Main test runner for `test_c_oom_sweep`.
 * @return 0 on pass, non-zero on failure.
 */
int main(void) {
  FILE *fp;
  (void)test_mkdir_clean("oom_mig_dir");
  fp = fopen("oom_mig_dir/2026010101_init.up.sql", "wb");
  if (fp) {
    (void)fwrite("CREATE TABLE oom_m (id INT);", 1u, 28u, fp);
    fclose(fp);
  }
  if (run_oom_sweep("db_and_session", wl_db_and_session, 128) != 0) {
    return 1;
  }
  if (run_oom_sweep("pool", wl_pool, 64) != 0) {
    return 1;
  }
  if (run_oom_sweep("schema_and_row_buf", wl_schema_and_row_buf, 2048) != 0) {
    return 1;
  }
  if (run_oom_sweep("ast", wl_ast, 1024) != 0) {
    return 1;
  }
  if (run_oom_sweep("mainframe", wl_mainframe, 1024) != 0) {
    return 1;
  }
  if (run_oom_sweep("ddl_shard_uuid", wl_ddl_shard_uuid, 1024) != 0) {
    return 1;
  }
  (void)test_rmdir_rf("oom_mig_dir");
  printf("[PASS] test_c_oom_sweep\n");
  return 0;
}
