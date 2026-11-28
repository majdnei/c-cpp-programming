/**
 * @file Dense.cpp
 * @brief Implementation of the Dense layer constructors, accessors, and forward operator.
 */

#include "Dense.h"
#include <stdexcept>

/**
 * @brief Initializes a Dense layer with given `weights`, `bias`, and `activation` callback.
 *
 * @param weights Layer weight matrix.
 * @param bias Layer bias matrix.
 * @param activation Activation function pointer (`ActFunc`).
 */
Dense::Dense(const Matrix& weights, const Matrix& bias, ActFunc activation)
        : weights_(weights), bias_(bias), activation_(activation) {}

/**
 * @brief Default constructor initializing `activation_` to `nullptr`.
 */
Dense::Dense() : activation_(nullptr) {}

/**
 * @brief Evaluates the dense layer on `input` and applies its activation function.
 *
 * @param input Input column/matrix passed into the layer.
 * @return Matrix Output matrix after affine transformation and activation.
 * @throws std::runtime_error If no activation function has been set (`activation_ == nullptr`).
 */
Matrix Dense::operator()(const Matrix& input) const {
    if (activation_ == nullptr) {
        throw std::runtime_error("Activation function is not set");
    }
    return activation_((weights_ * input) + bias_);
}

/**
 * @brief Retrieves the weight matrix stored in the layer.
 *
 * @return Matrix Copy of `weights_`.
 */
Matrix Dense::get_weights() const {
    return weights_;
}

/**
 * @brief Retrieves the bias matrix stored in the layer.
 *
 * @return Matrix Copy of `bias_`.
 */
Matrix Dense::get_bias() const {
    return bias_;
}

/**
 * @brief Retrieves the activation function pointer stored in the layer.
 *
 * @return ActFunc Pointer to the activation function.
 */
ActFunc Dense::get_activation() const {
    return activation_;
}