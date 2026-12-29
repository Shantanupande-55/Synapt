#include "interpreter.h"
using namespace std;

void Interpreter::run() {
    while (!parser.atEnd()) statement();
}

long long Interpreter::eval(const Node* n) {
    if (n->t.type == "NUMBER") return stoll(n->t.text);
    if (n->t.type == "NAME") {
        if (!vars.count(n->t.text)) fail(n->t.line, "unknown variable " + n->t.text);
        return vars[n->t.text];
    }
    long long a = eval(n->left.get()), b = eval(n->right.get());
    if (n->t.text == "+") return a + b;
    if (n->t.text == "-") return a - b;
    if (n->t.text == "*") return a * b;
    if (n->t.text == "<") return a < b;
    if (n->t.text == ">") return a > b;
    if (n->t.text == "==") return a == b;
    if (b == 0) fail(n->t.line, "cannot divide by zero");
    return a / b;
}

void Interpreter::block() {
    parser.expect("{");
    while (parser.peek().text != "}" && !parser.atEnd()) statement();
    parser.expect("}");
}

void Interpreter::skipBlock() {
    parser.expect("{");
    int depth = 1;
    while (depth > 0) {
        if (parser.atEnd()) fail(parser.peek().line, "expected }");
        string text = parser.next().text;
        if (text == "{") depth++;
        if (text == "}") depth--;
    }
}

bool Interpreter::condition() {
    parser.expect("(");
    NodePtr c = parser.comparison();
    parser.expect(")");
    return eval(c.get()) != 0;
}

void Interpreter::statement() {
    if (parser.match("print")) {
        NodePtr e = parser.comparison();
        parser.expect(";");
        out << eval(e.get()) << '\n';
        return;
    }
    if (parser.match("if")) {
        if (condition()) {
            block();
            if (parser.match("else")) skipBlock();
        } else {
            skipBlock();
            if (parser.match("else")) block();
        }
        return;
    }
    if (parser.match("while")) {
        size_t start = parser.position();
        while (condition()) {
            block();
            parser.jumpTo(start);
        }
        skipBlock();
        return;
    }
    bool isNew = parser.match("let");
    Token name = parser.peek();
    if (name.type != "NAME") fail(name.line, "expected a variable name");
    parser.next();
    if (!isNew && !vars.count(name.text)) fail(name.line, "use let first for " + name.text);
    parser.expect("=");
    NodePtr e = parser.comparison();
    parser.expect(";");
    vars[name.text] = eval(e.get());
}
