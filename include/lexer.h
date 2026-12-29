#pragma once
#include <string>
#include <vector>

struct Token { std::string type, text; int line; };

// Breaks source code into tokens.
std::vector<Token> lex(const std::string& source);

// Stops the program with a line-numbered error.
[[noreturn]] void fail(int line, const std::string& message);
