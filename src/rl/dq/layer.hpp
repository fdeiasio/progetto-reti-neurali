#pragma once

#include <cstddef>
#include <cstdio>
#include <vector>

#include "shared/rng.hpp"

class Layer {
public:
    Layer(std::size_t inputSize, std::size_t outputSize, Rng& rng, bool useRelu = true);

    std::vector<float> Forward(const std::vector<float>& input);
    std::vector<float> Backward(const std::vector<float>& outputGrad);

    void ZeroGrad();

    void AdamStep(float learningRate, std::size_t batchSize);
    void SgdStep(float learningRate, std::size_t batchSize);

    bool Save(std::FILE* file) const;
    bool Load(std::FILE* file);

private:
    std::size_t inputSize_;
    std::size_t outputSize_;
    bool        useRelu_;

    std::vector<float> weights_;
    std::vector<float> biases_;
    std::vector<float> weightGrads_;
    std::vector<float> biasGrads_;

    std::vector<float> weightMean_;
    std::vector<float> weightVar_;
    std::vector<float> biasMean_;
    std::vector<float> biasVar_;
    int                adamSteps_ = 0;

    std::vector<float> lastInput_;
    std::vector<float> lastOutput_;
};
