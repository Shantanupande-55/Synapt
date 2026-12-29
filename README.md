# Synapt

Synapt is a mini interpreted programming language developed using C++. It is designed to demonstrate the core concepts of how programming languages work, including lexical analysis, parsing, and expression evaluation.

---

## Features

- Variable declaration using `let`
- Arithmetic operations: `+`, `-`, `*`, `/`
- Parentheses and operator precedence
- Comparison operators: `<`, `>`, `==`
- Conditional statements: `if` and `else`
- Looping using `while`
- Console output using `print`
- Error reporting with line numbers

---

## Example Program

```
let x = 0;

while (x < 3) {
    if (x == 1) {
        print 100;
    } else {
        print x;
    }

    x = x + 1;
}
```

### Output

```
0
100
2
```

---

## Workflow

Synapt follows a basic interpreter workflow:

1. **Lexical Analysis:** Converts source code into tokens.
2. **Parsing:** Builds expression trees while following operator precedence.
3. **Evaluation:** Evaluates expression trees to produce results.
4. **Variable Storage:** Uses an `unordered_map` to store and manage variables.

For example, consider this statement:

```
let x = 2 + 3 * 4;
```

- The source code is first split into tokens such as `let`, `x`, `=`, `2`, `+`, `3`, `*`, `4` and `;`.
- The expression `2 + 3 * 4` is then turned into a tree. Since `*` has higher precedence than `+`, `3 * 4` is grouped first.
- Evaluating the tree gives `14`.
- The result is stored under the name `x`, so later statements can use it.

---

## Requirements

- C++ compiler (g++)
- C++ compatible development environment

Developed and tested using g++ 16.2.0 on Windows.

---

## Setup

Compile the source code:

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o synapt
```

Run an example on Windows:

```powershell
.\synapt examples/loop.syn
```

Run the tests:

```powershell
g++ -std=c++17 -Iinclude src/lexer.cpp src/parser.cpp src/interpreter.cpp tests/test.cpp -o test
.\test
```

---

## Project Structure

- `include/` - header files
- `src/` - lexer, parser, interpreter and main
- `examples/` - sample Synapt programs
- `tests/` - checks for expected output

---

## Current Limitations

- No decimal numbers or string support.
- No user-defined functions.
- Negative numbers must be expressed using subtraction (for example, `0 - 5`).
- Does not support `!=`, `<=`, or `>=`.
- No `else if` support.
- Variables currently use global scope.

---

## Future Improvements

- Support for user-defined functions.
- Add string and decimal number support.
- Add more comparison operators.
- Implement `else if` statements.

---

## Purpose

Synapt is a learning-focused project built to explore the internal working of programming languages and gain practical experience with C++, interpreters, parsing, and evaluation.
