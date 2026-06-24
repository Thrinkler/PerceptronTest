//
// Created by Arturo Espejel on 22/06/26.
//

#include "perceptron.h"

#include <cmath>
#include <iostream>
#include <vector>
#include <numeric>


using namespace std;

perceptron::perceptron(int neuron_size, int neuron_num) {

    weights = vector<float>(neuron_size*neuron_num);
    bias = vector<float>(neuron_num);
    neuronSize = neuron_size;
    neuronNum = neuron_num;
}


vector <float> perceptron::predict(const std::vector<float>& inputs) const {
    vector<float> res;
    res.reserve(neuronNum);
    for (int i = 0; i < neuronNum; ++i) {
        auto inicio_fila = weights.begin() + (i * neuronSize);
        auto fin_fila = inicio_fila + neuronSize;

        float z = std::inner_product(inicio_fila, fin_fila, inputs.begin(), 0.0f);
        z += bias[i];
        res.push_back(1.0f/ (1.0f+ exp(-z)));
    }


    return res;
}

vector <float> perceptron::predict(const std::vector<float>& inputs, std::vector<float>& expected_res) {
    vector <float> results = predict(inputs);
    vector<float> errors(expected_res.size());
    for (int i = 0; i < neuronNum; ++i) {

        errors[i] = expected_res[i] - results[i];
        float gradient = results[i] * (1.0f - results[i]);
        bias[i] += blearningRate * errors[i] * gradient;


        for (int j = 0; j < neuronSize; j++) {
            weights[i*neuronSize + j] += wlearningRate * errors[i] * inputs[j] * gradient;
        }
    }

    return errors;
}

