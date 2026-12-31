#include <iostream>
#include <string>
#include <cstdlib>
#include "parser.h"
#include "scanner.h"

static token tk;  // current token, always unconsumed between functions

// one function per nonterminal, declared first since they call each other
static node_t* program();
static node_t* vars();
static node_t* block();
static node_t* stats();
static node_t* stat();
static node_t* in();
static node_t* out();
static node_t* cond();
static node_t* iter();
static node_t* assign();
static node_t* rel();
static node_t* exp();
static node_t* M();
static node_t* N();
static node_t* R();

// true if tk is this keyword
static bool is_kw(const std::string& word) {
    return tk.id == KW_tk && tk.instance == word;
}

// true if tk is this operator or delimiter
static bool is_op(const std::string& op) {
    return tk.id == OP_tk && tk.instance == op;
}

static void parse_error(const std::string& expected) {
    std::string received = (tk.id == EOF_tk) ? "EOF" : "'" + tk.instance + "'";
    std::cerr << "PARSER ERROR: " << expected << " expected but " << received
              << " received on line " << tk.line << std::endl;
    exit(1);
}

// new empty node labeled with its nonterminal
static node_t* get_node(const std::string& label) {
    node_t* p = new node_t;
    p->label = label;
    return p;
}

node_t* parser() {
    tk = scanner();
    node_t* root = program();
    if (tk.id != EOF_tk) {
        parse_error("EOF");
    }
    return root;
}

// <program> -> <vars> <block>
static node_t* program() {
    node_t* p = get_node("program");
    p->children.push_back(vars());
    p->children.push_back(block());
    return p;
}

// <vars> -> empty | identifier % integer <vars>
static node_t* vars() {
    node_t* p = get_node("vars");
    if (tk.id == IDENT_tk) {
        p->tokens.push_back(tk);
        tk = scanner();
        if (!is_op("%")) parse_error("'%'");
        tk = scanner();
        if (tk.id != NUM_tk) parse_error("integer");
        p->tokens.push_back(tk);
        tk = scanner();
        p->children.push_back(vars());
        return p;
    }
    return p;  // empty
}

// <block> -> go <vars> <stats> og
static node_t* block() {
    node_t* p = get_node("block");
    if (!is_kw("go")) parse_error("'go'");
    tk = scanner();
    p->children.push_back(vars());
    p->children.push_back(stats());
    if (!is_kw("og")) parse_error("'og'");
    tk = scanner();
    return p;
}

// <stats> -> <stat> | <stat> ; <stats>
static node_t* stats() {
    node_t* p = get_node("stats");
    p->children.push_back(stat());
    if (is_op(";")) {  // delay: after <stat>, ';' means more statements
        tk = scanner();
        p->children.push_back(stats());
        return p;
    }
    return p;
}

// <stat> -> <in> | <out> | <block> | <cond> | <iter> | <assign>
static node_t* stat() {
    node_t* p = get_node("stat");
    if (is_kw("in")) {
        p->children.push_back(in());
    } else if (is_kw("out")) {
        p->children.push_back(out());
    } else if (is_kw("go")) {
        p->children.push_back(block());
    } else if (is_kw("if")) {
        p->children.push_back(cond());
    } else if (is_kw("loop")) {
        p->children.push_back(iter());
    } else if (is_kw("var")) {
        p->children.push_back(assign());
    } else {
        parse_error("statement (in, out, go, if, loop, or var)");
    }
    return p;
}

// <in> -> in identifier
static node_t* in() {
    node_t* p = get_node("in");
    if (!is_kw("in")) parse_error("'in'");
    tk = scanner();
    if (tk.id != IDENT_tk) parse_error("identifier");
    p->tokens.push_back(tk);
    tk = scanner();
    return p;
}

// <out> -> out <exp>
static node_t* out() {
    node_t* p = get_node("out");
    if (!is_kw("out")) parse_error("'out'");
    tk = scanner();
    p->children.push_back(exp());
    return p;
}

// <cond> -> if ( <exp> <rel> <exp> ) <stat> fi
static node_t* cond() {
    node_t* p = get_node("cond");
    if (!is_kw("if")) parse_error("'if'");
    tk = scanner();
    if (!is_op("(")) parse_error("'('");
    tk = scanner();
    p->children.push_back(exp());
    p->children.push_back(rel());
    p->children.push_back(exp());
    if (!is_op(")")) parse_error("')'");
    tk = scanner();
    p->children.push_back(stat());
    if (!is_kw("fi")) parse_error("'fi'");
    tk = scanner();
    return p;
}

// <iter> -> loop <stat> ( <exp> <rel> <exp> ) pool
static node_t* iter() {
    node_t* p = get_node("iter");
    if (!is_kw("loop")) parse_error("'loop'");
    tk = scanner();
    p->children.push_back(stat());
    if (!is_op("(")) parse_error("'('");
    tk = scanner();
    p->children.push_back(exp());
    p->children.push_back(rel());
    p->children.push_back(exp());
    if (!is_op(")")) parse_error("')'");
    tk = scanner();
    if (!is_kw("pool")) parse_error("'pool'");
    tk = scanner();
    return p;
}

// <assign> -> var identifier = <exp>
static node_t* assign() {
    node_t* p = get_node("assign");
    if (!is_kw("var")) parse_error("'var'");
    tk = scanner();
    if (tk.id != IDENT_tk) parse_error("identifier");
    p->tokens.push_back(tk);
    tk = scanner();
    if (!is_op("=")) parse_error("'='");
    tk = scanner();
    p->children.push_back(exp());
    return p;
}

// <rel> -> .le | .lt | .ge | .gt | == | !=
static node_t* rel() {
    node_t* p = get_node("rel");
    if (is_op(".le") || is_op(".lt") || is_op(".ge") || is_op(".gt") || is_op("==") || is_op("!=")) {
        p->tokens.push_back(tk);
        tk = scanner();
    } else {
        parse_error("relational operator (.le .lt .ge .gt == !=)");
    }
    return p;
}

// <exp> -> <M> * <exp> | <M>
static node_t* exp() {
    node_t* p = get_node("exp");
    p->children.push_back(M());
    if (is_op("*")) {  // delay: after <M>, '*' means more expression
        p->tokens.push_back(tk);
        tk = scanner();
        p->children.push_back(exp());
        return p;
    }
    return p;
}

// <M> -> <N> + <M> | <N> - <M> | <N>
static node_t* M() {
    node_t* p = get_node("M");
    p->children.push_back(N());
    if (is_op("+") || is_op("-")) {  // delay: after <N>, '+' or '-' means more
        p->tokens.push_back(tk);
        tk = scanner();
        p->children.push_back(M());
        return p;
    }
    return p;
}

// <N> -> - <N> | <R>
static node_t* N() {
    node_t* p = get_node("N");
    if (is_op("-")) {
        p->tokens.push_back(tk);
        tk = scanner();
        p->children.push_back(N());
        return p;
    }
    p->children.push_back(R());
    return p;
}

// <R> -> ( <exp> ) | identifier | integer
static node_t* R() {
    node_t* p = get_node("R");
    if (is_op("(")) {
        tk = scanner();
        p->children.push_back(exp());
        if (!is_op(")")) parse_error("')'");
        tk = scanner();
    } else if (tk.id == IDENT_tk || tk.id == NUM_tk) {
        p->tokens.push_back(tk);
        tk = scanner();
    } else {
        parse_error("'(', identifier, or integer");
    }
    return p;
}
