/**
 * @file UsersLoader.cpp
 * @brief Implementation of `UsersLoader::create_users` and line-level rating parsing.
 */

#include "UsersLoader.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

#define INIT_BUCKET_SIZE 8
#define ERROR_MSG "input file is incorrect"
#define MIN_VAL 1.0
#define MAX_VAL 10.0

/**
 * @brief Parses a single user row (`<username> <rating_or_NA>...`) and appends a `User` to `users`.
 *
 * @param buffer Line containing username followed by ratings aligned with `movies`.
 * @param users Output vector of `User` instances to append to.
 * @param movies Ordered list of header movies corresponding to rating columns.
 * @param rs Shared pointer to `RecommendationSystem` attached to the created `User`.
 * @throws std::invalid_argument If a non-`"NA"` rating cannot be parsed or lies outside `[1.0, 10.0]`.
 */
static void parse_user_line(const std::string& buffer, std::vector<User>& users,
                            const std::vector<sp_movie>& movies,
                            const std::shared_ptr<RecommendationSystem>& rs) {
    std::string user_name;
    std::string ranking;
    std::istringstream splitted_line(buffer);
    splitted_line >> user_name;

    int i = 0;
    rank_map ranks(INIT_BUCKET_SIZE, sp_movie_hash, sp_movie_equal);

    while (splitted_line >> ranking) {
        if (ranking != "NA") {
            double rating;
            try {
                rating = std::stod(ranking);
            } catch (const std::exception&) {
                throw std::invalid_argument(ERROR_MSG);
            }

            if (rating < MIN_VAL || rating > MAX_VAL) {
                throw std::invalid_argument(ERROR_MSG + std::string(": Rating out of range: ") + ranking);
            }

            if (i < (int)movies.size()) {
                ranks[movies[i]] = rating;
            }
        }
        i++;
    }

    users.emplace_back(user_name, ranks, rs);
}

/**
 * @brief Reads a movie header line and subsequent user rating lines to construct `std::vector<User>`.
 *
 * @param users_file_path Path to the input file containing `<name>-<year>` headers and user rows.
 * @param rs Shared pointer to the `RecommendationSystem` containing all referenced movies.
 * @return std::vector<User> Constructed list of users with validated ratings.
 * @throws std::runtime_error If `users_file_path` cannot be opened.
 * @throws std::invalid_argument If movie tokens are malformed, missing from `rs`, or have invalid ratings.
 */
std::vector<User> UsersLoader::create_users(
    const std::string &users_file_path,
    std::shared_ptr<RecommendationSystem> rs) noexcept(false) {

    std::ifstream in_file(users_file_path);
    if (!in_file.is_open()) {
        throw std::runtime_error("Cannot open file: " + users_file_path);
    }

    std::vector<User> users;
    std::string buffer;
    getline(in_file, buffer);
    std::istringstream movies_names(buffer);
    std::vector<sp_movie> movies;

    while (movies_names >> buffer) {
        size_t end = buffer.rfind(YEAR_SEPARATOR);
        if (end == std::string::npos) {
            throw std::invalid_argument(ERROR_MSG);
        }

        std::string name = buffer.substr(0, end);
        int year;
        try {
            year = std::stoi(buffer.substr(end + 1));
        } catch (const std::exception&) {
            throw std::invalid_argument(ERROR_MSG);
        }

        sp_movie m = rs->get_movie(name, year);
        if (!m) {
            throw std::invalid_argument(ERROR_MSG + std::string(": Movie not found: ") + buffer);
        }
        movies.push_back(m);
    }

    while (getline(in_file, buffer)) {
        parse_user_line(buffer, users, movies, rs);
    }

    return users;
}