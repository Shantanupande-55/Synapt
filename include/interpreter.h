#pragma once
#include <ostream>
#include <string>
#include <unordered_map>
#include "parser.h"

// Runs a Synapt program and writes its output to `out`.
class Interpreter {
public:
    Interpreter(const std::string& source, std::ostream& out)
        : parser(lex(source)), out(out) {}

    void run();

private:
    long long eval(const Node* n);
    void statement();
    void block();
    void skipBlock();
    bool condition();

    Parser parser;
    std::ostream& out;
    std::unordered_map<std::string, long long> vars;
};
