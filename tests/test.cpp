#include <iostream>
#include <sstream>
#include "interpreter.h"
using namespace std;

int failed = 0;

void check(const string& source, const string& expected) {
    ostringstream out;
    try {
        Interpreter(source, out).run();
    } catch (const exception& e) {
        out << e.what() << '\n';
    }
    if (out.str() != expected) {
        cout << "FAIL: " << source << "\n got: " << out.str();
        failed++;
    }
}

int main() {
    check("print 2 + 3 * 4;", "14\n");
    check("print (2 + 3) * 4;", "20\n");
    check("let x = 5; x = x - 1; print x;", "4\n");
    check("if (1 > 2) { print 1; } else { print 2; }", "2\n");
    check("let i = 0; while (i < 3) { print i; i = i + 1; }", "0\n1\n2\n");
    check("print y;", "Line 1: unknown variable y\n");
    check("let a = 1;\nprint a / 0;", "Line 2: cannot divide by zero\n");
    cout << (failed ? "Some tests failed\n" : "All tests passed\n");
    return failed ? 1 : 0;
}
