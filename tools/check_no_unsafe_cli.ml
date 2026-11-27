(** CLI executable wrapper for [Ocaml_orm_tools.Check_no_unsafe]. *)

(** Runs the strong-typing and safe-subset auditor CLI using process arguments.
    @param () Unit entrypoint trigger.
    @return Exit status code from [Ocaml_orm_tools.Check_no_unsafe.run]. *)
let main () =
  let argc = Array.length Sys.argv in
  let args =
    if argc <= 1 then [] else Array.to_list (Array.sub Sys.argv 1 (argc - 1))
  in
  Ocaml_orm_tools.Check_no_unsafe.run args

(** Process entrypoint invoking [main]. *)
let () =
  let rc = main () in
  if rc <> 0 then Stdlib.at_exit (fun () -> Stdlib.exit rc)
