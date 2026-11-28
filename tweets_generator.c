/**
 * @file tweets_generator.c
 * @brief Tweet generator CLI using the generic `MarkovChain` with string callbacks.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "markov_chain.h"
#include "linked_list.h"

#define MAX_LINE_LENGTH 1000
#define DELIMITERS " \n\t\r"
#define MAX_TWEET_LENGTH 20
#define NO_LIMIT -1
#define DECIMAL_BASE 10

#define FILE_PATH_ERROR "Error: The file provided is invalid\n"
#define NUM_ARGS_ERROR "Usage: The program receives 3 or 4 arguments only.\n"

/**
 * @brief Determines whether a string token ends with a period (`'.'`).
 *
 * @param data Pointer to a null-terminated `char*` string.
 * @return bool True if non-empty and last character is `'.'`, false otherwise.
 */
bool is_last_string(void* data) {
    char* str = (char*)data;
    size_t len = strlen(str);
    return (len > 0 && str[len - 1] == '.');
}

/**
 * @brief Prints a word token with a trailing space unless it terminates a sentence.
 *
 * @param data Pointer to a null-terminated `char*` string.
 */
void print_string(void* data) {
    if (is_last_string(data)) {
        printf("%s", (char*)data);
    } else {
        printf("%s ", (char*)data);
    }
}

/**
 * @brief Compares two string payloads lexicographically via `strcmp`.
 *
 * @param data1 Pointer to the first `char*` string.
 * @param data2 Pointer to the second `char*` string.
 * @return int Result of `strcmp`.
 */
int compare_strings(void* data1, void* data2) {
    return strcmp((char*)data1, (char*)data2);
}

/**
 * @brief Frees a dynamically allocated string payload.
 *
 * @param data Pointer to a `char*` string to free.
 */
void free_string(void* data) {
    free((char*)data);
}

/**
 * @brief Allocates and duplicates a string payload on the heap.
 *
 * @param data Pointer to source `char*` string.
 * @return void* Pointer to copied string, or NULL on allocation failure.
 */
void* copy_string(void* data) {
    char* str = (char*)data;
    char* copy = malloc(strlen(str) + 1);
    if (copy == NULL) {
        return NULL;
    }
    strcpy(copy, str);
    return copy;
}

/**
 * @brief Allocates and initializes a generic MarkovChain configured for string tokens.
 *
 * @return MarkovChain* Initialized MarkovChain pointer, or NULL on allocation failure.
 */
MarkovChain* init_markov_chain_tweets() {
    MarkovChain *chain = malloc(sizeof(MarkovChain));
    if (!chain) return NULL;
    
    chain->database = malloc(sizeof(LinkedList));
    if (!chain->database) {
        free(chain);
        return NULL;
    }
    
    chain->database->first = NULL;
    chain->database->last = NULL;
    chain->database->size = 0;
    
    chain->print_func = print_string;
    chain->comp_func = compare_strings;
    chain->free_data = free_string;
    chain->copy_func = copy_string;
    chain->is_last = is_last_string;
    
    return chain;
}

/**
 * @brief Reads words from `fp` and populates `markov_chain` with transition frequencies.
 *
 * @param fp Open input text stream.
 * @param words_to_read Maximum number of tokens to read, or `NO_LIMIT` for all tokens.
 * @param markov_chain Generic MarkovChain to populate.
 * @return int 0 on success, or 1 on invalid input or memory allocation error.
 */
int fill_database(FILE *fp, int words_to_read, MarkovChain *markov_chain) {
    if (!fp || !markov_chain) return 1;

    char line[MAX_LINE_LENGTH];
    int word_count = 0;
    Node *prev_node = NULL;

    while (fgets(line, sizeof(line), fp) &&
           (words_to_read == NO_LIMIT || word_count < words_to_read)) {

        char *word = strtok(line, DELIMITERS);

        while (word && (words_to_read == NO_LIMIT || word_count < words_to_read)) {
            Node *current_node = add_to_database(markov_chain, word);
            if (!current_node) return 1;

            if (prev_node) {
                MarkovNode *prev_markov = (MarkovNode*)prev_node->data;
                MarkovNode *curr_markov = (MarkovNode*)current_node->data;

                if (!markov_chain->is_last(prev_markov->data)) {
                    if (add_node_to_frequency_list(prev_markov, curr_markov) != 0) {
                        return 1;
                    }
                }
            }

            prev_node = current_node;
            word = strtok(NULL, DELIMITERS);
            word_count++;
        }
    }
    return 0;
}

/**
 * @brief Parses CLI arguments (`<seed> <num_tweets> <file_path> [words_to_read]`).
 *
 * @param argc Argument count (must be 4 or 5).
 * @param argv Argument vector.
 * @param seed Output parameter for unsigned seed.
 * @param num_tweets Output parameter for tweet count (must be > 0).
 * @param words Output parameter for optional word limit (`NO_LIMIT` if omitted, else > 0).
 * @return bool True if arguments are valid, false otherwise.
 */
bool parse_args_tweets(int argc, char *argv[], unsigned int *seed, int *num_tweets, int *words) {
    char *endptr;
    if (argc != 4 && argc != 5) return false;
    
    *seed = (unsigned int)strtoul(argv[1], &endptr, DECIMAL_BASE);
    if (*endptr != '\0' || errno == ERANGE) return false;

    *num_tweets = (int)strtol(argv[2], &endptr, DECIMAL_BASE);
    if (*endptr != '\0' || *num_tweets <= 0 || errno == ERANGE) return false;

    *words = NO_LIMIT;
    if (argc == 5) {
        *words = (int)strtol(argv[4], &endptr, DECIMAL_BASE);
        if (*endptr != '\0' || *words <= 0 || errno == ERANGE) return false;
    }
    return true;
}

/**
 * @brief Entry point that trains a string Markov chain from a corpus file and prints tweets.
 *
 * @param argc Command-line argument count.
 * @param argv Command-line argument vector.
 * @return int `EXIT_SUCCESS` on completion, or `EXIT_FAILURE` on argument, file, or memory errors.
 */
int main(int argc, char *argv[]) {
    unsigned int seed;
    int num_tweets, words_to_read;
    
    if (!parse_args_tweets(argc, argv, &seed, &num_tweets, &words_to_read)) {
        printf("%s", NUM_ARGS_ERROR);
        return EXIT_FAILURE;
    }
    
    srand(seed);
    char *file_path = argv[3];

    FILE *fp = fopen(file_path, "r");
    if (!fp) {
        printf("%s", FILE_PATH_ERROR);
        return EXIT_FAILURE;
    }

    MarkovChain *markov_chain = init_markov_chain_tweets();
    if (!markov_chain) {
        fclose(fp);
        printf("%s", ALLOCATION_ERROR_MESSAGE);
        return EXIT_FAILURE;
    }

    if (fill_database(fp, words_to_read, markov_chain) != 0) {
        free_database(&markov_chain);
        fclose(fp);
        printf("%s", ALLOCATION_ERROR_MESSAGE);
        return EXIT_FAILURE;
    }

    fclose(fp);

    for (int i = 0; i < num_tweets; i++) {
        printf("Tweet %d: ", i + 1);
        generate_random_sequence(markov_chain, NULL, MAX_TWEET_LENGTH);
        printf("\n");
    }

    free_database(&markov_chain);
    return EXIT_SUCCESS;
}