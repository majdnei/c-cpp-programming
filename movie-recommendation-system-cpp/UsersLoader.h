/**
 * @file UsersLoader.h
 * @brief Declaration of `UsersLoader` for parsing user rating matrices from input files.
 */

#ifndef USERFACTORY_H
#define USERFACTORY_H

#include <sstream>
#include <fstream>
#include <vector>
#include <memory>
#include "User.h"
#include "RecommendationSystem.h"

#define YEAR_SEPARATOR '-'

/**
 * @brief Non-instantiable loader utility constructing `User` profiles from a ratings table file.
 */
class UsersLoader {
public:
    /**
     * @brief Deleted constructor preventing instantiation of `UsersLoader`.
     */
    UsersLoader() = delete;

    /**
     * @brief Loads users and their movie ratings from `users_file_path` against catalog `rs`.
     *
     * @param users_file_path Path to the users input file.
     * @param rs Shared pointer to the populated `RecommendationSystem`.
     * @return std::vector<User> Vector of constructed `User` objects.
     * @throws std::runtime_error If the file cannot be opened.
     * @throws std::invalid_argument If header format, years, movie lookups, or ratings are invalid.
     */
    static std::vector<User> create_users(
        const std::string& users_file_path,
        std::shared_ptr<RecommendationSystem> rs) noexcept(false);
};

#endif // USERFACTORY_H