/**
 * @file sort_bus_lines.c
 * @brief Implementation of Bubble Sort and QuickSort algorithms for BusLine arrays.
 */

#include "sort_bus_lines.h"

/**
 * @brief Sorts BusLine elements in place by name in ascending lexicographical order.
 *
 * Uses an early-exit optimization if a full pass completes without swapping elements.
 *
 * @param start Pointer to the first BusLine element to sort.
 * @param end Pointer to the last BusLine element to sort.
 */
void bus_bubble_sort (BusLine *start, BusLine *end)
{
    if (!start || !end || start >= end) { return; }
    int n = (int)(end - start + 1);
    for (int i = 0; i < n - 1; i++)
    {
        int swapped = 0;
        for (BusLine *j = start; j < end - i; j++)
        {
            if (strcmp (j->name, (j + 1)->name) > 0)
            {
                BusLine t = *j;
                *j = *(j + 1);
                *(j + 1) = t;
                swapped = 1;
            }
        }
        if (!swapped) { break; }
    }
}

/**
 * @brief Partitions elements between `start` and `end` using `end` as the pivot.
 *
 * Places elements with values less than or equal to the pivot (according to `sort_type`)
 * before the pivot index and moves the pivot into its sorted position.
 *
 * @param start Pointer to the first BusLine element in the subarray.
 * @param end Pointer to the last BusLine element in the subarray (pivot).
 * @param sort_type Sorting criterion (DISTANCE, DURATION, or STOPS).
 * @return BusLine* Pointer to the partitioned pivot element.
 */
BusLine *partition (BusLine *start, BusLine *end, SortType sort_type)
{
    BusLine *pivot = end;
    BusLine *i = start;
    for (BusLine *j = start; j < end; j++)
    {
        int swap = 0;
        if (sort_type == DURATION) swap = (j->duration <= pivot->duration);
        else if (sort_type == DISTANCE) swap = (j->distance <= pivot->distance);
        else if (sort_type == STOPS) swap = (j->stops <= pivot->stops);

        if (swap)
        {
            BusLine t = *i;
            *i = *j;
            *j = t;
            i++;
        }
    }
    BusLine t = *i;
    *i = *end;
    *end = t;
    return i;
}

/**
 * @brief Recursively sorts BusLine elements in place using QuickSort.
 *
 * @param start Pointer to the first BusLine element in the range.
 * @param end Pointer to the last BusLine element in the range.
 * @param sort_type Numeric field used to order elements (DISTANCE, DURATION, or STOPS).
 */
void bus_quick_sort (BusLine *start, BusLine *end, SortType sort_type)
{
    if (start < end)
    {
        BusLine *p = partition (start, end, sort_type);
        bus_quick_sort (start, p - 1, sort_type);
        bus_quick_sort (p + 1, end, sort_type);
    }
}