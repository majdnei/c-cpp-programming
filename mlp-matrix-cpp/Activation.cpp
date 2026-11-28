/**
 * @file Activation.cpp
 * @brief Implementation of ReLU and softmax activation functions for Matrix instances.
 */

#include "Activation.h"
#include <cmath>

namespace activation {
    /**
     * @brief Computes element-wise ReLU (`f(x) = max(0, x)`) on matrix `m`.
     *
     * @param m Input matrix of dimensions `rows x cols`.
     * @return Matrix Resulting matrix with non-positive values clamped to `0.0f`.
     */
    Matrix relu(const Matrix& m) {
        Matrix result(m.get_rows(), m.get_cols());
        int size = m.get_rows() * m.get_cols();
        for (int i = 0; i < size; ++i) {
            float val = m[i];
            result[i] = (val > 0.0f) ? val : 0.0f;
        }
        return result;
    }

    /**
     * @brief Computes softmax probabilities over all entries of matrix `m`.
     *
     * Exponentiates each entry with `std::exp`, accumulates the total sum, and divides
     * each entry by `sum` when `sum != 0.0f`.
     *
     * @param m Input matrix of dimensions `rows x cols`.
     * @return Matrix Resulting matrix of the same dimensions containing normalized values.
     */
    Matrix softmax(const Matrix& m) {
        Matrix result(m.get_rows(), m.get_cols());
        int size = m.get_rows() * m.get_cols();
        float sum = 0.0f;
        for (int i = 0; i < size; ++i) {
            result[i] = std::exp(m[i]);
            sum += result[i];
        }
        if (sum != 0.0f) {
            for (int i = 0; i < size; ++i) {
                result[i] /= sum;
            }
        }
        return result;
    }
}