/**
 * @file ocaml_orm_internal.h
 * @module ocaml_orm_internal
 * @brief Internal C89 concrete handle structures, allocator wrappers, and
 * conversion helpers shared across `src/c/ocaml_orm_*.c`.
 */

#ifndef OCAML_ORM_INTERNAL_H
#define OCAML_ORM_INTERNAL_H

/* clang-format off */
#include "ocaml_orm_ffi.h"
#include "c_orm_meta.h"
#include "c_orm_db.h"
#include "c_orm_api.h"
#include "c_orm_ast.h"
#include "c_orm_decimal.h"
#include "c_orm_ebcdic.h"
#include "c_orm_copybook.h"
#include "c_orm_migrations.h"
#include "c_orm_c_to_sql.h"
#include "c_orm_sql.h"
#include "c_orm_uuid.h"
#include "c_orm_odbc.h"
#include "c_orm_db2.h"
#include "abstract_struct.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/** @brief Concrete database connection wrapper tracking open/pooled state. */
struct ocaml_orm_db {
  c_orm_db_t *raw;            /**< Underlying `c_orm_db_t` pointer */
  c_orm_identity_map_t *imap; /**< Optional session identity map */
  char tz_name_buf[64];       /**< Owned copy of session IANA timezone string */
  int is_open;                /**< Non-zero while open */
  int is_pooled; /**< Non-zero if borrowed from a connection pool */
};

/** @brief Concrete connection pool wrapper. */
struct ocaml_orm_pool {
  c_orm_pool_t *raw; /**< Underlying `c_orm_pool_t` pointer */
  int32_t max_conns; /**< Configured maximum connections */
  int is_open;       /**< Non-zero while live */
};

/** @brief Concrete prepared/cached statement wrapper. */
struct ocaml_orm_stmt {
  c_orm_db_t *db_raw; /**< Parent `c_orm_db_t` pointer */
  c_orm_query_t *raw; /**< Underlying `c_orm_query_t` statement */
  int is_cached;      /**< Non-zero if obtained via `c_orm_prepare_cached` */
  int is_open;        /**< Non-zero while live */
};

/** @brief Mutable relation entry owned by an `ocaml_orm_schema_t`. */
struct ocaml_orm_rel_owned {
  char *rel_name;                   /**< Owned relation field name */
  char *target_table;               /**< Owned target table name */
  char *local_col;                  /**< Owned local key column name */
  char *foreign_col;                /**< Owned foreign key column name */
  char *through_table;              /**< Owned join table name or NULL */
  char *join_local_col;             /**< Owned join local column or NULL */
  char *join_foreign_col;           /**< Owned join foreign column or NULL */
  ocaml_orm_rel_kind_t kind;        /**< Relation cardinality */
  const ocaml_orm_schema_t *target; /**< Borrowed sealed target schema */
};

/** @brief Concrete dynamic ORM table schema and synthesized `c-orm` metadata.
 */
struct ocaml_orm_schema {
  char *table_name;                      /**< Owned SQL table name */
  char **col_names;                      /**< Owned column name strings */
  ocaml_orm_col_type_t *col_kinds;       /**< Logical scalar column types */
  int *col_auto_inc;                     /**< Per-column auto-increment flags */
  c_orm_column_meta_t *cols;             /**< `c-orm` column metadata array */
  size_t num_cols;                       /**< Number of columns */
  size_t cap_cols;                       /**< Allocated column capacity */
  struct ocaml_orm_rel_owned *rel_owned; /**< Owned relation string storage */
  c_orm_relation_meta_t *rels;           /**< `c-orm` relation metadata array */
  size_t num_rels;                       /**< Number of relations */
  size_t cap_rels;                       /**< Allocated relation capacity */
  int32_t version_col_idx; /**< Optimistic lock col index (`-1` if none) */
  char *q_select_all;      /**< Synthesized `SELECT ...` */
  char *q_select_pk;       /**< Synthesized `SELECT ... WHERE pk = ?` */
  char *q_select_pk_upd;   /**< Synthesized `SELECT ... FOR UPDATE` */
  char *q_insert;          /**< Synthesized `INSERT INTO ...` */
  char *q_update;          /**< Synthesized `UPDATE ...` */
  char *q_delete_pk;       /**< Synthesized `DELETE FROM ...` */
  c_orm_table_meta_t meta; /**< Live `c_orm_table_meta_t` descriptor */
  int is_sealed;           /**< Non-zero after `ocaml_orm_schema_seal` */
};

/** @brief Concrete contiguous row buffer for 0..N records of `schema`. */
struct ocaml_orm_row_buf {
  const ocaml_orm_schema_t *schema; /**< Associated sealed schema */
  uint8_t *data;       /**< Contiguous `capacity * struct_size` bytes */
  uint8_t *null_flags; /**< Per `(row, col)` explicit null flags */
  size_t count;        /**< Active row count (`0 .. capacity`) */
  size_t capacity;     /**< Allocated row slot count (`>= 1`) */
};

/** @brief Concrete streaming chunked batch iterator wrapper. */
struct ocaml_orm_iter {
  const ocaml_orm_schema_t *schema; /**< Associated sealed schema */
  struct c_orm_iterator *raw;       /**< Underlying `c_orm_iterator` pointer */
  char *sql_owned;                  /**< Owned custom SQL string or NULL */
  size_t chunk_size;                /**< Configured chunk capacity */
  int is_open;                      /**< Non-zero while open */
};

/** @brief Concrete dynamic schema-less result-set wrapper. */
struct ocaml_orm_rs {
  cdd_c_abstract_struct_array_t
      arr;     /**< Underlying `c-orm` abstract row array */
  int is_open; /**< Non-zero while valid */
};

/** @brief Arena-allocated linked list node tracking owned cloned child ASTs. */
struct ocaml_orm_ast_child {
  c_orm_ast_query_t *q; /**< Owned cloned child `c_orm_ast_query_t` */
  struct ocaml_orm_ast_child *next; /**< Next owned child AST node */
};

/** @brief Concrete fluent AST query wrapper. */
struct ocaml_orm_ast {
  c_orm_ast_query_t *q; /**< Underlying `c-orm` AST query builder */
  struct ocaml_orm_ast_child
      *children_head; /**< Head of arena-allocated owned child AST list */
  const ocaml_orm_schema_t
      *upsert_schema; /**< Non-NULL when AST is an upsert */
  char *proj_buf;     /**< Owned comma-separated SELECT projection */
  int is_open;        /**< Non-zero while live */
};

/** @brief Concrete parsed COBOL Copybook + synthesized ORM schema wrapper. */
struct ocaml_orm_copybook {
  c_orm_cobol_record_t *rec;         /**< Parsed `c-orm` COBOL record AST */
  ocaml_orm_schema_t *synth_schema;  /**< Synthesized ORM schema for SQL CRUD */
  ocaml_orm_col_info_t *leaf_fields; /**< Flattened elementary field table */
  size_t num_leaf_fields;            /**< Count of elementary leaf fields */
  int is_open;                       /**< Non-zero while live */
};

/** @brief Concrete migration runner wrapper. */
struct ocaml_orm_migration {
  c_orm_db_t *db_raw; /**< Borrowed `c_orm_db_t` connection */
  char *dir_path;     /**< Owned migration directory path */
  int is_open;        /**< Non-zero while live */
};

/** @brief Concrete shard manager wrapper retaining node handles for SQL
 * scatter. */
struct ocaml_orm_shard {
  c_orm_shard_manager_t *raw; /**< Underlying `c_orm_shard_manager_t` */
  c_orm_db_t **nodes;         /**< Borrowed per-shard `c_orm_db_t` array */
  size_t num_shards;          /**< Configured shard count */
  int is_open;                /**< Non-zero while live */
};

/**
 * @brief Allocates `size` bytes via `c_orm_system_malloc`.
 * @param[in] size Byte count (`>= 1`).
 * @param[out] out_ptr Receives allocated pointer.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_MEMORY`.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_alloc(size_t size,
                                                       void **out_ptr);

/**
 * @brief Zero-allocates `nmemb * size` bytes via `c_orm_system_calloc`.
 * @param[in] nmemb Element count.
 * @param[in] size Element byte size.
 * @param[out] out_ptr Receives zeroed pointer.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_MEMORY`.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_calloc(size_t nmemb,
                                                        size_t size,
                                                        void **out_ptr);

/**
 * @brief Reallocates `ptr` to `size` bytes via `c_orm_system_realloc`.
 * @param[in] ptr Existing allocation or NULL.
 * @param[in] size New byte size.
 * @param[out] out_ptr Receives reallocated pointer.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_MEMORY`.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_realloc(void *ptr, size_t size,
                                                         void **out_ptr);

/**
 * @brief Frees a pointer previously allocated via `ocaml_orm_alloc` / `c-orm`.
 * @param[in] ptr Heap pointer or NULL.
 * @return OCAML_ORM_OK.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_free_ptr(void *ptr);

/**
 * @brief Duplicates a NUL-terminated C string via `ocaml_orm_alloc`.
 * @param[in] s Source string (treated as `""` if NULL).
 * @param[out] out_dup Receives heap-allocated copy.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_MEMORY`.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_strdup(const char *s,
                                                        char **out_dup);

/**
 * @brief Converts a `c_orm_error_t` directly to `ocaml_orm_error_t`.
 * @param[in] rc `c-orm` error code.
 * @return Mapped `ocaml_orm_error_t`.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_map_err(c_orm_error_t rc);

/**
 * @brief Converts a POD `ocaml_orm_decimal_pod_t` into `c_orm_decimal_t`.
 * @param[in] pod Source POD decimal.
 * @param[out] out_dec Destination `c-orm` decimal.
 * @return OCAML_ORM_OK on success, or validation/overflow error.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_pod_to_c_dec(
    const ocaml_orm_decimal_pod_t *pod, c_orm_decimal_t *out_dec);

/**
 * @brief Converts a `c_orm_decimal_t` into POD `ocaml_orm_decimal_pod_t`.
 * @param[in] dec Source `c-orm` decimal.
 * @param[out] out_pod Destination POD decimal.
 * @return OCAML_ORM_OK on success, or overflow error.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t ocaml_orm_c_dec_to_pod(
    const c_orm_decimal_t *dec, ocaml_orm_decimal_pod_t *out_pod);

/**
 * @brief Maps `ocaml_orm_dialect_t` to `c_orm_dialect_t`.
 * @param[in] d Facade dialect enum.
 * @param[out] out_d Receives `c_orm_dialect_t`.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_VALIDATION`.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_to_c_dialect(ocaml_orm_dialect_t d, c_orm_dialect_t *out_d);

/**
 * @brief Maps `ocaml_orm_dialect_t` to `c_to_sql_dialect_t`.
 * @param[in] d Facade dialect enum.
 * @param[out] out_d Receives `c_to_sql_dialect_t`.
 * @return OCAML_ORM_OK on success, or `OCAML_ORM_ERROR_VALIDATION`.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_to_ddl_dialect(ocaml_orm_dialect_t d, c_to_sql_dialect_t *out_d);

/**
 * @brief Queries remaining fault-injection countdown steps (`0` if fault
 * fired).
 * @param[out] out_rem Receives remaining `g_fail_alloc_countdown`.
 * @return OCAML_ORM_OK.
 */
OCAML_ORM_NO_DISCARD ocaml_orm_error_t
ocaml_orm_test_countdown_remaining(int32_t *out_rem);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* OCAML_ORM_INTERNAL_H */
