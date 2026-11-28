# Hybrid CMake (ISO C89 facade + c-orm) + Dune 3.17+ (OCaml 5.5+) Makefile

OPAM_ROOT ?= $(CURDIR)/_opam/opam-root
OPAM_SWITCH ?= default
ifneq ($(wildcard $(OPAM_ROOT)/$(OPAM_SWITCH)),)
  OPAM_ENV = OPAMROOT="$(OPAM_ROOT)" OPAMSWITCH="$(OPAM_SWITCH)"
  OPAM_EXEC = $(OPAM_ENV) opam exec --root="$(OPAM_ROOT)" --switch="$(OPAM_SWITCH)" --
else
  OPAM_ENV =
  OPAM_EXEC = opam exec --
endif

BUILD_DIR ?= build
COV_C_DIR ?= build_cov
ASAN_C_DIR ?= build_asan
JOBS ?= 8

UNAME_S := $(shell uname -s 2>/dev/null || echo Unknown)
ifeq ($(UNAME_S),Darwin)
  DYLIB_PATH ?= $(CURDIR)/$(BUILD_DIR)/lib/libocaml_orm_c.dylib
else ifneq (,$(findstring MINGW,$(UNAME_S))$(findstring MSYS,$(UNAME_S))$(findstring CYGWIN,$(UNAME_S)))
  DYLIB_PATH ?= $(CURDIR)/$(BUILD_DIR)/bin/libocaml_orm_c.dll
else
  DYLIB_PATH ?= $(CURDIR)/$(BUILD_DIR)/lib/libocaml_orm_c.so
endif

.PHONY: all deps regen regen-check build-c build test-c test-py test doc doc-check \
        coverage-c coverage lint fmt fmt-check doc-shield test-shield shields \
        package clean help

all: build test doc-check lint

help:
	@echo "Targets:"
	@echo "  make deps         Bootstrap local _opam/opam-root for OCaml 5.5+"
	@echo "  make regen        Regenerate C89 stubs, Raw_ffi, and Ctypes via ../cdd-c"
	@echo "  make regen-check  Verify zero FFI binding drift"
	@echo "  make build-c      Configure and compile C89 facade + c-orm static/shared libs"
	@echo "  make build        Compile C89 + OCaml 5.5 SDK, optional Ctypes, and CLI"
	@echo "  make test-c       Run C89 unit, ABI, stub, OOM, and ASan+UBSan suites"
	@echo "  make test-py      Run Python script unit tests with 100% branch coverage"
	@echo "  make test         Run C89 + Python + OCaml 5.5 test suites"
	@echo "  make doc          Generate odoc HTML and Doxygen C89 API docs"
	@echo "  make doc-check    Enforce 100% OCaml, C89, and Python doc coverage"
	@echo "  make coverage-c   Enforce 100% C89 function/line/branch coverage"
	@echo "  make coverage     Enforce 100% OCaml + C89 + Python function/line/branch coverage"
	@echo "  make lint         Run check_no_unsafe, cppcheck, check_enum_returns, opam lint"
	@echo "  make fmt          Format C89, Python, and Dune sources"
	@echo "  make fmt-check    Verify C89 formatting and Dune file formatting"
	@echo "  make shields      Verify 100% doc & test coverage and update README badges"
	@echo "  make package      Build local OS+arch binary & source archives in dist/"
	@echo "  make clean        Remove build artifacts"

deps:
	@if [ ! -d "$(OPAM_ROOT)/$(OPAM_SWITCH)" ]; then \
		mkdir -p "$(OPAM_ROOT)" && \
		opam init --root="$(OPAM_ROOT)" --bare --no-setup --disable-sandboxing -y && \
		opam switch create "$(OPAM_SWITCH)" --root="$(OPAM_ROOT)" ocaml-system -y; \
	fi
	OPAMROOT="$(OPAM_ROOT)" OPAMSWITCH="$(OPAM_SWITCH)" \
		opam install --root="$(OPAM_ROOT)" --switch="$(OPAM_SWITCH)" \
		dune odoc bisect_ppx_ng ctypes ctypes-foreign -y

regen:
	./scripts/generate_bindings.sh

regen-check:
	./scripts/generate_bindings.sh --check

build-c:
	cmake -S . -B "$(BUILD_DIR)" -DCMAKE_BUILD_TYPE=Release
	cmake --build "$(BUILD_DIR)" -j"$(JOBS)"

build: build-c
	$(OPAM_EXEC) dune build @all

test-c: build-c
	ctest --test-dir "$(BUILD_DIR)" --output-on-failure

test-py:
	python3 -m coverage run --branch --source=scripts -m pytest -q tests/python
	python3 -m coverage report --fail-under=100 --show-missing

test: test-c build
	OCAML_ORM_DYLIB_TEST_PATH="$(DYLIB_PATH)" $(OPAM_EXEC) dune runtest --force

doc: build
	$(OPAM_EXEC) dune build @doc
	@if command -v doxygen >/dev/null 2>&1 && [ -f Doxyfile.in ]; then \
		sed "s|@PROJECT_SOURCE_DIR@|$(CURDIR)|g; s|@PROJECT_BINARY_DIR@|$(CURDIR)/$(BUILD_DIR)|g" Doxyfile.in > "$(BUILD_DIR)/Doxyfile" && \
		doxygen "$(BUILD_DIR)/Doxyfile"; \
	fi

doc-check: doc
	$(OPAM_EXEC) dune exec tools/check_doc_coverage_cli.exe -- lib lib_ctypes bin tools test
	python3 scripts/generate_undercovered.py --doc
	python3 scripts/check_python_docs.py scripts tests/python

coverage-c:
	cmake -S . -B "$(COV_C_DIR)" -DCMAKE_BUILD_TYPE=Release -DOCAML_ORM_ENABLE_COVERAGE=ON
	find "$(COV_C_DIR)" -name '*.gcda' -delete
	cmake --build "$(COV_C_DIR)" -j"$(JOBS)"
	ctest --test-dir "$(COV_C_DIR)" --output-on-failure
	python3 scripts/generate_undercovered.py --doc --coverage --build-dir "$(COV_C_DIR)"
	rm -rf "$(COV_C_DIR)"

coverage: coverage-c build-c test-py
	rm -rf _coverage bisect*.coverage coverage.xml coverage.summary
	mkdir -p _coverage
	BISECT_FILE="$(CURDIR)/_coverage/bisect" OCAML_ORM_DYLIB_TEST_PATH="$(DYLIB_PATH)" \
		$(OPAM_EXEC) dune runtest --instrument-with bisect_ppx_ng --force
	$(OPAM_EXEC) bisect-ppx-report cobertura coverage.xml --coverage-path _coverage
	$(OPAM_EXEC) bisect-ppx-report summary --per-file --coverage-path _coverage > coverage.summary
	cat coverage.summary
	$(OPAM_EXEC) dune exec tools/check_coverage_cli.exe -- coverage.xml --summary coverage.summary --dirs lib,lib_ctypes,bin,tools

lint: build
	./scripts/generate_bindings.sh --check
	$(OPAM_EXEC) dune exec tools/check_no_unsafe_cli.exe -- lib lib_ctypes bin tools test
	python3 scripts/check_enum_returns_clang.py include src/c -p "$(BUILD_DIR)"
	python3 scripts/check_python_docs.py scripts tests/python
	@if command -v cppcheck >/dev/null 2>&1; then \
		cppcheck --error-exitcode=1 --enable=warning,performance,portability \
			--suppress=missingIncludeSystem -I include -I src/c include src/c; \
	fi
	$(OPAM_EXEC) opam lint ocaml-orm.opam

fmt:
	clang-format -i include/*.h src/c/*.h src/c/*.c tests/c/*.h tests/c/*.c
	@if command -v ruff >/dev/null 2>&1; then ruff format scripts tests/python; fi
	$(OPAM_EXEC) dune build @fmt --auto-promote || true

fmt-check:
	clang-format --dry-run --Werror include/*.h src/c/*.h src/c/*.c tests/c/*.h tests/c/*.c
	$(OPAM_EXEC) dune build @fmt

doc-shield: doc-check
	$(OPAM_EXEC) dune exec tools/update_shields_cli.exe -- --readme README.md --doc-dirs lib,lib_ctypes,bin,tools

test-shield: coverage
	$(OPAM_EXEC) dune exec tools/update_shields_cli.exe -- --readme README.md --coverage-summary coverage.summary --coverage-xml coverage.xml

shields: doc-check coverage
	$(OPAM_EXEC) dune exec tools/update_shields_cli.exe -- --readme README.md --doc-dirs lib,lib_ctypes,bin,tools --coverage-summary coverage.summary --coverage-xml coverage.xml

package: build
	$(OPAM_EXEC) dune build -p ocaml-orm @install
	python3 scripts/package_release.py --mode source --version v0.1.0-local --repo-root . --out-dir dist

clean:
	$(OPAM_EXEC) dune clean || true
	rm -rf "$(BUILD_DIR)" "$(COV_C_DIR)" "$(ASAN_C_DIR)" dist _coverage coverage.xml coverage.summary .coverage bisect*.coverage
