(** Monadic, applicative, list-traversal, and exception-free resource-bracket
    combinators over [('a, Error.t) result]. *)

(** Monadic bind operator for [('a, Error.t) result].
    @param r Upstream result computation.
    @param f Continuation applied on [Ok].
    @return Chained result. *)
let ( let* ) (r : ('a, Error.t) result) (f : 'a -> ('b, Error.t) result) :
    ('b, Error.t) result =
  Result.bind r f

(** Functorial map operator for [('a, Error.t) result].
    @param r Upstream result computation.
    @param f Pure transformation applied on [Ok].
    @return Mapped result. *)
let ( let+ ) (r : ('a, Error.t) result) (f : 'a -> 'b) : ('b, Error.t) result =
  Result.map f r

(** Applicative product operator pairing two independent results.
    @param a Left result.
    @param b Right result.
    @return [Ok (va, vb)] or the first encountered [Error]. *)
let ( and+ ) (a : ('a, Error.t) result) (b : ('b, Error.t) result) :
    ('a * 'b, Error.t) result =
  match a with
  | Error e -> Error e
  | Ok va -> (
      match b with
      | Error e -> Error e
      | Ok vb -> Ok (va, vb))

(** Wraps a pure value into [Ok x].
    @param x Value to lift.
    @return [Ok x]. *)
let return (x : 'a) : ('a, Error.t) result = Ok x

(** Constructs an [Error] result from an {!Error.code} and message.
    @param code Algebraic error category.
    @param msg Diagnostic description.
    @return [Error (Error.make code msg)]. *)
let fail (code : Error.code) (msg : string) : ('a, Error.t) result =
  Error (Error.make code msg)

(** Enforces boolean invariant [cond], failing with [(code, msg)] when false.
    @param cond Boolean condition that must hold.
    @param code Error category when [cond] is false.
    @param msg Diagnostic message when [cond] is false.
    @return [Ok ()] when [cond] holds, else [Error]. *)
let guard (cond : bool) (code : Error.code) (msg : string) :
    (unit, Error.t) result =
  if cond then Ok () else fail code msg

(** Tail-recursive worker for {!map_list}.
    @param f Per-element fallible mapper.
    @param acc Reversed accumulator of mapped values.
    @param xs Remaining input list.
    @return [Ok] list or first [Error]. *)
let rec map_list_loop (f : 'a -> ('b, Error.t) result) (acc : 'b list)
    (xs : 'a list) : ('b list, Error.t) result =
  match xs with
  | [] -> Ok (List.rev acc)
  | x :: rest -> (
      match f x with
      | Ok y -> map_list_loop f (y :: acc) rest
      | Error e -> Error e)

(** Maps a fallible function [f] across [xs] from left to right, short-circuiting
    on the first [Error].
    @param f Per-element fallible mapper.
    @param xs Input list.
    @return [Ok] list of mapped elements or first [Error]. *)
let map_list (f : 'a -> ('b, Error.t) result) (xs : 'a list) :
    ('b list, Error.t) result =
  map_list_loop f [] xs

(** Applies a fallible side-effecting function [f] across [xs] in order.
    @param f Per-element fallible action.
    @param xs Input list.
    @return [Ok ()] or first [Error]. *)
let rec iter_list (f : 'a -> (unit, Error.t) result) (xs : 'a list) :
    (unit, Error.t) result =
  match xs with
  | [] -> Ok ()
  | x :: rest -> (
      match f x with
      | Ok () -> iter_list f rest
      | Error e -> Error e)

(** Left-folds a fallible accumulator function [f] across [xs].
    @param f Fallible step function [('acc -> 'a -> ('acc, Error.t) result)].
    @param init Initial accumulator value.
    @param xs Input list.
    @return Final [Ok acc] or first [Error]. *)
let rec fold_left_m (f : 'acc -> 'a -> ('acc, Error.t) result) (init : 'acc)
    (xs : 'a list) : ('acc, Error.t) result =
  match xs with
  | [] -> Ok init
  | x :: rest -> (
      match f init x with
      | Ok next -> fold_left_m f next rest
      | Error e -> Error e)

(** Exception-free deterministic resource bracket ensuring [release] runs on
    both [Ok] and [Error] paths of [body].
    @param acquire Resource acquisition thunk.
    @param release Resource cleanup function.
    @param body Scoped computation using the acquired resource.
    @return Result of [body] (propagating [release] failure if [body] succeeded). *)
let protect ~(acquire : unit -> ('r, Error.t) result)
    ~(release : 'r -> (unit, Error.t) result)
    (body : 'r -> ('a, Error.t) result) : ('a, Error.t) result =
  match acquire () with
  | Error e -> Error e
  | Ok res -> (
      match body res with
      | Ok v -> (
          match release res with
          | Ok () -> Ok v
          | Error rel_err -> Error rel_err)
      | Error body_err ->
          let _ignored : (unit, Error.t) result = release res in
          Error body_err)
