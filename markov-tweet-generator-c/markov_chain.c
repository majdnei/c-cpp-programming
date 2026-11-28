/**
 * @file markov_chain.c
 * @brief Implementation of Markov chain database management, transition tracking, and text generation.
 */

#include "markov_chain.h"
#include <stdlib.h>
#include <string.h>

#define MAX_ATTEMPTS 100

/**
 * @brief Linearly scans `markov_chain->database` for a node storing `data_ptr`.
 *
 * @param markov_chain Pointer to the MarkovChain whose linked list is searched.
 * @param data_ptr Target word string to compare against stored MarkovNode data.
 * @return Node* Matching linked-list Node if found, or NULL otherwise.
 */
Node* get_node_from_database(MarkovChain *markov_chain, char *data_ptr) {
    if (markov_chain == NULL || data_ptr == NULL) {
        return NULL;
    }
    Node *current = markov_chain->database->first;
    while (current != NULL) {
        MarkovNode *markov_node = (MarkovNode*)current->data;
        if (strcmp(data_ptr, markov_node->data) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

/**
 * @brief Finds an existing word node or allocates a new MarkovNode and appends it to the database.
 *
 * Copies `data_ptr` into a heap buffer, initializes transition tracking fields to zero/NULL,
 * and appends the node via `add`.
 *
 * @param markov_chain Target MarkovChain instance.
 * @param data_ptr Word string to locate or insert.
 * @return Node* Pointer to the existing or newly added tail node, or NULL on allocation error.
 */
Node* add_to_database(MarkovChain *markov_chain, char *data_ptr) {
    Node *existing_node = get_node_from_database(markov_chain, data_ptr);
    if (existing_node != NULL) {
        return existing_node;
    }

    MarkovNode* new_markov_node = (MarkovNode*)malloc(sizeof(MarkovNode));
    if (new_markov_node == NULL) {
        return NULL;
    }

    new_markov_node->data = malloc(strlen(data_ptr) + 1);
    if (new_markov_node->data == NULL) {
        free(new_markov_node);
        return NULL;
    }
    strcpy(new_markov_node->data, data_ptr);
    new_markov_node->frequency_list = NULL;
    new_markov_node->size = 0;
    new_markov_node->frequencies_sum = 0;

    int add_result = add(markov_chain->database, new_markov_node);
    if (add_result != 0) {
        free(new_markov_node->data);
        free(new_markov_node);
        return NULL;
    }

    return markov_chain->database->last;
}

/**
 * @brief Increments an existing transition count or appends `second_node` to `first_node`'s list.
 *
 * Updates both the matching `MarkovNodeFrequency` entry (or new entry with frequency 1)
 * and `first_node->frequencies_sum`.
 *
 * @param first_node Source MarkovNode whose outgoing transitions are updated.
 * @param second_node Destination MarkovNode following `first_node`.
 * @return int 0 on success, or 1 if either node is NULL or `realloc` fails.
 */
int add_node_to_frequency_list(MarkovNode *first_node, MarkovNode *second_node) {
    if (first_node == NULL || second_node == NULL) {
        return 1;
    }

    for (int i = 0; i < first_node->size; i++) {
        if (first_node->frequency_list[i].markov_node == second_node) {
            first_node->frequency_list[i].frequency++;
            first_node->frequencies_sum++;
            return 0;
        }
    }

    int new_size = first_node->size + 1;
    MarkovNodeFrequency *new_list = realloc(first_node->frequency_list,
                                          new_size * sizeof(MarkovNodeFrequency));
    if (new_list == NULL) {
        return 1;
    }

    first_node->frequency_list = new_list;
    first_node->frequency_list[first_node->size].markov_node = second_node;
    first_node->frequency_list[first_node->size].frequency = 1;
    first_node->size = new_size;
    first_node->frequencies_sum++;

    return 0;
}

/**
 * @brief Frees all memory owned by the MarkovChain and sets the caller's pointer to NULL.
 *
 * Iterates through all linked-list nodes, freeing each `MarkovNode`'s word buffer,
 * frequency array, `MarkovNode` struct, and list `Node`, then frees `database` and `chain`.
 *
 * @param ptr_chain Pointer to the MarkovChain pointer to clean up.
 */
void free_database(MarkovChain **ptr_chain) {
    if (ptr_chain == NULL || *ptr_chain == NULL) {
        return;
    }

    MarkovChain *chain = *ptr_chain;
    Node *current = chain->database->first;

    while (current != NULL) {
        Node *next = current->next;
        MarkovNode *markov_node = (MarkovNode*)current->data;

        if (markov_node->data != NULL) {
            free(markov_node->data);
        }
        if (markov_node->frequency_list != NULL) {
            free(markov_node->frequency_list);
        }
        free(markov_node);
        free(current);

        current = next;
    }

    free(chain->database);
    free(chain);
    *ptr_chain = NULL;
}

/**
 * @brief Returns a pseudo-random integer in `[0, max_number)` using `rand() % max_number`.
 *
 * @param max_number Positive upper bound for the modulo range.
 * @return int Generated value in `[0, max_number)`.
 */
int get_random_number(int max_number) {
    return rand() % max_number;
}

/**
 * @brief Randomly picks a valid starting MarkovNode whose text does not end with `'.'`.
 *
 * Retries up to `MAX_ATTEMPTS` times when a sampled node terminates a sentence.
 *
 * @param markov_chain Populated MarkovChain instance.
 * @return MarkovNode* Candidate starting node, or NULL if database is empty or no valid node found.
 */
MarkovNode* get_first_random_node(MarkovChain *markov_chain) {
    if (markov_chain == NULL || markov_chain->database == NULL || markov_chain->database->first == NULL) {
        return NULL;
    }

    int list_size = markov_chain->database->size;
    if (list_size == 0) {
        return NULL;
    }

    MarkovNode *random_node = NULL;
    int attempts = 0;

    while (random_node == NULL && attempts < MAX_ATTEMPTS) {
        int random_index = get_random_number(list_size);
        Node *current = markov_chain->database->first;

        for (int i = 0; i < random_index && current != NULL; i++) {
            current = current->next;
        }

        if (current != NULL) {
            random_node = (MarkovNode*)current->data;

            int len = strlen(random_node->data);
            if (len > 0 && random_node->data[len - 1] == '.') {
                random_node = NULL;
                attempts++;
            }
        }
    }

    return random_node;
}

/**
 * @brief Selects the next MarkovNode proportionally to transition frequencies.
 *
 * Sums frequencies across `cur_markov_node->frequency_list`, draws a random offset,
 * and returns the node where cumulative frequency exceeds the drawn value.
 *
 * @param cur_markov_node Current MarkovNode in the chain.
 * @return MarkovNode* Next MarkovNode, or NULL if `cur_markov_node` has no transitions.
 */
MarkovNode* get_next_random_node(MarkovNode *cur_markov_node) {
    if (cur_markov_node == NULL || cur_markov_node->size == 0) {
        return NULL;
    }

    int total_frequency = 0;
    for (int i = 0; i < cur_markov_node->size; i++) {
        total_frequency += cur_markov_node->frequency_list[i].frequency;
    }

    if (total_frequency == 0) {
        return NULL;
    }

    int random_num = get_random_number(total_frequency);
    int cumulative = 0;

    for (int i = 0; i < cur_markov_node->size; i++) {
        cumulative += cur_markov_node->frequency_list[i].frequency;
        if (random_num < cumulative) {
            return cur_markov_node->frequency_list[i].markov_node;
        }
    }

    return NULL;
}

/**
 * @brief Generates and prints a tweet starting from `first_node`.
 *
 * Stops early if `max_length` is reached, a word ends with `'.'`, or no next node exists.
 *
 * @param first_node Starting MarkovNode for the tweet.
 * @param max_length Maximum number of words to print.
 */
void generate_tweet(MarkovNode *first_node, int max_length) {
    if (first_node == NULL || max_length <= 0) {
        return;
    }

    MarkovNode *current = first_node;
    int count = 1;

    printf("%s", current->data);

    while (count < max_length && current != NULL) {
        char *data = current->data;
        int len = strlen(data);
        if (len > 0 && data[len - 1] == '.') {
            break;
        }

        MarkovNode *next = get_next_random_node(current);
        if (next == NULL) {
            break;
        }

        printf(" %s", next->data);
        count++;
        current = next;
    }
    printf("\n");
}