/**
 * @file test_bus_lines.h
 * @brief Declarations for sorting order verification and array equivalence test helpers.
 */

#ifndef EX2_REPO_TESTBUSLINES_H
#define EX2_REPO_TESTBUSLINES_H

#include "sort_bus_lines.h"

/**
 * @brief Checks whether a BusLine range is sorted in non-decreasing order by distance.
 *
 * @param start Pointer to the first element in the range.
 * @param end Pointer to the last element in the range.
 * @return int 1 if sorted by distance, 0 otherwise.
 */
int is_sorted_by_distance (const BusLine *start, const BusLine *end);

/**
 * @brief Checks whether a BusLine range is sorted in non-decreasing order by duration.
 *
 * @param start Pointer to the first element in the range.
 * @param end Pointer to the last element in the range.
 * @return int 1 if sorted by duration, 0 otherwise.
 */
int is_sorted_by_duration (const BusLine *start, const BusLine *end);

/**
 * @brief Checks whether a BusLine range is sorted in non-decreasing order by stops count.
 *
 * @param start Pointer to the first element in the range.
 * @param end Pointer to the last element in the range.
 * @return int 1 if sorted by stops, 0 otherwise.
 */
int is_sorted_by_stops (const BusLine *start, const BusLine *end);

/**
 * @brief Checks whether a BusLine range is sorted lexicographically by name.
 *
 * @param start Pointer to the first element in the range.
 * @param end Pointer to the last element in the range.
 * @return int 1 if sorted by name, 0 otherwise.
 */
int is_sorted_by_name (const BusLine *start, const BusLine *end);

/**
 * @brief Verifies that two BusLine ranges contain matching line names with equal count.
 *
 * @param start_sorted Pointer to the first element of the processed range.
 * @param end_sorted Pointer to the last element of the processed range.
 * @param start_original Pointer to the first element of the reference range.
 * @param end_original Pointer to the last element of the reference range.
 * @return int 1 if both ranges have identical size and matched names, 0 otherwise.
 */
int is_equal (const BusLine *start_sorted,
              const BusLine *end_sorted,
              const BusLine *start_original,
              const BusLine *end_original);

#endif