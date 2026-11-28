# Caesar Cipher & Unit Testing Suite (C)

A command-line implementation of the Caesar Cipher encryption and decryption algorithm in C, complete with CLI validation and unit tests.

## Overview
Implements modular cyclic shifting over printable ASCII alphabetical characters (`a-z`, `A-Z`) while preserving non-alphabetic characters, handling positive and negative shift keys (`k`), and processing text files line by line.

## Files
* `cipher.h` / `cipher.c`: Core encryption (`cipher`) and decryption (`decipher`) routines.
* `main.c`: Command-line argument parsing, validation, and file stream handling.
* `tests.h` / `tests.c`: Unit tests covering cyclic shifts, negative offsets, special characters, and test runner mode.

## Build and Run
Compile with `gcc`:
```bash
gcc -Wall -Wextra -Werror -std=c99 main.c cipher.c tests.c -o caesar_cipher