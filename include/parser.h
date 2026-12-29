#pragma once
#include <memory>
#include <string>
#include <vector>
#include "lexer.h"

struct Node { Token t; std::unique_ptr<Node> left, right; };
using NodePtr = std::unique_ptr<Node>;

// Reads tokens and builds expression trees.
class Parser {
public:
    explicit Parser(std::vector<Token> tokens) : tk(std::move(tokens)) {}

    NodePtr comparison();
    const Token& peek() const { return tk[pos]; }
    Token next() { return tk[pos++]; }
    bool match(const std::string& text);
    void expect(const std::string& text);
    bool atEnd() const { return tk[pos].type == "END"; }
    size_t position() const { return pos; }
    void jumpTo(size_t p) { pos = p; }

private:
    NodePtr expression();
    NodePtr term();
    NodePtr primary();

    std::vector<Token> tk;
    size_t pos = 0;
};
