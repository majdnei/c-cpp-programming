/**
 * @file RecommendationSystem.cpp
 * @brief Implementation of catalog management, preference modeling, content recommendations, and CF.
 */

#include "RecommendationSystem.h"
#include "User.h"
#include <cmath>
#include <algorithm>
#include <queue>
#include <limits>
#include <iostream>

#define MIN_VAL 1.0
#define MAX_VAL 10.0

/**
 * @brief Default constructor creating an empty movie catalog.
 */
RecommendationSystem::RecommendationSystem() = default;

/**
 * @brief Validates feature bounds (`[1.0, 10.0]`) and inserts or updates a movie in `_movies`.
 *
 * @param name Movie title.
 * @param year Release year.
 * @param features Numeric feature vector for the movie.
 * @return sp_movie Shared pointer to the inserted or existing `Movie` key.
 * @throws std::invalid_argument If any feature is `< MIN_VAL` or `> MAX_VAL`.
 */
sp_movie RecommendationSystem::add_movie_to_rs(const std::string& name,
                                               int year,
                                               const std::vector<double>& features) {
    for (double feature : features) {
        if (feature < MIN_VAL || feature > MAX_VAL) {
            throw std::invalid_argument("Features must be between 1 and 10");
        }
    }

    sp_movie new_movie = std::make_shared<Movie>(name, year);

    auto it = _movies.find(new_movie);
    if (it != _movies.end()) {
        it->second = features;
        return it->first;
    }

    _movies[new_movie] = features;
    return new_movie;
}

/**
 * @brief Searches `_movies` for a movie matching `name` and `year`.
 *
 * @param name Movie title.
 * @param year Movie release year.
 * @return sp_movie Matching `sp_movie` if found, or `nullptr` otherwise.
 */
sp_movie RecommendationSystem::get_movie(const std::string &name,
                                         int year) const {
    auto temp_movie = std::make_shared<Movie>(name, year);
    auto it = _movies.find(temp_movie);
    return (it != _movies.end()) ? it->first : nullptr;
}

/**
 * @brief Calculates the average rating across all movies rated by `user`.
 *
 * @param user User whose ratings are averaged.
 * @return double Average rating, or `0.0` if `user` has no ratings.
 */
double RecommendationSystem::get_average(const User& user) {
    const auto& ranks = user.get_ranks();
    if (ranks.empty()) return 0.0;

    double sum = 0.0;
    for (const auto& pair : ranks) {
        sum += pair.second;
    }
    return sum / ranks.size();
}

/**
 * @brief Subtracts the user's mean rating from each rated movie score.
 *
 * @param user User whose ratings are normalized.
 * @return rank_map Map of movies to mean-centered rating offsets.
 */
rank_map RecommendationSystem::normalize(const User& user) {
    rank_map normalized = user.get_ranks();
    double avg = get_average(user);

    for (auto& pair : normalized) {
        pair.second -= avg;
    }
    return normalized;
}

/**
 * @brief Computes a user's feature preference vector by summing `normalized_rating * movie_features`.
 *
 * @param user User whose ratings drive the preference vector.
 * @return std::vector<double> Resulting preference vector, or empty vector if catalog/ratings are empty.
 */
std::vector<double> RecommendationSystem::preference_vector(const User& user) {
    rank_map n_ranks = normalize(user);

    if (_movies.empty() || n_ranks.empty()) {
        return std::vector<double>();
    }

    size_t feature_size = _movies.begin()->second.size();
    std::vector<double> result(feature_size, 0.0);

    for (const auto& pair : n_ranks) {
        auto movie_it = _movies.find(pair.first);
        if (movie_it != _movies.end()) {
            const auto& features = movie_it->second;
            for (size_t i = 0; i < feature_size && i < features.size(); i++) {
                result[i] += pair.second * features[i];
            }
        }
    }

    return result;
}

/**
 * @brief Computes the Euclidean norm (`sqrt(sum(v_i^2))`) of `vec`.
 *
 * @param vec Vector of double values.
 * @return double Vector magnitude.
 */
double RecommendationSystem::vec_len(const std::vector<double>& vec) {
    double sum = 0.0;
    for (double val : vec) {
        sum += val * val;
    }
    return std::sqrt(sum);
}

/**
 * @brief Computes cosine similarity between `pref_vec` and `features`.
 *
 * @param pref_vec First feature/preference vector.
 * @param features Second feature vector.
 * @return double Cosine similarity score, or `0.0` if either vector is empty or has zero norm.
 */
double RecommendationSystem::similarity(const std::vector<double>& pref_vec,
                                        const std::vector<double>& features) {
    if (pref_vec.empty() || features.empty()) {
        return 0.0;
    }

    double dot_product = 0.0;
    size_t min_size = std::min(pref_vec.size(), features.size());

    for (size_t i = 0; i < min_size; i++) {
        dot_product += pref_vec[i] * features[i];
    }

    double len1 = vec_len(pref_vec);
    double len2 = vec_len(features);

    if (len1 == 0.0 || len2 == 0.0) {
        return 0.0;
    }

    return dot_product / (len1 * len2);
}

/**
 * @brief Finds the unrated catalog movie with highest cosine similarity to `user`'s preference vector.
 *
 * @param user User to generate a content-based recommendation for.
 * @return sp_movie Best matching unseen movie, or `nullptr` if preference vector is empty.
 */
sp_movie RecommendationSystem::recommend_by_content(const User& user) {
    std::vector<double> pref_vec = preference_vector(user);
    if (pref_vec.empty()) {
        return nullptr;
    }

    rank_map n_ranks = normalize(user);
    sp_movie best_movie = nullptr;
    double best_similarity = -std::numeric_limits<double>::infinity();

    for (const auto& pair : _movies) {
        if (n_ranks.find(pair.first) != n_ranks.end()) {
            continue;
        }

        double sim = similarity(pref_vec, pair.second);
        if (sim > best_similarity) {
            best_similarity = sim;
            best_movie = pair.first;
        }
    }

    return best_movie;
}

/**
 * @brief Predicts a score for `movie` using a similarity-weighted average of top `k` rated movies.
 *
 * Considers rated movies in `_movies` with strictly positive cosine similarity (`sim > 0`) to `movie`,
 * sorts them descending by similarity, and averages their ratings weighted by similarity over up to `k` items.
 *
 * @param user User providing reference ratings.
 * @param movie Target movie to predict a score for.
 * @param k Maximum number of top similar rated items to aggregate (`k > 0`).
 * @return double Predicted rating score, or `0.0` if invalid or no positive similarities exist.
 */
double RecommendationSystem::predict_movie_score(const User &user,
                                                 const sp_movie &movie,
                                                 int k) {
    if (!movie || k <= 0) {
        return 0.0;
    }

    const auto& user_ranks = user.get_ranks();
    auto target_it = _movies.find(movie);

    if (target_it == _movies.end() || user_ranks.empty()) {
        return 0.0;
    }

    const std::vector<double>& target_features = target_it->second;
    std::vector<std::pair<double, double>> similarities;

    for (const auto& user_pair : user_ranks) {
        auto movie_it = _movies.find(user_pair.first);
        if (movie_it == _movies.end()) continue;

        const std::vector<double>& features = movie_it->second;
        double sim = similarity(target_features, features);

        if (sim > 0) {
            similarities.emplace_back(sim, user_pair.second);
        }
    }

    if (similarities.empty()) {
        return 0.0;
    }

    std::sort(similarities.begin(), similarities.end(),
              [](const auto& a, const auto& b) {
                  return a.first > b.first;
              });

    size_t use_k = std::min((size_t)k, similarities.size());
    double weighted_sum = 0.0;
    double sim_sum = 0.0;

    for (size_t i = 0; i < use_k; i++) {
        weighted_sum += similarities[i].first * similarities[i].second;
        sim_sum += similarities[i].first;
    }

    return (sim_sum > 0.0) ? (weighted_sum / sim_sum) : 0.0;
}

/**
 * @brief Selects the unrated movie with the highest predicted score from `predict_movie_score`.
 *
 * @param user Target user profile.
 * @param k Number of top similar movies used in each score prediction (`k > 0`).
 * @return sp_movie Highest-scoring unrated movie, or `nullptr` if none qualify.
 */
sp_movie RecommendationSystem::recommend_by_cf(const User& user, int k) {
    const auto& user_ranks = user.get_ranks();
    if (user_ranks.empty() || k <= 0) {
        return nullptr;
    }

    sp_movie best_movie = nullptr;
    double best_score = -std::numeric_limits<double>::infinity();

    for (const auto& pair : _movies) {
        if (user_ranks.find(pair.first) != user_ranks.end()) {
            continue;
        }

        double score = predict_movie_score(user, pair.first, k);
        if (score > best_score) {
            best_score = score;
            best_movie = pair.first;
        }
    }

    return best_movie;
}

/**
 * @brief Streams each movie entry in `_movies` to `os`.
 *
 * @param os Output stream.
 * @param rs Recommendation system whose catalog is printed.
 * @return std::ostream& Reference to `os`.
 */
std::ostream &operator<<(std::ostream &os, const RecommendationSystem& rs) {
    for (const auto& pair : rs._movies) {
        os << *(pair.first);
    }
    return os;
}