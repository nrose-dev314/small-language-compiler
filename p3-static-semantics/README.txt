Static Semantics
================

What it does:
   The third stage of the compiler. It walks the parse tree from P2 with a symbol table,
   catching variables that are used before they're defined or defined twice (errors) and
   variables that are never used (warnings).

   Concepts: semantic analysis, symbol tables, tree traversal

------------------------------------------------------------

Author: Nathan Rose

1. Global option: one scope for the whole program.
   Static semantics are in staticSemantics.cpp, and staticSemantics() is called from main
   with the parse tree from the P2 parser.

2. One preorder traversal of the tree. An identifier in a vars node is a definition and is
   added with insert(). Any other identifier is a use and is checked with verify().
   checkVars() runs after the traversal to warn about variables that were never used.

3. Errors (variable used before it is defined, or defined twice) print ERROR in P3:
   with the variable and its line number, then exit. Warnings (variable never used)
   print WARNING in P3: and the program continues. A program with no errors ends with
   Static semantics OK.

4. The P1 scanner and P2 parser are used unchanged. testTree() is still included but
   is no longer called from main.

Build and run:
  Type 'make' to compile.
  ./P3              reads from the keyboard until EOF (Ctrl+D)
  ./P3 < somefile   reads somefile through redirection (same as keyboard input)
  ./P3 name         reads name.fs26s2

The Makefile's clean command removes the executable.
