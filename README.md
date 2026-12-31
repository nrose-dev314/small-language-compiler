# Small Language Compiler

A compiler for a small programming language, written in C++ for my Fall 2026 compilers course and built one stage at a time. Each project adds the next stage of the compiler on top of the last, from reading characters to writing assembly code.

```
source code ─▶ scanner ─▶ parser ─▶ static semantics ─▶ code generator ─▶ assembly
               (P1)       (P2)      (P3)                (P4)
```

| Project | What it does | Key concepts |
|---|---|---|
| [P0. Binary search tree](p0-binary-search-tree) | Warm-up: builds a binary search tree from input and writes preorder and postorder traversals | Trees, recursion, file and keyboard input |
| [P1. Scanner](p1-scanner) | Breaks source code into tokens (identifiers, numbers, keywords, operators) with line numbers. The hand-drawn state diagram is in [Design.jpg](p1-scanner/Design.jpg) | Lexical analysis, finite-state automaton driven by a table |
| [P2. Parser](p2-parser) | Checks the token stream against the language grammar and builds a parse tree | Recursive descent parsing, LL(1) grammars, syntax errors |
| [P3. Static semantics](p3-static-semantics) | Walks the parse tree to catch variables used before they're defined or defined twice, and warns about unused ones | Symbol tables, semantic analysis |
| [P4. Code generator](p4-code-generator) | Walks the tree again and writes assembly for the target machine, with temporaries and labels for conditions and loops | Code generation, expression evaluation, control flow |

The P4 folder holds the complete compiler: scanner, parser, static semantics and code generator together.

## Building and running

Each stage builds with `g++` and `make`:

```bash
cd p4-code-generator
make
./P4 tests/p4_1     # compiles tests/p4_1.fs26s2 into tests/p4_1.asm
make clean
```

Test programs are in each project's `tests` folder (or in the project folder for P0 and P1). Each `README.txt` explains that stage's design choices.

## About this coursework

These were written as coursework for my Program Translation (compilers) class.

Nathan Rose: [GitHub](https://github.com/nrose-dev314) · [LinkedIn](https://www.linkedin.com/in/nathan-rose-301461322/)
