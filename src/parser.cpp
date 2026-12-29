#include "parser.h"
using namespace std;

static NodePtr join(const Token& op, NodePtr left, NodePtr right) {
    NodePtr n = make_unique<Node>();
    n->t = op;
    n->left = move(left);
    n->right = move(right);
    return n;
}

bool Parser::match(const string& text) {
    if (peek().text != text) return false;
    pos++;
    return true;
}

void Parser::expect(const string& text) {
    if (!match(text)) fail(peek().line, "expected " + text);
}

NodePtr Parser::primary() {
    if (match("(")) {
        NodePtr n = comparison();
        expect(")");
        return n;
    }
    if (peek().type != "NUMBER" && peek().type != "NAME")
        fail(peek().line, "expected a number or name");
    NodePtr n = make_unique<Node>();
    n->t = next();
    return n;
}

NodePtr Parser::term() {
    NodePtr n = primary();
    while (peek().text == "*" || peek().text == "/") {
        Token op = next();
        n = join(op, move(n), primary());
    }
    return n;
}

NodePtr Parser::expression() {
    NodePtr n = term();
    while (peek().text == "+" || peek().text == "-") {
        Token op = next();
        n = join(op, move(n), term());
    }
    return n;
}

NodePtr Parser::comparison() {
    NodePtr n = expression();
    while (peek().text == "<" || peek().text == ">" || peek().text == "==") {
        Token op = next();
        n = join(op, move(n), expression());
    }
    return n;
}
