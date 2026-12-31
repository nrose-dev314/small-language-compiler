#ifndef NODE_H
#define NODE_H

#include <string>
#include <vector>


struct node_t {
    int key;                            // key = number of digits in the token
    std::vector<std::string> values;    // values = distinct tokens with that key
    node_t* left;
    node_t* right;
};

#endif