//
// Created by Arturo Espejel on 22/06/26.
//

#ifndef PERCEPTRON_PERCEPTRON_H
#define PERCEPTRON_PERCEPTRON_H
#include <vector>

class perceptron {
    private:
    std::vector<float> weights;
    std::vector<float> bias;
    float blearningRate = 0.1f;
    float wlearningRate = 0.001f;

    int neuronSize;
    int neuronNum;

    public:
    perceptron(int neuron_size, int neuron_num);
    [[nodiscard]] std::vector<float> predict(const std::vector<float>& augmented_inputs) const;
    std::vector<float> predict(const std::vector<float>& augmented_inputs, std::vector<float>&  expected_res);
};


#endif //PERCEPTRON_PERCEPTRON_H