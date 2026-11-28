/**
 * @file Dense.h
 * @brief Declaration of the Dense neural network layer class and activation function pointer type.
 */

#ifndef DENSE_H
#define DENSE_H

#include "Matrix.h"
#include "Activation.h"

/**
 * @brief Function pointer type for layer activation functions taking and returning a `Matrix`.
 */
typedef Matrix (*ActFunc)(const Matrix&);

/**
 * @brief Fully connected neural layer computing `activation(weights * input + bias)`.
 */
class Dense {
private:
    Matrix weights_;
    Matrix bias_;
    ActFunc activation_;

public:
    /**
     * @brief Constructs a Dense layer with explicit weight matrix, bias vector/matrix, and activation.
     *
     * @param weights Weight matrix for the layer.
     * @param bias Bias matrix added after matrix multiplication.
     * @param activation Activation function pointer applied to the affine output.
     */
    Dense(const Matrix& weights, const Matrix& bias, ActFunc activation);

    /**
     * @brief Default-constructs a Dense layer with default matrices and a null activation pointer.
     */
    Dense();

    /**
     * @brief Returns a copy of the layer's weight matrix.
     *
     * @return Matrix Layer weights.
     */
    Matrix get_weights() const;

    /**
     * @brief Returns a copy of the layer's bias matrix.
     *
     * @return Matrix Layer bias.
     */
    Matrix get_bias() const;

    /**
     * @brief Returns the activation function pointer assigned to the layer.
     *
     * @return ActFunc Pointer to the activation function, or `nullptr` if unset.
     */
    ActFunc get_activation() const;

    /**
     * @brief Performs forward propagation on `input`: `activation_((weights_ * input) + bias_)`.
     *
     * @param input Input feature matrix.
     * @return Matrix Activated layer output matrix.
     * @throws std::runtime_error if `activation_` is `nullptr`.
     */
    Matrix operator()(const Matrix& input) const;
};

#endif