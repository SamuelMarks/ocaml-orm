(** CLI executable wrapper for [Ocaml_orm_tools.Check_doc_coverage]. *)

(** Runs the documentation coverage CLI using process arguments.
    @param () Unit entrypoint trigger.
    @return Never returns; terminates the process with the verifier exit code. *)
val main : unit -> int
