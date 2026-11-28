/**
 * @file Activation.h
 * @brief Declarations of neural network activation functions operating on Matrix objects.
 */

#ifndef ACTIVATION_H
#define ACTIVATION_H

#include "Matrix.h"

namespace activation {
    /**
     * @brief Applies the Rectified Linear Unit (ReLU) element-wise to a matrix.
     *
     * @param m Input matrix.
     * @return Matrix New matrix where each element is `max(0.0f, m[i])`.
     */
    Matrix relu(const Matrix& m);

    /**
     * @brief Applies the softmax normalization across all elements of a matrix.
     *
     * @param m Input matrix.
     * @return Matrix New matrix with exponentiated entries normalized by their sum.
     */
    Matrix softmax(const Matrix& m);
}

#endif