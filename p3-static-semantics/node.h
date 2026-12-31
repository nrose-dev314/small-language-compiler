#ifndef NODE_H
#define NODE_H

#include <string>
#include <vector>
#include "token.h"

// one parse tree node, made by the parser function with the same name as label
struct node_t {
    std::string label;              // nonterminal name, e.g. "block"
    std::vector<token> tokens;      // semantic tokens kept from the program
    std::vector<node_t*> children;  // subtrees, left to right
};

#endif
