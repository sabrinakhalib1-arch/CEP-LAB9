# CEP-LAB9

## Project Overview
This is an embedded systems / C project (CEP Lab 9), running on Linux.

## Files
- `bill_splitter.c` — Main program: splits a bill evenly among named people
- `Makefile` — Build script

## Build & Run
```bash
make              # compile
./bill_splitter   # run
make clean        # remove binary
```

## Features
- Enter a total bill amount (rent, groceries, etc.)
- Enter number of people and their names
- Outputs exactly what each person owes (equal split, 2 decimal places)

## Notes
- Written in C (C11 standard), compiles with gcc
- No external dependencies
- Compatible with any Linux system / matrix environment
