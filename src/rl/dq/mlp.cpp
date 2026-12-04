#include <cassert>
#include <cstdint>
#include <cstdio>

#include "mlp.hpp"

Mlp::Mlp(const std::size_t* layer_sizes, std::size_t count, Rng& rng) 
    : layer_sizes_(layer_sizes, layer_sizes + count) 
{
    assert(count >= 2);

    for (std::size_t i = 0; i + 1 < count; i++) {
        const bool is_output_layer = (i + 2 == count);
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

void Mlp::AdamStep(float learning_rate, std::size_t batch_size) {
    for (Layer& layer : layers_) layer.AdamStep(learning_rate, batch_size);
}

void Mlp::SgdStep(float learning_rate, std::size_t batch_size) {
    for (Layer& layer : layers_) layer.SgdStep(learning_rate, batch_size);
}

bool Mlp::Save(const char* path) const {
    std::FILE* file = std::fopen(path, "wb");
    if (!file) return false;

    const std::uint32_t count = static_cast<std::uint32_t>(layer_sizes_.size());
    bool ok = std::fwrite(&count, sizeof(count), 1, file) == 1;
    for (std::size_t size : layer_sizes_) {
        const std::uint32_t value = static_cast<std::uint32_t>(size);
        ok = ok && std::fwrite(&value, sizeof(value), 1, file) == 1;
    }
    for (const Layer& layer : layers_) ok = ok && layer.Save(file);

    std::fclose(file);
    return ok;
}

bool Mlp::Load(const char* path) {
    std::FILE* file = std::fopen(path, "rb");
    if (!file) return false;

    std::uint32_t count = 0;
    bool ok = std::fread(&count, sizeof(count), 1, file) == 1 && count == layer_sizes_.size();
    for (std::size_t i = 0; ok && i < layer_sizes_.size(); i++) {
        std::uint32_t value = 0;
        ok = std::fread(&value, sizeof(value), 1, file) == 1 && value == layer_sizes_[i];
    }
    for (Layer& layer : layers_) ok = ok && layer.Load(file);

    std::fclose(file);
    return ok;
}
