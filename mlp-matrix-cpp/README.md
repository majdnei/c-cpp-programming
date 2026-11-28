# Matrix Algebra & 4-Layer MLP Network (C++)

A C++ object-oriented implementation of a dense `Matrix` class with rule-of-three memory management, linear algebra operations, activation functions (`ReLU` and `Softmax`), dense layers (`Dense`), and a 4-layer feed-forward network (`MlpNetwork`).

## Overview
Implements heap-backed 2D matrices with bounds-checked indexing, operator overloading, matrix multiplication, transposition, vectorization, element-wise operations, and RREF, composed into a 4-layer neural network pipeline (`784 -> 128 -> 64 -> 20 -> 10`).

## Project Structure
* **`Matrix.h` / `Matrix.cpp`**: `Matrix` class implementing deep copy/assignment, destructor, arithmetic/stream operators, `transpose`, `vectorize`, `dot`, `norm`, `argmax`, `sum`, and `rref`.
* **`Activation.h` / `Activation.cpp`**: `activation::relu` and `activation::softmax` functions operating on `Matrix` objects.
* **`Dense.h` / `Dense.cpp`**: `Dense` layer encapsulating weight/bias matrices and an `ActFunc` callback to evaluate `activation((weights * input) + bias)`.
* **`MlpNetwork.h` / `MlpNetwork.cpp`**: `MlpNetwork` chaining four `Dense` layers and returning the predicted class (`digit`) via `argmax`.

## Compilation Example
Compile your C++ source files (along with your driver/main file if separate) using `g++`:
```bash
g++ -Wall -Wextra -Werror -std=c++17 Matrix.cpp Activation.cpp Dense.cpp MlpNetwork.cpp -o mlp_network