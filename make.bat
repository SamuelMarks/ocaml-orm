@echo off
setlocal enabledelayedexpansion

if "%BUILD_DIR%"=="" set BUILD_DIR=build

if "%1"=="" goto :all
if "%1"=="all" goto :all
if "%1"=="build-c" goto :build_c
if "%1"=="build" goto :build
if "%1"=="test-c" goto :test_c
if "%1"=="test-py" goto :test_py
if "%1"=="test" goto :test
if "%1"=="doc" goto :doc
if "%1"=="doc-check" goto :doc_check
if "%1"=="lint" goto :lint
if "%1"=="clean" goto :clean
if "%1"=="help" goto :help
echo Unknown target: %1
exit /b 2

:build_c
cmake -S . -B "%BUILD_DIR%" -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 exit /b 1
cmake --build "%BUILD_DIR%" --config Release
exit /b %errorlevel%

:build
call :build_c
if errorlevel 1 exit /b 1
opam exec -- dune build @all
exit /b %errorlevel%

:test_c
call :build_c
if errorlevel 1 exit /b 1
ctest --test-dir "%BUILD_DIR%" -C Release --output-on-failure
exit /b %errorlevel%

:test_py
python -m coverage run --branch --source=scripts -m pytest -q tests\python
if errorlevel 1 exit /b 1
python -m coverage report --fail-under=100 --show-missing
exit /b %errorlevel%

:test
call :test_c
if errorlevel 1 exit /b 1
if exist "%CD%\%BUILD_DIR%\bin\libocaml_orm_c.dll" (
  set "OCAML_ORM_DYLIB_TEST_PATH=%CD%\%BUILD_DIR%\bin\libocaml_orm_c.dll"
) else if exist "%CD%\%BUILD_DIR%\bin\ocaml_orm_c.dll" (
  set "OCAML_ORM_DYLIB_TEST_PATH=%CD%\%BUILD_DIR%\bin\ocaml_orm_c.dll"
)
if not "%OCAML_ORM_DYLIB_TEST_PATH%"=="" set "OCAML_ORM_LIB_PATH=%OCAML_ORM_DYLIB_TEST_PATH%"
opam exec -- dune runtest --force
exit /b %errorlevel%

:doc
opam exec -- dune build @doc
exit /b %errorlevel%

:doc_check
call :doc
if errorlevel 1 exit /b 1
opam exec -- dune exec tools/check_doc_coverage_cli.exe -- lib lib_ctypes bin tools test
if errorlevel 1 exit /b 1
python scripts\generate_undercovered.py --doc
if errorlevel 1 exit /b 1
python scripts\check_python_docs.py scripts tests\python
exit /b %errorlevel%

:lint
opam exec -- dune exec tools/check_no_unsafe_cli.exe -- lib lib_ctypes bin tools test
if errorlevel 1 exit /b 1
python scripts\check_enum_returns_clang.py include src\c
if errorlevel 1 exit /b 1
python scripts\check_python_docs.py scripts tests\python
exit /b %errorlevel%

:all
call :build
if errorlevel 1 exit /b 1
call :test
if errorlevel 1 exit /b 1
call :doc_check
if errorlevel 1 exit /b 1
call :lint
exit /b %errorlevel%

:clean
opam exec -- dune clean
if exist "%BUILD_DIR%" rmdir /s /q "%BUILD_DIR%"
exit /b 0

:help
echo Usage: make.bat [all^|build-c^|build^|test-c^|test-py^|test^|doc^|doc-check^|lint^|clean^|help]
exit /b 0
