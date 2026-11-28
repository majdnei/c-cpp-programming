/**
 * @file test_bus_lines.c
 * @brief Implementation of test verification helpers for BusLine sorting routines.
 */

#include "test_bus_lines.h"
#include <string.h>
#include <stdlib.h>

/**
 * @brief Verifies non-decreasing ordering of `distance` across `[start, end]`.
 *
 * @param start Pointer to the first BusLine element.
 * @param end Pointer to the last BusLine element.
 * @return int 1 if sorted by distance or range has at most one element, 0 otherwise.
 */
int is_sorted_by_distance (const BusLine *start, const BusLine *end)
{
    if (start >= end) return 1;
    for (const BusLine *curr = start; curr < end; curr++)
    {
        if (curr->distance > (curr + 1)->distance) return 0;
    }
    return 1;
}

/**
 * @brief Verifies non-decreasing ordering of `duration` across `[start, end]`.
 *
 * @param start Pointer to the first BusLine element.
 * @param end Pointer to the last BusLine element.
 * @return int 1 if sorted by duration or range has at most one element, 0 otherwise.
 */
int is_sorted_by_duration (const BusLine *start, const BusLine *end)
{
    if (start >= end) return 1;
    for (const BusLine *curr = start; curr < end; curr++)
    {
        if (curr->duration > (curr + 1)->duration) return 0;
    }
    return 1;
}

/**
 * @brief Verifies non-decreasing ordering of `stops` across `[start, end]`.
 *
 * @param start Pointer to the first BusLine element.
 * @param end Pointer to the last BusLine element.
 * @return int 1 if sorted by stops or range has at most one element, 0 otherwise.
 */
int is_sorted_by_stops (const BusLine *start, const BusLine *end)
{
    if (start >= end) return 1;
    for (const BusLine *curr = start; curr < end; curr++)
    {
        if (curr->stops > (curr + 1)->stops) return 0;
    }
    return 1;
}

/**
 * @brief Verifies ascending lexicographical ordering of `name` across `[start, end]`.
 *
 * @param start Pointer to the first BusLine element.
 * @param end Pointer to the last BusLine element.
 * @return int 1 if sorted by name or range has at most one element, 0 otherwise.
 */
int is_sorted_by_name (const BusLine *start, const BusLine *end)
{
    if (start >= end) return 1;
    for (const BusLine *curr = start; curr < end; curr++)
    {
        if (strcmp (curr->name, (curr + 1)->name) > 0) return 0;
    }
    return 1;
}

/**
 * @brief Checks that two ranges have the same length and one-to-one matching bus names.
 *
 * Allocates a temporary tracking array to mark matched elements in `start_sorted`
 * so duplicate names are matched distinctly without reuse.
 *
 * @param start_sorted Pointer to the first element of the sorted/modified range.
 * @param end_sorted Pointer to the last element of the sorted/modified range.
 * @param start_original Pointer to the first element of the original range.
 * @param end_original Pointer to the last element of the original range.
 * @return int 1 if sizes match and every original name matches an unmatched entry, 0 otherwise.
 */
int is_equal (const BusLine *start_sorted, const BusLine *end_sorted,
              const BusLine *start_original, const BusLine *end_original)
{
    int size1 = (int)(end_sorted - start_sorted + 1);
    int size2 = (int)(end_original - start_original + 1);
    if (size1 != size2) return 0;

    int *found = calloc ((size_t)size1, sizeof (int));
    if (!found) return 0;

    for (int i = 0; i < size2; i++)
    {
        int match = 0;
        for (int j = 0; j < size1; j++)
        {
            if (!found[j] && strcmp ((start_original + i)->name, (start_sorted + j)->name) == 0)
            {
                found[j] = 1;
                match = 1;
                break;
            }
        }
        if (!match)
        {
            free (found);
            return 0;
        }
    }
    free (found);
    return 1;
}