#ifndef GENERATOR_H
#define GENERATOR_H

#include <string>
#include "node.h"

void generate(node_t* root, const std::string& filename);  // writes the target to filename

#endif
