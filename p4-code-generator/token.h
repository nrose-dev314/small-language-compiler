#ifndef TOKEN_H
#define TOKEN_H

#include <string>

// operators and delimiters share one group; the instance tells them apart
enum tokenID { IDENT_tk, NUM_tk, KW_tk, OP_tk, EOF_tk };

struct token {
    tokenID id;
    std::string instance;
    int line;
};

#endif
