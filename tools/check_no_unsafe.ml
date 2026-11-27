(** Strong-typing and safe-subset static auditor banning unsafe casts, partial
    unwraps, unchecked exceptions, and warning/coverage suppressions across OCaml sources. *)

(** Single safety or strong-typing violation discovered in an OCaml file. *)
type violation = {
  file : string;  (** Path to the offending [.ml] or [.mli] file. *)
  line : int;  (** 1-based line number where the forbidden construct starts. *)
  col : int;  (** 1-based column number where the forbidden construct starts. *)
  construct : string;  (** Identifier or directive that triggered the violation. *)
  reason : string;  (** Human-readable explanation of why the construct is banned. *)
}

(** Internal lexical token kind used by the strong-typing scanner. *)
type scan_tok_kind =
  | T_ident of string  (** Lowercase or uppercase identifier. *)
  | T_dot  (** Module access dot ['.']. *)
  | T_attr of string  (** Attribute payload inside [[@...]]. *)
  | T_comment of string  (** Comment body inside [(* ... *)]. *)
  | T_other  (** String literal, character literal, number, or other punctuation. *)

(** Positioned scanner token. *)
type scan_tok = {
  tk : scan_tok_kind;  (** Syntactic token category. *)
  ln : int;  (** 1-based line number. *)
  cl : int;  (** 1-based column number. *)
}

(** Checks whether character [c] can start an OCaml identifier.
    @param c Character to inspect.
    @return [true] for ASCII letters and ['_']. *)
let is_id_start c =
  (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c = '_'

(** Checks whether character [c] can continue an OCaml identifier.
    @param c Character to inspect.
    @return [true] for alphanumeric characters, ['_'], and ['\'']. *)
let is_id_cont c =
  is_id_start c || (c >= '0' && c <= '9') || c = '\x27'

(** Checks whether [sub] occurs in [src] at byte offset [pos].
    @param src Full input string.
    @param pos Starting byte index in [src].
    @param sub Substring to match at [pos].
    @return [true] if [sub] matches at [pos]. *)
let matches_at src pos sub =
  let slen = String.length src in
  let mlen = String.length sub in
  if pos + mlen > slen then false
  else
    let rec go k =
      if k = mlen then true
      else if src.[pos + k] <> sub.[k] then false
      else go (k + 1)
    in
    go 0

(** Skips a double-quoted string literal starting after the opening quote.
    @param src Source buffer.
    @param pos Byte offset after opening quote.
    @param line Current 1-based line.
    @param col Current 1-based column.
    @return Tuple [(next_pos, next_line, next_col)]. *)
let rec skip_string src pos line col =
  let len = String.length src in
  if pos >= len then (len, line, col)
  else
    match src.[pos] with
    | '\x22' -> (pos + 1, line, col + 1)
    | '\x5c' ->
        if pos + 1 >= len then (len, line, col + 1)
        else if src.[pos + 1] = '\x0a' then skip_string src (pos + 2) (line + 1) 1
        else skip_string src (pos + 2) line (col + 2)
    | '\x0a' -> skip_string src (pos + 1) (line + 1) 1
    | _ -> skip_string src (pos + 1) line (col + 1)

(** Attempts to skip a quoted string [{delim|...|delim}] starting at ['{'].
    @param src Source buffer.
    @param pos Byte offset of ['{'].
    @param line Current 1-based line.
    @param col Current 1-based column.
    @return [Some (next_pos, next_line, next_col)] if valid quoted string, else [None]. *)
let skip_quoted_string src pos line col =
  let len = String.length src in
  let rec scan_delim p =
    if p >= len then None
    else
      let c = src.[p] in
      if c = '|' then Some (String.sub src (pos + 1) (p - pos - 1), p + 1)
      else if (c >= 'a' && c <= 'z') || c = '_' then scan_delim (p + 1)
      else None
  in
  match scan_delim (pos + 1) with
  | None -> None
  | Some (delim, body_pos) ->
      let term = "|" ^ delim ^ "}" in
      let tlen = String.length term in
      let rec seek p ln cl =
        if p >= len then Some (len, ln, cl)
        else if matches_at src p term then Some (p + tlen, ln, cl + tlen)
        else if src.[p] = '\x0a' then seek (p + 1) (ln + 1) 1
        else seek (p + 1) ln (cl + 1)
      in
      seek body_pos line (col + (body_pos - pos))

(** Skips a nested OCaml comment starting immediately after ["(*"].
    @param src Source buffer.
    @param pos Byte offset after ["(*"].
    @param line Current 1-based line.
    @param col Current 1-based column.
    @param depth Nesting depth (starts at [1]).
    @return Tuple [(next_pos, next_line, next_col)]. *)
let rec skip_comment src pos line col depth =
  let len = String.length src in
  if pos >= len then (len, line, col)
  else if matches_at src pos "*)" then
    if depth = 1 then (pos + 2, line, col + 2)
    else skip_comment src (pos + 2) line (col + 2) (depth - 1)
  else if matches_at src pos "(*" then
    skip_comment src (pos + 2) line (col + 2) (depth + 1)
  else if src.[pos] = '\x22' then
    let p2, l2, c2 = skip_string src (pos + 1) line (col + 1) in
    skip_comment src p2 l2 c2 depth
  else if src.[pos] = '{' then
    match skip_quoted_string src pos line col with
    | Some (p2, l2, c2) -> skip_comment src p2 l2 c2 depth
    | None -> skip_comment src (pos + 1) line (col + 1) depth
  else if src.[pos] = '\x0a' then
    skip_comment src (pos + 1) (line + 1) 1 depth
  else skip_comment src (pos + 1) line (col + 1) depth

(** Skips an attribute payload starting immediately after ["["].
    @param src Source buffer.
    @param pos Byte offset after ["["].
    @param line Current 1-based line.
    @param col Current 1-based column.
    @param depth Bracket nesting depth (starts at [1]).
    @return Tuple [(next_pos, next_line, next_col)]. *)
let rec skip_attr src pos line col depth =
  let len = String.length src in
  if pos >= len then (len, line, col)
  else
    match src.[pos] with
    | ']' ->
        if depth = 1 then (pos + 1, line, col + 1)
        else skip_attr src (pos + 1) line (col + 1) (depth - 1)
    | '[' -> skip_attr src (pos + 1) line (col + 1) (depth + 1)
    | '\x22' ->
        let p2, l2, c2 = skip_string src (pos + 1) line (col + 1) in
        skip_attr src p2 l2 c2 depth
    | '(' when matches_at src pos "(*" ->
        let p2, l2, c2 = skip_comment src (pos + 2) line (col + 2) 1 in
        skip_attr src p2 l2 c2 depth
    | '\x0a' -> skip_attr src (pos + 1) (line + 1) 1 depth
    | _ -> skip_attr src (pos + 1) line (col + 1) depth

(** Tokenizes an OCaml source file while isolating strings and comments.
    @param src UTF-8 source text.
    @return Ordered list of [scan_tok] tokens. *)
let tokenize src =
  let len = String.length src in
  let rec loop pos line col acc =
    if pos >= len then List.rev acc
    else
      let c = src.[pos] in
      if c = ' ' || c = '\x09' || c = '\x0d' || c = '\x0c' then
        loop (pos + 1) line (col + 1) acc
      else if c = '\x0a' then loop (pos + 1) (line + 1) 1 acc
      else if matches_at src pos "(*" then
        let p2, l2, c2 = skip_comment src (pos + 2) line (col + 2) 1 in
        let body = String.sub src (pos + 2) (max 0 (p2 - pos - 4)) in
        loop p2 l2 c2 ({ tk = T_comment body; ln = line; cl = col } :: acc)
      else if matches_at src pos "[@" then
        let p2, l2, c2 = skip_attr src (pos + 1) line (col + 1) 1 in
        let body = String.sub src (pos + 1) (max 0 (p2 - pos - 2)) in
        loop p2 l2 c2 ({ tk = T_attr body; ln = line; cl = col } :: acc)
      else if c = '\x22' then
        let p2, l2, c2 = skip_string src (pos + 1) line (col + 1) in
        loop p2 l2 c2 ({ tk = T_other; ln = line; cl = col } :: acc)
      else if c = '{' then
        match skip_quoted_string src pos line col with
        | Some (p2, l2, c2) ->
            loop p2 l2 c2 ({ tk = T_other; ln = line; cl = col } :: acc)
        | None ->
            loop (pos + 1) line (col + 1)
              ({ tk = T_other; ln = line; cl = col } :: acc)
      else if c = '\x27' then
        if pos + 2 < len && src.[pos + 1] <> '\x5c' && src.[pos + 2] = '\x27' then
          loop (pos + 3) line (col + 3)
            ({ tk = T_other; ln = line; cl = col } :: acc)
        else if pos + 2 < len && src.[pos + 1] = '\x5c' then
          let rec end_ch p =
            if p >= len then p
            else if src.[p] = '\x27' then p + 1
            else end_ch (p + 1)
          in
          let p2 = end_ch (pos + 3) in
          loop p2 line (col + (p2 - pos))
            ({ tk = T_other; ln = line; cl = col } :: acc)
        else
          let rec end_tv p =
            if p < len && is_id_cont src.[p] then end_tv (p + 1) else p
          in
          let p2 = max (pos + 1) (end_tv (pos + 1)) in
          loop p2 line (col + (p2 - pos))
            ({ tk = T_other; ln = line; cl = col } :: acc)
      else if is_id_start c then
        let rec end_id p =
          if p < len && is_id_cont src.[p] then end_id (p + 1) else p
        in
        let p2 = end_id (pos + 1) in
        let id = String.sub src pos (p2 - pos) in
        loop p2 line (col + (p2 - pos))
          ({ tk = T_ident id; ln = line; cl = col } :: acc)
      else if c = '.' then
        loop (pos + 1) line (col + 1)
          ({ tk = T_dot; ln = line; cl = col } :: acc)
      else
        loop (pos + 1) line (col + 1)
          ({ tk = T_other; ln = line; cl = col } :: acc)
  in
  loop 0 1 1 []

(** Audits a single OCaml source or interface string for banned constructs.
    @param allow_raise Whether [raise] / [raise_notrace] is permitted (false for SDK/CLI modules).
    @param file Logical file path used in diagnostics.
    @param content UTF-8 source text to inspect.
    @return Ordered list of [violation] records (empty when 100% compliant). *)
let check_source ?(allow_raise = false) ~file content =
  let all_toks = tokenize content in
  let directive_errs =
    List.filter_map
      (fun t ->
        match t.tk with
        | T_comment body when String.includes ~affix:"BISECT-IGNORE" body ->
            Some
              {
                file;
                line = t.ln;
                col = t.cl;
                construct = "BISECT-IGNORE";
                reason = "Coverage suppression comments are forbidden";
              }
        | T_attr body
          when String.includes ~affix:"coverage" body
               && String.includes ~affix:"off" body ->
            Some
              {
                file;
                line = t.ln;
                col = t.cl;
                construct = "[@coverage off]";
                reason = "Coverage exclusion attributes are forbidden";
              }
        | T_attr body
          when String.includes ~affix:"warning" body
               && String.includes ~affix:"\x22-" body ->
            Some
              {
                file;
                line = t.ln;
                col = t.cl;
                construct = "[@warning \"-...\"]";
                reason = "Compiler warning suppressions are forbidden";
              }
        | _ -> None)
      all_toks
  in
  let code_toks =
    List.filter
      (fun t ->
        match t.tk with T_comment _ | T_attr _ -> false | _ -> true)
      all_toks
  in
  let rec scan ts acc =
    match ts with
    | [] -> List.rev acc
    | { tk = T_ident "Obj"; ln; cl }
      :: { tk = T_dot; _ }
      :: { tk = T_ident member; _ }
      :: rest ->
        scan rest
          ({
             file;
             line = ln;
             col = cl;
             construct = "Obj." ^ member;
             reason = "Unsafe Obj module operations violate strong typing";
           }
          :: acc)
    | { tk = T_ident "Option"; ln; cl }
      :: { tk = T_dot; _ }
      :: { tk = T_ident "get"; _ }
      :: rest ->
        scan rest
          ({
             file;
             line = ln;
             col = cl;
             construct = "Option.get";
             reason = "Partial Option.get unwrap is forbidden; pattern-match instead";
           }
          :: acc)
    | { tk = T_ident "Result"; ln; cl }
      :: { tk = T_dot; _ }
      :: { tk = T_ident (("get_ok" | "get_error") as fn); _ }
      :: rest ->
        scan rest
          ({
             file;
             line = ln;
             col = cl;
             construct = "Result." ^ fn;
             reason = "Partial Result unwrap is forbidden; propagate Error.t instead";
           }
          :: acc)
    | { tk = T_ident "List"; ln; cl }
      :: { tk = T_dot; _ }
      :: { tk = T_ident (("hd" | "tl") as fn); _ }
      :: rest ->
        scan rest
          ({
             file;
             line = ln;
             col = cl;
             construct = "List." ^ fn;
             reason = "Partial List." ^ fn ^ " is forbidden; pattern-match instead";
           }
          :: acc)
    | { tk = T_ident "Stdlib"; ln; cl }
      :: { tk = T_dot; _ }
      :: { tk = T_ident (("failwith" | "invalid_arg") as fn); _ }
      :: rest ->
        scan rest
          ({
             file;
             line = ln;
             col = cl;
             construct = "Stdlib." ^ fn;
             reason = "Unchecked exception throw is forbidden; return Error.t";
           }
          :: acc)
    | { tk = T_ident (("failwith" | "invalid_arg") as fn); ln; cl } :: rest ->
        scan rest
          ({
             file;
             line = ln;
             col = cl;
             construct = fn;
             reason = "Unchecked exception throw is forbidden; return Error.t";
           }
          :: acc)
    | { tk = T_ident "assert"; ln; cl }
      :: { tk = T_ident "false"; _ }
      :: rest ->
        scan rest
          ({
             file;
             line = ln;
             col = cl;
             construct = "assert false";
             reason = "Unreachable assert false is forbidden; type exhaustively";
           }
          :: acc)
    | { tk = T_ident (("raise" | "raise_notrace") as fn); ln; cl } :: rest
      when not allow_raise ->
        scan rest
          ({
             file;
             line = ln;
             col = cl;
             construct = fn;
             reason = "Raw exception raising is forbidden; use ('a, Error.t) result";
           }
          :: acc)
    | _ :: rest -> scan rest acc
  in
  directive_errs @ scan code_toks []

(** Recursively lists [.ml] and [.mli] files under [root].
    @param root File or directory path.
    @return Sorted list of OCaml source/interface paths. *)
let rec collect_files root =
  if not (Sys.file_exists root) then []
  else if Sys.is_directory root then
    let base = Filename.basename root in
    if String.equal base "_build" || String.equal base "_opam"
       || (String.length base > 0 && base.[0] = '.')
    then []
    else
      let entries = Sys.readdir root |> Array.to_list |> List.sort String.compare in
      List.concat_map (fun e -> collect_files (Filename.concat root e)) entries
  else if
    (Filename.check_suffix root ".ml" || Filename.check_suffix root ".mli")
    && not
         (Filename.check_suffix root ".pp.ml"
         || Filename.check_suffix root ".pp.mli")
  then [ root ]
  else []

(** Reads a file completely into memory without throwing uncaught exceptions.
    @param path File path to read.
    @return [Ok content] or [Error detail]. *)
let read_file_safe path =
  try
    let ic = open_in_bin path in
    let len = in_channel_length ic in
    let buf = really_input_string ic len in
    close_in ic;
    Ok buf
  with Sys_error msg -> Error msg

(** Recursively audits a list of files or directories for banned constructs.
    @param allow_raise Whether [raise] is permitted in scanned files.
    @param paths File or directory roots to scan (defaults to [["lib"; "lib_ctypes"; "bin"; "tools"]] when empty).
    @return [Ok violations] on success or [Error io_detail] when a root is missing or unreadable. *)
let check_paths ?(allow_raise = false) paths =
  let roots =
    if paths = [] then
      List.filter Sys.file_exists [ "lib"; "lib_ctypes"; "bin"; "tools" ]
    else paths
  in
  let missing = List.filter (fun p -> not (Sys.file_exists p)) roots in
  match missing with
  | m :: _ -> Error ("Path does not exist: " ^ m)
  | [] ->
      let files = List.concat_map collect_files roots in
      let rec loop fs acc =
        match fs with
        | [] -> Ok (List.rev acc)
        | f :: rest -> (
            match read_file_safe f with
            | Error e -> Error (f ^ ": " ^ e)
            | Ok src ->
                let vs = check_source ~allow_raise ~file:f src in
                loop rest (List.rev_append vs acc))
      in
      loop files []

(** Parses command-line flags for [check_no_unsafe].
    @param argv Arguments excluding executable name.
    @return [Ok (allow_raise, paths)] or [Error usage_msg]. *)
let parse_cli argv =
  let rec go args allow_r paths_rev =
    match args with
    | [] -> Ok (allow_r, List.rev paths_rev)
    | "--allow-raise" :: rest -> go rest true paths_rev
    | flag :: _ when String.starts_with ~prefix:"-" flag ->
        Error ("Unknown flag: " ^ flag)
    | p :: rest -> go rest allow_r (p :: paths_rev)
  in
  go argv false []

(** Command-line entrypoint scanning target paths and returning a process exit code.
    @param argv Command-line arguments ([--allow-raise] followed by file/directory paths).
    @return [0] when zero violations exist, [1] when violations are found, or [2] on CLI/IO error. *)
let run argv =
  match parse_cli argv with
  | Error msg ->
      Printf.eprintf "[NO-UNSAFE ERROR] %s\x0a%!" msg;
      2
  | Ok (allow_raise, paths) -> (
      match check_paths ~allow_raise paths with
      | Error detail ->
          Printf.eprintf "[NO-UNSAFE IO ERROR] %s\x0a%!" detail;
          2
      | Ok [] ->
          Printf.printf
            "[NO-UNSAFE PASS] Zero unsafe casts, partial unwraps, or suppressions found.\x0a%!";
          0
      | Ok vs ->
          List.iter
            (fun v ->
              Printf.eprintf "%s:%d:%d: [FORBIDDEN %s] %s\x0a%!" v.file v.line
                v.col v.construct v.reason)
            vs;
          Printf.eprintf
            "[NO-UNSAFE FAILED] %d strong-typing/safety violation(s) detected.\x0a%!"
            (List.length vs);
          1)
