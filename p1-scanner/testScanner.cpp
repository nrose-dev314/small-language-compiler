#include <iostream>
#include <string>
#include "testScanner.h"
#include "scanner.h"

// same order as the tokenID enum in token.h
static const std::string tokenNames[] = {"Identifier", "Number", "Keyword", "Operator", "EOF"};

void testScanner() {
    token t = scanner();
    while (true) {
        std::cout << tokenNames[t.id];
        if (t.instance != "") {
            std::cout << " " << t.instance;
        }
        std::cout << " on line " << t.line << std::endl;

        if (t.id == EOF_tk) {
            break;
        }
        t = scanner();
    }
}
