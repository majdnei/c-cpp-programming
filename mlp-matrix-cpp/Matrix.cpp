/**
 * @file Matrix.cpp
 * @brief Implementation of the `Matrix` class methods, operators, and linear algebra routines.
 */

#include "Matrix.h"
#include <iomanip>

#define PRINT_THRESHOLD 0.1f

/**
 * @brief Allocates a `rows x cols` matrix and initializes all elements to `0.0f`.
 *
 * @param rows Number of rows (must be `> 0`).
 * @param cols Number of columns (must be `> 0`).
 * @throws std::length_error If `rows <= 0` or `cols <= 0`.
 */
Matrix::Matrix(int rows, int cols) : rows_(rows), cols_(cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::length_error("Matrix dimensions must be positive");
    }
    data_ = new float[rows_ * cols_];
    for (int i = 0; i < rows_ * cols_; ++i) {
        data_[i] = 0.0f;
    }
}

/**
 * @brief Constructs a default `1 x 1` matrix with value `0.0f`.
 */
Matrix::Matrix() : rows_(1), cols_(1) {
    data_ = new float[1];
    data_[0] = 0.0f;
}

/**
 * @brief Copy constructor performing a deep copy of dimensions and element buffer.
 *
 * @param other Matrix instance to duplicate.
 */
Matrix::Matrix(const Matrix& other) : rows_(other.rows_), cols_(other.cols_) {
    data_ = new float[rows_ * cols_];
    for (int i = 0; i < rows_ * cols_; ++i) {
        data_[i] = other.data_[i];
    }
}

/**
 * @brief Destructor freeing the underlying `data_` array.
 */
Matrix::~Matrix() {
    delete[] data_;
}

/**
 * @brief Copy assignment operator performing deep copy with exception safety and self-check.
 *
 * @param other Source matrix to copy.
 * @return Matrix& Reference to `*this`.
 */
Matrix& Matrix::operator=(const Matrix& other) {
    if (this == &other) {
        return *this;
    }
    float* new_data = new float[other.rows_ * other.cols_];
    for (int i = 0; i < other.rows_ * other.cols_; ++i) {
        new_data[i] = other.data_[i];
    }
    delete[] data_;
    rows_ = other.rows_;
    cols_ = other.cols_;
    data_ = new_data;
    return *this;
}

/**
 * @brief Gets the number of rows in the matrix.
 *
 * @return int Number of rows.
 */
int Matrix::get_rows() const { return rows_; }

/**
 * @brief Gets the number of columns in the matrix.
 *
 * @return int Number of columns.
 */
int Matrix::get_cols() const { return cols_; }

/**
 * @brief Performs in-place element-wise addition `this += other`.
 *
 * @param other Matrix with the same `rows_` and `cols_`.
 * @return Matrix& Reference to `*this`.
 * @throws std::length_error If dimensions of `*this` and `other` differ.
 */
Matrix& Matrix::operator+=(const Matrix& other) {
    if (rows_ != other.rows_ || cols_ != other.cols_) {
        throw std::length_error("Matrix dimensions must match for addition");
    }
    for (int i = 0; i < rows_ * cols_; ++i) {
        data_[i] += other.data_[i];
    }
    return *this;
}

/**
 * @brief Computes element-wise sum `(*this) + other` without mutating `*this`.
 *
 * @param other Matrix with matching dimensions.
 * @return Matrix Resulting sum matrix.
 * @throws std::length_error If dimensions do not match.
 */
Matrix Matrix::operator+(const Matrix& other) const {
    Matrix result(*this);
    result += other;
    return result;
}

/**
 * @brief Multiplies this `rows_ x cols_` matrix by `other` (`other.rows_ x other.cols_`).
 *
 * @param other Right-hand operand matrix.
 * @return Matrix Product matrix of size `rows_ x other.cols_`.
 * @throws std::length_error If `cols_ != other.rows_`.
 */
Matrix Matrix::operator*(const Matrix& other) const {
    if (cols_ != other.rows_) {
        throw std::length_error("Matrix dimensions incompatible for multiplication");
    }
    Matrix result(rows_, other.cols_);
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < other.cols_; ++j) {
            float sum_val = 0.0f;
            for (int k = 0; k < cols_; ++k) {
                sum_val += (*this)(i, k) * other(k, j);
            }
            result(i, j) = sum_val;
        }
    }
    return result;
}

/**
 * @brief Scales every entry of the matrix by `scalar` on the right (`m * scalar`).
 *
 * @param scalar Scalar value to multiply by.
 * @return Matrix New scaled matrix.
 */
Matrix Matrix::operator*(float scalar) const {
    Matrix result(rows_, cols_);
    for (int i = 0; i < rows_ * cols_; ++i) {
        result.data_[i] = data_[i] * scalar;
    }
    return result;
}

/**
 * @brief Scales matrix `m` by `scalar` on the left (`scalar * m`).
 *
 * @param scalar Scalar multiplier.
 * @param m Matrix to multiply.
 * @return Matrix New scaled matrix.
 */
Matrix operator*(float scalar, const Matrix& m) {
    return m * scalar;
}

/**
 * @brief Accesses element `(i, j)` for modification with bounds checking.
 *
 * @param i Row index.
 * @param j Column index.
 * @return float& Mutable reference to element `(i, j)`.
 * @throws std::out_of_range If `i` or `j` is outside valid bounds.
 */
float& Matrix::operator()(int i, int j) {
    if (i < 0 || i >= rows_ || j < 0 || j >= cols_) {
        throw std::out_of_range("Matrix index out of range");
    }
    return data_[i * cols_ + j];
}

/**
 * @brief Accesses element `(i, j)` in const context with bounds checking.
 *
 * @param i Row index.
 * @param j Column index.
 * @return const float& Const reference to element `(i, j)`.
 * @throws std::out_of_range If `i` or `j` is outside valid bounds.
 */
const float& Matrix::operator()(int i, int j) const {
    if (i < 0 || i >= rows_ || j < 0 || j >= cols_) {
        throw std::out_of_range("Matrix index out of range");
    }
    return data_[i * cols_ + j];
}

/**
 * @brief Accesses element at linear index `i` for modification with bounds checking.
 *
 * @param i Flattened row-major index.
 * @return float& Mutable reference to `data_[i]`.
 * @throws std::out_of_range If `i < 0` or `i >= rows_ * cols_`.
 */
float& Matrix::operator[](int i) {
    if (i < 0 || i >= rows_ * cols_) {
        throw std::out_of_range("Matrix index out of range");
    }
    return data_[i];
}

/**
 * @brief Accesses element at linear index `i` in const context with bounds checking.
 *
 * @param i Flattened row-major index.
 * @return const float& Const reference to `data_[i]`.
 * @throws std::out_of_range If `i < 0` or `i >= rows_ * cols_`.
 */
const float& Matrix::operator[](int i) const {
    if (i < 0 || i >= rows_ * cols_) {
        throw std::out_of_range("Matrix index out of range");
    }
    return data_[i];
}

/**
 * @brief Prints a visual grid representation using `"**"` above `PRINT_THRESHOLD` and `"  "` otherwise.
 *
 * @param os Destination output stream.
 * @param m Matrix to display.
 * @return std::ostream& Reference to `os`.
 */
std::ostream& operator<<(std::ostream& os, const Matrix& m) {
    for (int i = 0; i < m.rows_; ++i) {
        for (int j = 0; j < m.cols_; ++j) {
            if (m(i, j) > PRINT_THRESHOLD) {
                os << "**";
            } else {
                os << "  ";
            }
        }
        os << std::endl;
    }
    return os;
}

/**
 * @brief Reads `rows * cols` raw floats from binary input stream `is` into matrix `m`.
 *
 * @param is Source input stream opened in binary mode.
 * @param m Matrix whose `data_` buffer is filled.
 * @return std::istream& Reference to `is`.
 * @throws std::runtime_error If the stream read fails or hits an error state.
 */
std::istream& operator>>(std::istream& is, Matrix& m) {
    is.read(reinterpret_cast<char*>(m.data_), m.rows_ * m.cols_ * sizeof(float));
    if (!is) {
        throw std::runtime_error("Error reading matrix from stream");
    }
    return is;
}

/**
 * @brief Prints matrix values row by row with fixed precision of 4 decimal places.
 */
void Matrix::plain_print() const {
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            std::cout << std::fixed << std::setprecision(4) << (*this)(i, j) << " ";
        }
        std::cout << std::endl;
    }
}

/**
 * @brief Transposes the matrix in place (`(i, j)` moves to `(j, i)`) and swaps dimensions.
 *
 * @return Matrix& Reference to `*this`.
 */
Matrix& Matrix::transpose() {
    float* new_data = new float[rows_ * cols_];
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            new_data[j * rows_ + i] = (*this)(i, j);
        }
    }
    int temp = rows_;
    rows_ = cols_;
    cols_ = temp;
    delete[] data_;
    data_ = new_data;
    return *this;
}

/**
 * @brief Flattens the matrix into a single column (`(rows * cols) x 1`) in place.
 *
 * @return Matrix& Reference to `*this`.
 */
Matrix& Matrix::vectorize() {
    rows_ = rows_ * cols_;
    cols_ = 1;
    return *this;
}

/**
 * @brief Computes the element-wise (Hadamard) product with `other`.
 *
 * @param other Matrix of identical dimensions.
 * @return Matrix Resulting matrix of element-wise products.
 * @throws std::length_error If dimensions do not match.
 */
Matrix Matrix::dot(const Matrix& other) const {
    if (rows_ != other.rows_ || cols_ != other.cols_) {
        throw std::length_error("Matrix dimensions must match for dot product");
    }
    Matrix result(rows_, cols_);
    for (int i = 0; i < rows_ * cols_; ++i) {
        result.data_[i] = data_[i] * other.data_[i];
    }
    return result;
}

/**
 * @brief Computes the Frobenius norm (`sqrt(sum(data_[i]^2))`) of the matrix.
 *
 * @return float Euclidean norm over all matrix entries.
 */
float Matrix::norm() const {
    float sum = 0.0f;
    for (int i = 0; i < rows_ * cols_; ++i) {
        sum += data_[i] * data_[i];
    }
    return std::sqrt(sum);
}

/**
 * @brief Finds the flattened index of the largest element in the matrix.
 *
 * @return int Linear index of the maximum value.
 * @throws std::runtime_error If the matrix has zero elements.
 */
int Matrix::argmax() const {
    if (rows_ * cols_ == 0) {
        throw std::runtime_error("Cannot find argmax of empty matrix");
    }
    int max_idx = 0;
    float max_val = data_[0];
    for (int i = 1; i < rows_ * cols_; ++i) {
        if (data_[i] > max_val) {
            max_val = data_[i];
            max_idx = i;
        }
    }
    return max_idx;
}

/**
 * @brief Computes the arithmetic sum of all elements in the matrix.
 *
 * @return float Sum of all entries.
 */
float Matrix::sum() const {
    float total = 0.0f;
    for (int i = 0; i < rows_ * cols_; ++i) {
        total += data_[i];
    }
    return total;
}

/**
 * @brief Computes Gauss-Jordan elimination to produce the Reduced Row Echelon Form (RREF).
 *
 * @return Matrix Copy of the matrix transformed into RREF.
 */
Matrix Matrix::rref() const {
    Matrix result(*this);
    int lead = 0;
    int rowCount = result.rows_;
    int columnCount = result.cols_;
    for (int r = 0; r < rowCount; ++r) {
        if (lead >= columnCount) return result;
        int i = r;
        while (result(i, lead) == 0.0f) {
            ++i;
            if (i == rowCount) {
                i = r;
                ++lead;
                if (lead == columnCount) return result;
            }
        }
        for (int j = 0; j < columnCount; ++j) {
            float temp = result(i, j);
            result(i, j) = result(r, j);
            result(r, j) = temp;
        }
        float div = result(r, lead);
        if (div != 0.0f) {
            for (int j = 0; j < columnCount; ++j) {
                result(r, j) /= div;
            }
        }
        for (int k = 0; k < rowCount; ++k) {
            if (k != r) {
                float mult = result(k, lead);
                for (int j = 0; j < columnCount; ++j) {
                    result(k, j) -= mult * result(r, j);
                }
            }
        }
        ++lead;
    }
    return result;
}