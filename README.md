Synapt

Synapt is a mini interpreted programming language developed using C++. It is designed to demonstrate the core concepts of how programming languages work, including lexical analysis, parsing, and expression evaluation.

Features

- Variable declaration using "let"
- Arithmetic operations: "+", "-", "*", "/"
- Parentheses and operator precedence
- Comparison operators: "<", ">", "=="
- Conditional statements: "if" and "else"
- Looping using "while"
- Console output using "print"
- Error reporting with line numbers

Example Program

let x = 0;

while (x < 3) {
    if (x == 1) {
        print 100;
    } else {
        print x;
    }

    x = x + 1;
}

Output

0
100
2

How It Works

Synapt follows a basic interpreter workflow:

1. Lexical Analysis: Converts source code into tokens.
2. Parsing: Builds expression trees while following operator precedence.
3. Evaluation: Evaluates expression trees to produce results.
4. Variable Storage: Uses an "unordered_map" to store and manage variables.

Requirements

- C++ compiler (g++)
- C++ compatible development environment

Developed and tested using g++ 16.2.0 on Windows.

How to Run

Compile the source code:

g++ main.cpp -o mini

Run the executable on Windows:

.\mini

Currently, programs are executed by modifying the code inside the "main()" function.

Current Limitations

- No decimal numbers or string support.
- No user-defined functions.
- Negative numbers must be expressed using subtraction (for example, "0 - 5").
- Does not support "!=", "<=", or ">=".
- No "else if" support.
- Variables currently use global scope.

Future Improvements

- Support for user-defined functions.
- Execute programs from external source files.
- Add string and decimal number support.
- Add more comparison operators.
- Implement "else if" statements.

Project Purpose

Synapt is a learning-focused project built to explore the internal working of programming languages and gain practical experience with C++, interpreters, parsing, and evaluation.

