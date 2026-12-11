cmake_minimum_required(VERSION 3.14)

if(POLICY CMP0077)
  cmake_policy(SET CMP0077 NEW)
  set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
endif()
if(POLICY CMP0135)
  cmake_policy(SET CMP0135 NEW)
endif()

project(ocaml_orm_c VERSION 0.1.0 LANGUAGES C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
foreach(_cfg DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${_cfg} "${CMAKE_BINARY_DIR}/bin")
  set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${_cfg} "${CMAKE_BINARY_DIR}/lib")
  set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${_cfg} "${CMAKE_BINARY_DIR}/lib")
endforeach()

option(OCAML_ORM_BUILD_TESTS "Build C89 unit, ABI, stub, and OOM test suites" ON)
option(OCAML_ORM_ENABLE_COVERAGE "Enable gcov/llvm-cov instrumentation on ocaml-orm C89 sources" OFF)
option(OCAML_ORM_ENABLE_ASAN "Enable AddressSanitizer + UndefinedBehaviorSanitizer" OFF)
option(OCAML_ORM_USE_SIBLINGS "Prefer sibling checkouts in ../ or ../../ when present" ON)

# Configure upstream c-orm options before loading ../c-orm
set(C_ORM_SQLITE "LINKED" CACHE STRING "SQLite driver linkage" FORCE)
set(C_ORM_POSTGRESQL "DYNAMIC" CACHE STRING "PostgreSQL driver linkage")
set(C_ORM_MYSQL "DYNAMIC" CACHE STRING "MySQL driver linkage")
set(C_ORM_ENABLE_ODBC ON CACHE BOOL "Enable Generic ODBC 3.52 driver" FORCE)
set(C_ORM_ENABLE_DB2 ON CACHE BOOL "Enable IBM Db2 CLI/ODBC driver" FORCE)
set(C_ORM_ENABLE_COPYBOOK ON CACHE BOOL "Enable COBOL Copybook engine" FORCE)
set(C_ORM_THREADING ON CACHE BOOL "Enable thread-safe pools and mutexes" FORCE)

# Prefer sibling checkouts in ../ or ../../ when present for zero-network builds
if(OCAML_ORM_USE_SIBLINGS)
  set(_SIBLING_ROOTS "${CMAKE_CURRENT_SOURCE_DIR}/.." "${CMAKE_CURRENT_SOURCE_DIR}/../..")
  foreach(_pair
      "C_STR_SPAN:c-str-span"
      "C89STRINGUTILS:c89stringutils"
      "CFS:c-fs"
      "PARSON:parson"
      "GREATEST:greatest"
      "CDD_C:cdd-c")
    string(REPLACE ":" ";" _parts "${_pair}")
    list(GET _parts 0 _fc_key)
    list(GET _parts 1 _dir_name)
    foreach(_sib_root IN LISTS _SIBLING_ROOTS)
      if(EXISTS "${_sib_root}/${_dir_name}/CMakeLists.txt" AND NOT DEFINED FETCHCONTENT_SOURCE_DIR_${_fc_key})
        get_filename_component(_real_dep "${_sib_root}/${_dir_name}" REALPATH)
        set(FETCHCONTENT_SOURCE_DIR_${_fc_key} "${_real_dep}" CACHE PATH "Local ${_dir_name} source" FORCE)
      endif()
    endforeach()
  endforeach()
endif()

set(_SAVED_BUILD_TESTING "${BUILD_TESTING}")
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
set(C_ORM_BUILD_TESTS OFF CACHE BOOL "Disable upstream c-orm tests" FORCE)
set(C_ORM_BUILD_EXAMPLES OFF CACHE BOOL "Disable upstream c-orm examples" FORCE)
set(C_ORM_BUILD_BENCHMARKS OFF CACHE BOOL "Disable upstream c-orm benchmarks" FORCE)
set(C_CDD_BUILD_TESTS OFF CACHE BOOL "Disable upstream cdd-c tests" FORCE)
set(C_CDD_INSTALL OFF CACHE BOOL "Disable upstream cdd-c install rules" FORCE)

if(DEFINED OCAML_ORM_C_ORM_DIR AND EXISTS "${OCAML_ORM_C_ORM_DIR}/CMakeLists.txt")
  get_filename_component(_C_ORM_REAL "${OCAML_ORM_C_ORM_DIR}" REALPATH)
  add_subdirectory("${_C_ORM_REAL}" "${CMAKE_BINARY_DIR}/c_orm_build" EXCLUDE_FROM_ALL)
elseif(OCAML_ORM_USE_SIBLINGS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../c-orm/CMakeLists.txt")
  get_filename_component(_C_ORM_REAL "${CMAKE_CURRENT_SOURCE_DIR}/../c-orm" REALPATH)
  add_subdirectory("${_C_ORM_REAL}" "${CMAKE_BINARY_DIR}/c_orm_build" EXCLUDE_FROM_ALL)
elseif(OCAML_ORM_USE_SIBLINGS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../c-orm/CMakeLists.txt")
  get_filename_component(_C_ORM_REAL "${CMAKE_CURRENT_SOURCE_DIR}/../../c-orm" REALPATH)
  add_subdirectory("${_C_ORM_REAL}" "${CMAKE_BINARY_DIR}/c_orm_build" EXCLUDE_FROM_ALL)
else()
  include(FetchContent)
  FetchContent_Declare(
    c_orm_upstream
    GIT_REPOSITORY https://github.com/SamuelMarks/c-orm.git
    GIT_TAG master
  )
  FetchContent_MakeAvailable(c_orm_upstream)
endif()

set(BUILD_TESTING "${_SAVED_BUILD_TESTING}" CACHE BOOL "" FORCE)

# Strip leaked -Werror / -WX / /WX from fetched upstream subproject INTERFACE
# flag targets (c_str_span, c89stringutils, c-fs, cdd-c) and link PRIVATE
# ocaml_orm_upstream_no_werror (-Wno-error / /WX-) onto third-party upstream
# targets so compiler-specific heuristics (e.g. Ubuntu 24.04 GCC 13 -O2/-O3
# -Wstringop-overread in cdd_ffi_ir_extractor.c and -Wrestrict in rewriter_body.c)
# never abort downstream builds, while keeping strict -Werror on all ocaml-orm targets.
foreach(_ext_flag_tgt
    c_str_span_compiler_flags
    c89stringutils_compiler_flags
    cfs_build_flags
    c_cdd_internal_flags
    c_cdd_compiler_flags)
  if(TARGET ${_ext_flag_tgt})
    get_target_property(_ext_if_opts ${_ext_flag_tgt} INTERFACE_COMPILE_OPTIONS)
    if(_ext_if_opts)
      list(REMOVE_ITEM _ext_if_opts "-Werror" "/WX" "-WX")
      string(REPLACE "-Werror;" "" _ext_if_opts "${_ext_if_opts}")
      string(REPLACE ";-Werror" "" _ext_if_opts "${_ext_if_opts}")
      string(REPLACE "-WX;" "" _ext_if_opts "${_ext_if_opts}")
      string(REPLACE ";-WX" "" _ext_if_opts "${_ext_if_opts}")
      string(REPLACE "/WX;" "" _ext_if_opts "${_ext_if_opts}")
      string(REPLACE ";/WX" "" _ext_if_opts "${_ext_if_opts}")
      set_target_properties(${_ext_flag_tgt} PROPERTIES INTERFACE_COMPILE_OPTIONS "${_ext_if_opts}")
    endif()
  endif()
endforeach()

add_library(ocaml_orm_upstream_no_werror INTERFACE)
if(MSVC)
  target_compile_options(ocaml_orm_upstream_no_werror INTERFACE /WX-)
else()
  target_compile_options(ocaml_orm_upstream_no_werror INTERFACE -Wno-error)
  if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
    target_compile_options(ocaml_orm_upstream_no_werror INTERFACE
      -Wno-restrict
      -Wno-stringop-overread
    )
  endif()
endif()

foreach(_up_tgt
    c_cdd
    cdd-c
    cdd-c-transform
    c-orm
    c-orm-async
    c_orm_legacy_cdd_db
    c_orm_standalone_fixtures
    cfs
    c89stringutils
    c_str_span)
  if(TARGET ${_up_tgt})
    get_target_property(_up_aliased ${_up_tgt} ALIASED_TARGET)
    get_target_property(_up_type ${_up_tgt} TYPE)
    if(NOT _up_aliased AND NOT _up_type STREQUAL "INTERFACE_LIBRARY")
      target_link_libraries(${_up_tgt} PRIVATE "$<BUILD_INTERFACE:ocaml_orm_upstream_no_werror>")
    endif()
  endif()
endforeach()

# Strict ISO C89 compiler flags for all ocaml-orm C sources
if(MSVC)
  set(OCAML_ORM_C89_FLAGS /W4 /WX)
else()
  set(OCAML_ORM_C89_FLAGS
    -std=c90
    -pedantic
    -Wall
    -Wextra
    -Werror
    -Wdeclaration-after-statement
    -Wmissing-prototypes
    -Wstrict-prototypes
    -Wold-style-definition
    -Wwrite-strings
    -Wcast-qual
    -Wshadow
    -Wconversion
    -Wno-long-long
  )
  if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
    list(APPEND OCAML_ORM_C89_FLAGS -Wno-unused-result)
  endif()
endif()

set(OCAML_ORM_COV_COMPILE_FLAGS "")
set(OCAML_ORM_COV_LINK_FLAGS "")
if(OCAML_ORM_ENABLE_COVERAGE AND NOT MSVC)
  set(OCAML_ORM_COV_COMPILE_FLAGS --coverage -O0 -g)
  set(OCAML_ORM_COV_LINK_FLAGS --coverage)
endif()

if(OCAML_ORM_ENABLE_ASAN AND NOT MSVC)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -g)
  add_link_options(-fsanitize=address,undefined)
endif()

set(OCAML_ORM_FACADE_SOURCES
  src/c/ocaml_orm_alloc.c
  src/c/ocaml_orm_db.c
  src/c/ocaml_orm_pool.c
  src/c/ocaml_orm_tx.c
  src/c/ocaml_orm_stmt.c
  src/c/ocaml_orm_schema_crud.c
  src/c/ocaml_orm_abstract.c
  src/c/ocaml_orm_ast.c
  src/c/ocaml_orm_mainframe.c
  src/c/ocaml_orm_migrations.c
)

add_library(ocaml_orm_c_obj OBJECT ${OCAML_ORM_FACADE_SOURCES})
target_include_directories(ocaml_orm_c_obj
  PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
  PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/c"
)
target_compile_definitions(ocaml_orm_c_obj PRIVATE C_ORM_TEST_ALLOCATOR)
target_compile_options(ocaml_orm_c_obj PRIVATE ${OCAML_ORM_C89_FLAGS} ${OCAML_ORM_COV_COMPILE_FLAGS})
target_link_libraries(ocaml_orm_c_obj PUBLIC c-orm)

# 1. Static archive for Dune zero-dependency <caml/*.h> linking
# Upstream c-orm links c_cdd (which provides native json_dom.c symbols); do not
# also link legacy parson or Linux/MinGW GNU ld fails with multiple json_* definitions.
add_library(ocaml_orm_c_static STATIC $<TARGET_OBJECTS:ocaml_orm_c_obj>)
set_target_properties(ocaml_orm_c_static PROPERTIES OUTPUT_NAME "ocaml_orm_c")
target_include_directories(ocaml_orm_c_static PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(ocaml_orm_c_static PUBLIC c-orm ${OCAML_ORM_COV_LINK_FLAGS})

# 2. Shared library (.dylib / .so / .dll) for optional ocaml-orm.ctypes dlopen.
# Compile facade sources directly with OCAML_ORM_SHARED + OCAML_ORM_BUILDING_DLL so
# OCAML_ORM_EXPORT expands to __declspec(dllexport) in the Windows PE export table,
# and omit gcovr --coverage flags here so CTest coverage only measures ocaml_orm_c_obj.
add_library(ocaml_orm_c_shared SHARED ${OCAML_ORM_FACADE_SOURCES})
set_target_properties(ocaml_orm_c_shared PROPERTIES OUTPUT_NAME "ocaml_orm_c")
target_include_directories(ocaml_orm_c_shared
  PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
  PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/c"
)
target_compile_definitions(ocaml_orm_c_shared
  PUBLIC
    OCAML_ORM_SHARED
  PRIVATE
    OCAML_ORM_BUILDING_DLL
    C_ORM_TEST_ALLOCATOR
)
target_compile_options(ocaml_orm_c_shared PRIVATE ${OCAML_ORM_C89_FLAGS})
target_link_libraries(ocaml_orm_c_shared PUBLIC c-orm)
if(UNIX AND NOT APPLE)
  target_link_options(ocaml_orm_c_shared PRIVATE -Wl,-Bsymbolic)
endif()

# Ensure upstream static archives are emitted into ${CMAKE_BINARY_DIR}/lib so Dune
# can link against a single -L directory cleanly.
foreach(_dep_tgt c-orm c_cdd cfs c89stringutils c_str_span sqlite3)
  if(TARGET ${_dep_tgt})
    set_target_properties(${_dep_tgt} PROPERTIES
      ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
      LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    )
  endif()
endforeach()

# Verify generated C89 stubs compile cleanly both:
# (a) in strict ISO C89 (-std=c90 -pedantic -Werror) via CDD_OCAML_STUB_STANDALONE
# (b) against OCaml 5.5's C11 <caml/*.h> runtime headers (-std=c11 -Werror)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/generated/ocaml_orm_c_stubs.c")
  add_library(ocaml_orm_c_stubs_c89_check OBJECT src/generated/ocaml_orm_c_stubs.c)
  target_include_directories(ocaml_orm_c_stubs_c89_check PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
  )
  target_compile_definitions(ocaml_orm_c_stubs_c89_check PRIVATE CDD_OCAML_STUB_STANDALONE)
  target_compile_options(ocaml_orm_c_stubs_c89_check PRIVATE ${OCAML_ORM_C89_FLAGS})
endif()

execute_process(
  COMMAND ocamlc -where
  OUTPUT_VARIABLE OCAML_STDLIB_DIR
  OUTPUT_STRIP_TRAILING_WHITESPACE
  ERROR_QUIET
)
if(OCAML_STDLIB_DIR AND EXISTS "${OCAML_STDLIB_DIR}/caml/mlvalues.h"
   AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/generated/ocaml_orm_c_stubs.c")
  add_library(ocaml_orm_c_stubs_check OBJECT src/generated/ocaml_orm_c_stubs.c)
  target_include_directories(ocaml_orm_c_stubs_check PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
  )
  target_include_directories(ocaml_orm_c_stubs_check SYSTEM PRIVATE
    "${OCAML_STDLIB_DIR}"
  )
  if(MSVC)
    target_compile_options(ocaml_orm_c_stubs_check PRIVATE /W4 /WX)
  else()
    target_compile_options(ocaml_orm_c_stubs_check PRIVATE
      -std=c11
      -Wall
      -Wextra
      -Werror
      -Wdeclaration-after-statement
      -Wmissing-prototypes
      -Wstrict-prototypes
      -Wold-style-definition
      -Wwrite-strings
      -Wcast-qual
      -Wshadow
    )
    if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
      target_compile_options(ocaml_orm_c_stubs_check PRIVATE -Wno-unused-result)
    endif()
  endif()
endif()

# CTest C89 test suites (populated in Phase 11)
if(OCAML_ORM_BUILD_TESTS)
  enable_testing()
  set(OCAML_ORM_C_TESTS
    test_c_abi_and_errors
    test_c_db_pool_tx_stmt
    test_c_schema_crud_ast
    test_c_mainframe_migrations
    test_c_stubs_standalone
    test_c_oom_sweep
  )
  foreach(_t ${OCAML_ORM_C_TESTS})
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/c/${_t}.c")
      add_executable(${_t} "tests/c/${_t}.c")
      target_include_directories(${_t} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/c"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/generated"
      )
      target_compile_definitions(${_t} PRIVATE C_ORM_TEST_ALLOCATOR)
      target_compile_options(${_t} PRIVATE ${OCAML_ORM_C89_FLAGS} ${OCAML_ORM_COV_COMPILE_FLAGS})
      target_link_libraries(${_t} PRIVATE ocaml_orm_c_static ${OCAML_ORM_COV_LINK_FLAGS})
      add_test(NAME ${_t} COMMAND ${_t})
    endif()
  endforeach()
endif()
