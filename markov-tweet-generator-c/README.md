# Markov Chain Tweet Generator (C)

A C implementation of a word-level Markov chain model that builds transition frequency tables from text corpora and generates synthetic tweets via weighted random sampling.

## Overview
Reads words from an input text file, stores unique tokens inside a linked-list-backed database, tracks weighted successor frequencies (excluding transitions after sentence-ending periods `.`), and generates tweets up to a configurable word limit. Supports optional corpus word limits and an optional starting seed word.

## Project Structure
* **`markov_chain.h` / `markov_chain.c`**: Core Markov chain structures (`MarkovChain`, `MarkovNode`, `MarkovNodeFrequency`), database insertion/lookup, frequency-list updates, weighted random sampling, tweet generation, and full heap cleanup.
* **`tweets_generator.c`**: CLI entry point handling argument validation, corpus parsing (`fill_database`), chain initialization, and tweet generation loop.
* **`linked_list.h` / `linked_list.c`**: Underlying singly linked list data structure used to store `MarkovNode` entries.

## Compilation & Usage

### Compile
Compile with `gcc` and your `linked_list.c` implementation:
```bash
gcc -Wall -Wextra -Werror -std=c99 tweets_generator.c markov_chain.c linked_list.c -o tweets_generator