(** CLI executable wrapper for [Ocaml_orm_tools.Check_coverage]. *)

(** Runs the test coverage CLI using process arguments.
    @param () Unit entrypoint trigger.
    @return Exit status code from [Ocaml_orm_tools.Check_coverage.run]. *)
val main : unit -> int
