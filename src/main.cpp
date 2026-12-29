#include <fstream>
#include <iostream>
#include <sstream>
#include "interpreter.h"
using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cout << "Usage: synapt <file.syn>\n";
        return 1;
    }
    ifstream file(argv[1]);
    if (!file) {
        cout << "Cannot open " << argv[1] << '\n';
        return 1;
    }
    stringstream source;
    source << file.rdbuf();
    try {
        Interpreter(source.str(), cout).run();
    } catch (const exception& e) {
        cout << e.what() << '\n';
        return 1;
    }
}
