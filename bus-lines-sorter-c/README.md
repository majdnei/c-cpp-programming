# Bus Lines Sorter & Test Suite (C)

A C implementation for sorting bus lines and validating sorting logic through dedicated unit tests.

## Overview
Provides sorting routines for bus line records along with automated test cases to verify correctness across different ordering criteria and edge cases.

## Project Structure
* **`main.c`**: Entry point and command-line/program flow handling bus lines processing.
* **`sort_bus_lines.h` / `sort_bus_lines.c`**: Data structures and sorting functions for bus lines.
* **`test_bus_lines.h` / `test_bus_lines.c`**: Unit tests verifying sorting behavior and edge cases.

## Compilation & Usage

### Compile
```bash
gcc -Wall -Wextra -Werror -std=c99 main.c sort_bus_lines.c test_bus_lines.c -o bus_lines_sorter