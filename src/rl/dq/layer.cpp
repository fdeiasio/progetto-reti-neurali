#include <algorithm>
#include <cmath>

#include "layer.hpp"
#include "dqparams.hpp"
#include "shared/math.hpp"

Layer::Layer(std::size_t inputSize, std::size_t outputSize, Rng& rng, bool useRelu)
    : inputSize_(inputSize), outputSize_(outputSize), useRelu_(useRelu)
    , weights_(inputSize * outputSize)
    , biases_(outputSize, 0.0f)
    , weightGrads_(inputSize * outputSize, 0.0f)
    , biasGrads_(outputSize, 0.0f)
    , weightMean_(inputSize * outputSize, 0.0f)
    , weightVar_(inputSize * outputSize, 0.0f)
    , biasMean_(outputSize, 0.0f)
    , biasVar_(outputSize, 0.0f)
    , lastInput_(inputSize)
    , lastOutput_(outputSize)
{
    const float initStddev = math::Sqrt(1.0f / static_cast<float>(inputSize));
    for (float& weight : weights_) weight = rng.Normal(0, initStddev);
}

std::vector<float> Layer::Forward(const std::vector<float>& input) {
    lastInput_ = input;

    std::vector<float> output(outputSize_);
    for (std::size_t neuron = 0; neuron < outputSize_; neuron++) {
        const float* neuronWeights = &weights_[neuron * inputSize_];

        float sum = biases_[neuron];
        for (std::size_t i = 0; i < inputSize_; i++) sum += neuronWeights[i] * input[i];

        output[neuron] = useRelu_ ? std::max(0.0f, sum) : sum;
    }

    lastOutput_ = output;
    return output;
}

std::vector<float> Layer::Backward(const std::vector<float>& outputGrad) {
    std::vector<float> inputGrad(inputSize_, 0.0f);

    for (std::size_t neuron = 0; neuron < outputSize_; neuron++) {
        const float neuronGrad = (useRelu_ && lastOutput_[neuron] <= 0.0f)
            ? 0.0f
            : outputGrad[neuron];
        if (neuronGrad == 0.0f) continue;  // ReLU off, or an action not taken: adds nothing

        biasGrads_[neuron] += neuronGrad;
        for (std::size_t i = 0; i < inputSize_; i++) {
            weightGrads_[neuron * inputSize_ + i] += neuronGrad * lastInput_[i];
            inputGrad[i]                           += neuronGrad * weights_[neuron * inputSize_ + i];
        }
    }
    return inputGrad;
}

void Layer::ZeroGrad() {
    std::fill(weightGrads_.begin(), weightGrads_.end(), 0.0f);
    std::fill(biasGrads_.begin(), biasGrads_.end(), 0.0f);
}

namespace {

// Keeps sqrt's input normal: -ffast-math turns sqrt into rsqrtps, which reads denormals as 0 and gives inf, then NaN
constexpr float kVarFloor = 1e-30f;

void AdamUpdate(std::vector<float>& params, const std::vector<float>& grads,
                std::vector<float>& mean, std::vector<float>& var,
                float learningRate, float batchSize, int step) {
    const float meanCorrection = 1.0f - std::pow(dq::kAdamBeta1, step);
    const float varCorrection  = 1.0f - std::pow(dq::kAdamBeta2, step);

    for (std::size_t i = 0; i < params.size(); i++) {
        const float grad = grads[i] / batchSize;
        mean[i] = dq::kAdamBeta1 * mean[i] + (1.0f - dq::kAdamBeta1) * grad;
        var[i]  = dq::kAdamBeta2 * var[i]  + (1.0f - dq::kAdamBeta2) * grad * grad;
        params[i] -= learningRate * (mean[i] / meanCorrection) / (std::sqrt(var[i] / varCorrection + kVarFloor) + dq::kAdamEpsilon);
    }
}

}  // namespace

void Layer::AdamStep(float learningRate, std::size_t batchSize) {
    adamSteps_++;
    const float batch = static_cast<float>(batchSize);
    AdamUpdate(weights_, weightGrads_, weightMean_, weightVar_, learningRate, batch, adamSteps_);
    AdamUpdate(biases_,  biasGrads_,   biasMean_,   biasVar_,   learningRate, batch, adamSteps_);
}

void Layer::SgdStep(float learningRate, std::size_t batchSize) {
    const float step = learningRate / static_cast<float>(batchSize);
    for (std::size_t i = 0; i < weights_.size(); i++) weights_[i] -= step * weightGrads_[i];
    for (std::size_t i = 0; i < biases_.size(); i++)  biases_[i]  -= step * biasGrads_[i];
}

bool Layer::Save(std::FILE* file) const {
    return std::fwrite(weights_.data(), sizeof(float), weights_.size(), file) == weights_.size()
        && std::fwrite(biases_.data(),  sizeof(float), biases_.size(),  file) == biases_.size();
}

bool Layer::Load(std::FILE* file) {
    return std::fread(weights_.data(), sizeof(float), weights_.size(), file) == weights_.size()
        && std::fread(biases_.data(),  sizeof(float), biases_.size(),  file) == biases_.size();
}
