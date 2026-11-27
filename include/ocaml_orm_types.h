/**
 * @file ocaml_orm_types.h
 * @module ocaml_orm_types
 * @brief Distinct opaque handle forward declarations, enumerations, and POD
 * value structures for the ocaml-orm C89 FFI facade.
 */

#ifndef OCAML_ORM_TYPES_H
#define OCAML_ORM_TYPES_H

/* clang-format off */
#include <stddef.h>
#if defined(_MSC_VER) && _MSC_VER < 1600
typedef signed __int8 int8_t;
typedef signed __int16 int16_t;
typedef signed __int32 int32_t;
typedef signed __int64 int64_t;
typedef unsigned __int8 uint8_t;
typedef unsigned __int16 uint16_t;
typedef unsigned __int32 uint32_t;
typedef unsigned __int64 uint64_t;
#else
#include <stdint.h>
#endif
#include "ocaml_orm_export.h"
#include "ocaml_orm_error.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/** @brief Marker byte alias mapped to zero-copy OCaml `Bigarray.Array1`. */
typedef uint8_t ocaml_orm_bigbytes_t;

/** @brief Opaque database connection handle. */
struct ocaml_orm_db;
/** @brief Typedef for opaque database connection handle. */
typedef struct ocaml_orm_db ocaml_orm_db_t;

/** @brief Opaque thread- and Domain-safe connection pool handle. */
struct ocaml_orm_pool;
/** @brief Typedef for opaque connection pool handle. */
typedef struct ocaml_orm_pool ocaml_orm_pool_t;

/** @brief Opaque prepared or cached SQL statement handle. */
struct ocaml_orm_stmt;
/** @brief Typedef for opaque SQL statement handle. */
typedef struct ocaml_orm_stmt ocaml_orm_stmt_t;

/** @brief Opaque streaming chunked batch iterator handle. */
struct ocaml_orm_iter;
/** @brief Typedef for opaque batch iterator handle. */
typedef struct ocaml_orm_iter ocaml_orm_iter_t;

/** @brief Opaque arena-backed fluent SQL AST query handle. */
struct ocaml_orm_ast;
/** @brief Typedef for opaque SQL AST handle. */
typedef struct ocaml_orm_ast ocaml_orm_ast_t;

/** @brief Opaque dynamic schema-less result-set handle. */
struct ocaml_orm_rs;
/** @brief Typedef for opaque dynamic result-set handle. */
typedef struct ocaml_orm_rs ocaml_orm_rs_t;

/** @brief Opaque dynamic ORM table and relation metadata handle. */
struct ocaml_orm_schema;
/** @brief Typedef for opaque ORM schema handle. */
typedef struct ocaml_orm_schema ocaml_orm_schema_t;

/** @brief Opaque contiguous row buffer handle for single and batch CRUD. */
struct ocaml_orm_row_buf;
/** @brief Typedef for opaque row buffer handle. */
typedef struct ocaml_orm_row_buf ocaml_orm_row_buf_t;

/** @brief Opaque parsed COBOL Copybook (`.cpy` / `DCLGEN`) handle. */
struct ocaml_orm_copybook;
/** @brief Typedef for opaque COBOL Copybook handle. */
typedef struct ocaml_orm_copybook ocaml_orm_copybook_t;

/** @brief Opaque schema migration runner handle. */
struct ocaml_orm_migration;
/** @brief Typedef for opaque migration runner handle. */
typedef struct ocaml_orm_migration ocaml_orm_migration_t;

/** @brief Opaque hash-routed database shard manager handle. */
struct ocaml_orm_shard;
/** @brief Typedef for opaque shard manager handle. */
typedef struct ocaml_orm_shard ocaml_orm_shard_t;

/**
 * @brief Supported SQL dialect identifiers for DDL and AST rendering.
 */
typedef enum ocaml_orm_dialect {
  /** SQLite (`?` placeholders) */
  OCAML_ORM_DIALECT_SQLITE = 0,
  /** PostgreSQL (`$N` placeholders, `RETURNING`) */
  OCAML_ORM_DIALECT_POSTGRES = 1,
  /** MySQL / MariaDB (`ON DUPLICATE KEY`) */
  OCAML_ORM_DIALECT_MYSQL = 2,
  /** IBM Db2 LUW / z/OS / i (`MERGE`, `FINAL TABLE`) */
  OCAML_ORM_DIALECT_DB2 = 3,
  /** Generic ANSI/ISO ODBC 3.52 */
  OCAML_ORM_DIALECT_ODBC = 4,
  /** In-memory test driver (`memory://`) */
  OCAML_ORM_DIALECT_MEMORY = 5
} ocaml_orm_dialect_t;

/**
 * @brief Column and dynamic variant scalar type discriminators.
 */
typedef enum ocaml_orm_col_type {
  /** SQL `NULL` value */
  OCAML_ORM_COL_NULL = 0,
  /** Boolean (`BOOLEAN`) */
  OCAML_ORM_COL_BOOL = 1,
  /** Signed 32-bit integer (`INTEGER`) */
  OCAML_ORM_COL_INT32 = 2,
  /** Signed 64-bit integer (`BIGINT`) */
  OCAML_ORM_COL_INT64 = 3,
  /** IEEE-754 double (`DOUBLE PRECISION`) */
  OCAML_ORM_COL_FLOAT64 = 4,
  /** UTF-8 text (`VARCHAR` / `TEXT`) */
  OCAML_ORM_COL_TEXT = 5,
  /** Binary byte buffer (`BLOB` / `BYTEA`) */
  OCAML_ORM_COL_BLOB = 6,
  /** Exact 38-digit fixed-point (`DECIMAL(p, s)`) */
  OCAML_ORM_COL_DECIMAL = 7
} ocaml_orm_col_type_t;

/**
 * @brief ORM relationship cardinality discriminators.
 */
typedef enum ocaml_orm_rel_kind {
  /** 1:1 child relation */
  OCAML_ORM_REL_ONE_TO_ONE = 0,
  /** N:1 parent foreign-key relation */
  OCAML_ORM_REL_BELONGS_TO = 1,
  /** 1:N collection relation */
  OCAML_ORM_REL_ONE_TO_MANY = 2,
  /** M:N join-table relation */
  OCAML_ORM_REL_MANY_TO_MANY = 3,
  /** 1:N through intermediate table */
  OCAML_ORM_REL_HAS_MANY_THROUGH = 4
} ocaml_orm_rel_kind_t;

/**
 * @brief Fixed-point decimal rounding modes.
 */
typedef enum ocaml_orm_round_mode {
  /** Truncate toward zero (COBOL default) */
  OCAML_ORM_ROUND_TRUNCATE = 0,
  /** Round half away from zero (`ROUNDED`) */
  OCAML_ORM_ROUND_HALF_UP = 1,
  /** Banker's round half to even */
  OCAML_ORM_ROUND_HALF_EVEN = 2,
  /** Fail with `OCAML_ORM_ERROR_DECIMAL_INEXACT` */
  OCAML_ORM_ROUND_ERROR_IF_INEXACT = 3
} ocaml_orm_round_mode_t;

/**
 * @brief Mainframe single-byte EBCDIC and ASCII/UTF-8 character codepages.
 */
typedef enum ocaml_orm_codepage {
  /** UTF-8 (CCSID 1208) */
  OCAML_ORM_CP_UTF8 = 0,
  /** 7-bit ASCII / Latin-1 (CCSID 367/819) */
  OCAML_ORM_CP_ASCII = 1,
  /** US/Canada z/OS MVS & Db2 EBCDIC (CCSID 37) */
  OCAML_ORM_CP_IBM037 = 2,
  /** z/OS USS C/COBOL EBCDIC (CCSID 1047) */
  OCAML_ORM_CP_IBM1047 = 3,
  /** International EBCDIC (CCSID 500) */
  OCAML_ORM_CP_IBM500 = 4,
  /** US/Canada EBCDIC + Euro (CCSID 1140) */
  OCAML_ORM_CP_IBM1140 = 5
} ocaml_orm_codepage_t;

/**
 * @brief COBOL Copybook source column layout modes.
 */
typedef enum ocaml_orm_cpy_format {
  /** Auto-detect fixed vs free format */
  OCAML_ORM_CPY_AUTO = 0,
  /** Traditional 80-column fixed format */
  OCAML_ORM_CPY_FIXED = 1,
  /** Modern free format */
  OCAML_ORM_CPY_FREE = 2
} ocaml_orm_cpy_format_t;

/**
 * @brief IBM Db2 and ODBC transaction isolation levels.
 */
typedef enum ocaml_orm_isolation {
  /** Uncommitted Read (`WITH UR`) */
  OCAML_ORM_ISOLATION_UR = 0,
  /** Cursor Stability / Read Committed (`WITH CS`) */
  OCAML_ORM_ISOLATION_CS = 1,
  /** Read Stability / Repeatable Read (`WITH RS`) */
  OCAML_ORM_ISOLATION_RS = 2,
  /** Repeatable Read / Serializable (`WITH RR`) */
  OCAML_ORM_ISOLATION_RR = 3
} ocaml_orm_isolation_t;

/**
 * @brief POD 128-bit fixed-point decimal representation (up to 38 base-10
 * digits).
 */
struct ocaml_orm_decimal_pod {
  /** Little-endian 128-bit unsigned unscaled mantissa */
  uint32_t limbs[4];
  /** Fractional base-10 digits after radix point (0..38) */
  int32_t scale;
  /** 0 for non-negative, 1 for negative */
  int32_t sign;
  /** Non-zero if NaN sentinel (rejected by SQL/COBOL) */
  int32_t is_nan;
};
/** @brief Typedef for POD 38-digit decimal value. */
typedef struct ocaml_orm_decimal_pod ocaml_orm_decimal_pod_t;

/**
 * @brief POD connection pool telemetry snapshot.
 */
struct ocaml_orm_pool_stats {
  /** Currently checked-out connections */
  uint32_t active_conns;
  /** Currently idle pooled connections */
  uint32_t idle_conns;
  /** Configured maximum connection capacity */
  uint32_t max_conns;
  /** Observed wait time in milliseconds */
  int64_t total_wait_ms;
  /** Total slow queries logged */
  int64_t slow_query_count;
};
/** @brief Typedef for POD connection pool telemetry stats. */
typedef struct ocaml_orm_pool_stats ocaml_orm_pool_stats_t;

/**
 * @brief POD summary descriptor for a parsed COBOL Copybook `01` record.
 */
struct ocaml_orm_cpy_info {
  /** COBOL `01` record identifier */
  char record_name[128];
  /** Derived or `DCLGEN` SQL table identifier */
  char sql_table_name[128];
  /** Total static wire byte length */
  uint32_t total_byte_size;
  /** Number of flattened elementary leaf fields */
  uint32_t field_count;
  /** Non-zero if `EXEC SQL DECLARE` was present */
  int32_t has_exec_sql;
};
/** @brief Typedef for POD COBOL Copybook summary. */
typedef struct ocaml_orm_cpy_info ocaml_orm_cpy_info_t;

/**
 * @brief POD descriptor for an elementary field or inspected SQL table column.
 */
struct ocaml_orm_col_info {
  /** Normalized field or SQL column name */
  char name[128];
  /** Original COBOL identifier (or SQL type name) */
  char cobol_name[128];
  /** Mapped `ocaml_orm_col_type_t` code */
  int32_t col_type;
  /** COBOL `USAGE` code (`0` for plain SQL column) */
  int32_t usage;
  /** 0-based wire byte offset */
  int32_t byte_offset;
  /** Wire or display byte length */
  int32_t byte_size;
  /** Total numeric digits (`1..38`, or `0`) */
  int32_t precision;
  /** Fractional numeric digits (`0..38`) */
  int32_t scale;
  /** Non-zero if signed numeric field */
  int32_t is_signed;
  /** Non-zero if SQL `NULL` is allowed */
  int32_t is_nullable;
  /** Non-zero if primary key column */
  int32_t is_pk;
  /** Attached level-`88` condition count */
  int32_t condition_cnt;
};
/** @brief Typedef for POD column / Copybook field descriptor. */
typedef struct ocaml_orm_col_info ocaml_orm_col_info_t;

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* OCAML_ORM_TYPES_H */
