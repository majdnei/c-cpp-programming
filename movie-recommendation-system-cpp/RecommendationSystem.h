/**
 * @file RecommendationSystem.h
 * @brief Declarations for `RecommendationSystem` supporting content-based and collaborative filtering.
 */

#ifndef RECOMMENDATIONSYSTEM_H
#define RECOMMENDATIONSYSTEM_H

#include <ostream>
#include <map>
#include <unordered_map>
#include <vector>
#include <string>
#include <memory>
#include "Movie.h"

class User;

/**
 * @brief Hash map associating `sp_movie` keys with numeric rating values.
 */
typedef std::unordered_map<sp_movie, double, hash_func, equal_func> rank_map;

/**
 * @brief Strict-weak-ordering comparator for ordering `sp_movie` keys in `std::map`.
 */
struct compare_movie {
    /**
     * @brief Compares two movies by dereferencing and invoking `Movie::operator<`.
     *
     * @param lhs Left-hand movie pointer.
     * @param rhs Right-hand movie pointer.
     * @return bool True if `*lhs < *rhs`, false otherwise.
     */
    bool operator()(const sp_movie& lhs, const sp_movie& rhs) const {
        return *lhs < *rhs;
    }
};

/**
 * @brief Ordered map storing movies and their feature vectors.
 */
typedef std::map<sp_movie, std::vector<double>, compare_movie> MovieMap;

/**
 * @brief Movie catalog and recommendation engine using cosine similarity and k-NN collaborative filtering.
 */
class RecommendationSystem {
private:
    MovieMap _movies;

    /**
     * @brief Computes the arithmetic mean of a user's existing movie ratings.
     *
     * @param user Target user profile.
     * @return double Mean rating, or `0.0` if the user has no ratings.
     */
    double get_average(const User& user);

    /**
     * @brief Mean-centers a user's ratings by subtracting their average rating from each score.
     *
     * @param user Target user profile.
     * @return rank_map Copy of the user's ratings shifted by the mean rating.
     */
    rank_map normalize(const User& user);

    /**
     * @brief Builds a weighted feature preference vector from the user's normalized ratings.
     *
     * @param user Target user profile.
     * @return std::vector<double> Preference vector across movie features, or empty vector if unavailable.
     */
    std::vector<double> preference_vector(const User& user);

    /**
     * @brief Computes the Euclidean (L2) norm of a numeric vector.
     *
     * @param vec Input feature or preference vector.
     * @return double Euclidean norm of `vec`.
     */
    double vec_len(const std::vector<double>& vec);

    /**
     * @brief Computes cosine similarity between two numeric vectors.
     *
     * @param pref_vec First vector (e.g., user preference or target features).
     * @param features Second vector (e.g., candidate or rated movie features).
     * @return double Cosine similarity in `[-1, 1]`, or `0.0` if either vector is empty or zero-norm.
     */
    double similarity(const std::vector<double>& pref_vec,
                      const std::vector<double>& features);

public:
    /**
     * @brief Default-constructs an empty `RecommendationSystem`.
     */
    explicit RecommendationSystem();

    /**
     * @brief Adds or updates a movie's feature vector in the recommendation system.
     *
     * @param name Movie title.
     * @param year Movie release year.
     * @param features Feature vector with values in `[1.0, 10.0]`.
     * @return sp_movie Shared pointer to the stored `Movie` instance.
     * @throws std::invalid_argument If any feature value lies outside `[1.0, 10.0]`.
     */
    sp_movie add_movie_to_rs(const std::string& name, int year,
                           const std::vector<double>& features);

    /**
     * @brief Recommends an unseen movie maximizing cosine similarity with `user`'s preference vector.
     *
     * @param user Target user profile.
     * @return sp_movie Recommended movie pointer, or `nullptr` if no recommendation can be made.
     */
    sp_movie recommend_by_content(const User& user);

    /**
     * @brief Recommends an unseen movie with the highest predicted score under collaborative filtering.
     *
     * @param user Target user profile.
     * @param k Maximum number of top positive-similarity rated movies to average.
     * @return sp_movie Recommended movie pointer, or `nullptr` if none can be scored.
     */
    sp_movie recommend_by_cf(const User& user, int k);

    /**
     * @brief Predicts a user's rating for `movie` via similarity-weighted average of top `k` rated movies.
     *
     * @param user Target user profile.
     * @param movie Candidate movie to score.
     * @param k Number of highest-similarity rated movies to include.
     * @return double Predicted score, or `0.0` if inputs/matches are insufficient.
     */
    double predict_movie_score(const User &user, const sp_movie &movie, int k);

    /**
     * @brief Looks up a movie in the catalog by title and release year.
     *
     * @param name Movie title.
     * @param year Movie release year.
     * @return sp_movie Shared pointer to the matching movie if present, or `nullptr`.
     */
    sp_movie get_movie(const std::string &name, int year) const;

    /**
     * @brief Prints all movies stored in the recommendation system to `os`.
     *
     * @param os Target output stream.
     * @param rs Recommendation system instance.
     * @return std::ostream& Reference to `os`.
     */
    friend std::ostream &operator<<(std::ostream &os,
                                   const RecommendationSystem &rs);
};

#endif //RECOMMENDATIONSYSTEM_H