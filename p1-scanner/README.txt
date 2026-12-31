Scanner
=======

What it does:
   The first stage of the compiler. The scanner reads source code one character at a
   time and groups it into tokens: identifiers, numbers, keywords and operators, each with
   the line it appears on. It's driven by a table built from a finite-state automaton; the
   hand-drawn state diagram is in Design.jpg. Invalid input is reported as a lexical error
   with its line number.

   Concepts: lexical analysis, finite-state automata, table-driven design

------------------------------------------------------------

Author: Nathan Rose

1. Option 3: DFSA mapped into a table with a driver. The design is in Design.jpg.
   The FSA table (fsa_table) is in scanner.cpp, and the driver is scanner() in scanner.cpp.

2. Line numbers are processed. Each token shows the line it starts on, and errors report their line.

3. Tokens do not have to be separated by spaces when they are different kinds of tokens,
   for example x1=12; works the same as x1 = 12 ;
   Spaces are needed between two tokens of the same kind that would otherwise run together,
   such as two numbers (12 34) or two keywords (go og).

Build and run:
  Type 'make' to compile.
  ./P1              reads from the keyboard until EOF (Ctrl+D)
  ./P1 < somefile   reads somefile through redirection (same as keyboard input)
  ./P1 name         reads name.fs26s2

The Makefile's clean command removes the executable.
