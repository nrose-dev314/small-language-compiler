#ifndef SCANNER_H
#define SCANNER_H

#include <iostream>
#include "token.h"

void init_scanner(std::istream& in);  // preparation, called once from main
token scanner();                      // returns the next token, EOF_tk at the end

#endif
