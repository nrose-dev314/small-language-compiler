#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <string>
#include "scanner.h"

// character categories = table columns
enum { X_COL, LETTER_COL, DIGIT_COL, DOT_COL, EQUAL_COL, BANG_COL, OP_COL, WS_COL, EOF_COL, BAD_COL, NUM_COLS };

const int NUM_STATES = 10;

// final states
const int FINAL_ID = 1001;
const int FINAL_NUM = 1002;
const int FINAL_WORD = 1003;   // letters only, checked against the keyword list
const int FINAL_OP = 1004;
const int FINAL_DOT = 1005;    // '.' plus two letters, checked against .le .lt .ge .gt
const int FINAL_EOF = 1006;

// errors
const int ERR_ALPHABET = -1;
const int ERR_BANG = -2;
const int ERR_DOT = -3;

// FSA table: rows = states, columns = character categories
static const int fsa_table[NUM_STATES][NUM_COLS] = {
    //              x     letter  digit  .     =     !     op    ws    EOF   bad
    /* 0 start */ { 1,    3,      2,     4,    7,    9,    8,    0,    1006, -1   },
    /* 1 id    */ { 1001, 1001,   1,     1001, 1001, 1001, 1001, 1001, 1001, 1001 },
    /* 2 num   */ { 1002, 1002,   2,     1002, 1002, 1002, 1002, 1002, 1002, 1002 },
    /* 3 word  */ { 1003, 3,      1003,  1003, 1003, 1003, 1003, 1003, 1003, 1003 },
    /* 4 .     */ { -3,   5,      -3,    -3,   -3,   -3,   -3,   -3,   -3,   -3   },
    /* 5 .?    */ { -3,   6,      -3,    -3,   -3,   -3,   -3,   -3,   -3,   -3   },
    /* 6 .??   */ { 1005, 1005,   1005,  1005, 1005, 1005, 1005, 1005, 1005, 1005 },
    /* 7 =     */ { 1004, 1004,   1004,  1004, 8,    1004, 1004, 1004, 1004, 1004 },
    /* 8 op    */ { 1004, 1004,   1004,  1004, 1004, 1004, 1004, 1004, 1004, 1004 },
    /* 9 !     */ { -2,   -2,     -2,    -2,   8,    -2,   -2,   -2,   -2,   -2   }
};

static const std::string keywords[] = {"go", "og", "if", "fi", "loop", "pool", "var", "in", "out", "func", "ret"};
const int NUM_KEYWORDS = 11;

static const std::string dot_ops[] = {".le", ".lt", ".ge", ".gt"};
const int NUM_DOT_OPS = 4;

static std::istream* source = nullptr;  // set by init_scanner
static int line_number = 1;
static bool last_was_newline = false;
static int lookahead;                   // next unconsumed character

static void lexical_error(const std::string& msg, int line) {
    std::cerr << "LEXICAL ERROR: " << msg << " on line " << line << std::endl;
    exit(1);
}

// filter: returns the next character, skipping comments and counting lines
static int next_char() {
    int c = source->get();
    if (last_was_newline && c != EOF) {
        line_number++;
    }
    if (c == '@') {
        while (c != '\n' && c != EOF) {   // the '\n' ending a comment acts as whitespace
            c = source->get();
        }
    }
    last_was_newline = (c == '\n');
    return c;
}

// filter: maps a character to its table column
static int column_of(int c) {
    if (c == EOF) return EOF_COL;
    if (c == 'x') return X_COL;
    if (isalpha(c)) return LETTER_COL;
    if (isdigit(c)) return DIGIT_COL;
    if (c == '.') return DOT_COL;
    if (c == '=') return EQUAL_COL;
    if (c == '!') return BANG_COL;
    if (isspace(c)) return WS_COL;
    if (std::string("(){}[]+-*%^;:").find((char)c) != std::string::npos) return OP_COL;
    return BAD_COL;
}

static bool in_list(const std::string& word, const std::string list[], int size) {
    for (int i = 0; i < size; i++) {
        if (list[i] == word) return true;
    }
    return false;
}

// turns a final state into a token, doing the keyword and .le/.lt/.ge/.gt lookups
static token finish_token(int final_state, const std::string& instance, int line) {
    token t;
    t.instance = instance;
    t.line = line;

    if (final_state == FINAL_ID) {
        t.id = IDENT_tk;
    } else if (final_state == FINAL_NUM) {
        t.id = NUM_tk;
    } else if (final_state == FINAL_WORD) {
        if (!in_list(instance, keywords, NUM_KEYWORDS)) {
            lexical_error("no such token '" + instance + "'", line);
        }
        t.id = KW_tk;
    } else if (final_state == FINAL_DOT) {
        if (!in_list(instance, dot_ops, NUM_DOT_OPS)) {
            lexical_error("no such operator '" + instance + "'", line);
        }
        t.id = OP_tk;
    } else if (final_state == FINAL_OP) {
        t.id = OP_tk;
    } else {
        t.id = EOF_tk;
        t.line = line_number;
    }
    return t;
}

void init_scanner(std::istream& in) {
    source = &in;
    lookahead = next_char();
}

// driver: walks the table one character at a time until a final state
token scanner() {
    int state = 0;
    std::string instance;
    int token_line = line_number;

    while (true) {
        int col = column_of(lookahead);
        int next = fsa_table[state][col];

        if (next == ERR_ALPHABET) {
            lexical_error("character '" + std::string(1, (char)lookahead) + "' not in the alphabet", line_number);
        }
        if (next == ERR_BANG) {
            lexical_error("'!' must be followed by '='", token_line);
        }
        if (next == ERR_DOT) {
            lexical_error("'.' must start .le .lt .ge or .gt", token_line);
        }

        if (next >= 1000) {
            return finish_token(next, instance, token_line);  // lookahead stays for the next token
        }

        if (state == 0 && col == WS_COL) {
            // whitespace between tokens is skipped
        } else {
            if (state == 0) {
                token_line = line_number;
            }
            instance += (char)lookahead;
        }

        state = next;
        lookahead = next_char();
    }
}
