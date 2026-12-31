Binary Search Tree (warm-up)
============================

What it does:
   Reads tokens from a file or the keyboard and builds a binary search tree, using each
   token's length as the key. Tokens with the same length share a node. The program then
   writes the tree out in preorder and postorder to two output files.

   Concepts: binary search trees, recursion, tree traversals, file and keyboard input

------------------------------------------------------------

Author: Nathan Rose
Date: 9/15/2026

Option 2 was selected for this project.

Build and run:
  Type 'make' to compile.
  Run with: ./P0 [filename]
    ./P0              reads from the keyboard until EOF (Ctrl+D)
    ./P0 < somefile    reads somefile via shell redirection (same as keyboard input)
    ./P0 P0_test3      reads P0_test3.fs26s2 and writes P0_test3.preorder/.postorder

3 test files are included: 	
1.fs26s2 - numbers spread across multiple lines and a tab to test whitespace handling
2.fs26s2 - more varied numbers and digits to test tree with more nodes
3.fs26s2 - empty input to test that the program still exits cleanly with no data.

The makefile's clean command will remove the executable and output files for easier testing.
Example:
make clean