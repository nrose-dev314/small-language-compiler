Code Generator (complete compiler)
==================================

What it does:
   The final stage, and the complete compiler: scanner, parser, static semantics and code
   generation together. After checking the program, it walks the parse tree again and
   writes assembly code for the target machine, using temporary variables for expressions
   and unique labels for conditions and loops. Running ./P4 name turns name.fs26s2 into
   name.asm.

   Concepts: code generation, expression evaluation, control flow, storage allocation

------------------------------------------------------------

Author: Nathan Rose

1. Global option: all program variables and temporaries are global storage.
   Code generation is in generator.cpp, and generate() is called from main after
   staticSemantics() with the same parse tree.

2. One new left to right traversal of the tree. Each node label always generates the same
   code. Expression results are left in the ACC, and temporaries (t0, t1, ...) save the
   ACC when it would be overwritten. Labels are L0, L1, ... and are unique.
   <cond> is an if without else and <iter> is a do-while loop.

3. Expressions follow the parse tree, so they use the precedence and associativity given
   by the BNF. After STOP, storage is written for every program variable with its
   initial value, then every temporary with 0.

4. The target is a.asm for keyboard input or name.asm for ./P4 name. The P1 scanner,
   P2 parser, and P3 static semantics are used unchanged, except Static semantics OK
   is no longer printed. testTree() is still included but is not called from main.

Build and run:
  Type 'make' to compile. This builds P4 and copies named comp and compile.
  ./P4              reads from the keyboard until EOF (Ctrl+D), writes a.asm
  ./P4 < somefile   reads somefile through redirection, writes a.asm
  ./P4 name         reads name.fs26s2, writes name.asm

The Makefile's clean command removes the executables.
