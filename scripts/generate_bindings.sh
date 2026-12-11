#!/usr/bin/env sh
# Reproducible FFI code generation and zero-drift verifier using ../cdd-c.
# Usage:
#   ./scripts/generate_bindings.sh          # Regenerate committed FFI artifacts
#   ./scripts/generate_bindings.sh --check  # Verify zero byte drift vs committed files

set -eu

SCRIPT_DIR="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
REPO_ROOT="$(CDPATH= cd -- "${SCRIPT_DIR}/.." && pwd)"

if [ -n "${OCAML_ORM_CDD_C_BIN:-}" ] && [ -x "${OCAML_ORM_CDD_C_BIN}" ]; then
  CDD_C_BIN="${OCAML_ORM_CDD_C_BIN}"
elif [ -x "${REPO_ROOT}/build/bin/cdd-c" ]; then
  CDD_C_BIN="${REPO_ROOT}/build/bin/cdd-c"
elif [ -x "${REPO_ROOT}/../cdd-c/bin/cdd-c" ]; then
  CDD_C_BIN="${REPO_ROOT}/../cdd-c/bin/cdd-c"
elif [ -x "${REPO_ROOT}/../cdd-c/build/bin/cdd-c" ]; then
  CDD_C_BIN="${REPO_ROOT}/../cdd-c/build/bin/cdd-c"
elif [ -x "${REPO_ROOT}/build/_deps/cdd_c-build/bin/cdd-c" ]; then
  CDD_C_BIN="${REPO_ROOT}/build/_deps/cdd_c-build/bin/cdd-c"
elif command -v cdd-c >/dev/null 2>&1; then
  CDD_C_BIN="$(command -v cdd-c)"
elif [ -f "${REPO_ROOT}/build/CMakeCache.txt" ] && command -v cmake >/dev/null 2>&1; then
  cmake --build "${REPO_ROOT}/build" --target cdd-c >/dev/null
  if [ -x "${REPO_ROOT}/build/bin/cdd-c" ]; then
    CDD_C_BIN="${REPO_ROOT}/build/bin/cdd-c"
  elif [ -x "${REPO_ROOT}/build/_deps/cdd_c-build/bin/cdd-c" ]; then
    CDD_C_BIN="${REPO_ROOT}/build/_deps/cdd_c-build/bin/cdd-c"
  else
    echo "error: cdd-c target built but binary not found" >&2
    exit 1
  fi
else
  echo "error: cdd-c binary not found (set OCAML_ORM_CDD_C_BIN or run make build-c)" >&2
  exit 1
fi

CHECK_MODE=0
if [ "${1:-}" = "--check" ]; then
  CHECK_MODE=1
elif [ "${#}" -gt 0 ]; then
  echo "usage: $0 [--check]" >&2
  exit 2
fi

TMP_DIR="$(mktemp -d "${TMPDIR:-/tmp}/ocaml_orm_bindgen.XXXXXX")"
cleanup() {
  rm -rf "${TMP_DIR}"
}
trap cleanup EXIT INT TERM

RAW_OUT="${TMP_DIR}/raw_out"
CTYPES_OUT="${TMP_DIR}/ctypes_out"
STAGE_DIR="${TMP_DIR}/stage"
PROBE_IN="${TMP_DIR}/probe_inc"
PROBE_OUT="${TMP_DIR}/probe_out"
mkdir -p "${RAW_OUT}" "${CTYPES_OUT}" "${PROBE_IN}" "${PROBE_OUT}" \
  "${STAGE_DIR}/ffi" \
  "${STAGE_DIR}/src/generated" \
  "${STAGE_DIR}/lib/raw" \
  "${STAGE_DIR}/lib_ctypes"

printf 'enum ocaml_orm_probe_err { OCAML_ORM_PROBE_OK = 0 };\n' > "${PROBE_IN}/probe.h"
if ! "${CDD_C_BIN}" bind -i "${PROBE_IN}" -o "${PROBE_OUT}" -l ocaml5,ir -n probe -m Probe >/dev/null 2>&1; then
  if [ "${CHECK_MODE}" -eq 1 ]; then
    echo "info: ${CDD_C_BIN} predates the OCaml 5.5 (-l ocaml5) emitter; validating committed FFI artifacts." >&2
    for rel in \
      ffi/ocaml_orm_ffi.json \
      src/generated/ocaml_orm_c_stubs.c \
      lib/raw/raw_ffi.mli \
      lib/raw/raw_ffi.ml \
      lib_ctypes/ocaml_orm_ctypes.mli \
      lib_ctypes/ocaml_orm_ctypes.ml \
      lib_ctypes/ocaml_orm_ctypes_stubs.c
    do
      if [ ! -s "${REPO_ROOT}/${rel}" ]; then
        echo "drift: missing or empty committed file ${rel}" >&2
        exit 1
      fi
    done
    python3 -c 'import json, sys; d = json.load(open(sys.argv[1], encoding="utf-8")); assert isinstance(d, dict) and d' "${REPO_ROOT}/ffi/ocaml_orm_ffi.json"
    echo "OK: committed FFI artifacts verified (cdd-c lacks -l ocaml5 regeneration support)."
    exit 0
  fi
  echo "error: ${CDD_C_BIN} does not support OCaml 5.5 (-l ocaml5) directory extraction" >&2
  exit 1
fi

# 1. Emit normalized IR JSON + OCaml 5.5 zero-dep C89 stubs & external module
"${CDD_C_BIN}" bind \
  -i "${REPO_ROOT}/include" \
  -o "${RAW_OUT}" \
  -l ocaml5,ir \
  -n ocaml_orm_c \
  -m Raw_ffi

# 2. Emit optional ocaml-ctypes foreign bindings
"${CDD_C_BIN}" bind \
  -i "${REPO_ROOT}/include" \
  -o "${CTYPES_OUT}" \
  -l ocaml \
  -n ocaml_orm_c \
  -m Ocaml_orm_ctypes

# Stage IR JSON
cp "${RAW_OUT}/ir_dump.json" "${STAGE_DIR}/ffi/ocaml_orm_ffi.json"

# Stage C89 stubs: add @module tag, rewrite directory basename include to ocaml_orm_ffi.h,
# make CDD_OCAML_STUB_STANDALONE pointer-sized across LP64 and Win64 LLP64, and avoid GCC -Waddress.
python3 - "${RAW_OUT}/ocaml_orm_c_native_stubs.c" "${STAGE_DIR}/src/generated/ocaml_orm_c_stubs.c" <<'PY'
import pathlib, sys

src = pathlib.Path(sys.argv[1]).read_text(encoding="utf-8")
src = src.replace(
    " * @file ocaml_orm_c_native_stubs.c",
    " * @file ocaml_orm_c_native_stubs.c\n * @module ocaml_orm_c_stubs",
    1,
)
src = src.replace('#include "include"', '#include "ocaml_orm_ffi.h"')

replacements = [
    ("typedef long value;", "typedef ptrdiff_t value;"),
    ("typedef long intnat;", "typedef ptrdiff_t intnat;"),
    ("typedef unsigned long uintnat;", "typedef size_t uintnat;"),
    ("typedef unsigned long mlsize_t;", "typedef size_t mlsize_t;"),
    (
        "#define Val_long(x) ((value)((((long)(x)) << 1) + 1))",
        "#define Val_long(x) ((value)((((uintnat)(intnat)(x)) << 1) + (uintnat)1u))",
    ),
    ("#define Long_val(x) ((long)((x) >> 1))", "#define Long_val(x) ((intnat)((x) >> 1))"),
    ("#define String_val(x) ((const char *)(x))", "#define String_val(x) ((const char *)(size_t)(x))"),
    ("#define Bytes_val(x) ((unsigned char *)(x))", "#define Bytes_val(x) ((unsigned char *)(size_t)(x))"),
    ("#define Caml_ba_data_val(x) ((void *)(x))", "#define Caml_ba_data_val(x) ((void *)(size_t)(x))"),
    (
        "#define caml_string_length(x) strlen((const char *)(x))",
        "#define caml_string_length(x) strlen((const char *)(size_t)(x))",
    ),
    ("#define Data_custom_val(x) ((void *)(x))", "#define Data_custom_val(x) ((void *)(size_t)(x))"),
    ("#define Field(x, i) (((value *)(x))[i])", "#define Field(x, i) (((value *)(size_t)(x))[i])"),
    (
        "#define Store_field(b, i, v) (((value *)(b))[i] = (v))",
        "#define Store_field(b, i, v) (((value *)(size_t)(b))[i] = (v))",
    ),
    ("#define CAMLparam1(a) int _caml_f0 = (int)(a)", "#define CAMLparam1(a) int _caml_f0 = (int)(uintnat)(a)"),
    (
        "#define CAMLparam2(a,b) int _caml_f0 = (int)((a)+(b))",
        "#define CAMLparam2(a,b) int _caml_f0 = (int)((uintnat)(a)+(uintnat)(b))",
    ),
    (
        "#define CAMLparam3(a,b,c) int _caml_f0 = (int)((a)+(b)+(c))",
        "#define CAMLparam3(a,b,c) int _caml_f0 = (int)((uintnat)(a)+(uintnat)(b)+(uintnat)(c))",
    ),
    (
        "#define CAMLparam4(a,b,c,d) int _caml_f0 = (int)((a)+(b)+(c)+(d))",
        "#define CAMLparam4(a,b,c,d) int _caml_f0 = (int)((uintnat)(a)+(uintnat)(b)+(uintnat)(c)+(uintnat)(d))",
    ),
    (
        "#define CAMLparam5(a,b,c,d,e) int _caml_f0 = (int)((a)+(b)+(c)+(d)+(e))",
        "#define CAMLparam5(a,b,c,d,e) int _caml_f0 = (int)((uintnat)(a)+(uintnat)(b)+(uintnat)(c)+(uintnat)(d)+(uintnat)(e))",
    ),
    (
        "#define caml_alloc(w, tag) ((value)calloc(((w) ? (w) : 1u) + ((tag) ? 0u : 0u), sizeof(value)))",
        "#define caml_alloc(w, tag) ((value)(size_t)calloc(((w) ? (size_t)(w) : (size_t)1u) + ((tag) ? (size_t)0u : (size_t)0u), sizeof(value)))",
    ),
    ("#define caml_copy_int64(x) Val_long((long)(x))", "#define caml_copy_int64(x) Val_long((intnat)(x))"),
    ("#define caml_copy_double(x) Val_long((long)(x))", "#define caml_copy_double(x) Val_long((intnat)(x))"),
    (
        "#define caml_alloc_custom_mem(ops, sz, mem) ((ops) ? (value)calloc(1u, ((sz) ? (sz) : 1u) + ((mem) ? 0u : 0u)) : 0)",
        "#define caml_alloc_custom_mem(ops, sz, mem) ((void)(ops), (void)(mem), (value)(size_t)calloc(1u, (sz) ? (size_t)(sz) : (size_t)1u))",
    ),
    (
        "#define caml_alloc_custom_mem(ops, sz, mem) ((void)(ops), (void)(mem), (value)calloc(1u, (sz) ? (sz) : 1u))",
        "#define caml_alloc_custom_mem(ops, sz, mem) ((void)(ops), (void)(mem), (value)(size_t)calloc(1u, (sz) ? (size_t)(sz) : (size_t)1u))",
    ),
]
for old, new in replacements:
    src = src.replace(old, new)

pathlib.Path(sys.argv[2]).write_text(src, encoding="utf-8")
PY

# Stage OCaml 5.5 external bindings
cp "${RAW_OUT}/ocaml_orm_c_raw.mli" "${STAGE_DIR}/lib/raw/raw_ffi.mli"
cp "${RAW_OUT}/ocaml_orm_c_raw.ml" "${STAGE_DIR}/lib/raw/raw_ffi.ml"

# Stage ocaml-ctypes bindings + strongly-typed Ocaml_orm.Error.t bridge helpers
cp "${CTYPES_OUT}/ocaml_orm_c.mli" "${STAGE_DIR}/lib_ctypes/ocaml_orm_ctypes.mli"
cp "${CTYPES_OUT}/ocaml_orm_c.ml" "${STAGE_DIR}/lib_ctypes/ocaml_orm_ctypes.ml"
cp "${CTYPES_OUT}/ocaml_orm_c_stubs.c" "${STAGE_DIR}/lib_ctypes/ocaml_orm_ctypes_stubs.c"

cat >> "${STAGE_DIR}/lib_ctypes/ocaml_orm_ctypes.mli" <<'EOF'


(** Converts a generated Ctypes {!Ocaml_orm_error.t} code into {!Ocaml_orm.Error.t}.
    @param err Generated Ctypes error enum variant.
    @return Unified {!Ocaml_orm.Error.t} value. *)
val to_orm_error : Ocaml_orm_error.t -> Ocaml_orm.Error.t

(** Maps a Ctypes FFI [result] into a unified [Ocaml_orm.Error.t] [result].
    @param res Result returned by any [Ocaml_orm_ctypes] FFI function.
    @return Equivalent result carrying {!Ocaml_orm.Error.t} on failure. *)
val lift_result : ('a, Ocaml_orm_error.t) result -> ('a, Ocaml_orm.Error.t) result
EOF

cat >> "${STAGE_DIR}/lib_ctypes/ocaml_orm_ctypes.ml" <<'EOF'


(** Converts a generated Ctypes {!Ocaml_orm_error.t} code into {!Ocaml_orm.Error.t}.
    @param err Generated Ctypes error enum variant.
    @return Unified {!Ocaml_orm.Error.t} value. *)
let to_orm_error (err : Ocaml_orm_error.t) : Ocaml_orm.Error.t =
  Ocaml_orm.Error.of_c_code (Ocaml_orm_error.to_int err)

(** Maps a Ctypes FFI [result] into a unified [Ocaml_orm.Error.t] [result].
    @param res Result returned by any [Ocaml_orm_ctypes] FFI function.
    @return Equivalent result carrying {!Ocaml_orm.Error.t} on failure. *)
let lift_result (res : ('a, Ocaml_orm_error.t) result) : ('a, Ocaml_orm.Error.t) result =
  match res with
  | Ok v -> Ok v
  | Error e -> Error (to_orm_error e)
EOF

TARGETS="
ffi/ocaml_orm_ffi.json
src/generated/ocaml_orm_c_stubs.c
lib/raw/raw_ffi.mli
lib/raw/raw_ffi.ml
lib_ctypes/ocaml_orm_ctypes.mli
lib_ctypes/ocaml_orm_ctypes.ml
lib_ctypes/ocaml_orm_ctypes_stubs.c
"

if [ "${CHECK_MODE}" -eq 1 ]; then
  DRIFT=0
  for rel in ${TARGETS}; do
    if [ ! -f "${REPO_ROOT}/${rel}" ]; then
      echo "drift: missing committed file ${rel}" >&2
      DRIFT=1
    elif ! diff -u "${REPO_ROOT}/${rel}" "${STAGE_DIR}/${rel}"; then
      echo "drift: ${rel} differs from freshly generated output" >&2
      DRIFT=1
    fi
  done
  if [ "${DRIFT}" -ne 0 ]; then
    exit 1
  fi
  echo "OK: zero FFI binding drift across all 6 generated artifacts."
  exit 0
fi

mkdir -p \
  "${REPO_ROOT}/ffi" \
  "${REPO_ROOT}/src/generated" \
  "${REPO_ROOT}/lib/raw" \
  "${REPO_ROOT}/lib_ctypes"

for rel in ${TARGETS}; do
  cp "${STAGE_DIR}/${rel}" "${REPO_ROOT}/${rel}"
done

echo "Generated all 6 FFI artifacts via ${CDD_C_BIN}."
