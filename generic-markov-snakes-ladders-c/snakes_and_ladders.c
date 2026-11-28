/**
 * @file snakes_and_ladders.c
 * @brief Markov chain random-walk simulation for a 100-cell Snakes and Ladders board.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "markov_chain.h"
#include "linked_list.h"

#define BOARD_SIZE 100
#define MAX_LENGTH 60
#define NUM_ARGS_ERROR "Usage: snakes_and_ladders <seed> <num_walks>\n"
#define EMPTY (-1)
#define DICE_MAX 6
#define NUM_OF_TRANSITIONS 20
#define LAST_CELL_NUM 100
#define DECIMAL_BASE 10

/**
 * @brief Represents a single board square and any snake or ladder destination attached to it.
 */
typedef struct Cell {
    int number;
    int ladder_to;
    int snake_to;
} Cell;

/**
 * @brief Directed board jump pairs `{from, to}` defining ladders (`from < to`) and snakes (`from > to`).
 */
const int transitions[][2] = {
    {13, 4}, {85, 17}, {95, 67}, {97, 58}, {66, 89},
    {87, 31}, {57, 83}, {91, 25}, {28, 50}, {35, 11},
    {8, 30}, {41, 62}, {81, 43}, {69, 32}, {20, 39},
    {33, 70}, {79, 99}, {23, 76}, {15, 47}, {61, 14}
};

/**
 * @brief Formats and prints a `Cell` according to whether it ends the board or has a snake/ladder.
 *
 * @param data Pointer to a `Cell` struct.
 */
void print_cell(void* data) {
    Cell* cell = (Cell*)data;
    if (cell->number == LAST_CELL_NUM) {
        printf("[%d]", cell->number);
    }
    else if (cell->ladder_to == EMPTY && cell->snake_to == EMPTY) {
        printf("[%d] -> ", cell->number);
    }
    else if (cell->snake_to != EMPTY) {
        printf("[%d] -snake to-> ", cell->number);
    }
    else if (cell->ladder_to != EMPTY) {
        printf("[%d] -ladder to-> ", cell->number);
    }
}

/**
 * @brief Compares two `Cell` instances by cell `number`.
 *
 * @param data1 Pointer to the first `Cell`.
 * @param data2 Pointer to the second `Cell`.
 * @return int -1 if `data1 < data2`, 1 if `data1 > data2`, or 0 if equal.
 */
int compare_cells(void* data1, void* data2) {
    Cell* cell1 = (Cell*)data1;
    Cell* cell2 = (Cell*)data2;
    if (cell1->number < cell2->number) return -1;
    if (cell1->number > cell2->number) return 1;
    return 0;
}

/**
 * @brief Frees a heap-allocated `Cell` pointer.
 *
 * @param data Pointer to a `Cell` to free.
 */
void free_cell(void* data) {
    free((Cell*)data);
}

/**
 * @brief Allocates and copies a `Cell` struct.
 *
 * @param data Pointer to source `Cell`.
 * @return void* Newly allocated `Cell` copy, or NULL on allocation failure.
 */
void* copy_cell(void* data) {
    Cell* original = (Cell*)data;
    Cell* copy = malloc(sizeof(Cell));
    if (copy == NULL) {
        return NULL;
    }
    copy->number = original->number;
    copy->ladder_to = original->ladder_to;
    copy->snake_to = original->snake_to;
    return copy;
}

/**
 * @brief Checks whether a `Cell` corresponds to the final square (`LAST_CELL_NUM`).
 *
 * @param data Pointer to a `Cell` struct.
 * @return bool True if `cell->number == LAST_CELL_NUM`, false otherwise.
 */
bool is_last_cell(void* data) {
    Cell* cell = (Cell*)data;
    return (cell->number == LAST_CELL_NUM);
}

/**
 * @brief Allocates and configures a generic MarkovChain with `Cell` callbacks.
 *
 * @return MarkovChain* Initialized MarkovChain pointer, or NULL on allocation failure.
 */
MarkovChain* init_markov_chain_snakes() {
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
    
    chain->print_func = print_cell;
    chain->comp_func = compare_cells;
    chain->free_data = free_cell;
    chain->copy_func = copy_cell;
    chain->is_last = is_last_cell;
    
    return chain;
}

/**
 * @brief Allocates all board cells (`1..BOARD_SIZE`) and applies configured snake/ladder jumps.
 *
 * @param cells Array of `BOARD_SIZE` `Cell*` pointers to populate.
 * @return int 1 on success, or 0 if any `malloc` fails.
 */
int create_board(Cell *cells[BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        cells[i] = malloc(sizeof(Cell));
        if (cells[i] == NULL) {
            for (int j = 0; j < i; j++) free(cells[j]);
            return 0;
        }
        cells[i]->number = i + 1;
        cells[i]->ladder_to = EMPTY;
        cells[i]->snake_to = EMPTY;
    }

    for (int i = 0; i < NUM_OF_TRANSITIONS; i++) {
        int from = transitions[i][0];
        int to = transitions[i][1];
        if (from < to) {
            cells[from - 1]->ladder_to = to;
        } else {
            cells[from - 1]->snake_to = to;
        }
    }
    return 1;
}

/**
 * @brief Inserts all board cells into `markov_chain` and adds deterministic jump or dice transitions.
 *
 * For cells with a snake or ladder, adds a transition directly to `target_num`;
 * otherwise adds transitions for die rolls `1..DICE_MAX` up to `BOARD_SIZE`.
 *
 * @param markov_chain Target generic MarkovChain to populate.
 * @param cells Array of initialized `Cell*` entries representing the board.
 * @return int 1 on success, or 0 if database lookup/insertion fails.
 */
int fill_database_snakes(MarkovChain *markov_chain, Cell *cells[BOARD_SIZE]) {
    if (!markov_chain || !cells) return 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        Node* node = add_to_database(markov_chain, cells[i]);
        if (!node) return 0;
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        Node* from_node_ptr = get_node_from_database(markov_chain, cells[i]);
        if (!from_node_ptr) return 0;

        MarkovNode* from_node = (MarkovNode*)from_node_ptr->data;

        if (cells[i]->snake_to != EMPTY || cells[i]->ladder_to != EMPTY) {
            int target_num = (cells[i]->snake_to != EMPTY) ?
                             cells[i]->snake_to : cells[i]->ladder_to;
            Cell target_cell = {target_num, EMPTY, EMPTY};
            Node* to_node_ptr = get_node_from_database(markov_chain, &target_cell);
            if (!to_node_ptr) return 0;
            
            MarkovNode* to_node = (MarkovNode*)to_node_ptr->data;
            add_node_to_frequency_list(from_node, to_node);
        }
        else {
            for (int j = 1; j <= DICE_MAX; j++) {
                int next_cell_num = cells[i]->number + j;
                if (next_cell_num > BOARD_SIZE) break;
                
                Cell target_cell = {next_cell_num, EMPTY, EMPTY};
                Node* to_node_ptr = get_node_from_database(markov_chain, &target_cell);
                if (!to_node_ptr) return 0;
                
                MarkovNode* to_node = (MarkovNode*)to_node_ptr->data;
                add_node_to_frequency_list(from_node, to_node);
            }
        }
    }
    return 1;
}

/**
 * @brief Frees all heap-allocated `Cell` entries in `cells`.
 *
 * @param cells Array of `BOARD_SIZE` `Cell*` pointers.
 */
void cleanup_cells(Cell *cells[BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        free(cells[i]);
    }
}

/**
 * @brief Validates CLI arguments (`<seed> <num_walks>`) for the Snakes and Ladders simulation.
 *
 * @param argc Argument count (must be 3).
 * @param argv Argument vector.
 * @param seed Output parameter for random seed.
 * @param num_walks Output parameter for number of walks (must be > 0).
 * @return bool True if arguments are valid, false otherwise.
 */
bool parse_args_snakes(int argc, char *argv[], unsigned int *seed, int *num_walks) {
    if (argc != 3) return false;
    
    char *endptr;
    *seed = (unsigned int)strtoul(argv[1], &endptr, DECIMAL_BASE);
    if (*endptr != '\0') return false;

    *num_walks = (int)strtol(argv[2], &endptr, DECIMAL_BASE);
    if (*endptr != '\0' || *num_walks <= 0) return false;
    
    return true;
}

/**
 * @brief Entry point that builds the board Markov chain and executes `num_walks` starting at cell 1.
 *
 * @param argc Command-line argument count.
 * @param argv Command-line argument vector.
 * @return int `EXIT_SUCCESS` on completion, or `EXIT_FAILURE` on argument or allocation failure.
 */
int main(int argc, char *argv[]) {
    unsigned int seed;
    int num_walks;
    
    if (!parse_args_snakes(argc, argv, &seed, &num_walks)) {
        printf("%s", NUM_ARGS_ERROR);
        return EXIT_FAILURE;
    }
    
    srand(seed);
    Cell* cells[BOARD_SIZE];
    if (!create_board(cells)) {
        printf("%s", ALLOCATION_ERROR_MESSAGE);
        return EXIT_FAILURE;
    }

    MarkovChain* markov_chain = init_markov_chain_snakes();
    if (!markov_chain) {
        cleanup_cells(cells);
        printf("%s", ALLOCATION_ERROR_MESSAGE);
        return EXIT_FAILURE;
    }

    if (!fill_database_snakes(markov_chain, cells)) {
        printf("%s", ALLOCATION_ERROR_MESSAGE);
        cleanup_cells(cells);
        free_database(&markov_chain);
        return EXIT_FAILURE;
    }

    Cell start_cell = {1, EMPTY, EMPTY};
    Node* start_node = get_node_from_database(markov_chain, &start_cell);
    if (!start_node) {
        printf("%s", ALLOCATION_ERROR_MESSAGE);
        cleanup_cells(cells);
        free_database(&markov_chain);
        return EXIT_FAILURE;
    }

    MarkovNode* first_markov_node = (MarkovNode*)start_node->data;

    for (int walk_num = 0; walk_num < num_walks; walk_num++) {
        printf("Random Walk %d: ", walk_num + 1);
        generate_random_sequence(markov_chain, first_markov_node, MAX_LENGTH);
        printf("\n");
    }

    cleanup_cells(cells);
    free_database(&markov_chain);
    return EXIT_SUCCESS;
}