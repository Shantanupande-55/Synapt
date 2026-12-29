#include <cctype>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

struct Token { string type, text; int line; };
struct Node { Token t; unique_ptr<Node> left, right; };
using P = unique_ptr<Node>;

vector<Token> tk;
size_t pos = 0;
unordered_map<string, long long> vars;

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

[[noreturn]] void fail(int line, const string& msg) {
    throw runtime_error("Line " + to_string(line) + ": " + msg);
}
bool match(const string& s) {
    if (tk[pos].text != s) return false;
    pos++;
    return true;
}
void expect(const string& s) {
    if (!match(s)) fail(tk[pos].line, "expected " + s);
}

P comparison();

P primary() {
    if (match("(")) { P n = comparison(); expect(")"); return n; }
    if (tk[pos].type != "NUMBER" && tk[pos].type != "NAME")
        fail(tk[pos].line, "expected a number or name");
    P n = make_unique<Node>();
    n->t = tk[pos++];
    return n;
}
P join(Token op, P l, P r) {
    P n = make_unique<Node>();
    n->t = op;
    n->left = move(l);
    n->right = move(r);
    return n;
}
P term() {
    P n = primary();
    while (tk[pos].text == "*" || tk[pos].text == "/") {
        Token op = tk[pos++];
        n = join(op, move(n), primary());
    }
    return n;
}
P expression() {
    P n = term();
    while (tk[pos].text == "+" || tk[pos].text == "-") {
        Token op = tk[pos++];
        n = join(op, move(n), term());
    }
    return n;
}
P comparison() {
    P n = expression();
    while (tk[pos].text == "<" || tk[pos].text == ">" || tk[pos].text == "==") {
        Token op = tk[pos++];
        n = join(op, move(n), expression());
    }
    return n;
}

long long eval(const Node* n) {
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

void statement();

void block() {
    expect("{");
    while (tk[pos].text != "}" && tk[pos].type != "END") statement();
    expect("}");
}
void skipBlock() {
    expect("{");
    int depth = 1;
    while (depth > 0) {
        if (tk[pos].type == "END") fail(tk[pos].line, "expected }");
        if (tk[pos].text == "{") depth++;
        if (tk[pos].text == "}") depth--;
        pos++;
    }
}
bool condition() {
    expect("(");
    P c = comparison();
    expect(")");
    return eval(c.get()) != 0;
}

void statement() {
    if (match("print")) {
        P e = comparison();
        expect(";");
        cout << eval(e.get()) << '\n';
        return;
    }
    if (match("if")) {
        if (condition()) {
            block();
            if (match("else")) skipBlock();
        } else {
            skipBlock();
            if (match("else")) block();
        }
        return;
    }
    if (match("while")) {
        size_t start = pos;
        while (condition()) {
            block();
            pos = start;
        }
        skipBlock();
        return;
    }
    bool isNew = match("let");
    Token name = tk[pos];
    if (name.type != "NAME") fail(name.line, "expected a variable name");
    pos++;
    if (!isNew && !vars.count(name.text)) fail(name.line, "use let first for " + name.text);
    expect("=");
    P e = comparison();
    expect(";");
    vars[name.text] = eval(e.get());
}

int main() {
    try {
        tk = lex(R"(
            let x = 0;
            while (x < 3) {
                if (x == 1) { print 100; } else { print x; }
                x = x + 1;
            }
        )");
        while (tk[pos].type != "END") statement();
    } catch (const exception& e) {
        cout << e.what() << '\n';
    }
}