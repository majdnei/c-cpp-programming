/**
 * @file MlpNetwork.cpp
 * @brief Implementation of the 4-layer `MlpNetwork` constructor and forward inference operator.
 */

#include "MlpNetwork.h"

/**
 * @brief Initializes the four `Dense` layers using corresponding weights, biases, and activations.
 *
 * @param weights Array of 4 weight matrices.
 * @param biases Array of 4 bias matrices.
 * @param activations Array of 4 activation functions.
 */
MlpNetwork::MlpNetwork(const Matrix weights[], const Matrix biases[], const ActFunc activations[])
        : layer1(weights[0], biases[0], activations[0]),
          layer2(weights[1], biases[1], activations[1]),
          layer3(weights[2], biases[2], activations[2]),
          layer4(weights[3], biases[3], activations[3]) {}

/**
 * @brief Propagates `input` sequentially through `layer1`..`layer4` and extracts the top prediction.
 *
 * @param input Input matrix passed into `layer1`.
 * @return digit Predicted class index (`value`) and its output entry (`probability`).
 */
digit MlpNetwork::operator()(const Matrix& input) const {
    Matrix r1 = layer1(input);
    Matrix r2 = layer2(r1);
    Matrix r3 = layer3(r2);
    Matrix net_out = layer4(r3);

    int max_idx = net_out.argmax();

    digit result;
    result.value = static_cast<unsigned int>(max_idx);
    result.probability = net_out[max_idx];

    return result;
}