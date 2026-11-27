(** CLI executable wrapper for [Ocaml_orm_tools.Check_no_unsafe]. *)

(** Runs the strong-typing and safe-subset auditor CLI using process arguments.
    @param () Unit entrypoint trigger.
    @return Exit status code from [Ocaml_orm_tools.Check_no_unsafe.run]. *)
val main : unit -> int
