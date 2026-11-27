(** Strongly-typed, exception-free unit and property test harness for [ocaml-orm]. *)

(** Outcome of executing a single named test case. *)
type outcome =
  | Passed  (** All assertions in the test case succeeded. *)
  | Failed of string list  (** Ordered list of failure messages recorded during the test case. *)

(** Mutable assertion collector passed explicitly to each test body. *)
type ctx

(** Named test case descriptor. *)
type test_case = {
  name : string;  (** Human-readable test case identifier. *)
  fn : ctx -> unit;  (** Test execution callback recording assertions on [ctx]. *)
}

(** Deterministic 64-bit SplitMix64 pseudo-random generator state for property tests. *)
type rng

(** Creates a fresh assertion context for isolated unit testing.
    @param () Unit constructor argument.
    @return Empty [ctx] with zero failures. *)
val create_ctx : unit -> ctx

(** Returns all failure messages accumulated in [ctx] in chronological order.
    @param ctx Assertion context to inspect.
    @return Ordered list of failure strings (empty when passing). *)
val failures : ctx -> string list

(** Records an unconditional failure message on [ctx].
    @param ctx Assertion context.
    @param msg Diagnostic failure description.
    @return [()]. *)
val fail : ctx -> string -> unit

(** Asserts that [cond] is [true].
    @param ctx Assertion context.
    @param label Diagnostic label shown on failure.
    @param cond Boolean condition expected to be [true].
    @return [()]. *)
val assert_true : ctx -> string -> bool -> unit

(** Asserts that [cond] is [false].
    @param ctx Assertion context.
    @param label Diagnostic label shown on failure.
    @param cond Boolean condition expected to be [false].
    @return [()]. *)
val assert_false : ctx -> string -> bool -> unit

(** Asserts equality using an explicit strongly-typed comparator and printer (never polymorphic [=]).
    @param eq Equality predicate for type ['a].
    @param pp Formatter converting ['a] to [string] on mismatch.
    @param ctx Assertion context.
    @param label Diagnostic assertion label.
    @param expected Expected value.
    @param actual Actual value produced by code under test.
    @return [()]. *)
val assert_equal :
  eq:('a -> 'a -> bool) ->
  pp:('a -> string) ->
  ctx ->
  string ->
  'a ->
  'a ->
  unit

(** Asserts equality of two [int] values.
    @param ctx Assertion context.
    @param label Diagnostic assertion label.
    @param expected Expected integer.
    @param actual Actual integer.
    @return [()]. *)
val assert_int_eq : ctx -> string -> int -> int -> unit

(** Asserts equality of two [int32] values.
    @param ctx Assertion context.
    @param label Diagnostic assertion label.
    @param expected Expected 32-bit integer.
    @param actual Actual 32-bit integer.
    @return [()]. *)
val assert_int32_eq : ctx -> string -> int32 -> int32 -> unit

(** Asserts equality of two [int64] values.
    @param ctx Assertion context.
    @param label Diagnostic assertion label.
    @param expected Expected 64-bit integer.
    @param actual Actual 64-bit integer.
    @return [()]. *)
val assert_int64_eq : ctx -> string -> int64 -> int64 -> unit

(** Asserts equality of two [string] values.
    @param ctx Assertion context.
    @param label Diagnostic assertion label.
    @param expected Expected UTF-8/byte string.
    @param actual Actual UTF-8/byte string.
    @return [()]. *)
val assert_string_eq : ctx -> string -> string -> string -> unit

(** Asserts equality of two [bytes] buffers.
    @param ctx Assertion context.
    @param label Diagnostic assertion label.
    @param expected Expected byte sequence.
    @param actual Actual byte sequence.
    @return [()]. *)
val assert_bytes_eq : ctx -> string -> bytes -> bytes -> unit

(** Asserts that [res] is [Ok v] and invokes [on_ok v]; records a failure on [Error e].
    @param pp_err Formatter converting error ['e] to [string].
    @param ctx Assertion context.
    @param label Diagnostic assertion label.
    @param res Result value under test.
    @param on_ok Continuation receiving unwrapped [v] when [res] is [Ok v].
    @return [()]. *)
val assert_ok :
  pp_err:('e -> string) ->
  ctx ->
  string ->
  ('a, 'e) result ->
  ('a -> unit) ->
  unit

(** Asserts that [res] is [Error e] and invokes [on_err e]; records a failure on [Ok _].
    @param ctx Assertion context.
    @param label Diagnostic assertion label.
    @param res Result value under test.
    @param on_err Continuation receiving error [e] when [res] is [Error e].
    @return [()]. *)
val assert_err :
  ctx -> string -> ('a, 'e) result -> ('e -> unit) -> unit

(** Initializes a deterministic SplitMix64 PRNG from [seed].
    @param seed Initial 64-bit seed.
    @return Fresh [rng] state. *)
val make_rng : int64 -> rng

(** Draws the next pseudo-random 64-bit integer from [rng].
    @param rng Mutable PRNG state.
    @return Next pseudo-random [int64]. *)
val next_int64 : rng -> int64

(** Draws a non-negative bounded integer in [[0, bound - 1]] from [rng].
    @param rng Mutable PRNG state.
    @param bound Positive exclusive upper bound (clamped to [>= 1]).
    @return Pseudo-random integer in [[0, max 1 bound - 1]]. *)
val next_int : rng -> int -> int

(** Executes asingle [test_case] and returns its [outcome].
    @param tc Test case to run.
    @return [Passed] or [Failed reasons]. *)
val run_case : test_case -> outcome

(** Runs an entire named suite of [test_case] items and returns a process exit code.
    @param suite_name Suite header printed to stdout.
    @param cases Ordered list of test cases.
    @return [0] when every case passes, [1] when any case fails. *)
val run_suite : string -> test_case list -> int
