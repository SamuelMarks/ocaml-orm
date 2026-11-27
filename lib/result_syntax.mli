(** Monadic, applicative, list-traversal, and exception-free resource-bracket
    combinators over [('a, Error.t) result]. *)

(** Monadic bind operator for [('a, Error.t) result].
    @param r Upstream result computation.
    @param f Continuation applied on [Ok].
    @return Chained result. *)
val ( let* ) : ('a, Error.t) result -> ('a -> ('b, Error.t) result) -> ('b, Error.t) result

(** Functorial map operator for [('a, Error.t) result].
    @param r Upstream result computation.
    @param f Pure transformation applied on [Ok].
    @return Mapped result. *)
val ( let+ ) : ('a, Error.t) result -> ('a -> 'b) -> ('b, Error.t) result

(** Applicative product operator pairing two independent results.
    @param a Left result.
    @param b Right result.
    @return [Ok (va, vb)] or the first encountered [Error]. *)
val ( and+ ) :
  ('a, Error.t) result -> ('b, Error.t) result -> ('a * 'b, Error.t) result

(** Wraps a pure value into [Ok x].
    @param x Value to lift.
    @return [Ok x]. *)
val return : 'a -> ('a, Error.t) result

(** Constructs an [Error] result from an {!Error.type-code} and message.
    @param code Algebraic error category.
    @param msg Diagnostic description.
    @return [Error (Error.make code msg)]. *)
val fail : Error.code -> string -> ('a, Error.t) result

(** Enforces boolean invariant [cond], failing with [(code, msg)] when false.
    @param cond Boolean condition that must hold.
    @param code Error category when [cond] is false.
    @param msg Diagnostic message when [cond] is false.
    @return [Ok ()] when [cond] holds, else [Error]. *)
val guard : bool -> Error.code -> string -> (unit, Error.t) result

(** Maps a fallible function [f] across [xs] from left to right, short-circuiting
    on the first [Error].
    @param f Per-element fallible mapper.
    @param xs Input list.
    @return [Ok] list of mapped elements or first [Error]. *)
val map_list : ('a -> ('b, Error.t) result) -> 'a list -> ('b list, Error.t) result

(** Applies a fallible side-effecting function [f] across [xs] in order.
    @param f Per-element fallible action.
    @param xs Input list.
    @return [Ok ()] or first [Error]. *)
val iter_list : ('a -> (unit, Error.t) result) -> 'a list -> (unit, Error.t) result

(** Left-folds a fallible accumulator function [f] across [xs].
    @param f Fallible step function [('acc -> 'a -> ('acc, Error.t) result)].
    @param init Initial accumulator value.
    @param xs Input list.
    @return Final [Ok acc] or first [Error]. *)
val fold_left_m :
  ('acc -> 'a -> ('acc, Error.t) result) ->
  'acc ->
  'a list ->
  ('acc, Error.t) result

(** Exception-free deterministic resource bracket ensuring [release] runs on
    both [Ok] and [Error] paths of [body].
    @param acquire Resource acquisition thunk.
    @param release Resource cleanup function.
    @param body Scoped computation using the acquired resource.
    @return Result of [body] (propagating [release] failure if [body] succeeded). *)
val protect :
  acquire:(unit -> ('r, Error.t) result) ->
  release:('r -> (unit, Error.t) result) ->
  ('r -> ('a, Error.t) result) ->
  ('a, Error.t) result
