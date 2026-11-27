(** Exhaustive unit tests for OCaml 5.5 {!Ocaml_orm.Effects} (`with_ambient_db`,
    `with_pool_provider`, `with_query_tracer`, `with_busy_retry`, unhandled
    fallbacks, and foreign-effect pass-through). *)

open Ocaml_orm
open Ocaml_orm.Result_syntax
open Ocaml_orm_test_support

(** Custom unrelated algebraic effect to verify `| _ -> None` pass-through in all
    `Effects` handlers. *)
type _ Effect.t += Ping_outer : int Effect.t

(** Wraps [thunk] in a handler answering {!Ping_outer} with `777`.
    @param thunk Computation performing {!Ping_outer}.
    @return Result of [thunk]. *)
let with_outer_ping (thunk : unit -> 'a) : 'a =
  Effect.Deep.try_with thunk ()
    {
      effc =
        (fun (type b) (eff : b Effect.t) ->
          match eff with
          | Ping_outer ->
              Some
                (fun (k : (b, _) Effect.Deep.continuation) ->
                  Effect.Deep.continue k 777)
          | _ -> None);
    }

(** Exercises ambient sessions, pooled sessions, query tracing, and unhandled fallbacks.
    @param ctx Test assertion context.
    @return [()]. *)
let test_ambient_and_tracer_effects ctx =
  (* Unhandled current_db returns Error Invalid_handle (never raises uncaught) *)
  Test_runner.assert_err ctx "unhandled current_db" (Effects.current_db ())
    (fun e ->
      Test_runner.assert_true ctx "invalid_handle"
        (Error.equal_code Error.Invalid_handle e.code));

  (* traced without a tracer handler quietly succeeds *)
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "untraced traced"
    (Effects.traced ~sql:"SELECT 1" (fun () -> Ok 42))
    (fun v -> Test_runner.assert_int_eq ctx "42" 42 v);

  let traced_events = ref [] in
  let res =
    with_outer_ping (fun () ->
        Effects.with_query_tracer
          ~on_query:(fun ~sql ~elapsed_ns ->
            traced_events := (sql, elapsed_ns) :: !traced_events)
          (fun () ->
            (* Foreign Ping_outer passes through with_query_tracer *)
            let p1 = Effect.perform Ping_outer in
            Test_runner.assert_int_eq ctx "ping through tracer" 777 p1;

            let* pool =
              Pool.create ~min_conns:1 ~max_conns:2 "sqlite://:memory:"
            in
            let* v =
              Effects.with_pool_provider pool (fun () ->
                  (* Foreign Ping_outer passes through with_ambient_db *)
                  let p2 = Effect.perform Ping_outer in
                  Test_runner.assert_int_eq ctx "ping through ambient_db" 777 p2;
                  let* () =
                    Effects.traced ~sql:"CREATE TABLE eff_t" (fun () ->
                        Effects.exec_ambient
                          "CREATE TABLE eff_t (id INT PRIMARY KEY, v TEXT);")
                  in
                  let* () =
                    Effects.with_ambient_tx (fun tx ->
                        Db.exec tx "INSERT INTO eff_t VALUES (1, 'hello');")
                  in
                  let* db = Effects.current_db () in
                  Stmt.query_one db "SELECT v FROM eff_t WHERE id = 1"
                    Stmt.Param_spec.empty () (Stmt.Decoder.col_text 0))
            in
            Test_runner.assert_string_eq ctx "fetched hello" "hello" v;
            Pool.close pool))
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "ambient+pool+tracer" res
    ignore;
  Test_runner.assert_int_eq ctx "1 traced query" 1 (List.length !traced_events)

(** Exercises `with_busy_retry` across custom sleep, default sleep (`0ms` & `1ms`),
    foreign-effect pass-through, retry exhaustion, and non-retryable short-circuiting.
    @param ctx Test assertion context.
    @return [()]. *)
let test_busy_retry_effects ctx =
  Test_runner.assert_err ctx "negative max_retries"
    (Effects.with_busy_retry ~max_retries:(-1) ~base_delay_ms:0 (fun () ->
         Ok ()))
    ignore;
  Test_runner.assert_err ctx "negative base_delay_ms"
    (Effects.with_busy_retry ~max_retries:1 ~base_delay_ms:(-1) (fun () ->
         Ok ()))
    ignore;

  (* Custom sleep handler + exponential backoff recovery *)
  let delays = ref [] in
  let attempts = ref 0 in
  let ok_res =
    with_outer_ping (fun () ->
        Effects.with_busy_retry ~max_retries:3 ~base_delay_ms:5
          ~sleep:(fun ms -> delays := ms :: !delays)
          (fun () ->
            let p = Effect.perform Ping_outer in
            Test_runner.assert_int_eq ctx "ping through retry" 777 p;
            incr attempts;
            if !attempts < 3 then fail Error.Busy "sqlite busy" else Ok "done"))
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "recovered on 3rd try"
    ok_res (fun s -> Test_runner.assert_string_eq ctx "done" "done" s);
  Test_runner.assert_equal ~eq:(List.equal Int.equal) ~pp:(fun _ -> "delays")
    ctx "exponential delays 5, 10" [ 10; 5 ] !delays;

  (* Default sleep with 0ms and 1ms + retry exhaustion *)
  let tries_0 = ref 0 in
  let r0 =
    Effects.with_busy_retry ~max_retries:1 ~base_delay_ms:0 (fun () ->
        incr tries_0;
        if !tries_0 = 1 then fail Error.Deadlock "deadlock" else Ok 1)
  in
  Test_runner.assert_ok ~pp_err:Error.to_string ctx "default sleep 0ms" r0
    ignore;

  let exhaust =
    Effects.with_busy_retry ~max_retries:1 ~base_delay_ms:1 (fun () ->
        fail Error.Timeout "still locked")
  in
  Test_runner.assert_err ctx "retry exhausted" exhaust (fun e ->
      Test_runner.assert_true ctx "timeout" (Error.is_timeout e));

  (* Non-retryable error fails immediately without sleeping *)
  let non_retry_calls = ref 0 in
  let nr =
    Effects.with_busy_retry ~max_retries:5 ~base_delay_ms:10 (fun () ->
        incr non_retry_calls;
        fail Error.Constraint "unique violation")
  in
  Test_runner.assert_err ctx "non-retryable" nr ignore;
  Test_runner.assert_int_eq ctx "called once" 1 !non_retry_calls

(** Suite entrypoint for `test_effects`. *)
let () =
  Stdlib.exit
    (Test_runner.run_suite "effects"
       [
         { name = "ambient_and_tracer_effects"; fn = test_ambient_and_tracer_effects };
         { name = "busy_retry_effects"; fn = test_busy_retry_effects };
       ])
