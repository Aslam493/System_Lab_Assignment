# Lab 3: Compiler Frontend

A small compiler frontend that converts a custom input language into an abstract syntax tree (AST), evaluates expressions, and prints the resulting symbol table and tree.

## Highlights

- Lexical analysis with Flex
- Syntax analysis with Bison/Yacc
- AST construction and pretty-printing
- Symbol-table management
- Expression evaluation with valid and invalid test inputs

## Requirements

- `g++` with C++17 support
- GNU Make
- Flex and Bison

## Build and run

```bash
cd src
make
./compiler < test.txt
```

The `Tests/Valid` and `Tests/Invalid` directories contain additional inputs.

## Layout

```text
Lab-3/
├── Readme.md
└── src/
    ├── src/                  # Lexer, parser, AST, evaluator, symbol table
    ├── Tests/Valid/
    ├── Tests/Invalid/
    ├── Demo/
    ├── Makefile
    └── Technical_report.pdf
```

## Author

Aslam Malik · M.Tech CSE, IIT Delhi
