# MSCS-632 – Statistics Calculator in Three Paradigms

Calculates the **mean**, **median**, **mode**, and **range** of a list of integers in three languages:

| Folder | Language | Paradigm |
|---|---|---|
| `c/` | C | Procedural |
| `ocaml/` | OCaml | Functional |
| `python/` | Python | Object-oriented |

Each program uses a built-in sample list (`4 8 15 16 23 42 8 15 8`) when run with no arguments, or you can pass your own integers on the command line. If several values tie for the highest count, all of them are reported as modes.

## Run

```bash
# C
cd c && gcc -Wall -o stats stats.c && ./stats && ./stats 1 2 2 3 3 4

# OCaml
cd ocaml && ocamlopt -o stats stats.ml && ./stats && ./stats 1 2 2 3 3 4
# or, without compiling:  ocaml stats.ml 1 2 2 3 3 4

# Python
cd python && python3 stats.py && python3 stats.py 1 2 2 3 3 4
```
