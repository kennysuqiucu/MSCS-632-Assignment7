(*
 * stats.ml - Functional statistics calculator (mean, median, mode, range)
 * MSCS-632 Advanced Programming Languages
 *
 * Build: ocamlfind ocamlopt -o stats stats.ml   (or: ocamlopt -o stats stats.ml)
 * Run:   ./stats                 (uses the built-in sample list)
 *        ./stats 4 8 15 16 23 42 8
 * Or without compiling: ocaml stats.ml 4 8 15 16 23 42 8
 *)

let sample = [4; 8; 15; 16; 23; 42; 8; 15; 8]

(* Mean: fold the list into a sum, then divide. *)
let mean nums =
  let sum = List.fold_left ( + ) 0 nums in
  float_of_int sum /. float_of_int (List.length nums)

(* Median: sort into a new list and pick the middle value(s). *)
let median nums =
  let sorted = List.sort compare nums in
  let n = List.length sorted in
  if n mod 2 = 0 then
    float_of_int (List.nth sorted (n / 2 - 1) + List.nth sorted (n / 2)) /. 2.0
  else
    float_of_int (List.nth sorted (n / 2))

(* Build (value, count) pairs from a sorted list without any mutable state. *)
let frequencies nums =
  let sorted = List.sort compare nums in
  let pairs =
    List.fold_left
      (fun acc x ->
        match acc with
        | (v, c) :: rest when v = x -> (v, c + 1) :: rest
        | _ -> (x, 1) :: acc)
      [] sorted
  in
  List.rev pairs

(* Mode: find the highest count, then filter for every value that has it. *)
let mode nums =
  let freqs = frequencies nums in
  let max_count = List.fold_left (fun m (_, c) -> max m c) 0 freqs in
  let modes = List.map fst (List.filter (fun (_, c) -> c = max_count) freqs) in
  (modes, max_count)

(* Extra feature: range (max - min). *)
let range nums =
  let lo = List.fold_left min max_int nums in
  let hi = List.fold_left max min_int nums in
  hi - lo

let list_to_string nums =
  "[" ^ String.concat ", " (List.map string_of_int nums) ^ "]"

(* Read numbers from the command line, or fall back to the sample list. *)
let read_input () =
  match Array.to_list Sys.argv with
  | _ :: (_ :: _ as args) -> List.map int_of_string args
  | _ -> sample

let () =
  let nums = read_input () in
  let modes, count = mode nums in
  print_endline "=== Statistics Calculator (OCaml - Functional) ===";
  Printf.printf "Input:  %s\n" (list_to_string nums);
  Printf.printf "Sorted: %s\n" (list_to_string (List.sort compare nums));
  Printf.printf "Count:  %d\n" (List.length nums);
  Printf.printf "Mean:   %.2f\n" (mean nums);
  Printf.printf "Median: %.2f\n" (median nums);
  Printf.printf "Mode:   %s\n" (list_to_string modes);
  Printf.printf "        (appears %d time%s)\n" count (if count = 1 then "" else "s");
  Printf.printf "Range:  %d\n" (range nums)
