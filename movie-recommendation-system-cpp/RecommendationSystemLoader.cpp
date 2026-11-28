/**
 * @file RecommendationSystemLoader.cpp
 * @brief Implementation of `RecommendationSystemLoader::create_rs_from_movies`.
 */

#include "RecommendationSystemLoader.h"
#include <fstream>
#include <sstream>
#include <memory>
#include <stdexcept>
#include <vector>
#include <string>

#define YEAR_SEPARATOR '-'
#define ERROR_MSG "input file is incorrect"
#define MIN_VAL 1.0
#define MAX_VAL 10.0

/**
 * @brief Reads movie titles, release years, and feature vectors from `movies_file_path`.
 *
 * Each non-empty line expects `<name>-<year>` followed by feature scores in `[1.0, 10.0]`,
 * splitting on the last occurrence of `YEAR_SEPARATOR` (`'-'`).
 *
 * @param movies_file_path Path to the movies input file.
 * @return rs_ptr Unique pointer to the newly populated `RecommendationSystem`.
 * @throws std::runtime_error If `movies_file_path` cannot be opened.
 * @throws std::invalid_argument If a line lacks `YEAR_SEPARATOR` or contains out-of-range features.
 */
rs_ptr RecommendationSystemLoader::create_rs_from_movies(
        const std::string &movies_file_path) noexcept(false) {

    rs_ptr rs = std::make_unique<RecommendationSystem>();
    std::ifstream in_file(movies_file_path);

    if (!in_file.is_open()) {
        throw std::runtime_error("Cannot open file: " + movies_file_path);
    }

    std::string buffer;

    while (std::getline(in_file, buffer)) {
        if (buffer.empty()) continue;

        std::istringstream splitted_line(buffer);
        std::string movie_det;

        if (!(splitted_line >> movie_det)) continue;

        std::vector<double> vec;
        double ranking;

        while (splitted_line >> ranking) {
            if (ranking < MIN_VAL || ranking > MAX_VAL) {
                throw std::invalid_argument(ERROR_MSG);
            }
            vec.push_back(ranking);
        }

        size_t end = movie_det.rfind(YEAR_SEPARATOR);
        if (end == std::string::npos) {
            throw std::invalid_argument(ERROR_MSG);
        }

        std::string name = movie_det.substr(0, end);
        int year = std::stoi(movie_det.substr(end + 1));

        rs->add_movie_to_rs(name, year, vec);
    }

    return rs;
}