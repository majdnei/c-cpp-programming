/**
 * @file User.cpp
 * @brief Implementation of `User` rating operations, recommendation delegates, and stream output.
 */

#include "User.h"
#include "RecommendationSystem.h"
#include <algorithm>
#include <stdexcept>
#include <iostream>

#define MIN_VAL 1.0
#define MAX_VAL 10.0

/**
 * @brief Initializes a `User` instance with username, ratings map, and recommendation engine.
 *
 * @param name Username string.
 * @param ranks Initial movie ratings map.
 * @param rs Shared pointer to `RecommendationSystem`.
 */
User::User(const std::string& name, const rank_map &ranks,
           const std::shared_ptr<RecommendationSystem>& rs) :
        _username(name),
        _ranks(ranks),
        _recommendation_system(rs) {
}

/**
 * @brief Gets the user's name.
 *
 * @return const std::string& Const reference to `_username`.
 */
const std::string &User::get_name() const {
    return _username;
}

/**
 * @brief Gets the user's ratings map.
 *
 * @return const rank_map& Const reference to `_ranks`.
 */
const rank_map &User::get_ranks() const {
    return _ranks;
}

/**
 * @brief Adds a movie with features and rating to the system and records `rate` for the user.
 *
 * @param name Movie title.
 * @param year Movie release year.
 * @param features Feature scores in `[1.0, 10.0]`.
 * @param rate Rating score in `[1.0, 10.0]`.
 * @throws std::invalid_argument If any feature or `rate` is outside `[1.0, 10.0]`.
 */
void User::add_movie_to_user(const std::string &name, int year,
                             const std::vector<double> &features, double rate) {
    for (double feature : features) {
        if (feature < MIN_VAL || feature > MAX_VAL) {
            throw std::invalid_argument("Features must be between 1 and 10");
        }
    }

    if (rate < MIN_VAL || rate > MAX_VAL) {
        throw std::invalid_argument("Rating must be between 1 and 10");
    }

    sp_movie new_movie = _recommendation_system->add_movie_to_rs(
            name, year, features);
    _ranks[new_movie] = rate;
}

/**
 * @brief Computes a content-based recommendation via `_recommendation_system`.
 *
 * @return sp_movie Recommended movie, or `nullptr` if `_recommendation_system` is null.
 */
sp_movie User::get_rs_recommendation_by_content() const {
    if (!_recommendation_system) {
        return nullptr;
    }
    return _recommendation_system->recommend_by_content(*this);
}

/**
 * @brief Computes a collaborative-filtering recommendation via `_recommendation_system`.
 *
 * @param k Number of top similar rated items to consider.
 * @return sp_movie Recommended movie, or `nullptr` if system is null or `k <= 0`.
 */
sp_movie User::get_rs_recommendation_by_cf(int k) const {
    if (!_recommendation_system || k <= 0) {
        return nullptr;
    }
    return _recommendation_system->recommend_by_cf(*this, k);
}

/**
 * @brief Looks up `name` and `year` in `_recommendation_system` and predicts this user's score.
 *
 * @param name Movie title.
 * @param year Movie release year.
 * @param k Number of top similar rated items to use.
 * @return double Predicted score, or `0.0` if `_recommendation_system` is null.
 * @throws std::invalid_argument If the movie is not found in `_recommendation_system`.
 */
double User::get_rs_prediction_score_for_movie(const std::string& name,
                                               int year, int k) const {
    if (!_recommendation_system) {
        return 0.0;
    }

    sp_movie movie = _recommendation_system->get_movie(name, year);
    if (!movie) {
        throw std::invalid_argument("Movie not found");
    }
    return _recommendation_system->predict_movie_score(*this, movie, k);
}

/**
 * @brief Outputs user name and catalog details to `os`.
 *
 * @param os Output stream.
 * @param user User instance to display.
 * @return std::ostream& Reference to `os`.
 */
std::ostream &operator<<(std::ostream &os, const User &user) {
    os << "name: " << user._username << std::endl;
    if (user._recommendation_system) {
        os << *(user._recommendation_system);
    }
    os << std::endl;
    return os;
}