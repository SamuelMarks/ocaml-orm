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

# Configure upstream c-orm options before loading ../c-orm
set(C_ORM_SQLITE "LINKED" CACHE STRING "SQLite driver linkage" FORCE)
set(C_ORM_POSTGRESQL "DYNAMIC" CACHE STRING "PostgreSQL driver linkage")
set(C_ORM_MYSQL "DYNAMIC" CACHE STRING "MySQL driver linkage")
set(C_ORM_ENABLE_ODBC ON CACHE BOOL "Enable Generic ODBC 3.52 driver" FORCE)
set(C_ORM_ENABLE_DB2 ON CACHE BOOL "Enable IBM Db2 CLI/ODBC driver" FORCE)
set(C_ORM_ENABLE_COPYBOOK ON CACHE BOOL "Enable COBOL Copybook engine" FORCE)
set(C_ORM_THREADING ON CACHE BOOL "Enable thread-safe pools and mutexes" FORCE)

# Prefer sibling checkouts in ../ when present for zero-network builds
set(_SIBLING_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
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
  if(EXISTS "${_SIBLING_ROOT}/${_dir_name}/CMakeLists.txt" AND NOT DEFINED FETCHCONTENT_SOURCE_DIR_${_fc_key})
    get_filename_component(_real_dep "${_SIBLING_ROOT}/${_dir_name}" REALPATH)
    set(FETCHCONTENT_SOURCE_DIR_${_fc_key} "${_real_dep}" CACHE PATH "Local ${_dir_name} source" FORCE)
  endif()
endforeach()

set(_SAVED_BUILD_TESTING "${BUILD_TESTING}")
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)

if(DEFINED OCAML_ORM_C_ORM_DIR AND EXISTS "${OCAML_ORM_C_ORM_DIR}/CMakeLists.txt")
  get_filename_component(_C_ORM_REAL "${OCAML_ORM_C_ORM_DIR}" REALPATH)
  add_subdirectory("${_C_ORM_REAL}" "${CMAKE_BINARY_DIR}/c_orm_build" EXCLUDE_FROM_ALL)
elseif(EXISTS "${_SIBLING_ROOT}/c-orm/CMakeLists.txt")
  get_filename_component(_C_ORM_REAL "${_SIBLING_ROOT}/c-orm" REALPATH)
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
target_compile_definitions(ocaml_orm_c_obj PRIVATE OCAML_ORM_BUILDING_DLL C_ORM_TEST_ALLOCATOR)
target_compile_options(ocaml_orm_c_obj PRIVATE ${OCAML_ORM_C89_FLAGS} ${OCAML_ORM_COV_COMPILE_FLAGS})
target_link_libraries(ocaml_orm_c_obj PUBLIC c-orm)

# 1. Static archive for Dune zero-dependency <caml/*.h> linking
add_library(ocaml_orm_c_static STATIC $<TARGET_OBJECTS:ocaml_orm_c_obj>)
set_target_properties(ocaml_orm_c_static PROPERTIES OUTPUT_NAME "ocaml_orm_c")
target_include_directories(ocaml_orm_c_static PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(ocaml_orm_c_static PUBLIC c-orm ${OCAML_ORM_COV_LINK_FLAGS})
if(TARGET parson)
  target_link_libraries(ocaml_orm_c_static PUBLIC parson)
endif()

# 2. Shared library (.dylib / .so / .dll) for optional ocaml-orm.ctypes dlopen
add_library(ocaml_orm_c_shared SHARED $<TARGET_OBJECTS:ocaml_orm_c_obj>)
set_target_properties(ocaml_orm_c_shared PROPERTIES OUTPUT_NAME "ocaml_orm_c")
target_compile_definitions(ocaml_orm_c_shared PUBLIC OCAML_ORM_SHARED)
target_include_directories(ocaml_orm_c_shared PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(ocaml_orm_c_shared PUBLIC c-orm ${OCAML_ORM_COV_LINK_FLAGS})
if(TARGET parson)
  target_link_libraries(ocaml_orm_c_shared PUBLIC parson)
endif()

# Ensure upstream static archives are emitted into ${CMAKE_BINARY_DIR}/lib so Dune
# can link against a single -L directory cleanly.
foreach(_dep_tgt c-orm c_cdd cfs c89stringutils c_str_span parson sqlite3)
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
