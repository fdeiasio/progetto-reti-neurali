#include <algorithm>

#include "layer.hpp"
#include "game/math.hpp"

Layer::Layer(std::size_t input_size, std::size_t output_size, Rng& rng, bool use_relu)
    : input_size_(input_size), output_size_(output_size), use_relu_(use_relu)
    , weights_(input_size * output_size)
    , biases_(output_size, 0.0f)
    , weight_grads_(input_size * output_size, 0.0f)
    , bias_grads_(output_size, 0.0f)
    , last_input_(input_size)
    , last_output_(output_size)
{
    const float init_stddev = math::Sqrt(1.0f / static_cast<float>(input_size));
    for (float& weight : weights_) weight = rng.Normal(0, init_stddev);
}

std::vector<float> Layer::Forward(const std::vector<float>& input) {
    last_input_ = input;

    std::vector<float> output(output_size_);
    for (std::size_t neuron = 0; neuron < output_size_; neuron++) {
        const float* neuron_weights = &weights_[neuron * input_size_];

        float sum = biases_[neuron];
        for (std::size_t i = 0; i < input_size_; i++) sum += neuron_weights[i] * input[i];

        output[neuron] = use_relu_ ? std::max(0.0f, sum) : sum;
    }
    
    last_output_ = output;
    return output;
}

std::vector<float> Layer::Backward(const std::vector<float>& output_grad) {
    std::vector<float> input_grad(input_size_, 0.0f);

    for (std::size_t neuron = 0; neuron < output_size_; neuron++) {
        const float neuron_grad = (use_relu_ && last_output_[neuron] <= 0.0f) 
            ? 0.0f 
            : output_grad[neuron];

        bias_grads_[neuron] += neuron_grad;
        for (std::size_t i = 0; i < input_size_; i++) {
            weight_grads_[neuron * input_size_ + i] += neuron_grad * last_input_[i];
            input_grad[i]                           += neuron_grad * weights_[neuron * input_size_ + i];
        }
    }
    return input_grad;
}

void Layer::ZeroGrad() {
    std::fill(weight_grads_.begin(), weight_grads_.end(), 0.0f);
    std::fill(bias_grads_.begin(), bias_grads_.end(), 0.0f);
}

void Layer::SgdStep(float learning_rate, std::size_t batch_size) {
    const float scale = learning_rate / static_cast<float>(batch_size);
    for (std::size_t i = 0; i < weights_.size(); i++) weights_[i] -= scale * weight_grads_[i];
    for (std::size_t i = 0; i < biases_.size();  i++) biases_[i]  -= scale * bias_grads_[i];
}

bool Layer::Save(std::FILE* file) const {
    return std::fwrite(weights_.data(), sizeof(float), weights_.size(), file) == weights_.size()
        && std::fwrite(biases_.data(),  sizeof(float), biases_.size(),  file) == biases_.size();
}

bool Layer::Load(std::FILE* file) {
    return std::fread(weights_.data(), sizeof(float), weights_.size(), file) == weights_.size()
        && std::fread(biases_.data(),  sizeof(float), biases_.size(),  file) == biases_.size();
}
