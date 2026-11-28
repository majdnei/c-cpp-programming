/**
 * @file User.h
 * @brief Declaration of the `User` class representing a viewer, ratings, and recommendation queries.
 */

#ifndef USER_H
#define USER_H

#include <unordered_map>
#include <vector>
#include <string>
#include <memory>
#include <ostream>
#include "Movie.h"

class RecommendationSystem;

/**
 * @brief Hash map storing ratings (`double`) keyed by `sp_movie`.
 */
typedef std::unordered_map<sp_movie, double, hash_func, equal_func> rank_map;

/**
 * @brief Represents a user profile bound to a `RecommendationSystem` with movie ratings.
 */
class User {
private:
    std::string _username;
    rank_map _ranks;
    std::shared_ptr<RecommendationSystem> _recommendation_system;

public:
    /**
     * @brief Constructs a `User` with username, initial ratings map, and recommendation system.
     *
     * @param name User's display name.
     * @param ranks Initial map of rated movies to scores.
     * @param recommendation_system Shared pointer to the associated `RecommendationSystem`.
     */
    User(const std::string& name, const rank_map &ranks,
         const std::shared_ptr<RecommendationSystem>& recommendation_system);

    /**
     * @brief Returns a const reference to the username.
     *
     * @return const std::string& User name (`_username`).
     */
    const std::string &get_name() const;

    /**
     * @brief Validates and records a movie rating in both the recommendation system and user map.
     *
     * @param name Movie title.
     * @param year Movie release year.
     * @param features Feature vector in `[1.0, 10.0]`.
     * @param rate User rating score in `[1.0, 10.0]`.
     * @throws std::invalid_argument If any feature or `rate` is outside `[1.0, 10.0]`.
     */
    void add_movie_to_user(const std::string &name, int year,
                           const std::vector<double> &features,
                           double rate);

    /**
     * @brief Returns a const reference to the user's movie ratings map.
     *
     * @return const rank_map& Map of rated movies (`_ranks`).
     */
    const rank_map &get_ranks() const;

    /**
     * @brief Requests a content-based movie recommendation for this user.
     *
     * @return sp_movie Recommended movie, or `nullptr` if unavailable.
     */
    sp_movie get_rs_recommendation_by_content() const;

    /**
     * @brief Requests a collaborative-filtering movie recommendation using top `k` neighbors.
     *
     * @param k Number of top similar rated items to use.
     * @return sp_movie Recommended movie, or `nullptr` if unavailable.
     */
    sp_movie get_rs_recommendation_by_cf(int k) const;

    /**
     * @brief Predicts this user's rating score for a catalog movie by name and year.
     *
     * @param name Target movie title.
     * @param year Target movie release year.
     * @param k Number of top similar rated items to use.
     * @return double Predicted score, or `0.0` if recommendation system is null.
     * @throws std::invalid_argument If the movie does not exist in the recommendation system.
     */
    double get_rs_prediction_score_for_movie(const std::string& name,
                                            int year, int k) const;

    /**
     * @brief Prints the username followed by the associated recommendation system catalog.
     *
     * @param os Target output stream.
     * @param user User instance to print.
     * @return std::ostream& Reference to `os`.
     */
    friend std::ostream &operator<<(std::ostream &os, const User &user);
};

#endif //USER_H