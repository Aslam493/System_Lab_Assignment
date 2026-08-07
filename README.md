# System Concepts Laboratory Assignments

A portfolio of six C/C++ systems-programming labs completed for the System Concepts course at IIT Delhi. The projects progress from process control and debugging to compiler construction, virtual-machine execution, garbage collection, and integrated runtime tooling.

## Skills demonstrated

- Linux process management, `fork`, `exec`, signals, pipes, and I/O redirection
- `ptrace`-based debugging and breakpoint management
- Lexical analysis, parsing, AST construction, and evaluation with Flex/Bison
- Bytecode assembly, stack-based virtual machines, and call frames
- Heap-object reachability and garbage collection
- C++ build automation with GNU Make

## Labs

| Lab | Project | What it demonstrates | Build and run |
| --- | --- | --- | --- |
| [Lab 1](Lab-1/src/README.md) | Mini UNIX Shell | Command execution, redirection, pipelines, background jobs, and signals | `cd Lab-1/src && make && ./myshell` |
| [Lab 2](Lab-2/Readme.md) | Mini Debugger | `ptrace`, registers, single stepping, and breakpoints | `cd Lab-2/src && make && ./main ./test` |
| [Lab 3](Lab-3/Readme.md) | Compiler Frontend | Flex/Bison, AST construction, symbol tables, and evaluation | `cd Lab-3/src && make && ./compiler < test.txt` |
| [Lab 4](Lab-4/README.md) | Stack-Based VM | Assembly parsing, bytecode execution, stack frames, and calls | `cd Lab-4/src && make test` |
| [Lab 5](Lab-5/README.md) | Memory Management & GC | Object graphs, reachability, and garbage collection | `cd Lab-5/src && make test` |
| [Lab 6](Lab-6/README.md) | Integrated Runtime Framework | Shell, compiler pipeline, VM, debugging, and heap accounting | `cd Lab-6/src && make && ./lab6` |

## Requirements

- Linux or another POSIX-like environment
- `g++`, GNU Make, Flex, and Bison
- Lab 2 requires Linux `ptrace` support

Each lab includes source code, a Makefile, sample inputs or tests, and—where applicable—technical documentation.

## Repository hygiene

Generated binaries, object files, bytecode, and editor files are excluded through `.gitignore`. Build an individual lab from its own `src` directory using the command shown above.

## Author

Aslam Malik · M.Tech CSE · IIT Delhi
