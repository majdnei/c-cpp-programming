# Generic Markov Chain Engine: Tweet Generator & Snakes and Ladders (C)

A generic `void*`-based Markov chain implementation in C supporting custom data types through function pointers (`print_func`, `comp_func`, `free_data`, `copy_func`, and `is_last`), demonstrated with both a text tweet generator and a 100-cell Snakes and Ladders random-walk simulator.

## Overview
Generalizes the Markov chain database and sequence generator so different domain models can plug in their own memory management, comparison, formatting, and terminal-state logic without duplicating core chain algorithms.

## Project Structure
* **`markov_chain.h` / `markov_chain.c`**: Generic Markov chain database lookup/insertion, weighted transition frequency updates, sequence sampling (`generate_random_sequence`), and full resource cleanup (`free_database`).
* **`tweets_generator.c`**: Instantiates `MarkovChain` with string callbacks (`char*`) to train on text files and generate tweets up to 20 tokens.
* **`snakes_and_ladders.c`**: Instantiates `MarkovChain` with `Cell` callbacks to model a 100-cell board with 20 snakes/ladders and simulate random walks starting from cell `1`.
* **`linked_list.h` / `linked_list.c`**: Underlying linked list structure storing `MarkovNode` entries.

## Compilation & Usage

### Compile Tweet Generator
```bash
gcc -Wall -Wextra -Werror -std=c99 tweets_generator.c markov_chain.c linked_list.c -o tweets_generator