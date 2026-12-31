#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include "generator.h"

static std::ofstream out;
static std::vector<std::string> storage;  // "name value" lines written after STOP
static int temp_count = 0;
static int label_count = 0;

static std::string new_temp() {
    return "t" + std::to_string(temp_count++);
}

static std::string new_label() {
    return "L" + std::to_string(label_count++);
}

static void gen(node_t* node);

// leaves left - right in the ACC
static void gen_compare(node_t* left, node_t* right) {
    std::string temp = new_temp();
    gen(right);
    out << "STORE " << temp << "\n";
    gen(left);
    out << "SUB " << temp << "\n";
}

// <exp> -> <M> * <exp> | <M>    and    <M> -> <N> + <M> | <N> - <M> | <N>
static void gen_binary(node_t* node) {
    if (node->tokens.empty()) {
        gen(node->children[0]);
        return;
    }
    std::string temp = new_temp();
    gen(node->children[1]);
    out << "STORE " << temp << "\n";
    gen(node->children[0]);

    std::string op = node->tokens[0].instance;
    if (op == "*") {
        out << "MULT " << temp << "\n";
    } else if (op == "+") {
        out << "ADD " << temp << "\n";
    } else {
        out << "SUB " << temp << "\n";
    }
}

// <cond> -> if ( <exp> <rel> <exp> ) <stat> fi
static void gen_cond(node_t* node) {
    std::string skip = new_label();
    gen_compare(node->children[0], node->children[2]);

    // jump past <stat> when the condition is false
    std::string rel = node->children[1]->tokens[0].instance;
    if (rel == ".le") {
        out << "BRPOS " << skip << "\n";
    } else if (rel == ".lt") {
        out << "BRZPOS " << skip << "\n";
    } else if (rel == ".ge") {
        out << "BRNEG " << skip << "\n";
    } else if (rel == ".gt") {
        out << "BRZNEG " << skip << "\n";
    } else if (rel == "==") {
        out << "BRNEG " << skip << "\n";
        out << "BRPOS " << skip << "\n";
    } else {
        out << "BRZERO " << skip << "\n";
    }

    gen(node->children[3]);
    out << skip << ": NOOP\n";
}

// <iter> -> loop <stat> ( <exp> <rel> <exp> ) pool    (do-while)
static void gen_iter(node_t* node) {
    std::string top = new_label();
    out << top << ": NOOP\n";
    gen(node->children[0]);
    gen_compare(node->children[1], node->children[3]);

    // jump back to the top while the condition is true
    std::string rel = node->children[2]->tokens[0].instance;
    if (rel == ".le") {
        out << "BRZNEG " << top << "\n";
    } else if (rel == ".lt") {
        out << "BRNEG " << top << "\n";
    } else if (rel == ".ge") {
        out << "BRZPOS " << top << "\n";
    } else if (rel == ".gt") {
        out << "BRPOS " << top << "\n";
    } else if (rel == "==") {
        out << "BRZERO " << top << "\n";
    } else {
        out << "BRNEG " << top << "\n";
        out << "BRPOS " << top << "\n";
    }
}

// left to right traversal, each node label always generates the same code
static void gen(node_t* node) {
    const std::string& label = node->label;

    if (label == "vars") {
        if (!node->tokens.empty()) {
            storage.push_back(node->tokens[0].instance + " " + node->tokens[1].instance);
        }
        for (node_t* child : node->children) gen(child);
    } else if (label == "in") {
        out << "READ " << node->tokens[0].instance << "\n";
    } else if (label == "out") {
        std::string temp = new_temp();
        gen(node->children[0]);
        out << "STORE " << temp << "\n";
        out << "WRITE " << temp << "\n";
    } else if (label == "assign") {
        gen(node->children[0]);
        out << "STORE " << node->tokens[0].instance << "\n";
    } else if (label == "cond") {
        gen_cond(node);
    } else if (label == "iter") {
        gen_iter(node);
    } else if (label == "exp" || label == "M") {
        gen_binary(node);
    } else if (label == "N") {
        gen(node->children[0]);
        if (!node->tokens.empty()) {
            out << "MULT -1\n";  // unary minus
        }
    } else if (label == "R") {
        if (node->tokens.empty()) {
            gen(node->children[0]);  // ( <exp> )
        } else {
            out << "LOAD " << node->tokens[0].instance << "\n";
        }
    } else {
        for (node_t* child : node->children) gen(child);  // program, block, stats, stat
    }
}

void generate(node_t* root, const std::string& filename) {
    out.open(filename);
    if (!out) {
        std::cerr << "ERROR in P4: cannot create " << filename << std::endl;
        exit(1);
    }

    gen(root);
    out << "STOP\n";

    for (const std::string& line : storage) {
        out << line << "\n";
    }
    for (int i = 0; i < temp_count; i++) {
        out << "t" << i << " 0\n";
    }
    out.close();
}
