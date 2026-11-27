/**
 * @file ocaml_orm_c_native_stubs.c
 * @brief Auto-generated OCaml 5.5 C runtime stubs for ocaml_orm_c.
 */

/* clang-format off */
#include <errno.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "ocaml_orm_ffi.h"

#if !defined(CDD_OCAML_STUB_STANDALONE)
#ifndef CAML_NAME_SPACE
/** @brief Restrict OCaml headers to prefixed namespace. */
#define CAML_NAME_SPACE
#endif
#include <caml/mlvalues.h>
#include <caml/memory.h>
#include <caml/alloc.h>
#include <caml/custom.h>
#include <caml/threads.h>
#include <caml/bigarray.h>
#else
typedef long value;
typedef long intnat;
typedef unsigned long uintnat;
typedef unsigned long mlsize_t;
#define Val_unit ((value)1)
#define Val_long(x) ((value)((((long)(x)) << 1) + 1))
#define Long_val(x) ((long)((x) >> 1))
#define Val_bool(x) ((x) ? (value)3 : (value)1)
#define Bool_val(x) ((x) != (value)1)
#define Int32_val(x) ((int32_t)Long_val(x))
#define Int64_val(x) ((int64_t)Long_val(x))
#define Nativeint_val(x) ((intnat)Long_val(x))
#define Double_val(x) ((double)Long_val(x))
#define String_val(x) ((const char *)(x))
#define Bytes_val(x) ((unsigned char *)(x))
#define Caml_ba_data_val(x) ((void *)(x))
#define caml_string_length(x) strlen((const char *)(x))
#define Data_custom_val(x) ((void *)(x))
#define Field(x, i) (((value *)(x))[i])
#define Store_field(b, i, v) (((value *)(b))[i] = (v))
#define CAMLparam0() int _caml_f0 = 0
#define CAMLparam1(a) int _caml_f0 = (int)(a)
#define CAMLparam2(a,b) int _caml_f0 = (int)((a)+(b))
#define CAMLparam3(a,b,c) int _caml_f0 = (int)((a)+(b)+(c))
#define CAMLparam4(a,b,c,d) int _caml_f0 = (int)((a)+(b)+(c)+(d))
#define CAMLparam5(a,b,c,d,e) int _caml_f0 = (int)((a)+(b)+(c)+(d)+(e))
#if defined(__GNUC__) || defined(__clang__)
#define CDD_CAMLP_UNUSED __attribute__((__unused__))
#else
#define CDD_CAMLP_UNUSED
#endif
#define CAMLxparam1(a) CDD_CAMLP_UNUSED int _caml_xp1_##a = (int)(a)
#define CAMLxparam2(a,b) CDD_CAMLP_UNUSED int _caml_xp2_##a = (int)((a)+(b))
#define CAMLxparam3(a,b,c) CDD_CAMLP_UNUSED int _caml_xp3_##a = (int)((a)+(b)+(c))
#define CAMLxparam4(a,b,c,d) CDD_CAMLP_UNUSED int _caml_xp4_##a = (int)((a)+(b)+(c)+(d))
#define CAMLxparam5(a,b,c,d,e) CDD_CAMLP_UNUSED int _caml_xp5_##a = (int)((a)+(b)+(c)+(d)+(e))
#define CAMLlocal1(a) value a = 0
#define CAMLlocal2(a,b) value a = 0, b = 0
#define CAMLlocal3(a,b,c) value a = 0, b = 0, c = 0
#define CAMLlocal4(a,b,c,d) value a = 0, b = 0, c = 0, d = 0
#define CAMLreturn(x) do { (void)_caml_f0; return (x); } while (0)
#define caml_release_runtime_system() do {} while (0)
#define caml_acquire_runtime_system() do {} while (0)
/** @brief Standalone OCaml custom_operations table. */
struct custom_operations {
  const char *identifier; /**< Custom block identifier. */
  void (*finalize)(value v); /**< Finalizer callback. */
  int (*compare)(value v1, value v2); /**< Structural comparator. */
  intnat (*hash)(value v); /**< Hash callback. */
  void (*serialize)(value v, uintnat *b32, uintnat *b64); /**< Serializer. */
  uintnat (*deserialize)(void *dst); /**< Deserializer. */
  int (*compare_ext)(value v1, value v2); /**< External comparator. */
  const void *fixed_length; /**< Fixed length descriptor. */
};
#define custom_serialize_default NULL
#define custom_deserialize_default NULL
#define custom_compare_ext_default NULL
#define custom_fixed_length_default NULL
#define caml_alloc(w, tag) ((void)(tag), (value)calloc((w) ? (w) : 1u, sizeof(value)))
#define caml_alloc_tuple(w) caml_alloc((w), 0)
#define caml_copy_int32(x) Val_long(x)
#define caml_copy_int64(x) Val_long((long)(x))
#define caml_copy_nativeint(x) Val_long(x)
#define caml_copy_double(x) Val_long((long)(x))
#define caml_copy_string(s) ((void)(s), Val_unit)
#define caml_alloc_initialized_string(n, p) ((void)(n), (void)(p), Val_unit)
#define caml_alloc_custom_mem(ops, sz, mem) ((void)(ops), (void)(mem), (value)calloc(1u, (sz) ? (sz) : 1u))
#endif
#ifndef CDD_OCAML_MALLOC
/** @brief Overridable C heap allocator macro for FFI stubs. */
#define CDD_OCAML_MALLOC(sz) malloc(sz)
#endif
#ifndef CDD_OCAML_FREE_HEAP
/** @brief Overridable C heap deallocator macro for FFI stubs. */
#define CDD_OCAML_FREE_HEAP(p) free(p)
#endif
/* clang-format on */

/** @brief Boxed OCaml custom-block cell for `struct ocaml_orm_db`. */
struct cdd_wrap_ocaml_orm_db {
  struct ocaml_orm_db *ptr; /**< Underlying C handle pointer (NULL when closed) */
};

/**
 * @brief GC finalizer for `struct ocaml_orm_db` custom blocks.
 * @param v OCaml custom block value.
 */
static void cdd_finalize_ocaml_orm_db(value v) {
  struct cdd_wrap_ocaml_orm_db *w = (struct cdd_wrap_ocaml_orm_db *)Data_custom_val(v);
  if (w->ptr != NULL) {
    (void)ocaml_orm_disconnect(w->ptr);
    w->ptr = NULL;
  }
}

/**
 * @brief Pointer-identity comparator for `struct ocaml_orm_db` custom blocks.
 * @param v1 First custom block.
 * @param v2 Second custom block.
 * @return -1, 0, or 1.
 */
static int cdd_compare_ocaml_orm_db(value v1, value v2) {
  const struct cdd_wrap_ocaml_orm_db *a = (const struct cdd_wrap_ocaml_orm_db *)Data_custom_val(v1);
  const struct cdd_wrap_ocaml_orm_db *b = (const struct cdd_wrap_ocaml_orm_db *)Data_custom_val(v2);
  const void *pa = (const void *)a->ptr;
  const void *pb = (const void *)b->ptr;
  return (pa > pb) - (pa < pb);
}

/**
 * @brief Address hash callback for `struct ocaml_orm_db` custom blocks.
 * @param v Custom block value.
 * @return Address-derived integer hash.
 */
static intnat cdd_hash_ocaml_orm_db(value v) {
  const struct cdd_wrap_ocaml_orm_db *w = (const struct cdd_wrap_ocaml_orm_db *)Data_custom_val(v);
  return (intnat)(size_t)w->ptr;
}

/** @brief OCaml custom-block operations table for `struct ocaml_orm_db`. */
static struct custom_operations cdd_ops_ocaml_orm_db = {
  "cdd_ocaml.ocaml_orm_db",
  cdd_finalize_ocaml_orm_db,
  cdd_compare_ocaml_orm_db,
  cdd_hash_ocaml_orm_db,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

/**
 * @brief Boxes a `struct ocaml_orm_db *` pointer into an OCaml custom block.
 * @param p C handle pointer to wrap.
 * @return Newly allocated OCaml custom block.
 */
static value cdd_box_ocaml_orm_db(struct ocaml_orm_db *p) {
  value v = caml_alloc_custom_mem(&cdd_ops_ocaml_orm_db, sizeof(struct cdd_wrap_ocaml_orm_db), 64u);
  struct cdd_wrap_ocaml_orm_db *w = (struct cdd_wrap_ocaml_orm_db *)Data_custom_val(v);
  w->ptr = p;
  return v;
}

/**
 * @brief Unboxes a `struct ocaml_orm_db *` pointer from an OCaml custom block.
 * @param v OCaml custom block value.
 * @return Underlying C pointer (or NULL if already closed).
 */
static struct ocaml_orm_db *cdd_unbox_ocaml_orm_db(value v) {
  struct cdd_wrap_ocaml_orm_db *w = (struct cdd_wrap_ocaml_orm_db *)Data_custom_val(v);
  return w->ptr;
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_db_of_ptr(value v);
#endif
/**
 * @brief Wraps a raw C pointer into boxed handle `ocaml_orm_db`.
 * @param v OCaml `nativeint` pointer address.
 * @return Newly allocated OCaml custom block.
 */
value cdd_ocaml_ocaml_orm_db_of_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(cdd_box_ocaml_orm_db((struct ocaml_orm_db *)Nativeint_val(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_db_to_ptr(value v);
#endif
/**
 * @brief Extracts the raw C pointer from boxed handle `ocaml_orm_db`.
 * @param v OCaml custom block value.
 * @return Boxed OCaml `nativeint` pointer address.
 */
value cdd_ocaml_ocaml_orm_db_to_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(caml_copy_nativeint((intnat)cdd_unbox_ocaml_orm_db(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_db_is_valid(value v);
#endif
/**
 * @brief Checks whether boxed handle `ocaml_orm_db` still wraps a non-NULL C pointer.
 * @param v OCaml custom block value.
 * @return `Val_bool(1)` when non-NULL, else `Val_bool(0)`.
 */
value cdd_ocaml_ocaml_orm_db_is_valid(value v) {
  CAMLparam1(v);
  CAMLreturn(Val_bool(cdd_unbox_ocaml_orm_db(v) != NULL));
}

/** @brief Boxed OCaml custom-block cell for `struct ocaml_orm_pool`. */
struct cdd_wrap_ocaml_orm_pool {
  struct ocaml_orm_pool *ptr; /**< Underlying C handle pointer (NULL when closed) */
};

/**
 * @brief GC finalizer for `struct ocaml_orm_pool` custom blocks.
 * @param v OCaml custom block value.
 */
static void cdd_finalize_ocaml_orm_pool(value v) {
  struct cdd_wrap_ocaml_orm_pool *w = (struct cdd_wrap_ocaml_orm_pool *)Data_custom_val(v);
  if (w->ptr != NULL) {
    (void)ocaml_orm_pool_destroy(w->ptr);
    w->ptr = NULL;
  }
}

/**
 * @brief Pointer-identity comparator for `struct ocaml_orm_pool` custom blocks.
 * @param v1 First custom block.
 * @param v2 Second custom block.
 * @return -1, 0, or 1.
 */
static int cdd_compare_ocaml_orm_pool(value v1, value v2) {
  const struct cdd_wrap_ocaml_orm_pool *a = (const struct cdd_wrap_ocaml_orm_pool *)Data_custom_val(v1);
  const struct cdd_wrap_ocaml_orm_pool *b = (const struct cdd_wrap_ocaml_orm_pool *)Data_custom_val(v2);
  const void *pa = (const void *)a->ptr;
  const void *pb = (const void *)b->ptr;
  return (pa > pb) - (pa < pb);
}

/**
 * @brief Address hash callback for `struct ocaml_orm_pool` custom blocks.
 * @param v Custom block value.
 * @return Address-derived integer hash.
 */
static intnat cdd_hash_ocaml_orm_pool(value v) {
  const struct cdd_wrap_ocaml_orm_pool *w = (const struct cdd_wrap_ocaml_orm_pool *)Data_custom_val(v);
  return (intnat)(size_t)w->ptr;
}

/** @brief OCaml custom-block operations table for `struct ocaml_orm_pool`. */
static struct custom_operations cdd_ops_ocaml_orm_pool = {
  "cdd_ocaml.ocaml_orm_pool",
  cdd_finalize_ocaml_orm_pool,
  cdd_compare_ocaml_orm_pool,
  cdd_hash_ocaml_orm_pool,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

/**
 * @brief Boxes a `struct ocaml_orm_pool *` pointer into an OCaml custom block.
 * @param p C handle pointer to wrap.
 * @return Newly allocated OCaml custom block.
 */
static value cdd_box_ocaml_orm_pool(struct ocaml_orm_pool *p) {
  value v = caml_alloc_custom_mem(&cdd_ops_ocaml_orm_pool, sizeof(struct cdd_wrap_ocaml_orm_pool), 64u);
  struct cdd_wrap_ocaml_orm_pool *w = (struct cdd_wrap_ocaml_orm_pool *)Data_custom_val(v);
  w->ptr = p;
  return v;
}

/**
 * @brief Unboxes a `struct ocaml_orm_pool *` pointer from an OCaml custom block.
 * @param v OCaml custom block value.
 * @return Underlying C pointer (or NULL if already closed).
 */
static struct ocaml_orm_pool *cdd_unbox_ocaml_orm_pool(value v) {
  struct cdd_wrap_ocaml_orm_pool *w = (struct cdd_wrap_ocaml_orm_pool *)Data_custom_val(v);
  return w->ptr;
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_pool_of_ptr(value v);
#endif
/**
 * @brief Wraps a raw C pointer into boxed handle `ocaml_orm_pool`.
 * @param v OCaml `nativeint` pointer address.
 * @return Newly allocated OCaml custom block.
 */
value cdd_ocaml_ocaml_orm_pool_of_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(cdd_box_ocaml_orm_pool((struct ocaml_orm_pool *)Nativeint_val(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_pool_to_ptr(value v);
#endif
/**
 * @brief Extracts the raw C pointer from boxed handle `ocaml_orm_pool`.
 * @param v OCaml custom block value.
 * @return Boxed OCaml `nativeint` pointer address.
 */
value cdd_ocaml_ocaml_orm_pool_to_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(caml_copy_nativeint((intnat)cdd_unbox_ocaml_orm_pool(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_pool_is_valid(value v);
#endif
/**
 * @brief Checks whether boxed handle `ocaml_orm_pool` still wraps a non-NULL C pointer.
 * @param v OCaml custom block value.
 * @return `Val_bool(1)` when non-NULL, else `Val_bool(0)`.
 */
value cdd_ocaml_ocaml_orm_pool_is_valid(value v) {
  CAMLparam1(v);
  CAMLreturn(Val_bool(cdd_unbox_ocaml_orm_pool(v) != NULL));
}

/** @brief Boxed OCaml custom-block cell for `struct ocaml_orm_stmt`. */
struct cdd_wrap_ocaml_orm_stmt {
  struct ocaml_orm_stmt *ptr; /**< Underlying C handle pointer (NULL when closed) */
};

/**
 * @brief GC finalizer for `struct ocaml_orm_stmt` custom blocks.
 * @param v OCaml custom block value.
 */
static void cdd_finalize_ocaml_orm_stmt(value v) {
  struct cdd_wrap_ocaml_orm_stmt *w = (struct cdd_wrap_ocaml_orm_stmt *)Data_custom_val(v);
  if (w->ptr != NULL) {
    (void)ocaml_orm_stmt_finalize(w->ptr);
    w->ptr = NULL;
  }
}

/**
 * @brief Pointer-identity comparator for `struct ocaml_orm_stmt` custom blocks.
 * @param v1 First custom block.
 * @param v2 Second custom block.
 * @return -1, 0, or 1.
 */
static int cdd_compare_ocaml_orm_stmt(value v1, value v2) {
  const struct cdd_wrap_ocaml_orm_stmt *a = (const struct cdd_wrap_ocaml_orm_stmt *)Data_custom_val(v1);
  const struct cdd_wrap_ocaml_orm_stmt *b = (const struct cdd_wrap_ocaml_orm_stmt *)Data_custom_val(v2);
  const void *pa = (const void *)a->ptr;
  const void *pb = (const void *)b->ptr;
  return (pa > pb) - (pa < pb);
}

/**
 * @brief Address hash callback for `struct ocaml_orm_stmt` custom blocks.
 * @param v Custom block value.
 * @return Address-derived integer hash.
 */
static intnat cdd_hash_ocaml_orm_stmt(value v) {
  const struct cdd_wrap_ocaml_orm_stmt *w = (const struct cdd_wrap_ocaml_orm_stmt *)Data_custom_val(v);
  return (intnat)(size_t)w->ptr;
}

/** @brief OCaml custom-block operations table for `struct ocaml_orm_stmt`. */
static struct custom_operations cdd_ops_ocaml_orm_stmt = {
  "cdd_ocaml.ocaml_orm_stmt",
  cdd_finalize_ocaml_orm_stmt,
  cdd_compare_ocaml_orm_stmt,
  cdd_hash_ocaml_orm_stmt,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

/**
 * @brief Boxes a `struct ocaml_orm_stmt *` pointer into an OCaml custom block.
 * @param p C handle pointer to wrap.
 * @return Newly allocated OCaml custom block.
 */
static value cdd_box_ocaml_orm_stmt(struct ocaml_orm_stmt *p) {
  value v = caml_alloc_custom_mem(&cdd_ops_ocaml_orm_stmt, sizeof(struct cdd_wrap_ocaml_orm_stmt), 64u);
  struct cdd_wrap_ocaml_orm_stmt *w = (struct cdd_wrap_ocaml_orm_stmt *)Data_custom_val(v);
  w->ptr = p;
  return v;
}

/**
 * @brief Unboxes a `struct ocaml_orm_stmt *` pointer from an OCaml custom block.
 * @param v OCaml custom block value.
 * @return Underlying C pointer (or NULL if already closed).
 */
static struct ocaml_orm_stmt *cdd_unbox_ocaml_orm_stmt(value v) {
  struct cdd_wrap_ocaml_orm_stmt *w = (struct cdd_wrap_ocaml_orm_stmt *)Data_custom_val(v);
  return w->ptr;
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_stmt_of_ptr(value v);
#endif
/**
 * @brief Wraps a raw C pointer into boxed handle `ocaml_orm_stmt`.
 * @param v OCaml `nativeint` pointer address.
 * @return Newly allocated OCaml custom block.
 */
value cdd_ocaml_ocaml_orm_stmt_of_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(cdd_box_ocaml_orm_stmt((struct ocaml_orm_stmt *)Nativeint_val(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_stmt_to_ptr(value v);
#endif
/**
 * @brief Extracts the raw C pointer from boxed handle `ocaml_orm_stmt`.
 * @param v OCaml custom block value.
 * @return Boxed OCaml `nativeint` pointer address.
 */
value cdd_ocaml_ocaml_orm_stmt_to_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(caml_copy_nativeint((intnat)cdd_unbox_ocaml_orm_stmt(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_stmt_is_valid(value v);
#endif
/**
 * @brief Checks whether boxed handle `ocaml_orm_stmt` still wraps a non-NULL C pointer.
 * @param v OCaml custom block value.
 * @return `Val_bool(1)` when non-NULL, else `Val_bool(0)`.
 */
value cdd_ocaml_ocaml_orm_stmt_is_valid(value v) {
  CAMLparam1(v);
  CAMLreturn(Val_bool(cdd_unbox_ocaml_orm_stmt(v) != NULL));
}

/** @brief Boxed OCaml custom-block cell for `struct ocaml_orm_schema`. */
struct cdd_wrap_ocaml_orm_schema {
  struct ocaml_orm_schema *ptr; /**< Underlying C handle pointer (NULL when closed) */
};

/**
 * @brief GC finalizer for `struct ocaml_orm_schema` custom blocks.
 * @param v OCaml custom block value.
 */
static void cdd_finalize_ocaml_orm_schema(value v) {
  struct cdd_wrap_ocaml_orm_schema *w = (struct cdd_wrap_ocaml_orm_schema *)Data_custom_val(v);
  if (w->ptr != NULL) {
    (void)ocaml_orm_schema_free(w->ptr);
    w->ptr = NULL;
  }
}

/**
 * @brief Pointer-identity comparator for `struct ocaml_orm_schema` custom blocks.
 * @param v1 First custom block.
 * @param v2 Second custom block.
 * @return -1, 0, or 1.
 */
static int cdd_compare_ocaml_orm_schema(value v1, value v2) {
  const struct cdd_wrap_ocaml_orm_schema *a = (const struct cdd_wrap_ocaml_orm_schema *)Data_custom_val(v1);
  const struct cdd_wrap_ocaml_orm_schema *b = (const struct cdd_wrap_ocaml_orm_schema *)Data_custom_val(v2);
  const void *pa = (const void *)a->ptr;
  const void *pb = (const void *)b->ptr;
  return (pa > pb) - (pa < pb);
}

/**
 * @brief Address hash callback for `struct ocaml_orm_schema` custom blocks.
 * @param v Custom block value.
 * @return Address-derived integer hash.
 */
static intnat cdd_hash_ocaml_orm_schema(value v) {
  const struct cdd_wrap_ocaml_orm_schema *w = (const struct cdd_wrap_ocaml_orm_schema *)Data_custom_val(v);
  return (intnat)(size_t)w->ptr;
}

/** @brief OCaml custom-block operations table for `struct ocaml_orm_schema`. */
static struct custom_operations cdd_ops_ocaml_orm_schema = {
  "cdd_ocaml.ocaml_orm_schema",
  cdd_finalize_ocaml_orm_schema,
  cdd_compare_ocaml_orm_schema,
  cdd_hash_ocaml_orm_schema,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

/**
 * @brief Boxes a `struct ocaml_orm_schema *` pointer into an OCaml custom block.
 * @param p C handle pointer to wrap.
 * @return Newly allocated OCaml custom block.
 */
static value cdd_box_ocaml_orm_schema(struct ocaml_orm_schema *p) {
  value v = caml_alloc_custom_mem(&cdd_ops_ocaml_orm_schema, sizeof(struct cdd_wrap_ocaml_orm_schema), 64u);
  struct cdd_wrap_ocaml_orm_schema *w = (struct cdd_wrap_ocaml_orm_schema *)Data_custom_val(v);
  w->ptr = p;
  return v;
}

/**
 * @brief Unboxes a `struct ocaml_orm_schema *` pointer from an OCaml custom block.
 * @param v OCaml custom block value.
 * @return Underlying C pointer (or NULL if already closed).
 */
static struct ocaml_orm_schema *cdd_unbox_ocaml_orm_schema(value v) {
  struct cdd_wrap_ocaml_orm_schema *w = (struct cdd_wrap_ocaml_orm_schema *)Data_custom_val(v);
  return w->ptr;
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_schema_of_ptr(value v);
#endif
/**
 * @brief Wraps a raw C pointer into boxed handle `ocaml_orm_schema`.
 * @param v OCaml `nativeint` pointer address.
 * @return Newly allocated OCaml custom block.
 */
value cdd_ocaml_ocaml_orm_schema_of_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(cdd_box_ocaml_orm_schema((struct ocaml_orm_schema *)Nativeint_val(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_schema_to_ptr(value v);
#endif
/**
 * @brief Extracts the raw C pointer from boxed handle `ocaml_orm_schema`.
 * @param v OCaml custom block value.
 * @return Boxed OCaml `nativeint` pointer address.
 */
value cdd_ocaml_ocaml_orm_schema_to_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(caml_copy_nativeint((intnat)cdd_unbox_ocaml_orm_schema(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_schema_is_valid(value v);
#endif
/**
 * @brief Checks whether boxed handle `ocaml_orm_schema` still wraps a non-NULL C pointer.
 * @param v OCaml custom block value.
 * @return `Val_bool(1)` when non-NULL, else `Val_bool(0)`.
 */
value cdd_ocaml_ocaml_orm_schema_is_valid(value v) {
  CAMLparam1(v);
  CAMLreturn(Val_bool(cdd_unbox_ocaml_orm_schema(v) != NULL));
}

/** @brief Boxed OCaml custom-block cell for `struct ocaml_orm_row_buf`. */
struct cdd_wrap_ocaml_orm_row_buf {
  struct ocaml_orm_row_buf *ptr; /**< Underlying C handle pointer (NULL when closed) */
};

/**
 * @brief GC finalizer for `struct ocaml_orm_row_buf` custom blocks.
 * @param v OCaml custom block value.
 */
static void cdd_finalize_ocaml_orm_row_buf(value v) {
  struct cdd_wrap_ocaml_orm_row_buf *w = (struct cdd_wrap_ocaml_orm_row_buf *)Data_custom_val(v);
  if (w->ptr != NULL) {
    (void)ocaml_orm_row_buf_free(w->ptr);
    w->ptr = NULL;
  }
}

/**
 * @brief Pointer-identity comparator for `struct ocaml_orm_row_buf` custom blocks.
 * @param v1 First custom block.
 * @param v2 Second custom block.
 * @return -1, 0, or 1.
 */
static int cdd_compare_ocaml_orm_row_buf(value v1, value v2) {
  const struct cdd_wrap_ocaml_orm_row_buf *a = (const struct cdd_wrap_ocaml_orm_row_buf *)Data_custom_val(v1);
  const struct cdd_wrap_ocaml_orm_row_buf *b = (const struct cdd_wrap_ocaml_orm_row_buf *)Data_custom_val(v2);
  const void *pa = (const void *)a->ptr;
  const void *pb = (const void *)b->ptr;
  return (pa > pb) - (pa < pb);
}

/**
 * @brief Address hash callback for `struct ocaml_orm_row_buf` custom blocks.
 * @param v Custom block value.
 * @return Address-derived integer hash.
 */
static intnat cdd_hash_ocaml_orm_row_buf(value v) {
  const struct cdd_wrap_ocaml_orm_row_buf *w = (const struct cdd_wrap_ocaml_orm_row_buf *)Data_custom_val(v);
  return (intnat)(size_t)w->ptr;
}

/** @brief OCaml custom-block operations table for `struct ocaml_orm_row_buf`. */
static struct custom_operations cdd_ops_ocaml_orm_row_buf = {
  "cdd_ocaml.ocaml_orm_row_buf",
  cdd_finalize_ocaml_orm_row_buf,
  cdd_compare_ocaml_orm_row_buf,
  cdd_hash_ocaml_orm_row_buf,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

/**
 * @brief Boxes a `struct ocaml_orm_row_buf *` pointer into an OCaml custom block.
 * @param p C handle pointer to wrap.
 * @return Newly allocated OCaml custom block.
 */
static value cdd_box_ocaml_orm_row_buf(struct ocaml_orm_row_buf *p) {
  value v = caml_alloc_custom_mem(&cdd_ops_ocaml_orm_row_buf, sizeof(struct cdd_wrap_ocaml_orm_row_buf), 64u);
  struct cdd_wrap_ocaml_orm_row_buf *w = (struct cdd_wrap_ocaml_orm_row_buf *)Data_custom_val(v);
  w->ptr = p;
  return v;
}

/**
 * @brief Unboxes a `struct ocaml_orm_row_buf *` pointer from an OCaml custom block.
 * @param v OCaml custom block value.
 * @return Underlying C pointer (or NULL if already closed).
 */
static struct ocaml_orm_row_buf *cdd_unbox_ocaml_orm_row_buf(value v) {
  struct cdd_wrap_ocaml_orm_row_buf *w = (struct cdd_wrap_ocaml_orm_row_buf *)Data_custom_val(v);
  return w->ptr;
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_row_buf_of_ptr(value v);
#endif
/**
 * @brief Wraps a raw C pointer into boxed handle `ocaml_orm_row_buf`.
 * @param v OCaml `nativeint` pointer address.
 * @return Newly allocated OCaml custom block.
 */
value cdd_ocaml_ocaml_orm_row_buf_of_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(cdd_box_ocaml_orm_row_buf((struct ocaml_orm_row_buf *)Nativeint_val(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_row_buf_to_ptr(value v);
#endif
/**
 * @brief Extracts the raw C pointer from boxed handle `ocaml_orm_row_buf`.
 * @param v OCaml custom block value.
 * @return Boxed OCaml `nativeint` pointer address.
 */
value cdd_ocaml_ocaml_orm_row_buf_to_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(caml_copy_nativeint((intnat)cdd_unbox_ocaml_orm_row_buf(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_row_buf_is_valid(value v);
#endif
/**
 * @brief Checks whether boxed handle `ocaml_orm_row_buf` still wraps a non-NULL C pointer.
 * @param v OCaml custom block value.
 * @return `Val_bool(1)` when non-NULL, else `Val_bool(0)`.
 */
value cdd_ocaml_ocaml_orm_row_buf_is_valid(value v) {
  CAMLparam1(v);
  CAMLreturn(Val_bool(cdd_unbox_ocaml_orm_row_buf(v) != NULL));
}

/** @brief Boxed OCaml custom-block cell for `struct ocaml_orm_iter`. */
struct cdd_wrap_ocaml_orm_iter {
  struct ocaml_orm_iter *ptr; /**< Underlying C handle pointer (NULL when closed) */
};

/**
 * @brief GC finalizer for `struct ocaml_orm_iter` custom blocks.
 * @param v OCaml custom block value.
 */
static void cdd_finalize_ocaml_orm_iter(value v) {
  struct cdd_wrap_ocaml_orm_iter *w = (struct cdd_wrap_ocaml_orm_iter *)Data_custom_val(v);
  if (w->ptr != NULL) {
    (void)ocaml_orm_schema_iter_close(w->ptr);
    w->ptr = NULL;
  }
}

/**
 * @brief Pointer-identity comparator for `struct ocaml_orm_iter` custom blocks.
 * @param v1 First custom block.
 * @param v2 Second custom block.
 * @return -1, 0, or 1.
 */
static int cdd_compare_ocaml_orm_iter(value v1, value v2) {
  const struct cdd_wrap_ocaml_orm_iter *a = (const struct cdd_wrap_ocaml_orm_iter *)Data_custom_val(v1);
  const struct cdd_wrap_ocaml_orm_iter *b = (const struct cdd_wrap_ocaml_orm_iter *)Data_custom_val(v2);
  const void *pa = (const void *)a->ptr;
  const void *pb = (const void *)b->ptr;
  return (pa > pb) - (pa < pb);
}

/**
 * @brief Address hash callback for `struct ocaml_orm_iter` custom blocks.
 * @param v Custom block value.
 * @return Address-derived integer hash.
 */
static intnat cdd_hash_ocaml_orm_iter(value v) {
  const struct cdd_wrap_ocaml_orm_iter *w = (const struct cdd_wrap_ocaml_orm_iter *)Data_custom_val(v);
  return (intnat)(size_t)w->ptr;
}

/** @brief OCaml custom-block operations table for `struct ocaml_orm_iter`. */
static struct custom_operations cdd_ops_ocaml_orm_iter = {
  "cdd_ocaml.ocaml_orm_iter",
  cdd_finalize_ocaml_orm_iter,
  cdd_compare_ocaml_orm_iter,
  cdd_hash_ocaml_orm_iter,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

/**
 * @brief Boxes a `struct ocaml_orm_iter *` pointer into an OCaml custom block.
 * @param p C handle pointer to wrap.
 * @return Newly allocated OCaml custom block.
 */
static value cdd_box_ocaml_orm_iter(struct ocaml_orm_iter *p) {
  value v = caml_alloc_custom_mem(&cdd_ops_ocaml_orm_iter, sizeof(struct cdd_wrap_ocaml_orm_iter), 64u);
  struct cdd_wrap_ocaml_orm_iter *w = (struct cdd_wrap_ocaml_orm_iter *)Data_custom_val(v);
  w->ptr = p;
  return v;
}

/**
 * @brief Unboxes a `struct ocaml_orm_iter *` pointer from an OCaml custom block.
 * @param v OCaml custom block value.
 * @return Underlying C pointer (or NULL if already closed).
 */
static struct ocaml_orm_iter *cdd_unbox_ocaml_orm_iter(value v) {
  struct cdd_wrap_ocaml_orm_iter *w = (struct cdd_wrap_ocaml_orm_iter *)Data_custom_val(v);
  return w->ptr;
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_iter_of_ptr(value v);
#endif
/**
 * @brief Wraps a raw C pointer into boxed handle `ocaml_orm_iter`.
 * @param v OCaml `nativeint` pointer address.
 * @return Newly allocated OCaml custom block.
 */
value cdd_ocaml_ocaml_orm_iter_of_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(cdd_box_ocaml_orm_iter((struct ocaml_orm_iter *)Nativeint_val(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_iter_to_ptr(value v);
#endif
/**
 * @brief Extracts the raw C pointer from boxed handle `ocaml_orm_iter`.
 * @param v OCaml custom block value.
 * @return Boxed OCaml `nativeint` pointer address.
 */
value cdd_ocaml_ocaml_orm_iter_to_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(caml_copy_nativeint((intnat)cdd_unbox_ocaml_orm_iter(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_iter_is_valid(value v);
#endif
/**
 * @brief Checks whether boxed handle `ocaml_orm_iter` still wraps a non-NULL C pointer.
 * @param v OCaml custom block value.
 * @return `Val_bool(1)` when non-NULL, else `Val_bool(0)`.
 */
value cdd_ocaml_ocaml_orm_iter_is_valid(value v) {
  CAMLparam1(v);
  CAMLreturn(Val_bool(cdd_unbox_ocaml_orm_iter(v) != NULL));
}

/** @brief Boxed OCaml custom-block cell for `struct ocaml_orm_rs`. */
struct cdd_wrap_ocaml_orm_rs {
  struct ocaml_orm_rs *ptr; /**< Underlying C handle pointer (NULL when closed) */
};

/**
 * @brief GC finalizer for `struct ocaml_orm_rs` custom blocks.
 * @param v OCaml custom block value.
 */
static void cdd_finalize_ocaml_orm_rs(value v) {
  struct cdd_wrap_ocaml_orm_rs *w = (struct cdd_wrap_ocaml_orm_rs *)Data_custom_val(v);
  if (w->ptr != NULL) {
    (void)ocaml_orm_rs_free(w->ptr);
    w->ptr = NULL;
  }
}

/**
 * @brief Pointer-identity comparator for `struct ocaml_orm_rs` custom blocks.
 * @param v1 First custom block.
 * @param v2 Second custom block.
 * @return -1, 0, or 1.
 */
static int cdd_compare_ocaml_orm_rs(value v1, value v2) {
  const struct cdd_wrap_ocaml_orm_rs *a = (const struct cdd_wrap_ocaml_orm_rs *)Data_custom_val(v1);
  const struct cdd_wrap_ocaml_orm_rs *b = (const struct cdd_wrap_ocaml_orm_rs *)Data_custom_val(v2);
  const void *pa = (const void *)a->ptr;
  const void *pb = (const void *)b->ptr;
  return (pa > pb) - (pa < pb);
}

/**
 * @brief Address hash callback for `struct ocaml_orm_rs` custom blocks.
 * @param v Custom block value.
 * @return Address-derived integer hash.
 */
static intnat cdd_hash_ocaml_orm_rs(value v) {
  const struct cdd_wrap_ocaml_orm_rs *w = (const struct cdd_wrap_ocaml_orm_rs *)Data_custom_val(v);
  return (intnat)(size_t)w->ptr;
}

/** @brief OCaml custom-block operations table for `struct ocaml_orm_rs`. */
static struct custom_operations cdd_ops_ocaml_orm_rs = {
  "cdd_ocaml.ocaml_orm_rs",
  cdd_finalize_ocaml_orm_rs,
  cdd_compare_ocaml_orm_rs,
  cdd_hash_ocaml_orm_rs,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

/**
 * @brief Boxes a `struct ocaml_orm_rs *` pointer into an OCaml custom block.
 * @param p C handle pointer to wrap.
 * @return Newly allocated OCaml custom block.
 */
static value cdd_box_ocaml_orm_rs(struct ocaml_orm_rs *p) {
  value v = caml_alloc_custom_mem(&cdd_ops_ocaml_orm_rs, sizeof(struct cdd_wrap_ocaml_orm_rs), 64u);
  struct cdd_wrap_ocaml_orm_rs *w = (struct cdd_wrap_ocaml_orm_rs *)Data_custom_val(v);
  w->ptr = p;
  return v;
}

/**
 * @brief Unboxes a `struct ocaml_orm_rs *` pointer from an OCaml custom block.
 * @param v OCaml custom block value.
 * @return Underlying C pointer (or NULL if already closed).
 */
static struct ocaml_orm_rs *cdd_unbox_ocaml_orm_rs(value v) {
  struct cdd_wrap_ocaml_orm_rs *w = (struct cdd_wrap_ocaml_orm_rs *)Data_custom_val(v);
  return w->ptr;
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_rs_of_ptr(value v);
#endif
/**
 * @brief Wraps a raw C pointer into boxed handle `ocaml_orm_rs`.
 * @param v OCaml `nativeint` pointer address.
 * @return Newly allocated OCaml custom block.
 */
value cdd_ocaml_ocaml_orm_rs_of_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(cdd_box_ocaml_orm_rs((struct ocaml_orm_rs *)Nativeint_val(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_rs_to_ptr(value v);
#endif
/**
 * @brief Extracts the raw C pointer from boxed handle `ocaml_orm_rs`.
 * @param v OCaml custom block value.
 * @return Boxed OCaml `nativeint` pointer address.
 */
value cdd_ocaml_ocaml_orm_rs_to_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(caml_copy_nativeint((intnat)cdd_unbox_ocaml_orm_rs(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_rs_is_valid(value v);
#endif
/**
 * @brief Checks whether boxed handle `ocaml_orm_rs` still wraps a non-NULL C pointer.
 * @param v OCaml custom block value.
 * @return `Val_bool(1)` when non-NULL, else `Val_bool(0)`.
 */
value cdd_ocaml_ocaml_orm_rs_is_valid(value v) {
  CAMLparam1(v);
  CAMLreturn(Val_bool(cdd_unbox_ocaml_orm_rs(v) != NULL));
}

/** @brief Boxed OCaml custom-block cell for `struct ocaml_orm_ast`. */
struct cdd_wrap_ocaml_orm_ast {
  struct ocaml_orm_ast *ptr; /**< Underlying C handle pointer (NULL when closed) */
};

/**
 * @brief GC finalizer for `struct ocaml_orm_ast` custom blocks.
 * @param v OCaml custom block value.
 */
static void cdd_finalize_ocaml_orm_ast(value v) {
  struct cdd_wrap_ocaml_orm_ast *w = (struct cdd_wrap_ocaml_orm_ast *)Data_custom_val(v);
  if (w->ptr != NULL) {
    (void)ocaml_orm_ast_free(w->ptr);
    w->ptr = NULL;
  }
}

/**
 * @brief Pointer-identity comparator for `struct ocaml_orm_ast` custom blocks.
 * @param v1 First custom block.
 * @param v2 Second custom block.
 * @return -1, 0, or 1.
 */
static int cdd_compare_ocaml_orm_ast(value v1, value v2) {
  const struct cdd_wrap_ocaml_orm_ast *a = (const struct cdd_wrap_ocaml_orm_ast *)Data_custom_val(v1);
  const struct cdd_wrap_ocaml_orm_ast *b = (const struct cdd_wrap_ocaml_orm_ast *)Data_custom_val(v2);
  const void *pa = (const void *)a->ptr;
  const void *pb = (const void *)b->ptr;
  return (pa > pb) - (pa < pb);
}

/**
 * @brief Address hash callback for `struct ocaml_orm_ast` custom blocks.
 * @param v Custom block value.
 * @return Address-derived integer hash.
 */
static intnat cdd_hash_ocaml_orm_ast(value v) {
  const struct cdd_wrap_ocaml_orm_ast *w = (const struct cdd_wrap_ocaml_orm_ast *)Data_custom_val(v);
  return (intnat)(size_t)w->ptr;
}

/** @brief OCaml custom-block operations table for `struct ocaml_orm_ast`. */
static struct custom_operations cdd_ops_ocaml_orm_ast = {
  "cdd_ocaml.ocaml_orm_ast",
  cdd_finalize_ocaml_orm_ast,
  cdd_compare_ocaml_orm_ast,
  cdd_hash_ocaml_orm_ast,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

/**
 * @brief Boxes a `struct ocaml_orm_ast *` pointer into an OCaml custom block.
 * @param p C handle pointer to wrap.
 * @return Newly allocated OCaml custom block.
 */
static value cdd_box_ocaml_orm_ast(struct ocaml_orm_ast *p) {
  value v = caml_alloc_custom_mem(&cdd_ops_ocaml_orm_ast, sizeof(struct cdd_wrap_ocaml_orm_ast), 64u);
  struct cdd_wrap_ocaml_orm_ast *w = (struct cdd_wrap_ocaml_orm_ast *)Data_custom_val(v);
  w->ptr = p;
  return v;
}

/**
 * @brief Unboxes a `struct ocaml_orm_ast *` pointer from an OCaml custom block.
 * @param v OCaml custom block value.
 * @return Underlying C pointer (or NULL if already closed).
 */
static struct ocaml_orm_ast *cdd_unbox_ocaml_orm_ast(value v) {
  struct cdd_wrap_ocaml_orm_ast *w = (struct cdd_wrap_ocaml_orm_ast *)Data_custom_val(v);
  return w->ptr;
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_ast_of_ptr(value v);
#endif
/**
 * @brief Wraps a raw C pointer into boxed handle `ocaml_orm_ast`.
 * @param v OCaml `nativeint` pointer address.
 * @return Newly allocated OCaml custom block.
 */
value cdd_ocaml_ocaml_orm_ast_of_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(cdd_box_ocaml_orm_ast((struct ocaml_orm_ast *)Nativeint_val(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_ast_to_ptr(value v);
#endif
/**
 * @brief Extracts the raw C pointer from boxed handle `ocaml_orm_ast`.
 * @param v OCaml custom block value.
 * @return Boxed OCaml `nativeint` pointer address.
 */
value cdd_ocaml_ocaml_orm_ast_to_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(caml_copy_nativeint((intnat)cdd_unbox_ocaml_orm_ast(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_ast_is_valid(value v);
#endif
/**
 * @brief Checks whether boxed handle `ocaml_orm_ast` still wraps a non-NULL C pointer.
 * @param v OCaml custom block value.
 * @return `Val_bool(1)` when non-NULL, else `Val_bool(0)`.
 */
value cdd_ocaml_ocaml_orm_ast_is_valid(value v) {
  CAMLparam1(v);
  CAMLreturn(Val_bool(cdd_unbox_ocaml_orm_ast(v) != NULL));
}

/** @brief Boxed OCaml custom-block cell for `struct ocaml_orm_copybook`. */
struct cdd_wrap_ocaml_orm_copybook {
  struct ocaml_orm_copybook *ptr; /**< Underlying C handle pointer (NULL when closed) */
};

/**
 * @brief GC finalizer for `struct ocaml_orm_copybook` custom blocks.
 * @param v OCaml custom block value.
 */
static void cdd_finalize_ocaml_orm_copybook(value v) {
  struct cdd_wrap_ocaml_orm_copybook *w = (struct cdd_wrap_ocaml_orm_copybook *)Data_custom_val(v);
  if (w->ptr != NULL) {
    (void)ocaml_orm_cpy_free(w->ptr);
    w->ptr = NULL;
  }
}

/**
 * @brief Pointer-identity comparator for `struct ocaml_orm_copybook` custom blocks.
 * @param v1 First custom block.
 * @param v2 Second custom block.
 * @return -1, 0, or 1.
 */
static int cdd_compare_ocaml_orm_copybook(value v1, value v2) {
  const struct cdd_wrap_ocaml_orm_copybook *a = (const struct cdd_wrap_ocaml_orm_copybook *)Data_custom_val(v1);
  const struct cdd_wrap_ocaml_orm_copybook *b = (const struct cdd_wrap_ocaml_orm_copybook *)Data_custom_val(v2);
  const void *pa = (const void *)a->ptr;
  const void *pb = (const void *)b->ptr;
  return (pa > pb) - (pa < pb);
}

/**
 * @brief Address hash callback for `struct ocaml_orm_copybook` custom blocks.
 * @param v Custom block value.
 * @return Address-derived integer hash.
 */
static intnat cdd_hash_ocaml_orm_copybook(value v) {
  const struct cdd_wrap_ocaml_orm_copybook *w = (const struct cdd_wrap_ocaml_orm_copybook *)Data_custom_val(v);
  return (intnat)(size_t)w->ptr;
}

/** @brief OCaml custom-block operations table for `struct ocaml_orm_copybook`. */
static struct custom_operations cdd_ops_ocaml_orm_copybook = {
  "cdd_ocaml.ocaml_orm_copybook",
  cdd_finalize_ocaml_orm_copybook,
  cdd_compare_ocaml_orm_copybook,
  cdd_hash_ocaml_orm_copybook,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

/**
 * @brief Boxes a `struct ocaml_orm_copybook *` pointer into an OCaml custom block.
 * @param p C handle pointer to wrap.
 * @return Newly allocated OCaml custom block.
 */
static value cdd_box_ocaml_orm_copybook(struct ocaml_orm_copybook *p) {
  value v = caml_alloc_custom_mem(&cdd_ops_ocaml_orm_copybook, sizeof(struct cdd_wrap_ocaml_orm_copybook), 64u);
  struct cdd_wrap_ocaml_orm_copybook *w = (struct cdd_wrap_ocaml_orm_copybook *)Data_custom_val(v);
  w->ptr = p;
  return v;
}

/**
 * @brief Unboxes a `struct ocaml_orm_copybook *` pointer from an OCaml custom block.
 * @param v OCaml custom block value.
 * @return Underlying C pointer (or NULL if already closed).
 */
static struct ocaml_orm_copybook *cdd_unbox_ocaml_orm_copybook(value v) {
  struct cdd_wrap_ocaml_orm_copybook *w = (struct cdd_wrap_ocaml_orm_copybook *)Data_custom_val(v);
  return w->ptr;
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_copybook_of_ptr(value v);
#endif
/**
 * @brief Wraps a raw C pointer into boxed handle `ocaml_orm_copybook`.
 * @param v OCaml `nativeint` pointer address.
 * @return Newly allocated OCaml custom block.
 */
value cdd_ocaml_ocaml_orm_copybook_of_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(cdd_box_ocaml_orm_copybook((struct ocaml_orm_copybook *)Nativeint_val(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_copybook_to_ptr(value v);
#endif
/**
 * @brief Extracts the raw C pointer from boxed handle `ocaml_orm_copybook`.
 * @param v OCaml custom block value.
 * @return Boxed OCaml `nativeint` pointer address.
 */
value cdd_ocaml_ocaml_orm_copybook_to_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(caml_copy_nativeint((intnat)cdd_unbox_ocaml_orm_copybook(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_copybook_is_valid(value v);
#endif
/**
 * @brief Checks whether boxed handle `ocaml_orm_copybook` still wraps a non-NULL C pointer.
 * @param v OCaml custom block value.
 * @return `Val_bool(1)` when non-NULL, else `Val_bool(0)`.
 */
value cdd_ocaml_ocaml_orm_copybook_is_valid(value v) {
  CAMLparam1(v);
  CAMLreturn(Val_bool(cdd_unbox_ocaml_orm_copybook(v) != NULL));
}

/** @brief Boxed OCaml custom-block cell for `struct ocaml_orm_migration`. */
struct cdd_wrap_ocaml_orm_migration {
  struct ocaml_orm_migration *ptr; /**< Underlying C handle pointer (NULL when closed) */
};

/**
 * @brief GC finalizer for `struct ocaml_orm_migration` custom blocks.
 * @param v OCaml custom block value.
 */
static void cdd_finalize_ocaml_orm_migration(value v) {
  struct cdd_wrap_ocaml_orm_migration *w = (struct cdd_wrap_ocaml_orm_migration *)Data_custom_val(v);
  if (w->ptr != NULL) {
    (void)ocaml_orm_mig_free(w->ptr);
    w->ptr = NULL;
  }
}

/**
 * @brief Pointer-identity comparator for `struct ocaml_orm_migration` custom blocks.
 * @param v1 First custom block.
 * @param v2 Second custom block.
 * @return -1, 0, or 1.
 */
static int cdd_compare_ocaml_orm_migration(value v1, value v2) {
  const struct cdd_wrap_ocaml_orm_migration *a = (const struct cdd_wrap_ocaml_orm_migration *)Data_custom_val(v1);
  const struct cdd_wrap_ocaml_orm_migration *b = (const struct cdd_wrap_ocaml_orm_migration *)Data_custom_val(v2);
  const void *pa = (const void *)a->ptr;
  const void *pb = (const void *)b->ptr;
  return (pa > pb) - (pa < pb);
}

/**
 * @brief Address hash callback for `struct ocaml_orm_migration` custom blocks.
 * @param v Custom block value.
 * @return Address-derived integer hash.
 */
static intnat cdd_hash_ocaml_orm_migration(value v) {
  const struct cdd_wrap_ocaml_orm_migration *w = (const struct cdd_wrap_ocaml_orm_migration *)Data_custom_val(v);
  return (intnat)(size_t)w->ptr;
}

/** @brief OCaml custom-block operations table for `struct ocaml_orm_migration`. */
static struct custom_operations cdd_ops_ocaml_orm_migration = {
  "cdd_ocaml.ocaml_orm_migration",
  cdd_finalize_ocaml_orm_migration,
  cdd_compare_ocaml_orm_migration,
  cdd_hash_ocaml_orm_migration,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

/**
 * @brief Boxes a `struct ocaml_orm_migration *` pointer into an OCaml custom block.
 * @param p C handle pointer to wrap.
 * @return Newly allocated OCaml custom block.
 */
static value cdd_box_ocaml_orm_migration(struct ocaml_orm_migration *p) {
  value v = caml_alloc_custom_mem(&cdd_ops_ocaml_orm_migration, sizeof(struct cdd_wrap_ocaml_orm_migration), 64u);
  struct cdd_wrap_ocaml_orm_migration *w = (struct cdd_wrap_ocaml_orm_migration *)Data_custom_val(v);
  w->ptr = p;
  return v;
}

/**
 * @brief Unboxes a `struct ocaml_orm_migration *` pointer from an OCaml custom block.
 * @param v OCaml custom block value.
 * @return Underlying C pointer (or NULL if already closed).
 */
static struct ocaml_orm_migration *cdd_unbox_ocaml_orm_migration(value v) {
  struct cdd_wrap_ocaml_orm_migration *w = (struct cdd_wrap_ocaml_orm_migration *)Data_custom_val(v);
  return w->ptr;
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_migration_of_ptr(value v);
#endif
/**
 * @brief Wraps a raw C pointer into boxed handle `ocaml_orm_migration`.
 * @param v OCaml `nativeint` pointer address.
 * @return Newly allocated OCaml custom block.
 */
value cdd_ocaml_ocaml_orm_migration_of_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(cdd_box_ocaml_orm_migration((struct ocaml_orm_migration *)Nativeint_val(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_migration_to_ptr(value v);
#endif
/**
 * @brief Extracts the raw C pointer from boxed handle `ocaml_orm_migration`.
 * @param v OCaml custom block value.
 * @return Boxed OCaml `nativeint` pointer address.
 */
value cdd_ocaml_ocaml_orm_migration_to_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(caml_copy_nativeint((intnat)cdd_unbox_ocaml_orm_migration(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_migration_is_valid(value v);
#endif
/**
 * @brief Checks whether boxed handle `ocaml_orm_migration` still wraps a non-NULL C pointer.
 * @param v OCaml custom block value.
 * @return `Val_bool(1)` when non-NULL, else `Val_bool(0)`.
 */
value cdd_ocaml_ocaml_orm_migration_is_valid(value v) {
  CAMLparam1(v);
  CAMLreturn(Val_bool(cdd_unbox_ocaml_orm_migration(v) != NULL));
}

/** @brief Boxed OCaml custom-block cell for `struct ocaml_orm_shard`. */
struct cdd_wrap_ocaml_orm_shard {
  struct ocaml_orm_shard *ptr; /**< Underlying C handle pointer (NULL when closed) */
};

/**
 * @brief GC finalizer for `struct ocaml_orm_shard` custom blocks.
 * @param v OCaml custom block value.
 */
static void cdd_finalize_ocaml_orm_shard(value v) {
  struct cdd_wrap_ocaml_orm_shard *w = (struct cdd_wrap_ocaml_orm_shard *)Data_custom_val(v);
  if (w->ptr != NULL) {
    (void)ocaml_orm_shard_free(w->ptr);
    w->ptr = NULL;
  }
}

/**
 * @brief Pointer-identity comparator for `struct ocaml_orm_shard` custom blocks.
 * @param v1 First custom block.
 * @param v2 Second custom block.
 * @return -1, 0, or 1.
 */
static int cdd_compare_ocaml_orm_shard(value v1, value v2) {
  const struct cdd_wrap_ocaml_orm_shard *a = (const struct cdd_wrap_ocaml_orm_shard *)Data_custom_val(v1);
  const struct cdd_wrap_ocaml_orm_shard *b = (const struct cdd_wrap_ocaml_orm_shard *)Data_custom_val(v2);
  const void *pa = (const void *)a->ptr;
  const void *pb = (const void *)b->ptr;
  return (pa > pb) - (pa < pb);
}

/**
 * @brief Address hash callback for `struct ocaml_orm_shard` custom blocks.
 * @param v Custom block value.
 * @return Address-derived integer hash.
 */
static intnat cdd_hash_ocaml_orm_shard(value v) {
  const struct cdd_wrap_ocaml_orm_shard *w = (const struct cdd_wrap_ocaml_orm_shard *)Data_custom_val(v);
  return (intnat)(size_t)w->ptr;
}

/** @brief OCaml custom-block operations table for `struct ocaml_orm_shard`. */
static struct custom_operations cdd_ops_ocaml_orm_shard = {
  "cdd_ocaml.ocaml_orm_shard",
  cdd_finalize_ocaml_orm_shard,
  cdd_compare_ocaml_orm_shard,
  cdd_hash_ocaml_orm_shard,
  custom_serialize_default,
  custom_deserialize_default,
  custom_compare_ext_default,
  custom_fixed_length_default
};

/**
 * @brief Boxes a `struct ocaml_orm_shard *` pointer into an OCaml custom block.
 * @param p C handle pointer to wrap.
 * @return Newly allocated OCaml custom block.
 */
static value cdd_box_ocaml_orm_shard(struct ocaml_orm_shard *p) {
  value v = caml_alloc_custom_mem(&cdd_ops_ocaml_orm_shard, sizeof(struct cdd_wrap_ocaml_orm_shard), 64u);
  struct cdd_wrap_ocaml_orm_shard *w = (struct cdd_wrap_ocaml_orm_shard *)Data_custom_val(v);
  w->ptr = p;
  return v;
}

/**
 * @brief Unboxes a `struct ocaml_orm_shard *` pointer from an OCaml custom block.
 * @param v OCaml custom block value.
 * @return Underlying C pointer (or NULL if already closed).
 */
static struct ocaml_orm_shard *cdd_unbox_ocaml_orm_shard(value v) {
  struct cdd_wrap_ocaml_orm_shard *w = (struct cdd_wrap_ocaml_orm_shard *)Data_custom_val(v);
  return w->ptr;
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_shard_of_ptr(value v);
#endif
/**
 * @brief Wraps a raw C pointer into boxed handle `ocaml_orm_shard`.
 * @param v OCaml `nativeint` pointer address.
 * @return Newly allocated OCaml custom block.
 */
value cdd_ocaml_ocaml_orm_shard_of_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(cdd_box_ocaml_orm_shard((struct ocaml_orm_shard *)Nativeint_val(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_shard_to_ptr(value v);
#endif
/**
 * @brief Extracts the raw C pointer from boxed handle `ocaml_orm_shard`.
 * @param v OCaml custom block value.
 * @return Boxed OCaml `nativeint` pointer address.
 */
value cdd_ocaml_ocaml_orm_shard_to_ptr(value v) {
  CAMLparam1(v);
  CAMLreturn(caml_copy_nativeint((intnat)cdd_unbox_ocaml_orm_shard(v)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_ocaml_orm_shard_is_valid(value v);
#endif
/**
 * @brief Checks whether boxed handle `ocaml_orm_shard` still wraps a non-NULL C pointer.
 * @param v OCaml custom block value.
 * @return `Val_bool(1)` when non-NULL, else `Val_bool(0)`.
 */
value cdd_ocaml_ocaml_orm_shard_is_valid(value v) {
  CAMLparam1(v);
  CAMLreturn(Val_bool(cdd_unbox_ocaml_orm_shard(v) != NULL));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_sizeof_ocaml_orm_pool_stats(value _unit);
#endif
/**
 * @brief Returns `sizeof(struct ocaml_orm_pool_stats)` as an OCaml integer.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte size.
 */
value cdd_ocaml_sizeof_ocaml_orm_pool_stats(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)sizeof(struct ocaml_orm_pool_stats)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_pool_stats_active_conns(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_pool_stats, active_conns)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_pool_stats_active_conns(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_pool_stats, active_conns)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_pool_stats_idle_conns(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_pool_stats, idle_conns)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_pool_stats_idle_conns(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_pool_stats, idle_conns)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_pool_stats_max_conns(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_pool_stats, max_conns)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_pool_stats_max_conns(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_pool_stats, max_conns)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_pool_stats_total_wait_ms(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_pool_stats, total_wait_ms)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_pool_stats_total_wait_ms(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_pool_stats, total_wait_ms)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_pool_stats_slow_query_count(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_pool_stats, slow_query_count)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_pool_stats_slow_query_count(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_pool_stats, slow_query_count)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_sizeof_ocaml_orm_decimal_pod(value _unit);
#endif
/**
 * @brief Returns `sizeof(struct ocaml_orm_decimal_pod)` as an OCaml integer.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte size.
 */
value cdd_ocaml_sizeof_ocaml_orm_decimal_pod(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)sizeof(struct ocaml_orm_decimal_pod)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_decimal_pod_limbs(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_decimal_pod, limbs)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_decimal_pod_limbs(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_decimal_pod, limbs)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_decimal_pod_scale(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_decimal_pod, scale)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_decimal_pod_scale(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_decimal_pod, scale)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_decimal_pod_sign(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_decimal_pod, sign)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_decimal_pod_sign(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_decimal_pod, sign)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_decimal_pod_is_nan(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_decimal_pod, is_nan)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_decimal_pod_is_nan(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_decimal_pod, is_nan)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_sizeof_ocaml_orm_cpy_info(value _unit);
#endif
/**
 * @brief Returns `sizeof(struct ocaml_orm_cpy_info)` as an OCaml integer.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte size.
 */
value cdd_ocaml_sizeof_ocaml_orm_cpy_info(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)sizeof(struct ocaml_orm_cpy_info)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_cpy_info_record_name(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_cpy_info, record_name)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_cpy_info_record_name(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_cpy_info, record_name)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_cpy_info_sql_table_name(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_cpy_info, sql_table_name)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_cpy_info_sql_table_name(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_cpy_info, sql_table_name)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_cpy_info_total_byte_size(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_cpy_info, total_byte_size)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_cpy_info_total_byte_size(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_cpy_info, total_byte_size)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_cpy_info_field_count(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_cpy_info, field_count)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_cpy_info_field_count(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_cpy_info, field_count)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_cpy_info_has_exec_sql(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_cpy_info, has_exec_sql)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_cpy_info_has_exec_sql(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_cpy_info, has_exec_sql)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_sizeof_ocaml_orm_col_info(value _unit);
#endif
/**
 * @brief Returns `sizeof(struct ocaml_orm_col_info)` as an OCaml integer.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte size.
 */
value cdd_ocaml_sizeof_ocaml_orm_col_info(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)sizeof(struct ocaml_orm_col_info)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_col_info_name(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_col_info, name)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_col_info_name(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_col_info, name)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_col_info_cobol_name(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_col_info, cobol_name)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_col_info_cobol_name(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_col_info, cobol_name)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_col_info_col_type(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_col_info, col_type)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_col_info_col_type(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_col_info, col_type)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_col_info_usage(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_col_info, usage)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_col_info_usage(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_col_info, usage)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_col_info_byte_offset(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_col_info, byte_offset)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_col_info_byte_offset(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_col_info, byte_offset)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_col_info_byte_size(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_col_info, byte_size)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_col_info_byte_size(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_col_info, byte_size)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_col_info_precision(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_col_info, precision)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_col_info_precision(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_col_info, precision)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_col_info_scale(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_col_info, scale)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_col_info_scale(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_col_info, scale)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_col_info_is_signed(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_col_info, is_signed)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_col_info_is_signed(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_col_info, is_signed)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_col_info_is_nullable(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_col_info, is_nullable)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_col_info_is_nullable(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_col_info, is_nullable)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_col_info_is_pk(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_col_info, is_pk)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_col_info_is_pk(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_col_info, is_pk)));
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_offsetof_ocaml_orm_col_info_condition_cnt(value _unit);
#endif
/**
 * @brief Returns `offsetof(struct ocaml_orm_col_info, condition_cnt)` as an OCaml int.
 * @param _unit OCaml unit value.
 * @return Tagged OCaml byte offset.
 */
value cdd_ocaml_offsetof_ocaml_orm_col_info_condition_cnt(value _unit) {
  CAMLparam1(_unit);
  (void)_unit;
  CAMLreturn(Val_long((long)offsetof(struct ocaml_orm_col_info, condition_cnt)));
}

/**
 * @brief Converts `struct ocaml_orm_pool_stats` into an OCaml record value.
 * @param src Non-NULL C struct pointer.
 * @return Newly allocated OCaml record.
 */
static value cdd_c_to_ml_ocaml_orm_pool_stats(const struct ocaml_orm_pool_stats *src) {
  CAMLparam0();
  CAMLlocal3(_rec, _fv, _arr);
  size_t _ai;
  (void)_arr;
  (void)_ai;
  _rec = caml_alloc_tuple(5u);
    _fv = caml_copy_int64((int64_t)(src->active_conns));
  Store_field(_rec, 0u, _fv);
    _fv = caml_copy_int64((int64_t)(src->idle_conns));
  Store_field(_rec, 1u, _fv);
    _fv = caml_copy_int64((int64_t)(src->max_conns));
  Store_field(_rec, 2u, _fv);
    _fv = caml_copy_int64((int64_t)(src->total_wait_ms));
  Store_field(_rec, 3u, _fv);
    _fv = caml_copy_int64((int64_t)(src->slow_query_count));
  Store_field(_rec, 4u, _fv);
  CAMLreturn(_rec);
}

/**
 * @brief Converts `struct ocaml_orm_decimal_pod` into an OCaml record value.
 * @param src Non-NULL C struct pointer.
 * @return Newly allocated OCaml record.
 */
static value cdd_c_to_ml_ocaml_orm_decimal_pod(const struct ocaml_orm_decimal_pod *src) {
  CAMLparam0();
  CAMLlocal3(_rec, _fv, _arr);
  size_t _ai;
  (void)_arr;
  (void)_ai;
  _rec = caml_alloc_tuple(4u);
  _arr = caml_alloc_tuple(4u);
  for (_ai = 0; _ai < 4u; _ai++) {
    _fv = caml_copy_int64((int64_t)(src->limbs[_ai]));
    Store_field(_arr, _ai, _fv);
  }
  Store_field(_rec, 0u, _arr);
    _fv = caml_copy_int32((int32_t)(src->scale));
  Store_field(_rec, 1u, _fv);
    _fv = caml_copy_int32((int32_t)(src->sign));
  Store_field(_rec, 2u, _fv);
    _fv = caml_copy_int32((int32_t)(src->is_nan));
  Store_field(_rec, 3u, _fv);
  CAMLreturn(_rec);
}

/**
 * @brief Populates `struct ocaml_orm_decimal_pod` from an OCaml record value.
 * @param v OCaml record value.
 * @param dst Destination C struct pointer.
 */
static void cdd_ml_to_c_ocaml_orm_decimal_pod(value v, struct ocaml_orm_decimal_pod *dst) {
  size_t _ai;
  (void)_ai;
  memset(dst, 0, sizeof(*dst));
  for (_ai = 0; _ai < 4u; _ai++) {
  dst->limbs[_ai] = (uint32_t)Int64_val(Field(Field(v, 0u), _ai));
  }
  dst->scale = (int32_t)Int32_val(Field(v, 1u));
  dst->sign = (int32_t)Int32_val(Field(v, 2u));
  dst->is_nan = (int32_t)Int32_val(Field(v, 3u));
}

/**
 * @brief Converts `struct ocaml_orm_cpy_info` into an OCaml record value.
 * @param src Non-NULL C struct pointer.
 * @return Newly allocated OCaml record.
 */
static value cdd_c_to_ml_ocaml_orm_cpy_info(const struct ocaml_orm_cpy_info *src) {
  CAMLparam0();
  CAMLlocal3(_rec, _fv, _arr);
  size_t _ai;
  (void)_arr;
  (void)_ai;
  _rec = caml_alloc_tuple(5u);
  _fv = caml_copy_string(src->record_name);
  Store_field(_rec, 0u, _fv);
  _fv = caml_copy_string(src->sql_table_name);
  Store_field(_rec, 1u, _fv);
    _fv = caml_copy_int64((int64_t)(src->total_byte_size));
  Store_field(_rec, 2u, _fv);
    _fv = caml_copy_int64((int64_t)(src->field_count));
  Store_field(_rec, 3u, _fv);
    _fv = caml_copy_int32((int32_t)(src->has_exec_sql));
  Store_field(_rec, 4u, _fv);
  CAMLreturn(_rec);
}

/**
 * @brief Converts `struct ocaml_orm_col_info` into an OCaml record value.
 * @param src Non-NULL C struct pointer.
 * @return Newly allocated OCaml record.
 */
static value cdd_c_to_ml_ocaml_orm_col_info(const struct ocaml_orm_col_info *src) {
  CAMLparam0();
  CAMLlocal3(_rec, _fv, _arr);
  size_t _ai;
  (void)_arr;
  (void)_ai;
  _rec = caml_alloc_tuple(12u);
  _fv = caml_copy_string(src->name);
  Store_field(_rec, 0u, _fv);
  _fv = caml_copy_string(src->cobol_name);
  Store_field(_rec, 1u, _fv);
    _fv = caml_copy_int32((int32_t)(src->col_type));
  Store_field(_rec, 2u, _fv);
    _fv = caml_copy_int32((int32_t)(src->usage));
  Store_field(_rec, 3u, _fv);
    _fv = caml_copy_int32((int32_t)(src->byte_offset));
  Store_field(_rec, 4u, _fv);
    _fv = caml_copy_int32((int32_t)(src->byte_size));
  Store_field(_rec, 5u, _fv);
    _fv = caml_copy_int32((int32_t)(src->precision));
  Store_field(_rec, 6u, _fv);
    _fv = caml_copy_int32((int32_t)(src->scale));
  Store_field(_rec, 7u, _fv);
    _fv = caml_copy_int32((int32_t)(src->is_signed));
  Store_field(_rec, 8u, _fv);
    _fv = caml_copy_int32((int32_t)(src->is_nullable));
  Store_field(_rec, 9u, _fv);
    _fv = caml_copy_int32((int32_t)(src->is_pk));
  Store_field(_rec, 10u, _fv);
    _fv = caml_copy_int32((int32_t)(src->condition_cnt));
  Store_field(_rec, 11u, _fv);
  CAMLreturn(_rec);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_error_to_string(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_error_to_string`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_error_to_string(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  ocaml_orm_error_t _in_0;
  const char * _out_1 = (const char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (ocaml_orm_error_t)Long_val(_p0);
  _rc = ocaml_orm_error_to_string(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_1 ? _out_1 : "");
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_error_from_c_orm(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_error_from_c_orm`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_error_from_c_orm(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  int32_t _in_0;
  ocaml_orm_error_t _out_1 = (ocaml_orm_error_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (int32_t)Int32_val(_p0);
  _rc = ocaml_orm_error_from_c_orm(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = Val_long((long)(_out_1));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_test_set_fail_alloc_at(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_test_set_fail_alloc_at`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_test_set_fail_alloc_at(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  int32_t _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (int32_t)Int32_val(_p0);
  _rc = ocaml_orm_test_set_fail_alloc_at(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_test_reset_alloc(value _unit);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_test_reset_alloc`.
 * @param _unit OCaml unit value.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_test_reset_alloc(value _unit) {
  CAMLparam1(_unit);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  int64_t _out_0 = (int64_t)0;
  (void)_tup;
  (void)_vtmp;
  (void)_unit;
  _rc = ocaml_orm_test_reset_alloc(&_out_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int64((int64_t)(_out_0));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_version(value _unit);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_version`.
 * @param _unit OCaml unit value.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_version(value _unit) {
  CAMLparam1(_unit);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const char * _out_0 = (const char *)0;
  (void)_tup;
  (void)_vtmp;
  (void)_unit;
  _rc = ocaml_orm_version(&_out_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_0 ? _out_0 : "");
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_connect(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_connect`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_connect(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  struct ocaml_orm_db * _out_1 = (struct ocaml_orm_db *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_connect((const char *)_in_0, &_out_1);
  caml_acquire_runtime_system();
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_db(_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_disconnect(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_disconnect`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_disconnect(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  caml_release_runtime_system();
  _rc = ocaml_orm_disconnect(_in_0);
  caml_acquire_runtime_system();
  {
    struct cdd_wrap_ocaml_orm_db *_dw = (struct cdd_wrap_ocaml_orm_db *)Data_custom_val(_p0);
    _dw->ptr = NULL;
  }
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_db_is_open(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_db_is_open`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_db_is_open(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_db * _in_0;
  int32_t _out_1 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _rc = ocaml_orm_db_is_open(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_1));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_exec_raw(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_exec_raw`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_exec_raw(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  char *_in_1 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_exec_raw(_in_0, (const char *)_in_1);
  caml_acquire_runtime_system();
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_last_insert_rowid(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_last_insert_rowid`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_last_insert_rowid(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  int64_t _out_1 = (int64_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _rc = ocaml_orm_last_insert_rowid(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int64((int64_t)(_out_1));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_escape_string(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_escape_string`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_escape_string(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  char *_in_1 = NULL;
  char * _out_2 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_escape_string(_in_0, (const char *)_in_1, &_out_2);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_2 ? _out_2 : "");
    if (_out_2) CDD_OCAML_FREE_HEAP(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_last_error(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_last_error`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_last_error(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const char * _out_1 = (const char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _rc = ocaml_orm_last_error(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_1 ? _out_1 : "");
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_last_trace(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_last_trace`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_last_trace(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const char * _out_1 = (const char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _rc = ocaml_orm_last_trace(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_1 ? _out_1 : "");
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_enable_stmt_cache(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_enable_stmt_cache`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_enable_stmt_cache(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  size_t _in_1;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _rc = ocaml_orm_enable_stmt_cache(_in_0, _in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_disable_stmt_cache(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_disable_stmt_cache`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_disable_stmt_cache(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _rc = ocaml_orm_disable_stmt_cache(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_session_enable_identity_map(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_session_enable_identity_map`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_session_enable_identity_map(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _rc = ocaml_orm_session_enable_identity_map(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_session_sync(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_session_sync`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_session_sync(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _rc = ocaml_orm_session_sync(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_set_timezone(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_set_timezone`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_set_timezone(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  int32_t _in_1;
  char *_in_2 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_set_timezone(_in_0, _in_1, (const char *)_in_2);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_get_timezone(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_get_timezone`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_get_timezone(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_db * _in_0;
  int32_t _out_1 = (int32_t)0;
  const char * _out_2 = (const char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _rc = ocaml_orm_get_timezone(_in_0, &_out_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _tup = caml_alloc_tuple(2u);
  {
    _vtmp = caml_copy_int32((int32_t)(_out_1));
    Store_field(_tup, 0u, _vtmp);
  }
  {
    _vtmp = caml_copy_string(_out_2 ? _out_2 : "");
    Store_field(_tup, 1u, _vtmp);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _tup);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_set_slow_query_ms(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_set_slow_query_ms`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_set_slow_query_ms(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  int32_t _in_1;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _rc = ocaml_orm_set_slow_query_ms(_in_0, _in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_pool_create(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_pool_create`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_pool_create(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  int32_t _in_1;
  int32_t _in_2;
  int32_t _in_3;
  struct ocaml_orm_pool * _out_4 = (struct ocaml_orm_pool *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  _in_1 = (int32_t)Int32_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _in_3 = (int32_t)Int32_val(_p3);
  caml_release_runtime_system();
  _rc = ocaml_orm_pool_create((const char *)_in_0, _in_1, _in_2, _in_3, &_out_4);
  caml_acquire_runtime_system();
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_pool(_out_4);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_pool_acquire(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_pool_acquire`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_pool_acquire(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_pool * _in_0;
  struct ocaml_orm_db * _out_1 = (struct ocaml_orm_db *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_pool *)cdd_unbox_ocaml_orm_pool(_p0);
  caml_release_runtime_system();
  _rc = ocaml_orm_pool_acquire(_in_0, &_out_1);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_db(_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_pool_release(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_pool_release`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_pool_release(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_pool * _in_0;
  struct ocaml_orm_db * _in_1;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_pool *)cdd_unbox_ocaml_orm_pool(_p0);
  _in_1 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p1);
  caml_release_runtime_system();
  _rc = ocaml_orm_pool_release(_in_0, _in_1);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_pool_telemetry(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_pool_telemetry`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_pool_telemetry(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_pool * _in_0;
  struct ocaml_orm_pool_stats _out_1;
  (void)_tup;
  (void)_vtmp;
  memset(&_out_1, 0, sizeof(_out_1));
  _in_0 = (struct ocaml_orm_pool *)cdd_unbox_ocaml_orm_pool(_p0);
  _rc = ocaml_orm_pool_telemetry(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_c_to_ml_ocaml_orm_pool_stats(&_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_pool_destroy(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_pool_destroy`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_pool_destroy(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_pool * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_pool *)cdd_unbox_ocaml_orm_pool(_p0);
  caml_release_runtime_system();
  _rc = ocaml_orm_pool_destroy(_in_0);
  caml_acquire_runtime_system();
  {
    struct cdd_wrap_ocaml_orm_pool *_dw = (struct cdd_wrap_ocaml_orm_pool *)Data_custom_val(_p0);
    _dw->ptr = NULL;
  }
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_tx_begin(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_tx_begin`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_tx_begin(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  caml_release_runtime_system();
  _rc = ocaml_orm_tx_begin(_in_0);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_tx_commit(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_tx_commit`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_tx_commit(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  caml_release_runtime_system();
  _rc = ocaml_orm_tx_commit(_in_0);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_tx_rollback(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_tx_rollback`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_tx_rollback(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  caml_release_runtime_system();
  _rc = ocaml_orm_tx_rollback(_in_0);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_tx_savepoint(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_tx_savepoint`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_tx_savepoint(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  char *_in_1 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_tx_savepoint(_in_0, (const char *)_in_1);
  caml_acquire_runtime_system();
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_tx_release_savepoint(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_tx_release_savepoint`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_tx_release_savepoint(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  char *_in_1 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_tx_release_savepoint(_in_0, (const char *)_in_1);
  caml_acquire_runtime_system();
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_tx_rollback_to_savepoint(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_tx_rollback_to_savepoint`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_tx_rollback_to_savepoint(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  char *_in_1 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_tx_rollback_to_savepoint(_in_0, (const char *)_in_1);
  caml_acquire_runtime_system();
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_prepare(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_prepare`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_prepare(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  char *_in_1 = NULL;
  struct ocaml_orm_stmt * _out_2 = (struct ocaml_orm_stmt *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_stmt_prepare(_in_0, (const char *)_in_1, &_out_2);
  caml_acquire_runtime_system();
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_stmt(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_prepare_cached(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_prepare_cached`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_prepare_cached(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  char *_in_1 = NULL;
  struct ocaml_orm_stmt * _out_2 = (struct ocaml_orm_stmt *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_stmt_prepare_cached(_in_0, (const char *)_in_1, &_out_2);
  caml_acquire_runtime_system();
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_stmt(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_step(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_step`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_step(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _out_1 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  caml_release_runtime_system();
  _rc = ocaml_orm_stmt_step(_in_0, &_out_1);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_1));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_reset(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_reset`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_reset(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _rc = ocaml_orm_stmt_reset(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_finalize(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_finalize`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_finalize(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _rc = ocaml_orm_stmt_finalize(_in_0);
  {
    struct cdd_wrap_ocaml_orm_stmt *_dw = (struct cdd_wrap_ocaml_orm_stmt *)Data_custom_val(_p0);
    _dw->ptr = NULL;
  }
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_bind_null(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_bind_null`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_bind_null(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _rc = ocaml_orm_stmt_bind_null(_in_0, _in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_bind_bool(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_bind_bool`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_bind_bool(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  int32_t _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_stmt_bind_bool(_in_0, _in_1, _in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_bind_i32(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_bind_i32`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_bind_i32(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  int32_t _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_stmt_bind_i32(_in_0, _in_1, _in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_bind_i64(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_bind_i64`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_bind_i64(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  int64_t _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _in_2 = (int64_t)Int64_val(_p2);
  _rc = ocaml_orm_stmt_bind_i64(_in_0, _in_1, _in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_bind_f64(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_bind_f64`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_bind_f64(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  double _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _in_2 = (double)Double_val(_p2);
  _rc = ocaml_orm_stmt_bind_f64(_in_0, _in_1, _in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_bind_text(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_bind_text`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_bind_text(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  char *_in_2 = NULL;
  size_t _in_3;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  _in_3 = (size_t)Long_val(_p3);
  _rc = ocaml_orm_stmt_bind_text(_in_0, _in_1, (const char *)_in_2, _in_3);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_bind_blob(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_bind_blob`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_bind_blob(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  uint8_t *_in_2 = NULL;
  size_t _in_3;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  {
    size_t _blen = caml_string_length(_p2);
    _in_2 = (uint8_t *)CDD_OCAML_MALLOC(_blen + 1u);
    if (_in_2) {
      memcpy(_in_2, Bytes_val(_p2), _blen);
      _in_2[_blen] = 0u;
    }
  }
  _in_3 = (size_t)Long_val(_p3);
  _rc = ocaml_orm_stmt_bind_blob(_in_0, _in_1, (const uint8_t *)_in_2, _in_3);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_bind_bigblob(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_bind_bigblob`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_bind_bigblob(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  const ocaml_orm_bigbytes_t * _in_2;
  size_t _in_3;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _in_2 = (const ocaml_orm_bigbytes_t *)Caml_ba_data_val(_p2);
  _in_3 = (size_t)Long_val(_p3);
  _rc = ocaml_orm_stmt_bind_bigblob(_in_0, _in_1, _in_2, _in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_bind_decimal(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_bind_decimal`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_bind_decimal(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  struct ocaml_orm_decimal_pod _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p2, &_in_2);
  _rc = ocaml_orm_stmt_bind_decimal(_in_0, _in_1, &_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_col_count(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_col_count`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_col_count(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _out_1 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _rc = ocaml_orm_stmt_col_count(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_1));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_col_name(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_col_name`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_col_name(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  const char * _out_2 = (const char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _rc = ocaml_orm_stmt_col_name(_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_2 ? _out_2 : "");
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_col_is_null(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_col_is_null`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_col_is_null(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  int32_t _out_2 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _rc = ocaml_orm_stmt_col_is_null(_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_2));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_col_bool(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_col_bool`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_col_bool(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  int32_t _out_2 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _rc = ocaml_orm_stmt_col_bool(_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_2));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_col_i32(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_col_i32`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_col_i32(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  int32_t _out_2 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _rc = ocaml_orm_stmt_col_i32(_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_2));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_col_i64(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_col_i64`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_col_i64(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  int64_t _out_2 = (int64_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _rc = ocaml_orm_stmt_col_i64(_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int64((int64_t)(_out_2));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_col_f64(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_col_f64`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_col_f64(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  double _out_2 = (double)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _rc = ocaml_orm_stmt_col_f64(_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_double((double)(_out_2));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_col_text(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_col_text`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_col_text(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  const char * _out_2 = (const char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _rc = ocaml_orm_stmt_col_text(_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_2 ? _out_2 : "");
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_col_blob(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_col_blob`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_col_blob(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  uint8_t *_out_2 = NULL;
  size_t _out_3 = 0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _rc = ocaml_orm_stmt_col_blob(_in_0, _in_1, &_out_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_alloc_initialized_string(_out_3, _out_2 ? (const char *)_out_2 : "");
    if (_out_2) CDD_OCAML_FREE_HEAP(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_col_bigblob_into(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_col_bigblob_into`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_col_bigblob_into(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  ocaml_orm_bigbytes_t * _in_2;
  size_t _in_3;
  size_t _out_4 = (size_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _in_2 = (ocaml_orm_bigbytes_t *)Caml_ba_data_val(_p2);
  _in_3 = (size_t)Long_val(_p3);
  _rc = ocaml_orm_stmt_col_bigblob_into(_in_0, _in_1, _in_2, _in_3, &_out_4);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = Val_long((long)(_out_4));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_stmt_col_decimal(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_stmt_col_decimal`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_stmt_col_decimal(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_stmt * _in_0;
  int32_t _in_1;
  struct ocaml_orm_decimal_pod _out_2;
  (void)_tup;
  (void)_vtmp;
  memset(&_out_2, 0, sizeof(_out_2));
  _in_0 = (struct ocaml_orm_stmt *)cdd_unbox_ocaml_orm_stmt(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _rc = ocaml_orm_stmt_col_decimal(_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_c_to_ml_ocaml_orm_decimal_pod(&_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_new(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_new`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_new(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  struct ocaml_orm_schema * _out_1 = (struct ocaml_orm_schema *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_schema_new((const char *)_in_0, &_out_1);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_schema(_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_add_col(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5, value _p6, value _p7);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_add_col`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @param _p5 Input OCaml value 5.
 * @param _p6 Input OCaml value 6.
 * @param _p7 Input OCaml value 7.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_add_col(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5, value _p6, value _p7) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLxparam3(_p5, _p6, _p7);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_schema * _in_0;
  char *_in_1 = NULL;
  ocaml_orm_col_type_t _in_2;
  int32_t _in_3;
  int32_t _in_4;
  int32_t _in_5;
  int32_t _in_6;
  int32_t _in_7;
  int32_t _out_8 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  _in_2 = (ocaml_orm_col_type_t)Long_val(_p2);
  _in_3 = (int32_t)Int32_val(_p3);
  _in_4 = (int32_t)Int32_val(_p4);
  _in_5 = (int32_t)Int32_val(_p5);
  _in_6 = (int32_t)Int32_val(_p6);
  _in_7 = (int32_t)Int32_val(_p7);
  _rc = ocaml_orm_schema_add_col(_in_0, (const char *)_in_1, _in_2, _in_3, _in_4, _in_5, _in_6, _in_7, &_out_8);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_8));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_add_col_byte(value *argv, int argn);
#endif
/**
 * @brief Bytecode trampoline (>5 arguments) for `ocaml_orm_schema_add_col`.
 * @param argv OCaml bytecode argument vector.
 * @param argn Argument count (8).
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_add_col_byte(value *argv, int argn) {
  (void)argn;
  return cdd_ocaml_nat_ocaml_orm_schema_add_col(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], argv[7]);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_set_version_col(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_set_version_col`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_set_version_col(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_schema * _in_0;
  int32_t _in_1;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _rc = ocaml_orm_schema_set_version_col(_in_0, _in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_add_relation(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5, value _p6, value _p7, value _p8);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_add_relation`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @param _p5 Input OCaml value 5.
 * @param _p6 Input OCaml value 6.
 * @param _p7 Input OCaml value 7.
 * @param _p8 Input OCaml value 8.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_add_relation(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5, value _p6, value _p7, value _p8) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLxparam4(_p5, _p6, _p7, _p8);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_schema * _in_0;
  char *_in_1 = NULL;
  ocaml_orm_rel_kind_t _in_2;
  const struct ocaml_orm_schema * _in_3;
  char *_in_4 = NULL;
  char *_in_5 = NULL;
  char *_in_6 = NULL;
  char *_in_7 = NULL;
  char *_in_8 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  _in_2 = (ocaml_orm_rel_kind_t)Long_val(_p2);
  _in_3 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p3);
  {
    size_t _slen = caml_string_length(_p4);
    _in_4 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_4) {
      memcpy(_in_4, String_val(_p4), _slen);
      _in_4[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p5);
    _in_5 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_5) {
      memcpy(_in_5, String_val(_p5), _slen);
      _in_5[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p6);
    _in_6 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_6) {
      memcpy(_in_6, String_val(_p6), _slen);
      _in_6[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p7);
    _in_7 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_7) {
      memcpy(_in_7, String_val(_p7), _slen);
      _in_7[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p8);
    _in_8 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_8) {
      memcpy(_in_8, String_val(_p8), _slen);
      _in_8[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_schema_add_relation(_in_0, (const char *)_in_1, _in_2, _in_3, (const char *)_in_4, (const char *)_in_5, (const char *)_in_6, (const char *)_in_7, (const char *)_in_8);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if (_in_4) CDD_OCAML_FREE_HEAP(_in_4);
  if (_in_5) CDD_OCAML_FREE_HEAP(_in_5);
  if (_in_6) CDD_OCAML_FREE_HEAP(_in_6);
  if (_in_7) CDD_OCAML_FREE_HEAP(_in_7);
  if (_in_8) CDD_OCAML_FREE_HEAP(_in_8);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_add_relation_byte(value *argv, int argn);
#endif
/**
 * @brief Bytecode trampoline (>5 arguments) for `ocaml_orm_schema_add_relation`.
 * @param argv OCaml bytecode argument vector.
 * @param argn Argument count (9).
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_add_relation_byte(value *argv, int argn) {
  (void)argn;
  return cdd_ocaml_nat_ocaml_orm_schema_add_relation(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], argv[7], argv[8]);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_seal(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_seal`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_seal(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_schema * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p0);
  _rc = ocaml_orm_schema_seal(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_free(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_free`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_free(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_schema * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p0);
  _rc = ocaml_orm_schema_free(_in_0);
  {
    struct cdd_wrap_ocaml_orm_schema *_dw = (struct cdd_wrap_ocaml_orm_schema *)Data_custom_val(_p0);
    _dw->ptr = NULL;
  }
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_new(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_new`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_new(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_schema * _in_0;
  size_t _in_1;
  struct ocaml_orm_row_buf * _out_2 = (struct ocaml_orm_row_buf *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _rc = ocaml_orm_row_buf_new(_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_row_buf(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_count(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_count`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_count(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_row_buf * _in_0;
  size_t _out_1 = (size_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _rc = ocaml_orm_row_buf_count(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = Val_long((long)(_out_1));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_free(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_free`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_free(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_row_buf * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _rc = ocaml_orm_row_buf_free(_in_0);
  {
    struct cdd_wrap_ocaml_orm_row_buf *_dw = (struct cdd_wrap_ocaml_orm_row_buf *)Data_custom_val(_p0);
    _dw->ptr = NULL;
  }
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_set_null(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_set_null`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_set_null(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_row_buf_set_null(_in_0, _in_1, _in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_set_bool(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_set_bool`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_set_bool(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  int32_t _in_3;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _in_3 = (int32_t)Int32_val(_p3);
  _rc = ocaml_orm_row_buf_set_bool(_in_0, _in_1, _in_2, _in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_set_i32(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_set_i32`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_set_i32(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  int32_t _in_3;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _in_3 = (int32_t)Int32_val(_p3);
  _rc = ocaml_orm_row_buf_set_i32(_in_0, _in_1, _in_2, _in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_set_i64(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_set_i64`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_set_i64(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  int64_t _in_3;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _in_3 = (int64_t)Int64_val(_p3);
  _rc = ocaml_orm_row_buf_set_i64(_in_0, _in_1, _in_2, _in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_set_f64(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_set_f64`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_set_f64(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  double _in_3;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _in_3 = (double)Double_val(_p3);
  _rc = ocaml_orm_row_buf_set_f64(_in_0, _in_1, _in_2, _in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_set_text(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_set_text`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_set_text(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  char *_in_3 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  {
    size_t _slen = caml_string_length(_p3);
    _in_3 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_3) {
      memcpy(_in_3, String_val(_p3), _slen);
      _in_3[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_row_buf_set_text(_in_0, _in_1, _in_2, (const char *)_in_3);
  if (_in_3) CDD_OCAML_FREE_HEAP(_in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_set_blob(value _p0, value _p1, value _p2, value _p3, value _p4);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_set_blob`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_set_blob(value _p0, value _p1, value _p2, value _p3, value _p4) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  uint8_t *_in_3 = NULL;
  size_t _in_4;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  {
    size_t _blen = caml_string_length(_p3);
    _in_3 = (uint8_t *)CDD_OCAML_MALLOC(_blen + 1u);
    if (_in_3) {
      memcpy(_in_3, Bytes_val(_p3), _blen);
      _in_3[_blen] = 0u;
    }
  }
  _in_4 = (size_t)Long_val(_p4);
  _rc = ocaml_orm_row_buf_set_blob(_in_0, _in_1, _in_2, (const uint8_t *)_in_3, _in_4);
  if (_in_3) CDD_OCAML_FREE_HEAP(_in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_set_decimal(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_set_decimal`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_set_decimal(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  struct ocaml_orm_decimal_pod _in_3;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p3, &_in_3);
  _rc = ocaml_orm_row_buf_set_decimal(_in_0, _in_1, _in_2, &_in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_is_null(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_is_null`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_is_null(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  int32_t _out_3 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_row_buf_is_null(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_3));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_get_bool(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_get_bool`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_get_bool(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  int32_t _out_3 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_row_buf_get_bool(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_3));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_get_i32(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_get_i32`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_get_i32(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  int32_t _out_3 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_row_buf_get_i32(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_3));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_get_i64(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_get_i64`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_get_i64(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  int64_t _out_3 = (int64_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_row_buf_get_i64(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int64((int64_t)(_out_3));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_get_f64(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_get_f64`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_get_f64(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  double _out_3 = (double)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_row_buf_get_f64(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_double((double)(_out_3));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_get_text(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_get_text`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_get_text(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  const char * _out_3 = (const char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_row_buf_get_text(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_3 ? _out_3 : "");
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_get_blob(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_get_blob`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_get_blob(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  uint8_t *_out_3 = NULL;
  size_t _out_4 = 0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_row_buf_get_blob(_in_0, _in_1, _in_2, &_out_3, &_out_4);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_alloc_initialized_string(_out_4, _out_3 ? (const char *)_out_3 : "");
    if (_out_3) CDD_OCAML_FREE_HEAP(_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_row_buf_get_decimal(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_row_buf_get_decimal`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_row_buf_get_decimal(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_row_buf * _in_0;
  size_t _in_1;
  int32_t _in_2;
  struct ocaml_orm_decimal_pod _out_3;
  (void)_tup;
  (void)_vtmp;
  memset(&_out_3, 0, sizeof(_out_3));
  _in_0 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_row_buf_get_decimal(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_c_to_ml_ocaml_orm_decimal_pod(&_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_emit_create_table_sql(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_emit_create_table_sql`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_emit_create_table_sql(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_schema * _in_0;
  ocaml_orm_dialect_t _in_1;
  char * _out_2 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p0);
  _in_1 = (ocaml_orm_dialect_t)Long_val(_p1);
  _rc = ocaml_orm_schema_emit_create_table_sql(_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_2 ? _out_2 : "");
    if (_out_2) CDD_OCAML_FREE_HEAP(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_create_table(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_create_table`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_create_table(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  ocaml_orm_dialect_t _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (ocaml_orm_dialect_t)Long_val(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_create_table(_in_0, _in_1, _in_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_validate(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_validate`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_validate(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_schema * _in_0;
  const struct ocaml_orm_row_buf * _in_1;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p0);
  _in_1 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p1);
  _rc = ocaml_orm_schema_validate(_in_0, _in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_insert(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_insert`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_insert(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  const struct ocaml_orm_row_buf * _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_insert(_in_0, _in_1, _in_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_insert_batch(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_insert_batch`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_insert_batch(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  const struct ocaml_orm_row_buf * _in_2;
  size_t _in_3;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p2);
  _in_3 = (size_t)Long_val(_p3);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_insert_batch(_in_0, _in_1, _in_2, _in_3);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_save(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_save`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_save(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  const struct ocaml_orm_row_buf * _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_save(_in_0, _in_1, _in_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_upsert(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_upsert`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_upsert(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  const struct ocaml_orm_row_buf * _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_upsert(_in_0, _in_1, _in_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_upsert_batch(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_upsert_batch`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_upsert_batch(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  const struct ocaml_orm_row_buf * _in_2;
  size_t _in_3;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p2);
  _in_3 = (size_t)Long_val(_p3);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_upsert_batch(_in_0, _in_1, _in_2, _in_3);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_find_by_i32(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_find_by_i32`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_find_by_i32(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  int32_t _in_2;
  struct ocaml_orm_row_buf * _out_3 = (struct ocaml_orm_row_buf *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_find_by_i32(_in_0, _in_1, _in_2, &_out_3);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_row_buf(_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_find_by_str(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_find_by_str`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_find_by_str(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  char *_in_2 = NULL;
  struct ocaml_orm_row_buf * _out_3 = (struct ocaml_orm_row_buf *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_find_by_str(_in_0, _in_1, (const char *)_in_2, &_out_3);
  caml_acquire_runtime_system();
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_row_buf(_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_find_by_decimal(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_find_by_decimal`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_find_by_decimal(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  struct ocaml_orm_decimal_pod _in_2;
  struct ocaml_orm_row_buf * _out_3 = (struct ocaml_orm_row_buf *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p2, &_in_2);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_find_by_decimal(_in_0, _in_1, &_in_2, &_out_3);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_row_buf(_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_find_by_composite(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_find_by_composite`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_find_by_composite(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  const struct ocaml_orm_row_buf * _in_2;
  struct ocaml_orm_row_buf * _out_3 = (struct ocaml_orm_row_buf *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_find_by_composite(_in_0, _in_1, _in_2, &_out_3);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_row_buf(_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_find_for_update_i32(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_find_for_update_i32`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_find_for_update_i32(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  int32_t _in_2;
  struct ocaml_orm_row_buf * _out_3 = (struct ocaml_orm_row_buf *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_find_for_update_i32(_in_0, _in_1, _in_2, &_out_3);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_row_buf(_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_find_for_update_str(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_find_for_update_str`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_find_for_update_str(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  char *_in_2 = NULL;
  struct ocaml_orm_row_buf * _out_3 = (struct ocaml_orm_row_buf *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_find_for_update_str(_in_0, _in_1, (const char *)_in_2, &_out_3);
  caml_acquire_runtime_system();
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_row_buf(_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_exists_i32(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_exists_i32`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_exists_i32(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  int32_t _in_2;
  int32_t _out_3 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_exists_i32(_in_0, _in_1, _in_2, &_out_3);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_3));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_exists_str(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_exists_str`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_exists_str(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  char *_in_2 = NULL;
  int32_t _out_3 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_exists_str(_in_0, _in_1, (const char *)_in_2, &_out_3);
  caml_acquire_runtime_system();
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_3));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_find_all(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_find_all`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_find_all(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  struct ocaml_orm_row_buf * _out_2 = (struct ocaml_orm_row_buf *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_find_all(_in_0, _in_1, &_out_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_row_buf(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_iter_open(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_iter_open`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_iter_open(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  char *_in_2 = NULL;
  size_t _in_3;
  struct ocaml_orm_iter * _out_4 = (struct ocaml_orm_iter *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  _in_3 = (size_t)Long_val(_p3);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_iter_open(_in_0, _in_1, (const char *)_in_2, _in_3, &_out_4);
  caml_acquire_runtime_system();
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_iter(_out_4);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_iter_next(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_iter_next`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_iter_next(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_iter * _in_0;
  struct ocaml_orm_row_buf * _out_1 = (struct ocaml_orm_row_buf *)0;
  size_t _out_2 = (size_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_iter *)cdd_unbox_ocaml_orm_iter(_p0);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_iter_next(_in_0, &_out_1, &_out_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _tup = caml_alloc_tuple(2u);
  {
    _vtmp = cdd_box_ocaml_orm_row_buf(_out_1);
    Store_field(_tup, 0u, _vtmp);
  }
  {
    _vtmp = Val_long((long)(_out_2));
    Store_field(_tup, 1u, _vtmp);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _tup);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_iter_close(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_iter_close`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_iter_close(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_iter * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_iter *)cdd_unbox_ocaml_orm_iter(_p0);
  _rc = ocaml_orm_schema_iter_close(_in_0);
  {
    struct cdd_wrap_ocaml_orm_iter *_dw = (struct cdd_wrap_ocaml_orm_iter *)Data_custom_val(_p0);
    _dw->ptr = NULL;
  }
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_update(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_update`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_update(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  const struct ocaml_orm_row_buf * _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_update(_in_0, _in_1, _in_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_update_partial(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_update_partial`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_update_partial(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  const struct ocaml_orm_row_buf * _in_2;
  char *_in_3 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p2);
  {
    size_t _slen = caml_string_length(_p3);
    _in_3 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_3) {
      memcpy(_in_3, String_val(_p3), _slen);
      _in_3[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_update_partial(_in_0, _in_1, _in_2, (const char *)_in_3);
  caml_acquire_runtime_system();
  if (_in_3) CDD_OCAML_FREE_HEAP(_in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_update_optimistic(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_update_optimistic`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_update_optimistic(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  const struct ocaml_orm_row_buf * _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_update_optimistic(_in_0, _in_1, _in_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_update_batch(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_update_batch`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_update_batch(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  const struct ocaml_orm_row_buf * _in_2;
  size_t _in_3;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p2);
  _in_3 = (size_t)Long_val(_p3);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_update_batch(_in_0, _in_1, _in_2, _in_3);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_update_by_composite(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_update_by_composite`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_update_by_composite(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  const struct ocaml_orm_row_buf * _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_update_by_composite(_in_0, _in_1, _in_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_delete_by_i32(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_delete_by_i32`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_delete_by_i32(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  int32_t _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_delete_by_i32(_in_0, _in_1, _in_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_delete_by_str(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_delete_by_str`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_delete_by_str(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  char *_in_2 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_delete_by_str(_in_0, _in_1, (const char *)_in_2);
  caml_acquire_runtime_system();
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_delete_by_composite(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_delete_by_composite`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_delete_by_composite(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  const struct ocaml_orm_row_buf * _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_delete_by_composite(_in_0, _in_1, _in_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_delete_batch(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_delete_batch`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_delete_batch(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  const struct ocaml_orm_row_buf * _in_2;
  size_t _in_3;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p2);
  _in_3 = (size_t)Long_val(_p3);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_delete_batch(_in_0, _in_1, _in_2, _in_3);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_delete_all(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_delete_all`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_delete_all(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_delete_all(_in_0, _in_1);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_find_with_relation_i32(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_find_with_relation_i32`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_find_with_relation_i32(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  int32_t _in_2;
  char *_in_3 = NULL;
  struct ocaml_orm_row_buf * _out_4 = (struct ocaml_orm_row_buf *)0;
  struct ocaml_orm_row_buf * _out_5 = (struct ocaml_orm_row_buf *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  {
    size_t _slen = caml_string_length(_p3);
    _in_3 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_3) {
      memcpy(_in_3, String_val(_p3), _slen);
      _in_3[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_find_with_relation_i32(_in_0, _in_1, _in_2, (const char *)_in_3, &_out_4, &_out_5);
  caml_acquire_runtime_system();
  if (_in_3) CDD_OCAML_FREE_HEAP(_in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _tup = caml_alloc_tuple(2u);
  {
    _vtmp = cdd_box_ocaml_orm_row_buf(_out_4);
    Store_field(_tup, 0u, _vtmp);
  }
  {
    _vtmp = cdd_box_ocaml_orm_row_buf(_out_5);
    Store_field(_tup, 1u, _vtmp);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _tup);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_lazy_load_paginated(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_lazy_load_paginated`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @param _p5 Input OCaml value 5.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_lazy_load_paginated(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLxparam1(_p5);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_schema * _in_1;
  const struct ocaml_orm_row_buf * _in_2;
  char *_in_3 = NULL;
  size_t _in_4;
  size_t _in_5;
  struct ocaml_orm_row_buf * _out_6 = (struct ocaml_orm_row_buf *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p2);
  {
    size_t _slen = caml_string_length(_p3);
    _in_3 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_3) {
      memcpy(_in_3, String_val(_p3), _slen);
      _in_3[_slen] = '\0';
    }
  }
  _in_4 = (size_t)Long_val(_p4);
  _in_5 = (size_t)Long_val(_p5);
  caml_release_runtime_system();
  _rc = ocaml_orm_schema_lazy_load_paginated(_in_0, _in_1, _in_2, (const char *)_in_3, _in_4, _in_5, &_out_6);
  caml_acquire_runtime_system();
  if (_in_3) CDD_OCAML_FREE_HEAP(_in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_row_buf(_out_6);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_lazy_load_paginated_byte(value *argv, int argn);
#endif
/**
 * @brief Bytecode trampoline (>5 arguments) for `ocaml_orm_schema_lazy_load_paginated`.
 * @param argv OCaml bytecode argument vector.
 * @param argn Argument count (6).
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_lazy_load_paginated_byte(value *argv, int argn) {
  (void)argn;
  return cdd_ocaml_nat_ocaml_orm_schema_lazy_load_paginated(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_to_json(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_to_json`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_to_json(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_schema * _in_0;
  const struct ocaml_orm_row_buf * _in_1;
  size_t _in_2;
  char * _out_3 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p0);
  _in_1 = (const struct ocaml_orm_row_buf *)cdd_unbox_ocaml_orm_row_buf(_p1);
  _in_2 = (size_t)Long_val(_p2);
  _rc = ocaml_orm_schema_to_json(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_3 ? _out_3 : "");
    if (_out_3) CDD_OCAML_FREE_HEAP(_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_from_json(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_from_json`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_from_json(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_schema * _in_0;
  char *_in_1 = NULL;
  struct ocaml_orm_row_buf * _out_2 = (struct ocaml_orm_row_buf *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_schema_from_json(_in_0, (const char *)_in_1, &_out_2);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_row_buf(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_query_abstract(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_query_abstract`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_query_abstract(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  char *_in_1 = NULL;
  struct ocaml_orm_rs * _out_2 = (struct ocaml_orm_rs *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_query_abstract(_in_0, (const char *)_in_1, &_out_2);
  caml_acquire_runtime_system();
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_rs(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_rs_row_count(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_rs_row_count`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_rs_row_count(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_rs * _in_0;
  size_t _out_1 = (size_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_rs *)cdd_unbox_ocaml_orm_rs(_p0);
  _rc = ocaml_orm_rs_row_count(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = Val_long((long)(_out_1));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_rs_col_count(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_rs_col_count`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_rs_col_count(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_rs * _in_0;
  size_t _in_1;
  size_t _out_2 = (size_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_rs *)cdd_unbox_ocaml_orm_rs(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _rc = ocaml_orm_rs_col_count(_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = Val_long((long)(_out_2));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_rs_col_name(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_rs_col_name`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_rs_col_name(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_rs * _in_0;
  size_t _in_1;
  size_t _in_2;
  const char * _out_3 = (const char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_rs *)cdd_unbox_ocaml_orm_rs(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (size_t)Long_val(_p2);
  _rc = ocaml_orm_rs_col_name(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_3 ? _out_3 : "");
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_rs_col_type(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_rs_col_type`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_rs_col_type(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_rs * _in_0;
  size_t _in_1;
  size_t _in_2;
  ocaml_orm_col_type_t _out_3 = (ocaml_orm_col_type_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_rs *)cdd_unbox_ocaml_orm_rs(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (size_t)Long_val(_p2);
  _rc = ocaml_orm_rs_col_type(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = Val_long((long)(_out_3));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_rs_is_null(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_rs_is_null`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_rs_is_null(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_rs * _in_0;
  size_t _in_1;
  size_t _in_2;
  int32_t _out_3 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_rs *)cdd_unbox_ocaml_orm_rs(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (size_t)Long_val(_p2);
  _rc = ocaml_orm_rs_is_null(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_3));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_rs_get_bool(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_rs_get_bool`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_rs_get_bool(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_rs * _in_0;
  size_t _in_1;
  size_t _in_2;
  int32_t _out_3 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_rs *)cdd_unbox_ocaml_orm_rs(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (size_t)Long_val(_p2);
  _rc = ocaml_orm_rs_get_bool(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_3));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_rs_get_i32(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_rs_get_i32`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_rs_get_i32(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_rs * _in_0;
  size_t _in_1;
  size_t _in_2;
  int32_t _out_3 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_rs *)cdd_unbox_ocaml_orm_rs(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (size_t)Long_val(_p2);
  _rc = ocaml_orm_rs_get_i32(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_3));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_rs_get_i64(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_rs_get_i64`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_rs_get_i64(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_rs * _in_0;
  size_t _in_1;
  size_t _in_2;
  int64_t _out_3 = (int64_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_rs *)cdd_unbox_ocaml_orm_rs(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (size_t)Long_val(_p2);
  _rc = ocaml_orm_rs_get_i64(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int64((int64_t)(_out_3));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_rs_get_f64(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_rs_get_f64`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_rs_get_f64(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_rs * _in_0;
  size_t _in_1;
  size_t _in_2;
  double _out_3 = (double)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_rs *)cdd_unbox_ocaml_orm_rs(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (size_t)Long_val(_p2);
  _rc = ocaml_orm_rs_get_f64(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_double((double)(_out_3));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_rs_get_text(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_rs_get_text`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_rs_get_text(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_rs * _in_0;
  size_t _in_1;
  size_t _in_2;
  const char * _out_3 = (const char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_rs *)cdd_unbox_ocaml_orm_rs(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (size_t)Long_val(_p2);
  _rc = ocaml_orm_rs_get_text(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_3 ? _out_3 : "");
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_rs_get_blob(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_rs_get_blob`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_rs_get_blob(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_rs * _in_0;
  size_t _in_1;
  size_t _in_2;
  uint8_t *_out_3 = NULL;
  size_t _out_4 = 0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_rs *)cdd_unbox_ocaml_orm_rs(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (size_t)Long_val(_p2);
  _rc = ocaml_orm_rs_get_blob(_in_0, _in_1, _in_2, &_out_3, &_out_4);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_alloc_initialized_string(_out_4, _out_3 ? (const char *)_out_3 : "");
    if (_out_3) CDD_OCAML_FREE_HEAP(_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_rs_get_decimal(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_rs_get_decimal`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_rs_get_decimal(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_rs * _in_0;
  size_t _in_1;
  size_t _in_2;
  struct ocaml_orm_decimal_pod _out_3;
  (void)_tup;
  (void)_vtmp;
  memset(&_out_3, 0, sizeof(_out_3));
  _in_0 = (const struct ocaml_orm_rs *)cdd_unbox_ocaml_orm_rs(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (size_t)Long_val(_p2);
  _rc = ocaml_orm_rs_get_decimal(_in_0, _in_1, _in_2, &_out_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_c_to_ml_ocaml_orm_decimal_pod(&_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_rs_to_json(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_rs_to_json`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_rs_to_json(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_rs * _in_0;
  char * _out_1 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_rs *)cdd_unbox_ocaml_orm_rs(_p0);
  _rc = ocaml_orm_rs_to_json(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_1 ? _out_1 : "");
    if (_out_1) CDD_OCAML_FREE_HEAP(_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_rs_from_json(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_rs_from_json`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_rs_from_json(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  struct ocaml_orm_rs * _out_1 = (struct ocaml_orm_rs *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_rs_from_json((const char *)_in_0, &_out_1);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_rs(_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_rs_free(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_rs_free`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_rs_free(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_rs * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_rs *)cdd_unbox_ocaml_orm_rs(_p0);
  _rc = ocaml_orm_rs_free(_in_0);
  {
    struct cdd_wrap_ocaml_orm_rs *_dw = (struct cdd_wrap_ocaml_orm_rs *)Data_custom_val(_p0);
    _dw->ptr = NULL;
  }
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_new_select(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_new_select`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_new_select(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  char *_in_1 = NULL;
  struct ocaml_orm_ast * _out_2 = (struct ocaml_orm_ast *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_ast_new_select((const char *)_in_0, (const char *)_in_1, &_out_2);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_ast(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_new_insert(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_new_insert`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_new_insert(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  struct ocaml_orm_ast * _out_1 = (struct ocaml_orm_ast *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_ast_new_insert((const char *)_in_0, &_out_1);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_ast(_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_new_update(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_new_update`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_new_update(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  struct ocaml_orm_ast * _out_1 = (struct ocaml_orm_ast *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_ast_new_update((const char *)_in_0, &_out_1);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_ast(_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_new_delete(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_new_delete`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_new_delete(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  struct ocaml_orm_ast * _out_1 = (struct ocaml_orm_ast *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_ast_new_delete((const char *)_in_0, &_out_1);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_ast(_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_new_upsert(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_new_upsert`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_new_upsert(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_schema * _in_0;
  struct ocaml_orm_ast * _out_1 = (struct ocaml_orm_ast *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p0);
  _rc = ocaml_orm_ast_new_upsert(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_ast(_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_set_distinct(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_set_distinct`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_set_distinct(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  _rc = ocaml_orm_ast_set_distinct(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_add_column(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_add_column`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_add_column(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  char *_in_1 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_ast_add_column(_in_0, (const char *)_in_1);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_add_func_col(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_add_func_col`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_add_func_col(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  char *_in_1 = NULL;
  char *_in_2 = NULL;
  char *_in_3 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p3);
    _in_3 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_3) {
      memcpy(_in_3, String_val(_p3), _slen);
      _in_3[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_ast_add_func_col(_in_0, (const char *)_in_1, (const char *)_in_2, (const char *)_in_3);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if (_in_3) CDD_OCAML_FREE_HEAP(_in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_add_cast_col(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_add_cast_col`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_add_cast_col(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  char *_in_1 = NULL;
  char *_in_2 = NULL;
  char *_in_3 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p3);
    _in_3 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_3) {
      memcpy(_in_3, String_val(_p3), _slen);
      _in_3[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_ast_add_cast_col(_in_0, (const char *)_in_1, (const char *)_in_2, (const char *)_in_3);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if (_in_3) CDD_OCAML_FREE_HEAP(_in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_add_window_col(value _p0, value _p1, value _p2, value _p3, value _p4);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_add_window_col`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_add_window_col(value _p0, value _p1, value _p2, value _p3, value _p4) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  char *_in_1 = NULL;
  char *_in_2 = NULL;
  char *_in_3 = NULL;
  char *_in_4 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p3);
    _in_3 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_3) {
      memcpy(_in_3, String_val(_p3), _slen);
      _in_3[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p4);
    _in_4 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_4) {
      memcpy(_in_4, String_val(_p4), _slen);
      _in_4[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_ast_add_window_col(_in_0, (const char *)_in_1, (const char *)_in_2, (const char *)_in_3, (const char *)_in_4);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if (_in_3) CDD_OCAML_FREE_HEAP(_in_3);
  if (_in_4) CDD_OCAML_FREE_HEAP(_in_4);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_where_cmp(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_where_cmp`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @param _p5 Input OCaml value 5.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_where_cmp(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLxparam1(_p5);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  int32_t _in_1;
  char *_in_2 = NULL;
  char *_in_3 = NULL;
  char *_in_4 = NULL;
  int32_t _in_5;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p3);
    _in_3 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_3) {
      memcpy(_in_3, String_val(_p3), _slen);
      _in_3[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p4);
    _in_4 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_4) {
      memcpy(_in_4, String_val(_p4), _slen);
      _in_4[_slen] = '\0';
    }
  }
  _in_5 = (int32_t)Int32_val(_p5);
  _rc = ocaml_orm_ast_where_cmp(_in_0, _in_1, (const char *)_in_2, (const char *)_in_3, (const char *)_in_4, _in_5);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if (_in_3) CDD_OCAML_FREE_HEAP(_in_3);
  if (_in_4) CDD_OCAML_FREE_HEAP(_in_4);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_where_cmp_byte(value *argv, int argn);
#endif
/**
 * @brief Bytecode trampoline (>5 arguments) for `ocaml_orm_ast_where_cmp`.
 * @param argv OCaml bytecode argument vector.
 * @param argn Argument count (6).
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_where_cmp_byte(value *argv, int argn) {
  (void)argn;
  return cdd_ocaml_nat_ocaml_orm_ast_where_cmp(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_where_cmp_decimal(value _p0, value _p1, value _p2, value _p3, value _p4);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_where_cmp_decimal`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_where_cmp_decimal(value _p0, value _p1, value _p2, value _p3, value _p4) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  int32_t _in_1;
  char *_in_2 = NULL;
  char *_in_3 = NULL;
  struct ocaml_orm_decimal_pod _in_4;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p3);
    _in_3 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_3) {
      memcpy(_in_3, String_val(_p3), _slen);
      _in_3[_slen] = '\0';
    }
  }
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p4, &_in_4);
  _rc = ocaml_orm_ast_where_cmp_decimal(_in_0, _in_1, (const char *)_in_2, (const char *)_in_3, &_in_4);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if (_in_3) CDD_OCAML_FREE_HEAP(_in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_where_between_i64(value _p0, value _p1, value _p2, value _p3, value _p4);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_where_between_i64`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_where_between_i64(value _p0, value _p1, value _p2, value _p3, value _p4) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  int32_t _in_1;
  char *_in_2 = NULL;
  int64_t _in_3;
  int64_t _in_4;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  _in_3 = (int64_t)Int64_val(_p3);
  _in_4 = (int64_t)Int64_val(_p4);
  _rc = ocaml_orm_ast_where_between_i64(_in_0, _in_1, (const char *)_in_2, _in_3, _in_4);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_where_is_null(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_where_is_null`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_where_is_null(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  int32_t _in_1;
  char *_in_2 = NULL;
  int32_t _in_3;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  _in_3 = (int32_t)Int32_val(_p3);
  _rc = ocaml_orm_ast_where_is_null(_in_0, _in_1, (const char *)_in_2, _in_3);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_where_in_csv(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_where_in_csv`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_where_in_csv(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  int32_t _in_1;
  char *_in_2 = NULL;
  char *_in_3 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p3);
    _in_3 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_3) {
      memcpy(_in_3, String_val(_p3), _slen);
      _in_3[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_ast_where_in_csv(_in_0, _in_1, (const char *)_in_2, (const char *)_in_3);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if (_in_3) CDD_OCAML_FREE_HEAP(_in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_where_exists(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_where_exists`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_where_exists(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  int32_t _in_1;
  const struct ocaml_orm_ast * _in_2;
  int32_t _in_3;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _in_2 = (const struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p2);
  _in_3 = (int32_t)Int32_val(_p3);
  _rc = ocaml_orm_ast_where_exists(_in_0, _in_1, _in_2, _in_3);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_where_raw(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_where_raw`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_where_raw(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  int32_t _in_1;
  char *_in_2 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_ast_where_raw(_in_0, _in_1, (const char *)_in_2);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_add_join(value _p0, value _p1, value _p2, value _p3, value _p4);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_add_join`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_add_join(value _p0, value _p1, value _p2, value _p3, value _p4) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  char *_in_1 = NULL;
  char *_in_2 = NULL;
  char *_in_3 = NULL;
  char *_in_4 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p3);
    _in_3 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_3) {
      memcpy(_in_3, String_val(_p3), _slen);
      _in_3[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p4);
    _in_4 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_4) {
      memcpy(_in_4, String_val(_p4), _slen);
      _in_4[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_ast_add_join(_in_0, (const char *)_in_1, (const char *)_in_2, (const char *)_in_3, (const char *)_in_4);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if (_in_3) CDD_OCAML_FREE_HEAP(_in_3);
  if (_in_4) CDD_OCAML_FREE_HEAP(_in_4);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_add_group_by(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_add_group_by`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_add_group_by(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  char *_in_1 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_ast_add_group_by(_in_0, (const char *)_in_1);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_set_having(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_set_having`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_set_having(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  char *_in_1 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_ast_set_having(_in_0, (const char *)_in_1);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_add_order_by(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_add_order_by`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_add_order_by(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  char *_in_1 = NULL;
  int32_t _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_ast_add_order_by(_in_0, (const char *)_in_1, _in_2);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_set_limit_offset(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_set_limit_offset`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_set_limit_offset(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  int64_t _in_1;
  int64_t _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  _in_1 = (int64_t)Int64_val(_p1);
  _in_2 = (int64_t)Int64_val(_p2);
  _rc = ocaml_orm_ast_set_limit_offset(_in_0, _in_1, _in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_add_cte(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_add_cte`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_add_cte(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  char *_in_1 = NULL;
  const struct ocaml_orm_ast * _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  _in_2 = (const struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p2);
  _rc = ocaml_orm_ast_add_cte(_in_0, (const char *)_in_1, _in_2);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_add_union(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_add_union`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_add_union(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  const struct ocaml_orm_ast * _in_1;
  int32_t _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  _in_1 = (const struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_ast_add_union(_in_0, _in_1, _in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_assign(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_assign`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_assign(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  char *_in_1 = NULL;
  char *_in_2 = NULL;
  int32_t _in_3;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  _in_3 = (int32_t)Int32_val(_p3);
  _rc = ocaml_orm_ast_assign(_in_0, (const char *)_in_1, (const char *)_in_2, _in_3);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_assign_decimal(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_assign_decimal`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_assign_decimal(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  char *_in_1 = NULL;
  struct ocaml_orm_decimal_pod _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p2, &_in_2);
  _rc = ocaml_orm_ast_assign_decimal(_in_0, (const char *)_in_1, &_in_2);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_set_for_update(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_set_for_update`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_set_for_update(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  int32_t _in_1;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  _rc = ocaml_orm_ast_set_for_update(_in_0, _in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_set_db2_isolation(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_set_db2_isolation`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_set_db2_isolation(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  ocaml_orm_isolation_t _in_1;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  _in_1 = (ocaml_orm_isolation_t)Long_val(_p1);
  _rc = ocaml_orm_ast_set_db2_isolation(_in_0, _in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_add_returning(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_add_returning`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_add_returning(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  char *_in_1 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_ast_add_returning(_in_0, (const char *)_in_1);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_to_sql(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_to_sql`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_to_sql(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  ocaml_orm_dialect_t _in_1;
  char * _out_2 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  _in_1 = (ocaml_orm_dialect_t)Long_val(_p1);
  _rc = ocaml_orm_ast_to_sql(_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_2 ? _out_2 : "");
    if (_out_2) CDD_OCAML_FREE_HEAP(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_exec(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_exec`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_exec(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  struct ocaml_orm_ast * _in_1;
  struct ocaml_orm_rs * _out_2 = (struct ocaml_orm_rs *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p1);
  caml_release_runtime_system();
  _rc = ocaml_orm_ast_exec(_in_0, _in_1, &_out_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_rs(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ast_free(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ast_free`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ast_free(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_ast * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_ast *)cdd_unbox_ocaml_orm_ast(_p0);
  _rc = ocaml_orm_ast_free(_in_0);
  {
    struct cdd_wrap_ocaml_orm_ast *_dw = (struct cdd_wrap_ocaml_orm_ast *)Data_custom_val(_p0);
    _dw->ptr = NULL;
  }
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_from_str(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_dec_from_str`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_from_str(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  struct ocaml_orm_decimal_pod _out_1;
  (void)_tup;
  (void)_vtmp;
  memset(&_out_1, 0, sizeof(_out_1));
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_dec_from_str((const char *)_in_0, &_out_1);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_c_to_ml_ocaml_orm_decimal_pod(&_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_to_str(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_dec_to_str`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_to_str(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_decimal_pod _in_0;
  char * _out_1 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p0, &_in_0);
  _rc = ocaml_orm_dec_to_str(&_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_1 ? _out_1 : "");
    if (_out_1) CDD_OCAML_FREE_HEAP(_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_from_i64(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_dec_from_i64`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_from_i64(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  int64_t _in_0;
  struct ocaml_orm_decimal_pod _out_1;
  (void)_tup;
  (void)_vtmp;
  memset(&_out_1, 0, sizeof(_out_1));
  _in_0 = (int64_t)Int64_val(_p0);
  _rc = ocaml_orm_dec_from_i64(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_c_to_ml_ocaml_orm_decimal_pod(&_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_to_i64(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_dec_to_i64`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_to_i64(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_decimal_pod _in_0;
  ocaml_orm_round_mode_t _in_1;
  int64_t _out_2 = (int64_t)0;
  (void)_tup;
  (void)_vtmp;
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p0, &_in_0);
  _in_1 = (ocaml_orm_round_mode_t)Long_val(_p1);
  _rc = ocaml_orm_dec_to_i64(&_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int64((int64_t)(_out_2));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_add(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_dec_add`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_add(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_decimal_pod _in_0;
  struct ocaml_orm_decimal_pod _in_1;
  struct ocaml_orm_decimal_pod _out_2;
  (void)_tup;
  (void)_vtmp;
  memset(&_out_2, 0, sizeof(_out_2));
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p0, &_in_0);
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p1, &_in_1);
  _rc = ocaml_orm_dec_add(&_in_0, &_in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_c_to_ml_ocaml_orm_decimal_pod(&_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_sub(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_dec_sub`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_sub(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_decimal_pod _in_0;
  struct ocaml_orm_decimal_pod _in_1;
  struct ocaml_orm_decimal_pod _out_2;
  (void)_tup;
  (void)_vtmp;
  memset(&_out_2, 0, sizeof(_out_2));
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p0, &_in_0);
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p1, &_in_1);
  _rc = ocaml_orm_dec_sub(&_in_0, &_in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_c_to_ml_ocaml_orm_decimal_pod(&_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_mul(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_dec_mul`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_mul(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_decimal_pod _in_0;
  struct ocaml_orm_decimal_pod _in_1;
  int32_t _in_2;
  ocaml_orm_round_mode_t _in_3;
  struct ocaml_orm_decimal_pod _out_4;
  (void)_tup;
  (void)_vtmp;
  memset(&_out_4, 0, sizeof(_out_4));
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p0, &_in_0);
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p1, &_in_1);
  _in_2 = (int32_t)Int32_val(_p2);
  _in_3 = (ocaml_orm_round_mode_t)Long_val(_p3);
  _rc = ocaml_orm_dec_mul(&_in_0, &_in_1, _in_2, _in_3, &_out_4);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_c_to_ml_ocaml_orm_decimal_pod(&_out_4);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_div(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_dec_div`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_div(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_decimal_pod _in_0;
  struct ocaml_orm_decimal_pod _in_1;
  int32_t _in_2;
  ocaml_orm_round_mode_t _in_3;
  struct ocaml_orm_decimal_pod _out_4;
  (void)_tup;
  (void)_vtmp;
  memset(&_out_4, 0, sizeof(_out_4));
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p0, &_in_0);
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p1, &_in_1);
  _in_2 = (int32_t)Int32_val(_p2);
  _in_3 = (ocaml_orm_round_mode_t)Long_val(_p3);
  _rc = ocaml_orm_dec_div(&_in_0, &_in_1, _in_2, _in_3, &_out_4);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_c_to_ml_ocaml_orm_decimal_pod(&_out_4);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_cmp(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_dec_cmp`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_cmp(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_decimal_pod _in_0;
  struct ocaml_orm_decimal_pod _in_1;
  int32_t _out_2 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p0, &_in_0);
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p1, &_in_1);
  _rc = ocaml_orm_dec_cmp(&_in_0, &_in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_2));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_rescale(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_dec_rescale`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_rescale(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_decimal_pod _in_0;
  int32_t _in_1;
  int32_t _in_2;
  ocaml_orm_round_mode_t _in_3;
  struct ocaml_orm_decimal_pod _out_4;
  (void)_tup;
  (void)_vtmp;
  memset(&_out_4, 0, sizeof(_out_4));
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p0, &_in_0);
  _in_1 = (int32_t)Int32_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _in_3 = (ocaml_orm_round_mode_t)Long_val(_p3);
  _rc = ocaml_orm_dec_rescale(&_in_0, _in_1, _in_2, _in_3, &_out_4);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_c_to_ml_ocaml_orm_decimal_pod(&_out_4);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_to_comp3(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_dec_to_comp3`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_to_comp3(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_decimal_pod _in_0;
  int32_t _in_1;
  int32_t _in_2;
  int32_t _in_3;
  uint8_t *_out_4 = NULL;
  size_t _out_5 = 0;
  (void)_tup;
  (void)_vtmp;
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p0, &_in_0);
  _in_1 = (int32_t)Int32_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _in_3 = (int32_t)Int32_val(_p3);
  _rc = ocaml_orm_dec_to_comp3(&_in_0, _in_1, _in_2, _in_3, &_out_4, &_out_5);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_alloc_initialized_string(_out_5, _out_4 ? (const char *)_out_4 : "");
    if (_out_4) CDD_OCAML_FREE_HEAP(_out_4);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_from_comp3(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_dec_from_comp3`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_from_comp3(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  uint8_t *_in_0 = NULL;
  size_t _in_1;
  int32_t _in_2;
  struct ocaml_orm_decimal_pod _out_3;
  (void)_tup;
  (void)_vtmp;
  memset(&_out_3, 0, sizeof(_out_3));
  {
    size_t _blen = caml_string_length(_p0);
    _in_0 = (uint8_t *)CDD_OCAML_MALLOC(_blen + 1u);
    if (_in_0) {
      memcpy(_in_0, Bytes_val(_p0), _blen);
      _in_0[_blen] = 0u;
    }
  }
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_dec_from_comp3((const uint8_t *)_in_0, _in_1, _in_2, &_out_3);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_c_to_ml_ocaml_orm_decimal_pod(&_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_to_zoned(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5, value _p6);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_dec_to_zoned`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @param _p5 Input OCaml value 5.
 * @param _p6 Input OCaml value 6.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_to_zoned(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5, value _p6) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLxparam2(_p5, _p6);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_decimal_pod _in_0;
  int32_t _in_1;
  int32_t _in_2;
  int32_t _in_3;
  int32_t _in_4;
  int32_t _in_5;
  int32_t _in_6;
  uint8_t *_out_7 = NULL;
  size_t _out_8 = 0;
  (void)_tup;
  (void)_vtmp;
  cdd_ml_to_c_ocaml_orm_decimal_pod(_p0, &_in_0);
  _in_1 = (int32_t)Int32_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _in_3 = (int32_t)Int32_val(_p3);
  _in_4 = (int32_t)Int32_val(_p4);
  _in_5 = (int32_t)Int32_val(_p5);
  _in_6 = (int32_t)Int32_val(_p6);
  _rc = ocaml_orm_dec_to_zoned(&_in_0, _in_1, _in_2, _in_3, _in_4, _in_5, _in_6, &_out_7, &_out_8);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_alloc_initialized_string(_out_8, _out_7 ? (const char *)_out_7 : "");
    if (_out_7) CDD_OCAML_FREE_HEAP(_out_7);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_to_zoned_byte(value *argv, int argn);
#endif
/**
 * @brief Bytecode trampoline (>5 arguments) for `ocaml_orm_dec_to_zoned`.
 * @param argv OCaml bytecode argument vector.
 * @param argn Argument count (7).
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_to_zoned_byte(value *argv, int argn) {
  (void)argn;
  return cdd_ocaml_nat_ocaml_orm_dec_to_zoned(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5], argv[6]);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_from_zoned(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5, value _p6);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_dec_from_zoned`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @param _p5 Input OCaml value 5.
 * @param _p6 Input OCaml value 6.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_from_zoned(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5, value _p6) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLxparam2(_p5, _p6);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  uint8_t *_in_0 = NULL;
  size_t _in_1;
  int32_t _in_2;
  int32_t _in_3;
  int32_t _in_4;
  int32_t _in_5;
  int32_t _in_6;
  struct ocaml_orm_decimal_pod _out_7;
  (void)_tup;
  (void)_vtmp;
  memset(&_out_7, 0, sizeof(_out_7));
  {
    size_t _blen = caml_string_length(_p0);
    _in_0 = (uint8_t *)CDD_OCAML_MALLOC(_blen + 1u);
    if (_in_0) {
      memcpy(_in_0, Bytes_val(_p0), _blen);
      _in_0[_blen] = 0u;
    }
  }
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _in_3 = (int32_t)Int32_val(_p3);
  _in_4 = (int32_t)Int32_val(_p4);
  _in_5 = (int32_t)Int32_val(_p5);
  _in_6 = (int32_t)Int32_val(_p6);
  _rc = ocaml_orm_dec_from_zoned((const uint8_t *)_in_0, _in_1, _in_2, _in_3, _in_4, _in_5, _in_6, &_out_7);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_c_to_ml_ocaml_orm_decimal_pod(&_out_7);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_dec_from_zoned_byte(value *argv, int argn);
#endif
/**
 * @brief Bytecode trampoline (>5 arguments) for `ocaml_orm_dec_from_zoned`.
 * @param argv OCaml bytecode argument vector.
 * @param argn Argument count (7).
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_dec_from_zoned_byte(value *argv, int argn) {
  (void)argn;
  return cdd_ocaml_nat_ocaml_orm_dec_from_zoned(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5], argv[6]);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_i64_to_comp(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_i64_to_comp`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_i64_to_comp(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  int64_t _in_0;
  size_t _in_1;
  int32_t _in_2;
  uint8_t *_out_3 = NULL;
  size_t _out_4 = 0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (int64_t)Int64_val(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_i64_to_comp(_in_0, _in_1, _in_2, &_out_3, &_out_4);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_alloc_initialized_string(_out_4, _out_3 ? (const char *)_out_3 : "");
    if (_out_3) CDD_OCAML_FREE_HEAP(_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_i64_from_comp(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_i64_from_comp`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_i64_from_comp(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  uint8_t *_in_0 = NULL;
  size_t _in_1;
  int32_t _in_2;
  int32_t _in_3;
  int64_t _out_4 = (int64_t)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _blen = caml_string_length(_p0);
    _in_0 = (uint8_t *)CDD_OCAML_MALLOC(_blen + 1u);
    if (_in_0) {
      memcpy(_in_0, Bytes_val(_p0), _blen);
      _in_0[_blen] = 0u;
    }
  }
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _in_3 = (int32_t)Int32_val(_p3);
  _rc = ocaml_orm_i64_from_comp((const uint8_t *)_in_0, _in_1, _in_2, _in_3, &_out_4);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int64((int64_t)(_out_4));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_ebcdic_to_utf8(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_ebcdic_to_utf8`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_ebcdic_to_utf8(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  ocaml_orm_codepage_t _in_0;
  uint8_t *_in_1 = NULL;
  size_t _in_2;
  char * _out_3 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (ocaml_orm_codepage_t)Long_val(_p0);
  {
    size_t _blen = caml_string_length(_p1);
    _in_1 = (uint8_t *)CDD_OCAML_MALLOC(_blen + 1u);
    if (_in_1) {
      memcpy(_in_1, Bytes_val(_p1), _blen);
      _in_1[_blen] = 0u;
    }
  }
  _in_2 = (size_t)Long_val(_p2);
  _rc = ocaml_orm_ebcdic_to_utf8(_in_0, (const uint8_t *)_in_1, _in_2, &_out_3);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_3 ? _out_3 : "");
    if (_out_3) CDD_OCAML_FREE_HEAP(_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_utf8_to_ebcdic(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_utf8_to_ebcdic`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_utf8_to_ebcdic(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  ocaml_orm_codepage_t _in_0;
  char *_in_1 = NULL;
  size_t _in_2;
  uint8_t *_out_3 = NULL;
  size_t _out_4 = 0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (ocaml_orm_codepage_t)Long_val(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  _in_2 = (size_t)Long_val(_p2);
  _rc = ocaml_orm_utf8_to_ebcdic(_in_0, (const char *)_in_1, _in_2, &_out_3, &_out_4);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_alloc_initialized_string(_out_4, _out_3 ? (const char *)_out_3 : "");
    if (_out_3) CDD_OCAML_FREE_HEAP(_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_format_alpha(value _p0, value _p1, value _p2, value _p3, value _p4);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_format_alpha`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_format_alpha(value _p0, value _p1, value _p2, value _p3, value _p4) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  size_t _in_1;
  ocaml_orm_codepage_t _in_2;
  int32_t _in_3;
  int32_t _in_4;
  uint8_t *_out_5 = NULL;
  size_t _out_6 = 0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (ocaml_orm_codepage_t)Long_val(_p2);
  _in_3 = (int32_t)Int32_val(_p3);
  _in_4 = (int32_t)Int32_val(_p4);
  _rc = ocaml_orm_format_alpha((const char *)_in_0, _in_1, _in_2, _in_3, _in_4, &_out_5, &_out_6);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_alloc_initialized_string(_out_6, _out_5 ? (const char *)_out_5 : "");
    if (_out_5) CDD_OCAML_FREE_HEAP(_out_5);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_extract_alpha(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_extract_alpha`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_extract_alpha(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  uint8_t *_in_0 = NULL;
  size_t _in_1;
  ocaml_orm_codepage_t _in_2;
  int32_t _in_3;
  char * _out_4 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _blen = caml_string_length(_p0);
    _in_0 = (uint8_t *)CDD_OCAML_MALLOC(_blen + 1u);
    if (_in_0) {
      memcpy(_in_0, Bytes_val(_p0), _blen);
      _in_0[_blen] = 0u;
    }
  }
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (ocaml_orm_codepage_t)Long_val(_p2);
  _in_3 = (int32_t)Int32_val(_p3);
  _rc = ocaml_orm_extract_alpha((const uint8_t *)_in_0, _in_1, _in_2, _in_3, &_out_4);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_4 ? _out_4 : "");
    if (_out_4) CDD_OCAML_FREE_HEAP(_out_4);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_utf8_to_utf16(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_utf8_to_utf16`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_utf8_to_utf16(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  size_t _in_1;
  int32_t _in_2;
  uint8_t *_out_3 = NULL;
  size_t _out_4 = 0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_utf8_to_utf16((const char *)_in_0, _in_1, _in_2, &_out_3, &_out_4);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_alloc_initialized_string(_out_4, _out_3 ? (const char *)_out_3 : "");
    if (_out_3) CDD_OCAML_FREE_HEAP(_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_utf16_to_utf8(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_utf16_to_utf8`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_utf16_to_utf8(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  uint8_t *_in_0 = NULL;
  size_t _in_1;
  int32_t _in_2;
  char * _out_3 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _blen = caml_string_length(_p0);
    _in_0 = (uint8_t *)CDD_OCAML_MALLOC(_blen + 1u);
    if (_in_0) {
      memcpy(_in_0, Bytes_val(_p0), _blen);
      _in_0[_blen] = 0u;
    }
  }
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_utf16_to_utf8((const uint8_t *)_in_0, _in_1, _in_2, &_out_3);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_3 ? _out_3 : "");
    if (_out_3) CDD_OCAML_FREE_HEAP(_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_parse_file(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_parse_file`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_parse_file(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  ocaml_orm_cpy_format_t _in_1;
  struct ocaml_orm_copybook * _out_2 = (struct ocaml_orm_copybook *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  _in_1 = (ocaml_orm_cpy_format_t)Long_val(_p1);
  caml_release_runtime_system();
  _rc = ocaml_orm_cpy_parse_file((const char *)_in_0, _in_1, &_out_2);
  caml_acquire_runtime_system();
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_copybook(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_parse_str(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_parse_str`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_parse_str(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  ocaml_orm_cpy_format_t _in_1;
  struct ocaml_orm_copybook * _out_2 = (struct ocaml_orm_copybook *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  _in_1 = (ocaml_orm_cpy_format_t)Long_val(_p1);
  _rc = ocaml_orm_cpy_parse_str((const char *)_in_0, _in_1, &_out_2);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_copybook(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_get_info(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_get_info`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_get_info(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_copybook * _in_0;
  struct ocaml_orm_cpy_info _out_1;
  (void)_tup;
  (void)_vtmp;
  memset(&_out_1, 0, sizeof(_out_1));
  _in_0 = (const struct ocaml_orm_copybook *)cdd_unbox_ocaml_orm_copybook(_p0);
  _rc = ocaml_orm_cpy_get_info(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_c_to_ml_ocaml_orm_cpy_info(&_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_get_field_info(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_get_field_info`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_get_field_info(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_copybook * _in_0;
  size_t _in_1;
  struct ocaml_orm_col_info _out_2;
  (void)_tup;
  (void)_vtmp;
  memset(&_out_2, 0, sizeof(_out_2));
  _in_0 = (const struct ocaml_orm_copybook *)cdd_unbox_ocaml_orm_copybook(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _rc = ocaml_orm_cpy_get_field_info(_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_c_to_ml_ocaml_orm_col_info(&_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_emit_ddl(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_emit_ddl`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_emit_ddl(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_copybook * _in_0;
  ocaml_orm_dialect_t _in_1;
  char * _out_2 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_copybook *)cdd_unbox_ocaml_orm_copybook(_p0);
  _in_1 = (ocaml_orm_dialect_t)Long_val(_p1);
  _rc = ocaml_orm_cpy_emit_ddl(_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_2 ? _out_2 : "");
    if (_out_2) CDD_OCAML_FREE_HEAP(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_sql_to_cpy(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_sql_to_cpy`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_sql_to_cpy(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  ocaml_orm_cpy_format_t _in_1;
  int32_t _in_2;
  char * _out_3 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  _in_1 = (ocaml_orm_cpy_format_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _rc = ocaml_orm_sql_to_cpy((const char *)_in_0, _in_1, _in_2, &_out_3);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_3 ? _out_3 : "");
    if (_out_3) CDD_OCAML_FREE_HEAP(_out_3);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_validate_88(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_validate_88`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_validate_88(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_copybook * _in_0;
  char *_in_1 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_copybook *)cdd_unbox_ocaml_orm_copybook(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_cpy_validate_88(_in_0, (const char *)_in_1);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_pack_wire(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_pack_wire`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_pack_wire(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_copybook * _in_0;
  char *_in_1 = NULL;
  ocaml_orm_codepage_t _in_2;
  int32_t _in_3;
  uint8_t *_out_4 = NULL;
  size_t _out_5 = 0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_copybook *)cdd_unbox_ocaml_orm_copybook(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  _in_2 = (ocaml_orm_codepage_t)Long_val(_p2);
  _in_3 = (int32_t)Int32_val(_p3);
  _rc = ocaml_orm_cpy_pack_wire(_in_0, (const char *)_in_1, _in_2, _in_3, &_out_4, &_out_5);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_alloc_initialized_string(_out_5, _out_4 ? (const char *)_out_4 : "");
    if (_out_4) CDD_OCAML_FREE_HEAP(_out_4);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_unpack_wire(value _p0, value _p1, value _p2, value _p3, value _p4);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_unpack_wire`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_unpack_wire(value _p0, value _p1, value _p2, value _p3, value _p4) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_copybook * _in_0;
  uint8_t *_in_1 = NULL;
  size_t _in_2;
  ocaml_orm_codepage_t _in_3;
  int32_t _in_4;
  char * _out_5 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_copybook *)cdd_unbox_ocaml_orm_copybook(_p0);
  {
    size_t _blen = caml_string_length(_p1);
    _in_1 = (uint8_t *)CDD_OCAML_MALLOC(_blen + 1u);
    if (_in_1) {
      memcpy(_in_1, Bytes_val(_p1), _blen);
      _in_1[_blen] = 0u;
    }
  }
  _in_2 = (size_t)Long_val(_p2);
  _in_3 = (ocaml_orm_codepage_t)Long_val(_p3);
  _in_4 = (int32_t)Int32_val(_p4);
  _rc = ocaml_orm_cpy_unpack_wire(_in_0, (const uint8_t *)_in_1, _in_2, _in_3, _in_4, &_out_5);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_5 ? _out_5 : "");
    if (_out_5) CDD_OCAML_FREE_HEAP(_out_5);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_crud_create_table(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_crud_create_table`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_crud_create_table(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_copybook * _in_1;
  ocaml_orm_dialect_t _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_copybook *)cdd_unbox_ocaml_orm_copybook(_p1);
  _in_2 = (ocaml_orm_dialect_t)Long_val(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_cpy_crud_create_table(_in_0, _in_1, _in_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_crud_insert(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_crud_insert`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @param _p5 Input OCaml value 5.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_crud_insert(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLxparam1(_p5);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_copybook * _in_1;
  uint8_t *_in_2 = NULL;
  size_t _in_3;
  ocaml_orm_codepage_t _in_4;
  int32_t _in_5;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_copybook *)cdd_unbox_ocaml_orm_copybook(_p1);
  {
    size_t _blen = caml_string_length(_p2);
    _in_2 = (uint8_t *)CDD_OCAML_MALLOC(_blen + 1u);
    if (_in_2) {
      memcpy(_in_2, Bytes_val(_p2), _blen);
      _in_2[_blen] = 0u;
    }
  }
  _in_3 = (size_t)Long_val(_p3);
  _in_4 = (ocaml_orm_codepage_t)Long_val(_p4);
  _in_5 = (int32_t)Int32_val(_p5);
  caml_release_runtime_system();
  _rc = ocaml_orm_cpy_crud_insert(_in_0, _in_1, (const uint8_t *)_in_2, _in_3, _in_4, _in_5);
  caml_acquire_runtime_system();
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_crud_insert_byte(value *argv, int argn);
#endif
/**
 * @brief Bytecode trampoline (>5 arguments) for `ocaml_orm_cpy_crud_insert`.
 * @param argv OCaml bytecode argument vector.
 * @param argn Argument count (6).
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_crud_insert_byte(value *argv, int argn) {
  (void)argn;
  return cdd_ocaml_nat_ocaml_orm_cpy_crud_insert(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_crud_upsert(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_crud_upsert`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @param _p5 Input OCaml value 5.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_crud_upsert(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLxparam1(_p5);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_copybook * _in_1;
  uint8_t *_in_2 = NULL;
  size_t _in_3;
  ocaml_orm_codepage_t _in_4;
  int32_t _in_5;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_copybook *)cdd_unbox_ocaml_orm_copybook(_p1);
  {
    size_t _blen = caml_string_length(_p2);
    _in_2 = (uint8_t *)CDD_OCAML_MALLOC(_blen + 1u);
    if (_in_2) {
      memcpy(_in_2, Bytes_val(_p2), _blen);
      _in_2[_blen] = 0u;
    }
  }
  _in_3 = (size_t)Long_val(_p3);
  _in_4 = (ocaml_orm_codepage_t)Long_val(_p4);
  _in_5 = (int32_t)Int32_val(_p5);
  caml_release_runtime_system();
  _rc = ocaml_orm_cpy_crud_upsert(_in_0, _in_1, (const uint8_t *)_in_2, _in_3, _in_4, _in_5);
  caml_acquire_runtime_system();
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_crud_upsert_byte(value *argv, int argn);
#endif
/**
 * @brief Bytecode trampoline (>5 arguments) for `ocaml_orm_cpy_crud_upsert`.
 * @param argv OCaml bytecode argument vector.
 * @param argn Argument count (6).
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_crud_upsert_byte(value *argv, int argn) {
  (void)argn;
  return cdd_ocaml_nat_ocaml_orm_cpy_crud_upsert(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_crud_find_i32(value _p0, value _p1, value _p2, value _p3, value _p4);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_crud_find_i32`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_crud_find_i32(value _p0, value _p1, value _p2, value _p3, value _p4) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_copybook * _in_1;
  int32_t _in_2;
  ocaml_orm_codepage_t _in_3;
  int32_t _in_4;
  uint8_t *_out_5 = NULL;
  size_t _out_6 = 0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_copybook *)cdd_unbox_ocaml_orm_copybook(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  _in_3 = (ocaml_orm_codepage_t)Long_val(_p3);
  _in_4 = (int32_t)Int32_val(_p4);
  caml_release_runtime_system();
  _rc = ocaml_orm_cpy_crud_find_i32(_in_0, _in_1, _in_2, _in_3, _in_4, &_out_5, &_out_6);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_alloc_initialized_string(_out_6, _out_5 ? (const char *)_out_5 : "");
    if (_out_5) CDD_OCAML_FREE_HEAP(_out_5);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_crud_find_str(value _p0, value _p1, value _p2, value _p3, value _p4);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_crud_find_str`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_crud_find_str(value _p0, value _p1, value _p2, value _p3, value _p4) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_copybook * _in_1;
  char *_in_2 = NULL;
  ocaml_orm_codepage_t _in_3;
  int32_t _in_4;
  uint8_t *_out_5 = NULL;
  size_t _out_6 = 0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_copybook *)cdd_unbox_ocaml_orm_copybook(_p1);
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  _in_3 = (ocaml_orm_codepage_t)Long_val(_p3);
  _in_4 = (int32_t)Int32_val(_p4);
  caml_release_runtime_system();
  _rc = ocaml_orm_cpy_crud_find_str(_in_0, _in_1, (const char *)_in_2, _in_3, _in_4, &_out_5, &_out_6);
  caml_acquire_runtime_system();
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_alloc_initialized_string(_out_6, _out_5 ? (const char *)_out_5 : "");
    if (_out_5) CDD_OCAML_FREE_HEAP(_out_5);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_crud_update(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_crud_update`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @param _p5 Input OCaml value 5.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_crud_update(value _p0, value _p1, value _p2, value _p3, value _p4, value _p5) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLxparam1(_p5);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_copybook * _in_1;
  uint8_t *_in_2 = NULL;
  size_t _in_3;
  ocaml_orm_codepage_t _in_4;
  int32_t _in_5;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_copybook *)cdd_unbox_ocaml_orm_copybook(_p1);
  {
    size_t _blen = caml_string_length(_p2);
    _in_2 = (uint8_t *)CDD_OCAML_MALLOC(_blen + 1u);
    if (_in_2) {
      memcpy(_in_2, Bytes_val(_p2), _blen);
      _in_2[_blen] = 0u;
    }
  }
  _in_3 = (size_t)Long_val(_p3);
  _in_4 = (ocaml_orm_codepage_t)Long_val(_p4);
  _in_5 = (int32_t)Int32_val(_p5);
  caml_release_runtime_system();
  _rc = ocaml_orm_cpy_crud_update(_in_0, _in_1, (const uint8_t *)_in_2, _in_3, _in_4, _in_5);
  caml_acquire_runtime_system();
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_crud_update_byte(value *argv, int argn);
#endif
/**
 * @brief Bytecode trampoline (>5 arguments) for `ocaml_orm_cpy_crud_update`.
 * @param argv OCaml bytecode argument vector.
 * @param argn Argument count (6).
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_crud_update_byte(value *argv, int argn) {
  (void)argn;
  return cdd_ocaml_nat_ocaml_orm_cpy_crud_update(argv[0], argv[1], argv[2], argv[3], argv[4], argv[5]);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_crud_delete_i32(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_crud_delete_i32`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_crud_delete_i32(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  const struct ocaml_orm_copybook * _in_1;
  int32_t _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (const struct ocaml_orm_copybook *)cdd_unbox_ocaml_orm_copybook(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_cpy_crud_delete_i32(_in_0, _in_1, _in_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_cpy_free(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_cpy_free`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_cpy_free(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_copybook * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_copybook *)cdd_unbox_ocaml_orm_copybook(_p0);
  _rc = ocaml_orm_cpy_free(_in_0);
  {
    struct cdd_wrap_ocaml_orm_copybook *_dw = (struct cdd_wrap_ocaml_orm_copybook *)Data_custom_val(_p0);
    _dw->ptr = NULL;
  }
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_mig_init(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_mig_init`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_mig_init(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  char *_in_1 = NULL;
  struct ocaml_orm_migration * _out_2 = (struct ocaml_orm_migration *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_mig_init(_in_0, (const char *)_in_1, &_out_2);
  caml_acquire_runtime_system();
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_migration(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_mig_up(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_mig_up`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_mig_up(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_migration * _in_0;
  int32_t _in_1;
  int32_t _out_2 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_migration *)cdd_unbox_ocaml_orm_migration(_p0);
  _in_1 = (int32_t)Int32_val(_p1);
  caml_release_runtime_system();
  _rc = ocaml_orm_mig_up(_in_0, _in_1, &_out_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_2));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_mig_down(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_mig_down`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_mig_down(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_migration * _in_0;
  size_t _in_1;
  int32_t _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_migration *)cdd_unbox_ocaml_orm_migration(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (int32_t)Int32_val(_p2);
  caml_release_runtime_system();
  _rc = ocaml_orm_mig_down(_in_0, _in_1, _in_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_mig_verify(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_mig_verify`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_mig_verify(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_migration * _in_0;
  int32_t _out_1 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_migration *)cdd_unbox_ocaml_orm_migration(_p0);
  caml_release_runtime_system();
  _rc = ocaml_orm_mig_verify(_in_0, &_out_1);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_1));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_mig_version(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_mig_version`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_mig_version(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_migration * _in_0;
  char * _out_1 = (char *)0;
  int32_t _out_2 = (int32_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_migration *)cdd_unbox_ocaml_orm_migration(_p0);
  caml_release_runtime_system();
  _rc = ocaml_orm_mig_version(_in_0, &_out_1, &_out_2);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _tup = caml_alloc_tuple(2u);
  {
    _vtmp = caml_copy_string(_out_1 ? _out_1 : "");
    if (_out_1) CDD_OCAML_FREE_HEAP(_out_1);
    Store_field(_tup, 0u, _vtmp);
  }
  {
    _vtmp = caml_copy_int32((int32_t)(_out_2));
    Store_field(_tup, 1u, _vtmp);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _tup);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_mig_free(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_mig_free`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_mig_free(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_migration * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_migration *)cdd_unbox_ocaml_orm_migration(_p0);
  _rc = ocaml_orm_mig_free(_in_0);
  {
    struct cdd_wrap_ocaml_orm_migration *_dw = (struct cdd_wrap_ocaml_orm_migration *)Data_custom_val(_p0);
    _dw->ptr = NULL;
  }
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_inspect_table(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_inspect_table`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_inspect_table(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  char *_in_1 = NULL;
  struct ocaml_orm_rs * _out_2 = (struct ocaml_orm_rs *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_inspect_table(_in_0, (const char *)_in_1, &_out_2);
  caml_acquire_runtime_system();
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_rs(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_sql_parse_ddl_json(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_sql_parse_ddl_json`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_sql_parse_ddl_json(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  char * _out_1 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_sql_parse_ddl_json((const char *)_in_0, &_out_1);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_1 ? _out_1 : "");
    if (_out_1) CDD_OCAML_FREE_HEAP(_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_schema_diff_sql(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_schema_diff_sql`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_schema_diff_sql(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  const struct ocaml_orm_schema * _in_0;
  const struct ocaml_orm_schema * _in_1;
  ocaml_orm_dialect_t _in_2;
  char * _out_3 = (char *)0;
  char * _out_4 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p0);
  _in_1 = (const struct ocaml_orm_schema *)cdd_unbox_ocaml_orm_schema(_p1);
  _in_2 = (ocaml_orm_dialect_t)Long_val(_p2);
  _rc = ocaml_orm_schema_diff_sql(_in_0, _in_1, _in_2, &_out_3, &_out_4);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _tup = caml_alloc_tuple(2u);
  {
    _vtmp = caml_copy_string(_out_3 ? _out_3 : "");
    if (_out_3) CDD_OCAML_FREE_HEAP(_out_3);
    Store_field(_tup, 0u, _vtmp);
  }
  {
    _vtmp = caml_copy_string(_out_4 ? _out_4 : "");
    if (_out_4) CDD_OCAML_FREE_HEAP(_out_4);
    Store_field(_tup, 1u, _vtmp);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _tup);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_emit_create_index_sql(value _p0, value _p1, value _p2, value _p3);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_emit_create_index_sql`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_emit_create_index_sql(value _p0, value _p1, value _p2, value _p3) {
  CAMLparam4(_p0, _p1, _p2, _p3);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  char *_in_1 = NULL;
  char *_in_2 = NULL;
  int32_t _in_3;
  char * _out_4 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  _in_3 = (int32_t)Int32_val(_p3);
  _rc = ocaml_orm_emit_create_index_sql((const char *)_in_0, (const char *)_in_1, (const char *)_in_2, _in_3, &_out_4);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_4 ? _out_4 : "");
    if (_out_4) CDD_OCAML_FREE_HEAP(_out_4);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_emit_drop_index_sql(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_emit_drop_index_sql`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_emit_drop_index_sql(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char *_in_0 = NULL;
  char * _out_1 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  {
    size_t _slen = caml_string_length(_p0);
    _in_0 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_0) {
      memcpy(_in_0, String_val(_p0), _slen);
      _in_0[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_emit_drop_index_sql((const char *)_in_0, &_out_1);
  if (_in_0) CDD_OCAML_FREE_HEAP(_in_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_1 ? _out_1 : "");
    if (_out_1) CDD_OCAML_FREE_HEAP(_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_shard_create(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_shard_create`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_shard_create(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  size_t _in_0;
  struct ocaml_orm_shard * _out_1 = (struct ocaml_orm_shard *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (size_t)Long_val(_p0);
  _rc = ocaml_orm_shard_create(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_shard(_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_shard_add_node(value _p0, value _p1, value _p2);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_shard_add_node`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_shard_add_node(value _p0, value _p1, value _p2) {
  CAMLparam3(_p0, _p1, _p2);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_shard * _in_0;
  size_t _in_1;
  struct ocaml_orm_db * _in_2;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_shard *)cdd_unbox_ocaml_orm_shard(_p0);
  _in_1 = (size_t)Long_val(_p1);
  _in_2 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p2);
  _rc = ocaml_orm_shard_add_node(_in_0, _in_1, _in_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_shard_route_i64(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_shard_route_i64`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_shard_route_i64(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_shard * _in_0;
  int64_t _in_1;
  size_t _out_2 = (size_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_shard *)cdd_unbox_ocaml_orm_shard(_p0);
  _in_1 = (int64_t)Int64_val(_p1);
  _rc = ocaml_orm_shard_route_i64(_in_0, _in_1, &_out_2);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = Val_long((long)(_out_2));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_shard_route_str(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_shard_route_str`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_shard_route_str(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_shard * _in_0;
  char *_in_1 = NULL;
  size_t _out_2 = (size_t)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_shard *)cdd_unbox_ocaml_orm_shard(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  _rc = ocaml_orm_shard_route_str(_in_0, (const char *)_in_1, &_out_2);
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = Val_long((long)(_out_2));
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_shard_scatter_gather_sql(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_shard_scatter_gather_sql`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_shard_scatter_gather_sql(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_shard * _in_0;
  char *_in_1 = NULL;
  struct ocaml_orm_rs * _out_2 = (struct ocaml_orm_rs *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_shard *)cdd_unbox_ocaml_orm_shard(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_shard_scatter_gather_sql(_in_0, (const char *)_in_1, &_out_2);
  caml_acquire_runtime_system();
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = cdd_box_ocaml_orm_rs(_out_2);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_shard_free(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_shard_free`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_shard_free(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_shard * _in_0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_shard *)cdd_unbox_ocaml_orm_shard(_p0);
  _rc = ocaml_orm_shard_free(_in_0);
  {
    struct cdd_wrap_ocaml_orm_shard *_dw = (struct cdd_wrap_ocaml_orm_shard *)Data_custom_val(_p0);
    _dw->ptr = NULL;
  }
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_uuid_v4(value _unit);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_uuid_v4`.
 * @param _unit OCaml unit value.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_uuid_v4(value _unit) {
  CAMLparam1(_unit);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  char * _out_0 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  (void)_unit;
  _rc = ocaml_orm_uuid_v4(&_out_0);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_0 ? _out_0 : "");
    if (_out_0) CDD_OCAML_FREE_HEAP(_out_0);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_odbc_get_sqlstate(value _p0);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_odbc_get_sqlstate`.
 * @param _p0 Input OCaml value 0.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_odbc_get_sqlstate(value _p0) {
  CAMLparam1(_p0);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  char * _out_1 = (char *)0;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _rc = ocaml_orm_odbc_get_sqlstate(_in_0, &_out_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  {
    _vtmp = caml_copy_string(_out_1 ? _out_1 : "");
    if (_out_1) CDD_OCAML_FREE_HEAP(_out_1);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, _vtmp);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_odbc_set_isolation(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_odbc_set_isolation`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_odbc_set_isolation(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  ocaml_orm_isolation_t _in_1;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (ocaml_orm_isolation_t)Long_val(_p1);
  caml_release_runtime_system();
  _rc = ocaml_orm_odbc_set_isolation(_in_0, _in_1);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_db2_set_client_info(value _p0, value _p1, value _p2, value _p3, value _p4);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_db2_set_client_info`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @param _p2 Input OCaml value 2.
 * @param _p3 Input OCaml value 3.
 * @param _p4 Input OCaml value 4.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_db2_set_client_info(value _p0, value _p1, value _p2, value _p3, value _p4) {
  CAMLparam5(_p0, _p1, _p2, _p3, _p4);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  char *_in_1 = NULL;
  char *_in_2 = NULL;
  char *_in_3 = NULL;
  char *_in_4 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p2);
    _in_2 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_2) {
      memcpy(_in_2, String_val(_p2), _slen);
      _in_2[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p3);
    _in_3 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_3) {
      memcpy(_in_3, String_val(_p3), _slen);
      _in_3[_slen] = '\0';
    }
  }
  {
    size_t _slen = caml_string_length(_p4);
    _in_4 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_4) {
      memcpy(_in_4, String_val(_p4), _slen);
      _in_4[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_db2_set_client_info(_in_0, (const char *)_in_1, (const char *)_in_2, (const char *)_in_3, (const char *)_in_4);
  caml_acquire_runtime_system();
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if (_in_2) CDD_OCAML_FREE_HEAP(_in_2);
  if (_in_3) CDD_OCAML_FREE_HEAP(_in_3);
  if (_in_4) CDD_OCAML_FREE_HEAP(_in_4);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_db2_set_schema(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_db2_set_schema`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_db2_set_schema(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  char *_in_1 = NULL;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  {
    size_t _slen = caml_string_length(_p1);
    _in_1 = (char *)CDD_OCAML_MALLOC(_slen + 1u);
    if (_in_1) {
      memcpy(_in_1, String_val(_p1), _slen);
      _in_1[_slen] = '\0';
    }
  }
  caml_release_runtime_system();
  _rc = ocaml_orm_db2_set_schema(_in_0, (const char *)_in_1);
  caml_acquire_runtime_system();
  if (_in_1) CDD_OCAML_FREE_HEAP(_in_1);
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

#if !defined(CDD_OCAML_HAS_STUBS_HEADER)
value cdd_ocaml_nat_ocaml_orm_db2_set_isolation(value _p0, value _p1);
#endif
/**
 * @brief Native OCaml 5.5 C stub for `ocaml_orm_db2_set_isolation`.
 * @param _p0 Input OCaml value 0.
 * @param _p1 Input OCaml value 1.
 * @return Marshaled OCaml result value.
 */
value cdd_ocaml_nat_ocaml_orm_db2_set_isolation(value _p0, value _p1) {
  CAMLparam2(_p0, _p1);
  CAMLlocal3(_res, _tup, _vtmp);
  ocaml_orm_error_t _rc;
  struct ocaml_orm_db * _in_0;
  ocaml_orm_isolation_t _in_1;
  (void)_tup;
  (void)_vtmp;
  _in_0 = (struct ocaml_orm_db *)cdd_unbox_ocaml_orm_db(_p0);
  _in_1 = (ocaml_orm_isolation_t)Long_val(_p1);
  caml_release_runtime_system();
  _rc = ocaml_orm_db2_set_isolation(_in_0, _in_1);
  caml_acquire_runtime_system();
  if ((int)_rc != 0) {
    _res = caml_alloc(1u, 1);
    Store_field(_res, 0u, Val_long((long)_rc));
    CAMLreturn(_res);
  }
  _res = caml_alloc(1u, 0);
  Store_field(_res, 0u, Val_unit);
  CAMLreturn(_res);
}

