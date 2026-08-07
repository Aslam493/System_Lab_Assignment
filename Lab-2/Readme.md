# Lab 2: Mini Debugger

A Linux debugger written in C++ that launches a target under `ptrace` and provides an interactive command loop for inspecting execution.

## Features

- Launches a target process under debugger control
- Address and source-line breakpoints
- Single-step and continue execution
- Register inspection and breakpoint listing
- Runtime memory read/write helpers

## Requirements

- Linux with `ptrace` support
- `g++` and GNU Make

## Build and run

```bash
cd src
make
./main ./test
```

`make` builds the debugger as `main` and an included non-PIE sample target as `test`.

## Debugger commands

| Command | Description |
| --- | --- |
| `b_addr <hex-address>` | Set a breakpoint at an address. |
| `b_line <line>` | Set a breakpoint for a source line. |
| `rb <hex-address>` | Remove a breakpoint. |
| `c` | Continue execution. |
| `s` | Execute one instruction. |
| `regs` | Display CPU registers. |
| `l` | List breakpoints. |
| `h` / `q` | Show help / quit. |

## Layout

```text
Lab-2/
├── Readme.md
└── src/
    ├── main.cpp
    ├── Makefile
    ├── Tests/                 # Sample target programs
    ├── Demo/                  # Execution screenshots
    ├── Technical_report.pdf
    └── User_documentation.pdf
```

## Author

Aslam Malik · M.Tech CSE, IIT Delhi
