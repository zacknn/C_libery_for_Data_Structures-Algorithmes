# C Data Structures and Virtual Computer Components

This is a C learning project. It contains implementations of common data
structures and algorithms, as well as digital logic components for building a
simple virtual computer.

The virtual-computer part is a work in progress. It currently includes
components such as logic gates, registers, RAM, an ALU, and a 16-bit program
counter. It is not yet a complete computer emulator: the project does not
currently provide a CPU that fetches and executes machine instructions.

## What is included

### Data structures and algorithms

- Singly linked, doubly linked, and circular linked lists
- Stack and queue
- Hash set and hash map
- Binary search
- A few LeetCode-style exercises

### Virtual-computer building blocks

- NAND gate and other logic gates
- Bits, D flip-flops, and 16-bit registers
- Arithmetic gates and an ALU
- RAM modules with 8, 64, 512, 4K, and 16K 16-bit words
- A 16-bit program counter

The program counter can hold its current value, increment it, load a new
address, or reset to zero. When more than one control signal is active, the
priority is **reset**, then **load**, then **increment**, then **hold**.

There are also two `.asm` example files in `assembly/`. The Makefile does not
assemble or run these files.

## Project layout

- `include/` — public header files
- `src/` — library implementations
- `src/logic/` — virtual-computer logic components
- `tests/` — test programs for the library and logic components
- `tests/leetcode_test/` — individual algorithm exercise programs
- `assembly/` — assembly-language examples
- `Makefile` — build and test commands

## Requirements

- GCC
- GNU Make

## Build and run

Build the static library and all test programs:

```sh
make
```

Run the test programs and LeetCode examples:

```sh
make run
```

Build only the test programs:

```sh
make test
```

Build only the LeetCode examples:

```sh
make leetcode
```

Run one test program directly, for example:

```sh
./pc_test
```

Remove generated object files, the library, and test executables:

```sh
make clean
```

## Current status

The data-structure and logic-component implementations are accompanied by
test programs. The virtual computer is still being developed; the current
focus is on implementing and testing its individual building blocks.
