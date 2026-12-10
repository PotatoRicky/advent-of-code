# Advent of Code

My solutions to [Advent of Code](https://adventofcode.com/), written in C++20.

This repository is organised by year and day, with separate solutions for each part, shared utility functions and automated setup and compilation.

## Repository Structure

```
advent-of-code/
├── common.h
├── template.cpp
├── Makefile
├── setup.ps1
├── .gitignore
├── README.md
└── 2026/
    ├── day01/
    │   ├── part1.cpp
    │   ├── part2.cpp
    │   ├── Makefile
    │   ├── input.txt
    │   └── example.txt
    └── day02/
        └── ...
```

## Prerequisites

- GCC (`g++`) with C++20 support
- GNU Make
- PowerShell
- Git

Verify the compiler and build tools are installed:

```powershell
g++ --version
make --version
```

## Getting Started

### 1. Generate a New Day

From the repository root, run:

```powershell
.\setup.ps1 <year> <day>
```

For example:

```powershell
.\setup.ps1 2026 1
```

The setup script automatically:

- Creates the corresponding year and day directory.
- Generates `part1.cpp` and `part2.cpp` from `template.cpp`.
- Copies the reusable Makefile.
- Creates `input.txt` and `example.txt`.
- Preserves existing files to prevent accidental overwrites.

### 2. Add Puzzle Input

Navigate to the corresponding day directory:

```powershell
cd 2026/day01
```

Copy the puzzle input from Advent of Code into `input.txt`. Example inputs can be stored separately in `example.txt`.

### 3. Compile and Run

Each day contains a Makefile that handles compilation and execution.

| Command | Description |
|---|---|
| `make` | Compile both parts |
| `make run1` | Compile and run Part 1 |
| `make run2` | Compile and run Part 2 |
| `make part1.exe` | Compile Part 1 only |
| `make part2.exe` | Compile Part 2 only |
| `make clean` | Remove compiled executables |

Solutions are automatically recompiled when their source files or the shared header are modified.

## Shared Utilities

The `common.h` header contains commonly used imports, type aliases and reusable utility functions for input parsing and problem solving.

Each solution includes the shared header:

```cpp
#include "../../common.h"
```

Common utility functions can be added to this header and reused across all solutions.

## Solution Template

The `template.cpp` file provides the starting boilerplate for each solution.

```cpp
#include "../../common.h"

int main() {
    ifstream file("input.txt");
    auto lines = read_lines(file);

    // Solution

    return 0;
}
```

Solutions read directly from `input.txt` using file streams. Programs should be executed from their corresponding day directory.

## Compilation

Solutions are compiled using the following compiler flags:

| Flag | Purpose |
|---|---|
| `-std=c++20` | Enable C++20 |
| `-O2` | Enable compiler optimisations |
| `-Wall` | Enable common compiler warnings |
| `-Wextra` | Enable additional compiler warnings |

## Daily Workflow

```powershell
# Generate files from the repository root
.\setup.ps1 2026 1

# Navigate to the day directory
cd 2026/day01

# Compile and run Part 1
make run1

# Compile and run Part 2
make run2
```

## Progress

### 2026

| Day | Part 1 | Part 2 | Solutions |
|---|---|---|---|
| 01 | ⭐ | ⭐ | [Day 01](2026/day01) |
| 02 | ⭐ | ⭐ | [Day 02](2026/day02) |
| 03 | ⭐ | ⭐ | [Day 03](2026/day03) |
| 04 | ⭐ | ⭐ | [Day 04](2026/day04) |
| 05 | ⭐ | ⭐ | [Day 05](2026/day05) |
| 06 | ⭐ | ⭐ | [Day 06](2026/day06) |
| 07 | ⭐ | ⬜ | [Day 07](2026/day07) |
| 08 | ⭐ | ⭐ | [Day 08](2026/day08) |
| 09 | ⭐ | ⬜ | [Day 09](2026/day09) |
| 09 | ⭐ | ⬜ | [Day 10](2026/day10) |

⭐ Completed · ⬜ Incomplete

## Puzzle Inputs

Puzzle inputs, example inputs and compiled executables are excluded from version control through `.gitignore`.

Only original solutions and supporting code are published in this repository.

## Resources

- [Advent of Code](https://adventofcode.com/)
- [C++ Reference](https://en.cppreference.com/)
- [GNU Make Documentation](https://www.gnu.org/software/make/manual/)
