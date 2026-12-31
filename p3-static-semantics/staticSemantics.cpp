#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include "staticSemantics.h"

// one defined variable and whether it has been used
struct variable_t {
    token tk;    // the identifier token from its definition
    bool used;
};

static std::vector<variable_t> STV;  // all defined variables (one global scope)

static void semantics_error(const std::string& msg) {
    std::cout << "ERROR in P3: " << msg << std::endl;
    exit(1);
}

// adds a new variable, error if it's already defined
static void insert(const token& tk) {
    for (const variable_t& v : STV) {
        if (v.tk.instance == tk.instance) {
            semantics_error("variable " + tk.instance + " on line " + std::to_string(tk.line)
                            + " is already defined on line " + std::to_string(v.tk.line));
        }
    }
    variable_t v;
    v.tk = tk;
    v.used = false;
    STV.push_back(v);
}

// true if the variable is defined, and marks it as used
static bool verify(const token& tk) {
    for (variable_t& v : STV) {
        if (v.tk.instance == tk.instance) {
            v.used = true;
            return true;
        }
    }
    return false;
}

// warns about every defined variable that was never used
static void checkVars() {
    for (const variable_t& v : STV) {
        if (!v.used) {
            std::cout << "WARNING in P3: variable " << v.tk.instance << " defined on line "
                      << v.tk.line << " is never used" << std::endl;
        }
    }
}

// preorder walk: vars nodes define, every other identifier is a use
static void walk(node_t* node) {
    if (node == nullptr) return;

    for (const token& tk : node->tokens) {
        if (tk.id != IDENT_tk) continue;  // skip numbers and operators
        if (node->label == "vars") {
            insert(tk);
        } else if (!verify(tk)) {
            semantics_error("variable " + tk.instance + " on line " + std::to_string(tk.line)
                            + " is used before it is defined");
        }
    }

    for (node_t* child : node->children) {
        walk(child);
    }
}

void staticSemantics(node_t* root) {
    walk(root);
    checkVars();
    std::cout << "Static semantics OK" << std::endl;
}
