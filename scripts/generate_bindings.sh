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
  CDD_C_BIN="${REPO_ROOT}/build/bin/cdd-c"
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
mkdir -p "${RAW_OUT}" "${CTYPES_OUT}" \
  "${STAGE_DIR}/ffi" \
  "${STAGE_DIR}/src/generated" \
  "${STAGE_DIR}/lib/raw" \
  "${STAGE_DIR}/lib_ctypes"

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

# Stage C89 stubs, adding @module tag and rewriting directory basename include to ocaml_orm_ffi.h
sed -e 's| \* @file ocaml_orm_c_native_stubs.c| * @file ocaml_orm_c_native_stubs.c\
 * @module ocaml_orm_c_stubs|' \
    -e 's|#include "include"|#include "ocaml_orm_ffi.h"|g' \
  "${RAW_OUT}/ocaml_orm_c_native_stubs.c" \
  > "${STAGE_DIR}/src/generated/ocaml_orm_c_stubs.c"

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
