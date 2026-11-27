/**
 * @file ocaml_orm_export.h
 * @module ocaml_orm_export
 * @brief Symbol visibility and unused-result enforcement macros for the
 * ocaml-orm C89 FFI facade.
 */

#ifndef OCAML_ORM_EXPORT_H
#define OCAML_ORM_EXPORT_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#ifndef OCAML_ORM_EXPORT
#if defined(_WIN32) || defined(__CYGWIN__)
#if defined(OCAML_ORM_SHARED)
#if defined(OCAML_ORM_BUILDING_DLL)
/** @brief Exports public C symbol from shared DLL on Windows. */
#define OCAML_ORM_EXPORT __declspec(dllexport)
#else
/** @brief Imports public C symbol from shared DLL on Windows. */
#define OCAML_ORM_EXPORT __declspec(dllimport)
#endif
#else
/** @brief Static library symbol visibility macro. */
#define OCAML_ORM_EXPORT
#endif
#elif defined(__GNUC__) && __GNUC__ >= 4
/** @brief Default ELF/Mach-O shared symbol visibility macro. */
#define OCAML_ORM_EXPORT __attribute__((visibility("default")))
#else
/** @brief Fallback public symbol visibility macro. */
#define OCAML_ORM_EXPORT
#endif
#endif /* OCAML_ORM_EXPORT */

#ifndef OCAML_ORM_NO_DISCARD
#if defined(_MSC_VER) && _MSC_VER >= 1700
/** @brief Enforces checking of returned error status codes on MSVC. */
#define OCAML_ORM_NO_DISCARD _Check_return_
#elif defined(__GNUC__) || defined(__clang__)
/** @brief Enforces checking of returned error status codes on GCC/Clang. */
#define OCAML_ORM_NO_DISCARD __attribute__((warn_unused_result))
#else
/** @brief Fallback unused-return check annotation. */
#define OCAML_ORM_NO_DISCARD
#endif
#endif /* OCAML_ORM_NO_DISCARD */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* OCAML_ORM_EXPORT_H */
