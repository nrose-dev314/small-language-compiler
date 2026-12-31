Parser
======

What it does:
   The second stage of the compiler. A recursive descent parser reads the tokens from the
   P1 scanner, checks them against the language's grammar, and builds a parse tree, with
   one function for each grammar rule. Syntax errors report the expected token, the token
   that was found and the line number. The finished tree is printed in preorder.

   Concepts: recursive descent parsing, LL(1) grammars, parse trees, syntax errors

------------------------------------------------------------

Author: Nathan Rose

1. Recursive descent parser for the P2 BNF, with one function per nonterminal.
   The parser is in parser.cpp, and parser() is the auxiliary function called from main.

2. The grammar is LL(1) as given. <stats>, <exp>, and <M> have productions that
   start the same way, so their functions parse the shared part first, then check
   the next token (the delay approach).

3. The parse tree is printed in preorder by testTree() in testTree.cpp.
   Each line shows the node's label followed by its stored tokens: identifiers,
   integers, expression operators (* + -), and relational operators.
   Empty vars nodes are kept.

4. The P1 scanner is used unchanged. Syntax errors print PARSER ERROR: with the
   expected token, the received token, and the line number, then exit.

Build and run:
  Type 'make' to compile.
  ./P2              reads from the keyboard until EOF (Ctrl+D)
  ./P2 < somefile   reads somefile through redirection (same as keyboard input)
  ./P2 name         reads name.fs26s2

The Makefile's clean command removes the executable.
