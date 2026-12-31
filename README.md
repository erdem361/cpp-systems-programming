# C/C++ Systems Programming Suite (COMP 205)

A collection of five modular C/C++ systems programming projects developed for **COMP 205 – System Programming** at MEF University (Fall 2026). Each module uses clean header/source separation (`.h` / `.cpp`) and its own `Makefile`, focusing on low-level memory management, pointers, bitwise operations, CLI utilities, and file I/O.

## Modules

### 1. Number Analyzer & Bit Calculator (`project1/`)
- Interactive CLI utility for inspecting 32-bit integers using bitwise operators (`>>`, `&`, `|`, `^`).
- Supports full/trimmed binary display, counting set bits, and setting, clearing, or toggling specific bit positions with safe input validation.

### 2. Command-Line Text Analysis Tool (`project2/`)
- Parses text files (`sample.txt` or user-supplied input) to build a word frequency table and ASCII histogram.
- Implements custom case-insensitive string utilities (`to_lower`, `compareIgnoreCase`, `appendSafe`) and insertion sort by frequency without relying on high-level STL containers.

### 3. Recursion vs. Iterative & Memoization Lab (`project3/`)
- Compares recursive, memoized, and iterative implementations of factorial, Fibonacci (with pointer-tracked call counts), recursive multiplication, fast exponentiation, Euclid's GCD, binary search, in-place string reversal, and Tower of Hanoi.

### 4. Student Records & Grading System (`project4/`)
- Manages course rosters using nested `struct`s (`Date`, `Student`, `Course`), weighted grade calculation (midterms, homeworks, final), letter-grade assignment, and text file persistence (`students.txt`).

### 5. Dynamic Integer Array Library & Prime Sieve (`project5/`)
- Custom `DynArray` library built with manual heap allocation (`malloc` / `realloc` / `free`) and doubling capacity growth tracking.
- Implements traversal, reversal, summation, and linear search using **pointer arithmetic**, bubble sort with **function-pointer comparators** (`int (*cmp)(int, int)`), and pointer-stride experiments.

## How to Build & Run

Each project directory includes its own `Makefile`:

```bash
cd project5
make
./dynarray   # (check the target binary name in each Makefile)
make clean
```

## Tech Stack

- **Language:** C / C++
- **Build System:** GNU Make (`Makefile`)
- **Environment:** Linux / macOS CLI
