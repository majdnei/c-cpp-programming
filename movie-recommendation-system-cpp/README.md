# Movie Recommendation System (C++)

A C++ implementation of a movie catalog and recommendation engine supporting content-based filtering (cosine similarity over mean-centered preference vectors) and collaborative filtering (similarity-weighted top-k predictions), along with file loaders for movies and user ratings.

## Overview
Models movies with smart pointers (`std::shared_ptr<Movie>`), custom hash/equality and ordering comparators, and `std::map` / `std::unordered_map` containers, allowing `User` profiles to query recommendations and predicted ratings loaded from text files.

## Project Structure
* **`Movie.h` / `Movie.cpp`**: `Movie` class, `sp_movie` alias, custom ordering (`operator<`), stream output (`operator<<`), and `sp_movie_hash` / `sp_movie_equal` helpers.
* **`RecommendationSystem.h` / `RecommendationSystem.cpp`**: Catalog storage, rating normalization, preference vector calculation, cosine similarity, content-based recommendations (`recommend_by_content`), and k-NN collaborative filtering (`predict_movie_score`, `recommend_by_cf`).
* **`RecommendationSystemLoader.h` / `RecommendationSystemLoader.cpp`**: Static loader (`create_rs_from_movies`) parsing `<name>-<year>` entries and feature vectors in `[1.0, 10.0]`.
* **`User.h` / `User.cpp`**: `User` class holding ratings and delegating recommendations and score predictions to `RecommendationSystem`.
* **`UsersLoader.h` / `UsersLoader.cpp`**: Static loader (`create_users`) parsing movie headers and user rating rows (handling `"NA"` entries and range checks).

## Compilation Example
Compile your C++ source files (along with your driver/main file if separate) using `g++`:
```bash
g++ -Wall -Wextra -Werror -std=c++17 Movie.cpp RecommendationSystem.cpp RecommendationSystemLoader.cpp User.cpp UsersLoader.cpp -o recommendation_system