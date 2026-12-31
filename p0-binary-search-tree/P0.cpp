#include <iostream>
#include <fstream>
#include <string>
#include "tree.h"

static void exit_error(const std::string& msg);

const std::string EXTENSION = "fs26s2";

int main(int argc, char* argv[]) {

    if (argc > 2) {
        exit_error("Error: too many arguments. Usage: P0 [filename]");
    }

    std::string basename;
    std::ifstream infile;  // declared here so it outlives the istream& below

    if (argc == 1) {
        basename = "out";
    } else {
        std::string filename = std::string(argv[1]) + "." + EXTENSION;
        infile.open(filename);
        if (!infile) {
            exit_error("Error: could not open file " + filename);
        }
        basename = argv[1];
    }

    std::istream& in = (argc == 1) ? std::cin : infile;

    node_t* root = build_tree(in);
    print_preorder(root, basename);
    print_postorder(root, basename);

    return 0;
}

static void exit_error(const std::string& msg) {
    std::cerr << msg << std::endl;
    exit(1);
}