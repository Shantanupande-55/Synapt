#include "lexer.h"
#include <cctype>
#include <stdexcept>
using namespace std;

void fail(int line, const string& message) {
    throw runtime_error("Line " + to_string(line) + ": " + message);
}

vector<Token> lex(const string& s) {
    vector<Token> out;
    size_t i = 0;
    int line = 1;
    while (i < s.size()) {
        unsigned char c = s[i];
        if (c == '\n') line++;
        if (isspace(c)) { i++; continue; }
        size_t start = i;
        string type = "SYMBOL";
        if (isdigit(c)) {
            while (i < s.size() && isdigit((unsigned char)s[i])) i++;
            type = "NUMBER";
        } else if (isalpha(c)) {
            while (i < s.size() && isalnum((unsigned char)s[i])) i++;
            type = "NAME";
        } else if (s.compare(i, 2, "==") == 0) i += 2;
        else i++;
        string text = s.substr(start, i - start);
        if (text == "let" || text == "print" || text == "if" ||
            text == "else" || text == "while") type = "KEYWORD";
        out.push_back({type, text, line});
    }
    out.push_back({"END", "", line});
    return out;
}
