# Lab 5: Memory Management and Garbage Collection

An extension of the stack-based virtual machine that models heap objects, object graphs, reachability, and garbage collection.

## Highlights

- Pair, function, and closure heap objects
- Root-set and reachability analysis
- Garbage collection of unreachable objects
- Heap and operand-stack inspection
- Tests for reachable, unreachable, cyclic, transitive, deep, and stress object graphs

## Build and test

```bash
cd src
make
make test
```

Run an individual program:

```bash
./vm.exe exec tests/Reachable.asm
```

## Layout

```text
Lab-5/
├── README.md
└── src/
    ├── assembler/
    ├── vm/
    ├── tests/
    ├── Makefile
    ├── Technical_report.pdf
    └── README.pdf
```

## Author

Aslam Malik · M.Tech CSE, IIT Delhi
