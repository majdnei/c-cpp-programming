/**
 * @file sort_bus_lines.h
 * @brief Data structures, sorting criteria, and sorting function declarations for bus lines.
 */

#ifndef EX2_REPO_SORTBUSLINES_H
#define EX2_REPO_SORTBUSLINES_H

#include <string.h>

#define NAME_LEN 21

/**
 * @brief Represents a single bus line record and its operational attributes.
 */
typedef struct BusLine
{
    char name[NAME_LEN];
    int distance, duration, stops;
} BusLine;

/**
 * @brief Supported numeric sorting criteria for QuickSort.
 */
typedef enum SortType
{
    DISTANCE,
    DURATION,
    STOPS
} SortType;

/**
 * @brief Sorts bus line records lexicographically by name using Bubble Sort.
 *
 * @param start Pointer to the first BusLine element in the range.
 * @param end Pointer to the last BusLine element in the range.
 */
void bus_bubble_sort (BusLine *start, BusLine *end);

/**
 * @brief Sorts bus line records in ascending order by the specified numeric field using QuickSort.
 *
 * @param start Pointer to the first BusLine element in the range.
 * @param end Pointer to the last BusLine element in the range.
 * @param sort_type Numeric criterion used for comparison (DISTANCE, DURATION, or STOPS).
 */
void bus_quick_sort (BusLine *start, BusLine *end, SortType sort_type);

/**
 * @brief Partitions a BusLine range around the last element as pivot for QuickSort.
 *
 * @param start Pointer to the first BusLine element in the partition range.
 * @param end Pointer to the pivot (last) BusLine element in the partition range.
 * @param sort_type Numeric criterion used for comparison (DISTANCE, DURATION, or STOPS).
 * @return BusLine* Pointer to the final position of the pivot element.
 */
BusLine *partition (BusLine *start, BusLine *end, SortType sort_type);

#endif