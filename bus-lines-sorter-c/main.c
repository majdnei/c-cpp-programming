/**
 * @file main.c
 * @brief CLI entry point for reading, validating, sorting, and testing bus line records.
 */

#include "sort_bus_lines.h"
#include "test_bus_lines.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_LEN 60
#define MIN_L 1
#define MAX_L 1000
#define MIN_DIST 0
#define MIN_DUR 10
#define MAX_DUR 100
#define MIN_ST 1
#define MAX_ST 50
#define DEC_BASE 10
#define MATCH 0
#define SUCCESS 1
#define FAILURE 0

/**
 * @brief Validates that a bus line name is non-empty, fits within NAME_LEN, and uses lowercase letters or digits.
 *
 * @param n Candidate bus line name string.
 * @return int SUCCESS (1) if valid, FAILURE (0) otherwise.
 */
static int check_name (const char *n)
{
  if (!n || !*n || strlen (n) >= NAME_LEN) return FAILURE;
  for (const char *p = n; *p; p++)
  {
    if (!((*p >= '0' && *p <= '9') || (*p >= 'a' && *p <= 'z'))) return FAILURE;
  }
  return SUCCESS;
}

/**
 * @brief Parses a string as a base-10 integer and checks that it lies within `[min, max]`.
 *
 * @param s Input string to parse.
 * @param min Minimum allowed integer value (inclusive).
 * @param max Maximum allowed integer value (inclusive).
 * @return int 1 if valid and within bounds, FAILURE (0) otherwise.
 */
static int check_num (const char *s, int min, int max)
{
  if (!s || !*s) return FAILURE;
  char *end;
  long v = strtol (s, &end, DEC_BASE);
  if (end == s || (*end != '\0' && *end != '\r' && *end != '\n')) return FAILURE;
  return (v >= min && v <= max);
}

/**
 * @brief Prompts for and parses a comma-separated bus line record (`name,distance,duration,stops`).
 *
 * Loops until a valid line is entered or EOF is reached on stdin, printing
 * validation error messages when a field fails format or range checks.
 *
 * @param b Pointer to the BusLine struct to populate on valid input.
 * @return int SUCCESS (1) if a valid record was parsed, FAILURE (0) on EOF or read failure.
 */
static int parse_line (BusLine *b)
{
  char buf[BUF_LEN];
  printf ("Enter line info. Then enter\n");
  while (fgets (buf, BUF_LEN, stdin))
  {
    char *n = buf, *d = NULL, *du = NULL, *s = NULL;
    int c_cnt = 0;
    for (char *p = buf; *p; p++)
    {
      if (*p == ',')
      {
        *p = '\0';
        if (c_cnt == 0) d = p + 1;
        else if (c_cnt == 1) du = p + 1;
        else if (c_cnt == 2) s = p + 1;
        c_cnt++;
      }
      else if (*p == '\n' || *p == '\r') { *p = '\0'; }
    }

    if (!check_name (n)) {
      printf ("Error: bus name should contains only digits and small chars\n");
    } else if (!check_num (d, MIN_DIST, MAX_L)) {
      printf ("Error: distance should be an integer between 0 and 1000 (includes)\n");
    } else if (!check_num (du, MIN_DUR, MAX_DUR)) {
      printf ("Error: duration should be an integer between 10 and 100 (includes)\n");
    } else if (!check_num (s, MIN_ST, MAX_ST)) {
      printf ("Error: stops should be an integer between 1 and 50 (includes)\n");
    } else {
      strcpy (b->name, n);
      b->distance = (int)strtol (d, NULL, DEC_BASE);
      b->duration = (int)strtol (du, NULL, DEC_BASE);
      b->stops = (int)strtol (s, NULL, DEC_BASE);
      return SUCCESS;
    }
    printf ("Enter line info. Then enter\n");
  }
  return FAILURE;
}

/**
 * @brief Runs sorting and content-preservation checks across distance, duration, stops, and name.
 *
 * Creates a temporary copy of the input array to verify that each sort orders
 * the elements properly while preserving the original items.
 *
 * @param st Pointer to the first BusLine element in the working array.
 * @param en Pointer to the last BusLine element in the working array.
 * @param n Number of elements in the array.
 */
static void run_all_tests (BusLine *st, BusLine *en, int n)
{
  BusLine *orig = malloc (sizeof (BusLine) * (size_t)n);
  if (!orig) return;
  memcpy (orig, st, sizeof (BusLine) * (size_t)n);
  BusLine *o_en = orig + n - 1;

  bus_quick_sort (st, en, DISTANCE);
  if (is_sorted_by_distance (st, en)) printf ("TEST 1 PASSED: The array is sorted by distance\n");
  else printf ("TEST 1 FAILED: Not sorted by distance\n");
  if (is_equal (st, en, orig, o_en)) printf ("TEST 2 PASSED: The array has the same items after sorting\n");
  else printf ("TEST 2 FAILED: Array content changed\n");

  bus_quick_sort (st, en, DURATION);
  if (is_sorted_by_duration (st, en)) printf ("TEST 3 PASSED: The array is sorted by duration\n");
  else printf ("TEST 3 FAILED: Not sorted by duration\n");
  if (is_equal (st, en, orig, o_en)) printf ("TEST 4 PASSED: The array has the same items after sorting\n");
  else printf ("TEST 4 FAILED: Array content changed\n");

  bus_quick_sort (st, en, STOPS);
  if (is_sorted_by_stops (st, en)) printf ("TEST 5 PASSED: The array is sorted by stops\n");
  else printf ("TEST 5 FAILED: Not sorted by stops\n");
  if (is_equal (st, en, orig, o_en)) printf ("TEST 6 PASSED: The array has the same items after sorting\n");
  else printf ("TEST 6 FAILED: Array content changed\n");

  bus_bubble_sort (st, en);
  if (is_sorted_by_name (st, en)) printf ("TEST 7 PASSED: The array is sorted by name\n");
  else printf ("TEST 7 FAILED: Not sorted by name\n");
  if (is_equal (st, en, orig, o_en)) printf ("TEST 8 PASSED: The array has the same items after sorting\n");
  else printf ("TEST 8 FAILED: Array content changed\n");

  free (orig);
}

/**
 * @brief Reads bus line count and records, then executes either test mode or requested sort mode.
 *
 * Supported mode arguments in `argv[1]`: `test`, `by_name`, `by_distance`, `by_duration`, or `by_frequency`.
 *
 * @param argc Command-line argument count (must be 2).
 * @param argv Command-line argument vector.
 * @return int EXIT_SUCCESS on valid execution, EXIT_FAILURE on invalid arguments or allocation failure.
 */
int main (int argc, char *argv[])
{
  if (argc != 2) return EXIT_FAILURE;
  char buf[BUF_LEN];
  int n = 0;

  printf ("Enter number of lines. Then enter\n");
  while (fgets (buf, BUF_LEN, stdin))
  {
    if (check_num (buf, MIN_L, MAX_L))
    {
      n = (int)strtol (buf, NULL, DEC_BASE);
      break;
    }
    printf ("Error: number of lines should be an integer between 1 and 1000\n");
    printf ("Enter number of lines. Then enter\n");
  }

  if (n <= 0) return EXIT_FAILURE;

  BusLine *lines = malloc (sizeof (BusLine) * (size_t)n);
  if (!lines) return EXIT_FAILURE;

  for (int i = 0; i < n; i++)
  {
    parse_line (lines + i);
  }

  BusLine *st = lines;
  BusLine *en = lines + n - 1;

  if (strcmp (argv[1], "test") == MATCH)
  {
    run_all_tests (st, en, n);
  }
  else
  {
    if (strcmp (argv[1], "by_name") == MATCH) bus_bubble_sort (st, en);
    else if (strcmp (argv[1], "by_distance") == MATCH) bus_quick_sort (st, en, DISTANCE);
    else if (strcmp (argv[1], "by_duration") == MATCH) bus_quick_sort (st, en, DURATION);
    else if (strcmp (argv[1], "by_frequency") == MATCH) bus_quick_sort (st, en, STOPS);

    for (int i = 0; i < n; i++)
    {
      printf ("%s,%d,%d,%d\n", lines[i].name, lines[i].distance, lines[i].duration, lines[i].stops);
    }
  }

  free (lines);
  return EXIT_SUCCESS;
}