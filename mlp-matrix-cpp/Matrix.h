/**
 * @file Matrix.h
 * @brief Declaration of the 2D heap-allocated `Matrix` class with linear algebra and stream operators.
 */

#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <cmath>
#include <stdexcept>

/**
 * @brief Row-major floating-point matrix supporting arithmetic, indexing, reshaping, and RREF.
 */
class Matrix {
private:
    int rows_;
    int cols_;
    float* data_;

public:
    /**
     * @brief Constructs a zero-initialized `rows x cols` matrix.
     *
     * @param rows Number of rows (must be positive).
     * @param cols Number of columns (must be positive).
     * @throws std::length_error If `rows <= 0` or `cols <= 0`.
     */
    Matrix(int rows, int cols);

    /**
     * @brief Default-constructs a `1 x 1` matrix initialized to `0.0f`.
     */
    Matrix();

    /**
     * @brief Deep-copies another `Matrix` instance.
     *
     * @param other Source matrix to copy from.
     */
    Matrix(const Matrix& other);

    /**
     * @brief Releases dynamically allocated matrix storage.
     */
    ~Matrix();

    /**
     * @brief Deep-assigns another `Matrix` into this instance with self-assignment protection.
     *
     * @param other Source matrix to assign from.
     * @return Matrix& Reference to `*this`.
     */
    Matrix& operator=(const Matrix& other);

    /**
     * @brief Returns the number of rows in the matrix.
     *
     * @return int Row count (`rows_`).
     */
    int get_rows() const;

    /**
     * @brief Returns the number of columns in the matrix.
     *
     * @return int Column count (`cols_`).
     */
    int get_cols() const;

    /**
     * @brief Adds `other` into this matrix element-wise in place.
     *
     * @param other Matrix of matching dimensions.
     * @return Matrix& Reference to `*this`.
     * @throws std::length_error If dimensions do not match.
     */
    Matrix& operator+=(const Matrix& other);

    /**
     * @brief Returns the element-wise sum of this matrix and `other`.
     *
     * @param other Matrix of matching dimensions.
     * @return Matrix Sum matrix.
     * @throws std::length_error If dimensions do not match.
     */
    Matrix operator+(const Matrix& other) const;

    /**
     * @brief Computes standard matrix product `(*this) * other`.
     *
     * @param other Right-hand matrix with `rows == this->get_cols()`.
     * @return Matrix Product matrix of dimensions `this->get_rows() x other.get_cols()`.
     * @throws std::length_error If inner dimensions do not match.
     */
    Matrix operator*(const Matrix& other) const;

    /**
     * @brief Multiplies all matrix entries by a right-hand scalar `scalar`.
     *
     * @param scalar Scalar multiplier.
     * @return Matrix Scaled matrix.
     */
    Matrix operator*(float scalar) const;

    /**
     * @brief Multiplies matrix `m` by a left-hand scalar `scalar`.
     *
     * @param scalar Scalar multiplier.
     * @param m Matrix to scale.
     * @return Matrix Scaled matrix.
     */
    friend Matrix operator*(float scalar, const Matrix& m);

    /**
     * @brief Mutable 2D element access at row `i` and column `j`.
     *
     * @param i Row index (`0 <= i < rows_`).
     * @param j Column index (`0 <= j < cols_`).
     * @return float& Reference to element `(i, j)`.
     * @throws std::out_of_range If indices are out of bounds.
     */
    float& operator()(int i, int j);

    /**
     * @brief Read-only 2D element access at row `i` and column `j`.
     *
     * @param i Row index (`0 <= i < rows_`).
     * @param j Column index (`0 <= j < cols_`).
     * @return const float& Const reference to element `(i, j)`.
     * @throws std::out_of_range If indices are out of bounds.
     */
    const float& operator()(int i, int j) const;

    /**
     * @brief Mutable linear (1D row-major) element access at index `i`.
     *
     * @param i Linear index (`0 <= i < rows_ * cols_`).
     * @return float& Reference to element `i`.
     * @throws std::out_of_range If index is out of bounds.
     */
    float& operator[](int i);

    /**
     * @brief Read-only linear (1D row-major) element access at index `i`.
     *
     * @param i Linear index (`0 <= i < rows_ * cols_`).
     * @return const float& Const reference to element `i`.
     * @throws std::out_of_range If index is out of bounds.
     */
    const float& operator[](int i) const;

    /**
     * @brief Renders an ASCII visual representation of matrix `m` to an output stream.
     *
     * @param os Output stream.
     * @param m Matrix to visualize.
     * @return std::ostream& Reference to `os`.
     */
    friend std::ostream& operator<<(std::ostream& os, const Matrix& m);

    /**
     * @brief Reads raw binary `float` values from `is` into matrix `m`.
     *
     * @param is Input stream containing binary float data.
     * @param m Target matrix to populate.
     * @return std::istream& Reference to `is`.
     * @throws std::runtime_error If reading from `is` fails.
     */
    friend std::istream& operator>>(std::istream& is, Matrix& m);

    /**
     * @brief Prints numeric matrix entries formatted to four decimal places.
     */
    void plain_print() const;

    /**
     * @brief Transposes the matrix in place and swaps `rows_` and `cols_`.
     *
     * @return Matrix& Reference to `*this`.
     */
    Matrix& transpose();

    /**
     * @brief Reshapes the matrix into a single column vector (`rows * cols` by `1`) in place.
     *
     * @return Matrix& Reference to `*this`.
     */
    Matrix& vectorize();

    /**
     * @brief Computes the Hadamard (element-wise) product of this matrix and `other`.
     *
     * @param other Matrix with identical dimensions.
     * @return Matrix Element-wise product matrix.
     * @throws std::length_error If dimensions do not match.
     */
    Matrix dot(const Matrix& other) const;

    /**
     * @brief Computes the Frobenius (Euclidean L2) norm of the matrix entries.
     *
     * @return float Square root of the sum of squared elements.
     */
    float norm() const;

    /**
     * @brief Returns the linear index of the maximum element in the matrix.
     *
     * @return int Index of the largest entry.
     * @throws std::runtime_error If the matrix has no elements.
     */
    int argmax() const;

    /**
     * @brief Computes the sum of all elements in the matrix.
     *
     * @return float Total sum of entries.
     */
    float sum() const;

    /**
     * @brief Computes and returns the Reduced Row Echelon Form (RREF) of the matrix.
     *
     * @return Matrix New matrix in RREF.
     */
    Matrix rref() const;
};

#endif