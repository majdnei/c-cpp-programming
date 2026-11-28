/**
 * @file main.c
 * @brief Command-line interface and file processing entry point for the Caesar cipher tool.
 *
 * Supports two execution modes:
 * 1. Test mode (`<program> test`): runs all unit tests defined in tests.h.
 * 2. Cipher mode (`<program> <cipher|decipher> <k> <input_path> <output_path>`):
 *    reads lines from an input file, applies encryption or decryption with shift k,
 *    and writes the transformed lines to an output file.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cipher.h"
#include "tests.h"

#define invalid_arguments "The program receives 1 or 4 arguments only.\n"
#define invalid_test "Usage: cipher test\n"
#define invalid_command "The given command is invalid.\n"
#define invalid_shift_value "The given shift value is invalid.\n"
#define invalid_file "The given file is invalid.\n"
#define p_1 (5)
#define p_2 (2)

/**
 * @brief Opens input and output files, transforms each line, and writes the result.
 *
 * Reads the input file line by line using a fixed-size buffer, applies either
 * `cipher` or `decipher` based on `command`, writes each processed line to
 * `output_path`, and closes both file streams before returning.
 *
 * @param command Operation mode string ("cipher" or "decipher").
 * @param k Shift key passed to the cipher or decipher function.
 * @param input_path Path to the source text file to read.
 * @param output_path Path to the destination file to write processed output.
 * @return int Returns 1 on success, or 0 if opening either file fails.
 */
int open_and_process_files(const char *command, int k, const char *input_path, const char *output_path) {
    FILE *in_file = fopen(input_path, "r");
    if (in_file == NULL) {
        return 0;
    }

    FILE *out_file = fopen(output_path, "w");
    if (out_file == NULL) {
        fclose(in_file);
        return 0;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), in_file) != NULL) {
        if (strcmp(command, "cipher") == 0) {
            cipher(buffer, k);
        } else {
            decipher(buffer, k);
        }
        fputs(buffer, out_file);
    }

    fclose(in_file);
    fclose(out_file);
    return 1;
}

/**
 * @brief Executes the full suite of cipher and decipher unit tests.
 *
 * Each test function returns 0 on pass and a non-zero value on failure.
 * This function aggregates all test results using logical AND over negated return values.
 *
 * @return int Returns 1 if all unit tests pass, or 0 if any test fails.
 */
int check() {
    return
    !test_cipher_non_cyclic_lower_case_positive_k() &&
    !test_cipher_cyclic_lower_case_special_char_positive_k() &&
    !test_cipher_non_cyclic_lower_case_special_char_negative_k() &&
    !test_cipher_cyclic_lower_case_negative_k() &&
    !test_cipher_cyclic_upper_case_positive_k() &&
    !test_decipher_non_cyclic_lower_case_positive_k() &&
    !test_decipher_cyclic_lower_case_special_char_positive_k() &&
    !test_decipher_non_cyclic_lower_case_special_char_negative_k() &&
    !test_decipher_cyclic_lower_case_negative_k() &&
    !test_decipher_cyclic_upper_case_positive_k();
}

/**
 * @brief Program entry point that validates CLI arguments and dispatches execution.
 *
 * Validates argument count (`argc` equal to 2 or 5), runs the test suite when
 * invoked with `test`, or validates the command (`cipher`/`decipher`), parses the
 * integer shift `k`, and delegates file processing to `open_and_process_files`.
 * Diagnostic error messages are written to `stderr`.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line argument strings.
 * @return int `EXIT_SUCCESS` on valid completion, or `EXIT_FAILURE` on invalid input or error.
 */
int main(int argc, char *argv[]) {
    if (argc != p_1 && argc != p_2) {
        fprintf(stderr, invalid_arguments);
        return EXIT_FAILURE;
    }
    if (argc == p_2) {
        if (strcmp(argv[1], "test") != 0) {
            fprintf(stderr, invalid_test);
            return EXIT_FAILURE;
        } else {
            if (check()) {
                return EXIT_SUCCESS;
            } else {
                return EXIT_FAILURE;
            }
        }
    } else {
        if (strcmp(argv[1], "cipher") != 0 && (strcmp(argv[1], "decipher") != 0)) {
            fprintf(stderr, invalid_command);
            return EXIT_FAILURE;
        }

        char *endptr;
        long k = strtol(argv[2], &endptr, 10);
        if (*endptr != '\0') {
            fprintf(stderr, invalid_shift_value);
            return EXIT_FAILURE;
        }

        if (!open_and_process_files(argv[1], (int)k, argv[3], argv[4])) {
            fprintf(stderr, invalid_file);
            return EXIT_FAILURE;
        }

        return EXIT_SUCCESS;
    }
}