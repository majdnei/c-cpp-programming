/**
 * @file markov_chain.h
 * @brief Data structures and function declarations for a word-level Markov chain generator.
 */

#ifndef _MARKOV_CHAIN_H_
#define _MARKOV_CHAIN_H_

#include "linked_list.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ALLOCATION_ERROR_MESSAGE "Allocation failure: Failed to allocate new memory\n"

/**
 * @brief Container holding the linked list of unique MarkovNode entries.
 */
typedef struct MarkovChain {
    LinkedList *database;
} MarkovChain;

/**
 * @brief Weighted transition entry recording a successor node and its observed count.
 */
typedef struct MarkovNodeFrequency {
    struct MarkovNode *markov_node;
    int frequency;
} MarkovNodeFrequency;

/**
 * @brief Represents a unique word token and its outgoing transition frequency list.
 */
typedef struct MarkovNode {
    char *data;
    MarkovNodeFrequency *frequency_list;
    int size;
    int frequencies_sum;
} MarkovNode;

/**
 * @brief Searches the Markov chain database for a list node matching `data_ptr`.
 *
 * @param markov_chain Pointer to the initialized MarkovChain instance.
 * @param data_ptr Null-terminated word string to look up.
 * @return Node* Pointer to the matching linked-list Node, or NULL if not found or invalid input.
 */
Node* get_node_from_database(MarkovChain *markov_chain, char *data_ptr);

/**
 * @brief Retrieves an existing database entry for `data_ptr` or allocates and appends a new one.
 *
 * @param markov_chain Pointer to the target MarkovChain instance.
 * @param data_ptr Null-terminated word string to insert if absent.
 * @return Node* Pointer to the existing or newly appended linked-list Node, or NULL on failure.
 */
Node* add_to_database(MarkovChain *markov_chain, char *data_ptr);

/**
 * @brief Records or increments a directed transition from `first_node` to `second_node`.
 *
 * @param first_node Preceding MarkovNode whose frequency list is updated.
 * @param second_node Successor MarkovNode observed after `first_node`.
 * @return int 0 on success, 1 on invalid arguments or reallocation failure.
 */
int add_node_to_frequency_list(MarkovNode *first_node, MarkovNode *second_node);

/**
 * @brief Releases all dynamically allocated nodes, word buffers, frequency lists, and chain memory.
 *
 * @param ptr_chain Address of the MarkovChain pointer to free and reset to NULL.
 */
void free_database(MarkovChain **ptr_chain);

/**
 * @brief Selects a starting MarkovNode that does not end with a period ('.').
 *
 * @param markov_chain Pointer to the populated MarkovChain instance.
 * @return MarkovNode* Selected starting node, or NULL if unavailable within attempt limit.
 */
MarkovNode* get_first_random_node(MarkovChain *markov_chain);

/**
 * @brief Picks the next MarkovNode using weighted random sampling over `frequency_list`.
 *
 * @param cur_markov_node Current MarkovNode supplying candidate transitions.
 * @return MarkovNode* Next sampled MarkovNode, or NULL if no outgoing transitions exist.
 */
MarkovNode* get_next_random_node(MarkovNode *cur_markov_node);

/**
 * @brief Prints a generated tweet starting from `first_node` up to `max_length` words or a period.
 *
 * @param first_node Initial MarkovNode for generation.
 * @param max_length Maximum number of tokens to output in the generated tweet.
 */
void generate_tweet(MarkovNode *first_node, int max_length);

/**
 * @brief Generates a uniformly distributed pseudo-random integer in `[0, max_number)`.
 *
 * @param max_number Upper bound (exclusive) for modulo sampling.
 * @return int Pseudo-random integer in `[0, max_number)`.
 */
int get_random_number(int max_number);

#endif