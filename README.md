# DS-LIB

A C library for studying data structures, algorithms, and basic digital logic in C.

## What is included

This project currently contains:

- Data structures and algorithms:
  - linked list
  - circular linked list
  - doubly linked list
  - stack
  - queue
  - hash set
  - hash map
  - binary search algorithms

- Logic and hardware-style components:
  - NAND, logical gates, bit, DFF, register
  - arithmetic gates and ALU
  - RAM modules: 8-bit, 64-bit, 512-bit, 4K, 16K

- Practice and testing:
  - unit-style test programs under tests/
  - LeetCode-style problem solutions under tests/leetcode_test/

## Project structure

- include/ → header files
- src/ → implementation files
- tests/ → test programs and practice solutions
- Makefile → build system

## Build and run

Build the library and all test binaries:

```bash
make
```

Run the main test program:

```bash
./testprog
```

Run all available tests and LeetCode examples:

```bash
make run
```

Clean generated files:

```bash
make clean
```

## Current status

The project builds successfully with the current Makefile and includes a growing set of data structure, algorithm, and logic-component implementations.

