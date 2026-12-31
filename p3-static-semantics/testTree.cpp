#include <iostream>
#include <string>
#include "testTree.h"

// one line: indentation, label, then the instances of its stored tokens
static void print_node(node_t* node, int depth) {
    std::cout << std::string(depth * 2, ' ') << node->label;
    for (const token& t : node->tokens) {
        std::cout << " " << t.instance;
    }
    std::cout << std::endl;
}

// node, then its children left to right
static void walk_preorder(node_t* node, int depth) {
    if (node == nullptr) return;
    print_node(node, depth);
    for (node_t* child : node->children) {
        walk_preorder(child, depth + 1);
    }
}

void testTree(node_t* root) {
    walk_preorder(root, 0);
}
