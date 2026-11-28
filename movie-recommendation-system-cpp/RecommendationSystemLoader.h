/**
 * @file RecommendationSystemLoader.h
 * @brief Declaration of `RecommendationSystemLoader` for loading movie catalogs from text files.
 */

#ifndef RECOMMENDATIONSYSTEMLOADER_H
#define RECOMMENDATIONSYSTEMLOADER_H

#include <memory>
#include <string>
#include "RecommendationSystem.h"

/**
 * @brief Unique pointer alias owning a constructed `RecommendationSystem`.
 */
typedef std::unique_ptr<RecommendationSystem> rs_ptr;

/**
 * @brief Non-instantiable factory utility that builds a `RecommendationSystem` from a movie file.
 */
class RecommendationSystemLoader {
public:
    /**
     * @brief Deleted constructor preventing instantiation of `RecommendationSystemLoader`.
     */
    RecommendationSystemLoader() = delete;

    /**
     * @brief Parses a movie feature file and populates a new `RecommendationSystem`.
     *
     * @param movies_file_path Path to the input text file formatted as `<name>-<year> <f1> <f2> ...`.
     * @return rs_ptr Unique pointer to the loaded `RecommendationSystem`.
     * @throws std::runtime_error If the file cannot be opened.
     * @throws std::invalid_argument If formatting, year separator, or feature bounds are invalid.
     */
    static rs_ptr create_rs_from_movies(
        const std::string &movies_file_path) noexcept(false);
};

#endif // RECOMMENDATIONSYSTEMLOADER_H