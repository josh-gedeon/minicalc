# MiniCalc

[![Build and Test](https://github.com/josh-gedeon/minicalc/actions/workflows/ci.yml/badge.svg)](https://github.com/josh-gedeon/minicalc/actions/workflows/ci.yml)
![Language](https://img.shields.io/badge/C-C11-A8B9CC?logo=c)
![Tests](https://img.shields.io/badge/Regression%20Tests-25-brightgreen)
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20macOS-blue)

A lightweight command-line calculator built in C11, featuring an interactive REPL, mathematical algorithms, string processing, defensive input validation, and automated regression testing.

## Features

- Interactive and direct command-line execution
- Basic arithmetic and exponentiation
- Square root and modulo operations
- Multi-integer GCD using the Euclidean algorithm
- Case-sensitive anagram detection
- Numeric input validation and overflow detection
- Error handling and interactive error recovery
- Modular architecture
- Automated regression tests
- Continuous integration for Linux and macOS

## Installation

Requires a C compiler supporting C11 and Make.

```bash
git clone https://github.com/josh-gedeon/minicalc.git
cd minicalc
make
```

## Usage

### Interactive mode

```text
$ ./minicalc
MiniCalc v1.0
Type 'help' for available commands.

> add 5 3
8
> gcd 48 36 24
12
> anagram listen silent
true
> div 10 0
Error: Division by zero.
> exit
Goodbye!
```

### Command-line mode

```bash
./minicalc add 5 3
./minicalc sqrt 144
./minicalc gcd 48 36 24
./minicalc pow 2 10
```

## Supported Commands

| Command | Description | Example |
|---|---|---|
| `add` | Addition | `add 5 3` |
| `sub` | Subtraction | `sub 5 3` |
| `mul` | Multiplication | `mul 5 3` |
| `div` | Division | `div 5 2` |
| `sqrt` | Square root | `sqrt 144` |
| `pow` | Exponentiation | `pow 2 10` |
| `mod` | Integer remainder | `mod 10 3` |
| `gcd` | Greatest common divisor | `gcd 48 36 24` |
| `anagram` | Anagram detection | `anagram listen silent` |
| `help` | Display available commands | `help` |
| `exit` | Exit interactive mode | `exit` |

## Architecture

```text
minicalc/
├── src/
│   ├── main.c
│   ├── calculator.c
│   ├── parser.c
│   └── repl.c
├── include/
│   ├── calculator.h
│   ├── parser.h
│   └── repl.h
├── tests/
│   └── test_minicalc.sh
├── .github/workflows/
│   └── ci.yml
├── Makefile
└── README.md
```

The application separates mathematical operations, input
parsing, command execution, and the interactive interface
into independent modules.

## Testing

```bash
make test
```

The regression suite contains 25 automated tests covering
mathematical operations, algorithms, invalid inputs,
numeric range errors, and edge cases.

GitHub Actions is configured to build and test the project
on Linux and macOS.

## Technologies

- C11
- C Standard Library
- Bash
- Make
- Git
- GitHub Actions

## Author

Joshua Gedeon
