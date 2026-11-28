/**
 * @file MlpNetwork.h
 * @brief Declarations and layer dimension constants for a 4-layer Multi-Layer Perceptron (MLP).
 */

#ifndef MLPNETWORK_H
#define MLPNETWORK_H

#include "Matrix.h"
#include "Dense.h"

#define MLP_SIZE 4

/**
 * @brief Classification prediction holding the winning class index and its output score/probability.
 */
struct digit {
    unsigned int value;
    float probability;
};

/**
 * @brief Specifies 2D matrix dimensions (`rows` and `cols`).
 */
struct dimensions {
    int rows;
    int cols;
};

/**
 * @brief Weight matrix dimensions for each of the 4 dense layers (`128x784` -> `64x128` -> `20x64` -> `10x20`).
 */
const dimensions weights_dims[] = {
        {128, 784},
        {64, 128},
        {20, 64},
        {10, 20}
};

/**
 * @brief Bias matrix dimensions for each of the 4 dense layers.
 */
const dimensions bias_dims[] = {
        {128, 1},
        {64, 1},
        {20, 1},
        {10, 1}
};

/**
 * @brief Expected 2D image dimensions (`28 x 28`, flattened to `784` features).
 */
const dimensions img_dims = {28, 28};

/**
 * @brief Four-layer feed-forward network (`Dense` layers 1 through 4) for digit/vector inference.
 */
class MlpNetwork {
private:
    Dense layer1;
    Dense layer2;
    Dense layer3;
    Dense layer4;

public:
    /**
     * @brief Constructs the 4-layer MLP from arrays of weights, biases, and activation functions.
     *
     * @param weights Array of 4 weight matrices (`weights[0..3]`).
     * @param biases Array of 4 bias matrices (`biases[0..3]`).
     * @param activations Array of 4 activation function pointers (`activations[0..3]`).
     */
    MlpNetwork(const Matrix weights[], const Matrix biases[], const ActFunc activations[]);

    /**
     * @brief Runs forward inference through all 4 layers and returns the highest-scoring class.
     *
     * @param input Input feature matrix (typically a vectorized `784 x 1` image).
     * @return digit Struct containing `value` (`argmax`) and `probability` (`net_out[max_idx]`).
     */
    digit operator()(const Matrix& input) const;
};

#endif