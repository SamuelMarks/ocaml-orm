(lang dune 3.17)

(name ocaml-orm)

(version 0.1.0)

(formatting
 (enabled_for dune))

(generate_opam_files true)

(authors "Samuel Marks")

(maintainers "Samuel Marks")

(license "Apache-2.0 OR MIT")

(homepage "https://github.com/SamuelMarks/ocaml-orm")

(bug_reports "https://github.com/SamuelMarks/ocaml-orm/issues")

(package
 (name ocaml-orm)
 (synopsis
  "Strongly-typed OCaml 5.5 multi-backend ORM, SQL AST, and mainframe Copybook SDK & CLI over c-orm")
 (description
  "OCaml 5.5 FFI bindings, multicore Domain-safe connection pooling, GADT prepared statements, zero-PPX record & OOP class repositories, multi-dialect AST query builder, Algebraic Effects handlers, schema migrations, and lossless 38-digit Decimal / COMP-3 / EBCDIC / COBOL Copybook codecs generated via cdd-c over c-orm.")
 (depends
  (ocaml (>= 5.5.0))
  (dune (>= 3.17))
  (odoc :with-doc)
  (bisect_ppx_ng :with-test))
 (depopts ctypes ctypes-foreign))
