/**
 * @file tweets_generator.c
 * @brief CLI program that trains a Markov chain from a text file and generates tweets.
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
#define BASE 10

#define MIN_ARGS 4
#define ARGS_WITH_WORDS 5
#define MAX_ARGS 6

#define FILE_PATH_ERROR "Error: The file provided is invalid\n"
#define NUM_ARGS_ERROR "Usage: The program receives 3 or 4 arguments only.\n"

/**
 * @brief Parses and validates CLI arguments for seed, tweet count, input path, word limit, and optional seed word.
 *
 * @param argc Argument count passed to `main`.
 * @param argv Argument vector passed to `main`.
 * @param seed Output parameter for the unsigned random seed.
 * @param tweets Output parameter for the number of tweets to generate (must be > 0).
 * @param path Output parameter receiving the input corpus file path.
 * @param words Output parameter for max words to read (`NO_LIMIT` if omitted, else > 0).
 * @param seed_word Output parameter receiving an optional starting word if 5 arguments are given.
 * @return int `EXIT_SUCCESS` on valid arguments, or `EXIT_FAILURE` on invalid count or values.
 */
static int parse_args(int argc, char *argv[], unsigned int *seed, int *tweets,
                      char **path, int *words, char **seed_word) {
    if (argc < MIN_ARGS || argc > MAX_ARGS) {
        return EXIT_FAILURE;
    }

    char *endptr;
    *seed = strtoul(argv[1], &endptr, BASE);
    if (*endptr != '\0' || errno == ERANGE) {
        return EXIT_FAILURE;
    }

    *tweets = strtol(argv[2], &endptr, BASE);
    if (*endptr != '\0' || *tweets <= 0 || errno == ERANGE) {
        return EXIT_FAILURE;
    }

    *path = argv[3];
    *words = NO_LIMIT;
    *seed_word = NULL;

    if (argc >= ARGS_WITH_WORDS) {
        *words = strtol(argv[4], &endptr, BASE);
        if (*endptr != '\0' || *words <= 0 || errno == ERANGE) {
            return EXIT_FAILURE;
        }
    }
    if (argc == MAX_ARGS) {
        *seed_word = argv[5];
    }

    return EXIT_SUCCESS;
}

/**
 * @brief Allocates and initializes an empty MarkovChain and its underlying LinkedList database.
 *
 * @return MarkovChain* Initialized MarkovChain pointer, or NULL if memory allocation fails.
 */
static MarkovChain* init_chain() {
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
    return chain;
}

/**
 * @brief Populates `markov_chain` with tokens and bigrams read from `fp`.
 *
 * Tokenizes lines by whitespace delimiters up to `words_to_read` (unless `NO_LIMIT`),
 * adds each token to the database, and records transitions from the previous token
 * unless the previous token ends with `'.'`.
 *
 * @param fp Open input file stream containing source text.
 * @param words_to_read Maximum number of tokens to process, or `NO_LIMIT` for all tokens.
 * @param markov_chain Target MarkovChain to populate.
 * @return int 0 on success, or 1 on invalid input or memory allocation failure.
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
                MarkovNode *prev_markov = prev_node->data;
                MarkovNode *curr_markov = current_node->data;
                int prev_len = strlen(prev_markov->data);

                if (prev_len > 0 && prev_markov->data[prev_len - 1] != '.') {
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
 * @brief Entry point that parses arguments, builds the Markov chain from file, and prints tweets.
 *
 * @param argc Command-line argument count.
 * @param argv Command-line argument array.
 * @return int `EXIT_SUCCESS` on completion, or `EXIT_FAILURE` on argument, file, or memory errors.
 */
int main(int argc, char *argv[]) {
    unsigned int seed;
    int num_tweets, words_to_read;
    char *file_path, *seed_word;

    if (parse_args(argc, argv, &seed, &num_tweets, &file_path, &words_to_read, &seed_word) != EXIT_SUCCESS) {
        printf(NUM_ARGS_ERROR);
        return EXIT_FAILURE;
    }

    srand(seed);
    FILE *fp = fopen(file_path, "r");
    if (!fp) {
        printf(FILE_PATH_ERROR);
        return EXIT_FAILURE;
    }

    MarkovChain *markov_chain = init_chain();
    if (!markov_chain || fill_database(fp, words_to_read, markov_chain) != 0) {
        if (markov_chain) free_database(&markov_chain);
        fclose(fp);
        printf(ALLOCATION_ERROR_MESSAGE);
        return EXIT_FAILURE;
    }
    fclose(fp);

    for (int i = 0; i < num_tweets; i++) {
        MarkovNode *first_node = NULL;

        if (seed_word != NULL) {
            Node *n = get_node_from_database(markov_chain, seed_word);
            if (n) first_node = n->data;
        } else {
            first_node = get_first_random_node(markov_chain);
        }

        if (!first_node) {
            printf("Tweet %d: Unable to generate tweet\n", i + 1);
            continue;
        }
        printf("Tweet %d: ", i + 1);
        generate_tweet(first_node, MAX_TWEET_LENGTH);
    }

    free_database(&markov_chain);
    return EXIT_SUCCESS;
}