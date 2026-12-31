#ifndef TREE_H
#define TREE_H

#include <iostream>
#include "node.h"

node_t* build_tree(std::istream& in);            // reads tokens, returns root of the Binary Search Tree
void print_preorder(node_t* root, const std::string& basename);      // writes <basename>.preorder
void print_postorder(node_t* root, const std::string& basename);     // writes <basename>.postorder

#endif