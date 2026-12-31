#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include "scanner.h"
#include "parser.h"
#include "staticSemantics.h"
#include "generator.h"

static void exit_error(const std::string& msg);

const std::string EXTENSION = "fs26s2";

int main(int argc, char* argv[]) {

    if (argc > 2) {
        exit_error("too many arguments. Usage: P4 [filename]");
    }

    std::ifstream infile;  // declared here so it outlives the istream& below
    std::string target = "a.asm";

    if (argc == 2) {
        target = std::string(argv[1]) + ".asm";
        std::string filename = std::string(argv[1]) + "." + EXTENSION;
        infile.open(filename);
        if (!infile) {
            exit_error("file " + filename + " not found");
        }
    }

    std::istream& in = (argc == 1) ? std::cin : infile;

    init_scanner(in);
    node_t* root = parser();
    staticSemantics(root);
    generate(root, target);

    return 0;
}

static void exit_error(const std::string& msg) {
    std::cerr << "LEXICAL ERROR: " << msg << std::endl;
    exit(1);
}
