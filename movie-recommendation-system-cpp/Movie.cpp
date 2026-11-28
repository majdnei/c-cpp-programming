/**
 * @file Movie.cpp
 * @brief Implementation of `Movie` methods, comparison/stream operators, and `sp_movie` helpers.
 */

#include "Movie.h"

#define HASH_START 17
#define RES_MULT 31

/**
 * @brief Combines hashes of `movie->get_name()` and `movie->get_year()` using a rolling multiplier.
 *
 * @param movie Shared pointer to a valid `Movie` instance.
 * @return std::size_t Resulting hash digest.
 */
std::size_t sp_movie_hash(const sp_movie& movie) {
    std::size_t res = HASH_START;
    res = res * RES_MULT + std::hash<std::string>()(movie->get_name());
    res = res * RES_MULT + std::hash<int>()(movie->get_year());
    return res;
}

/**
 * @brief Evaluates equality between two dereferenced `Movie` objects via `operator<`.
 *
 * @param m1 First movie shared pointer.
 * @param m2 Second movie shared pointer.
 * @return bool True if `*m1` and `*m2` are equivalent under `<`, false otherwise.
 */
bool sp_movie_equal(const sp_movie& m1, const sp_movie& m2) {
    return !(*m1 < *m2) && !(*m2 < *m1);
}

/**
 * @brief Initializes a `Movie` with its title and release year.
 *
 * @param name Title of the movie.
 * @param year Year the movie was released.
 */
Movie::Movie(const std::string& name, int year) : _year(year) {
    this->_name = name;
}

/**
 * @brief Retrieves the release year of the movie.
 *
 * @return int Movie release year.
 */
int Movie::get_year() const {
    return _year;
}

/**
 * @brief Retrieves the title of the movie.
 *
 * @return const std::string& Const reference to `_name`.
 */
const std::string &Movie::get_name() const {
    return _name;
}

/**
 * @brief Compares two movies primarily by `_year` ascending and secondarily by `_name` ascending.
 *
 * @param rhs Right-hand `Movie` to compare against.
 * @return bool True if `*this` is less than `rhs`, false otherwise.
 */
bool Movie::operator<(const Movie &rhs) const {
    return (_year < rhs._year || (_year == rhs._year && _name < rhs._name));
}

/**
 * @brief Writes movie name and parenthesized year followed by a newline to `os`.
 *
 * @param os Output stream.
 * @param movie Movie to print.
 * @return std::ostream& Reference to `os`.
 */
std::ostream& operator<<(std::ostream& os, const Movie& movie) {
    os << movie._name << " (" << movie._year << ")" << std::endl;
    return os;
}