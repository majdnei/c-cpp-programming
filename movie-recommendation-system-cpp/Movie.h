/**
 * @file Movie.h
 * @brief Declarations for the `Movie` entity, `sp_movie` smart pointer, and hash/equality helpers.
 */

#ifndef INC_23B_C_C__EX5_MOVIE_H
#define INC_23B_C_C__EX5_MOVIE_H

#include <iostream>
#include <vector>
#include <memory>

#define HASH_START 17

class Movie;

/**
 * @brief Shared ownership pointer type for `Movie` instances.
 */
typedef std::shared_ptr<Movie> sp_movie;

/**
 * @brief Function pointer type for hashing `sp_movie` keys.
 */
typedef std::size_t (*hash_func)(const sp_movie& movie);

/**
 * @brief Function pointer type for testing equality between two `sp_movie` keys.
 */
typedef bool (*equal_func)(const sp_movie& m1, const sp_movie& m2);

/**
 * @brief Computes a composite hash for a `Movie` from its name and release year.
 *
 * @param movie Shared pointer to the target `Movie`.
 * @return std::size_t Computed hash value.
 */
std::size_t sp_movie_hash(const sp_movie& movie);

/**
 * @brief Checks equivalence of two movies using strict-weak-ordering negation (`!(a < b) && !(b < a)`).
 *
 * @param m1 First movie shared pointer.
 * @param m2 Second movie shared pointer.
 * @return bool True if neither movie is strictly less than the other, false otherwise.
 */
bool sp_movie_equal(const sp_movie& m1, const sp_movie& m2);

/**
 * @brief Immutable-style movie record storing title and release year.
 */
class Movie {
private:
    std::string _name;
    int _year;

public:
    /**
     * @brief Constructs a `Movie` with the given title and release year.
     *
     * @param name Movie title.
     * @param year Release year of the movie.
     */
    Movie(const std::string& name, int year);

    /**
     * @brief Returns a const reference to the movie's title.
     *
     * @return const std::string& Movie name (`_name`).
     */
    const std::string &get_name() const;

    /**
     * @brief Returns the release year of the movie.
     *
     * @return int Release year (`_year`).
     */
    int get_year() const;

    /**
     * @brief Orders movies chronologically by year, then lexicographically by name on ties.
     *
     * @param rhs Right-hand `Movie` operand.
     * @return bool True if `*this` precedes `rhs`, false otherwise.
     */
    bool operator<(const Movie &rhs) const;

    /**
     * @brief Formats a movie as `"<name> (<year>)\n"` into an output stream.
     *
     * @param os Target output stream.
     * @param movie Movie instance to format.
     * @return std::ostream& Reference to `os`.
     */
    friend std::ostream& operator<<(std::ostream& os, const Movie& movie);
};

#endif //INC_23B_C_C__EX5_MOVIE_H