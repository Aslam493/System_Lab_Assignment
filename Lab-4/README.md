# Lab 4: Stack-Based Virtual Machine

A C++ stack-based virtual machine with an assembler that translates assembly programs into bytecode and executes them.

## Highlights

- Assembly-to-bytecode translation
- Stack instructions and arithmetic operations
- Labels and control flow
- Function calls and call-frame handling
- Separate assemble, run, and assemble-and-run modes

## Build and test

```bash
cd src
make
make test
```

Run one assembly program directly:

```bash
./vm.exe exec tests/factorial.asm
```

Other modes are `asm <file.asm>` to create bytecode and `run <file.bc>` to execute it.

## Layout

```text
Lab-4/
├── README.md
└── src/
    ├── assembler/
    ├── vm/
    ├── tests/
    ├── Makefile
    ├── Benchmarks.pdf
    └── Technical_report.pdf
```

## Author

Aslam Malik · M.Tech CSE, IIT Delhi
