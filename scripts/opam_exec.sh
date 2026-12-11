#!/usr/bin/env sh
# Portable OPAM command runner for ocaml-orm Makefile and pre-commit hooks.
# Resolves an active OPAM switch across:
#   1. Project-local _opam/opam-root
#   2. Explicit OPAMROOT or initialized global opam (CI setup-ocaml or ~/.opam)
#   3. Sibling repository ../*/_opam/opam-root switches
#   4. Automatic local bootstrap via `make deps` when no switch exists yet.

set -eu

SCRIPT_DIR="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
REPO_ROOT="$(CDPATH= cd -- "${SCRIPT_DIR}/.." && pwd)"
SWITCH="${OPAM_SWITCH:-default}"

if [ "${#}" -eq 0 ]; then
  echo "usage: $0 <command> [args...]" >&2
  exit 2
fi

if [ -n "${OPAM_ROOT:-}" ] && [ -d "${OPAM_ROOT}/${SWITCH}" ]; then
  OPAMROOT="${OPAM_ROOT}"
  OPAMSWITCH="${SWITCH}"
  export OPAMROOT OPAMSWITCH
  exec opam exec --root="${OPAMROOT}" --switch="${OPAMSWITCH}" -- "$@"
fi

if [ -d "${REPO_ROOT}/_opam/opam-root/${SWITCH}" ]; then
  OPAMROOT="${REPO_ROOT}/_opam/opam-root"
  OPAMSWITCH="${SWITCH}"
  export OPAMROOT OPAMSWITCH
  exec opam exec --root="${OPAMROOT}" --switch="${OPAMSWITCH}" -- "$@"
fi

if opam exec -- dune --version >/dev/null 2>&1; then
  exec opam exec -- "$@"
fi

for cand in "${REPO_ROOT}"/../*/_opam/opam-root; do
  if [ -d "${cand}/${SWITCH}" ] && \
     opam exec --root="${cand}" --switch="${SWITCH}" -- dune --version >/dev/null 2>&1 && \
     opam exec --root="${cand}" --switch="${SWITCH}" -- odoc --version >/dev/null 2>&1; then
    OPAMROOT="${cand}"
    OPAMSWITCH="${SWITCH}"
    export OPAMROOT OPAMSWITCH
    exec opam exec --root="${OPAMROOT}" --switch="${OPAMSWITCH}" -- "$@"
  fi
done

make -C "${REPO_ROOT}" deps >&2
OPAMROOT="${REPO_ROOT}/_opam/opam-root"
OPAMSWITCH="${SWITCH}"
export OPAMROOT OPAMSWITCH
exec opam exec --root="${OPAMROOT}" --switch="${OPAMSWITCH}" -- "$@"
