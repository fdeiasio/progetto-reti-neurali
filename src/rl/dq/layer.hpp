#pragma once

#include <cstddef>
#include <cstdio>
#include <vector>

#include "shared/rng.hpp"

class Layer {
public:
    Layer(std::size_t input_size, std::size_t output_size, Rng& rng, bool use_relu = true);

    std::vector<float> Forward(const std::vector<float>& input);
    std::vector<float> Backward(const std::vector<float>& output_grad);

    void ZeroGrad();

    void AdamStep(float learning_rate, std::size_t batch_size);
    void SgdStep(float learning_rate, std::size_t batch_size);

    bool Save(std::FILE* file) const;
    bool Load(std::FILE* file);

private:
    std::size_t input_size_;
    std::size_t output_size_;
    bool        use_relu_;

    std::vector<float> weights_;
    std::vector<float> biases_;
    std::vector<float> weight_grads_;
    std::vector<float> bias_grads_;

    std::vector<float> weight_mean_;
    std::vector<float> weight_var_;
    std::vector<float> bias_mean_;
    std::vector<float> bias_var_;
    int                adam_steps_ = 0;

    std::vector<float> last_input_;
    std::vector<float> last_output_;
};
