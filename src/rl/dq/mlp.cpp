#include <cassert>

#include "mlp.hpp"

Mlp::Mlp(const std::vector<std::size_t>& layer_sizes, Rng& rng) {
    assert(layer_sizes.size() >= 2);

    for (std::size_t i = 0; i + 1 < layer_sizes.size(); i++) {
        const bool is_output_layer = (i + 2 == layer_sizes.size());
        layers_.emplace_back(layer_sizes[i], layer_sizes[i + 1], rng, !is_output_layer);
    }
}

std::vector<float> Mlp::Forward(const std::vector<float>& input) {
    std::vector<float> activation = input;
    for (Layer& layer : layers_) activation = layer.Forward(activation);
    return activation;
}

void Mlp::Backward(const std::vector<float>& output_grad) {
    std::vector<float> grad = output_grad;
    for (std::size_t i = layers_.size(); i-- > 0;) grad = layers_[i].Backward(grad);
}

void Mlp::ZeroGrad() {
    for (Layer& layer : layers_) layer.ZeroGrad();
}

void Mlp::SgdStep(float learning_rate, std::size_t batch_size) {
    for (Layer& layer : layers_) layer.SgdStep(learning_rate, batch_size);
}
