#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "layer.hpp"
#include "shared/rng.hpp"

class Mlp {
public:
    template <std::size_t N>
    Mlp(const std::array<std::size_t, N>& layer_sizes, Rng& rng) : Mlp(layer_sizes.data(), N, rng) {}

    std::vector<float> Forward(const std::vector<float>& input);
    void Backward(const std::vector<float>& output_grad);

    void ZeroGrad();
    void AdamStep(float learning_rate, std::size_t batch_size);
    void SgdStep(float learning_rate, std::size_t batch_size);

    bool Save(const char* path) const;
    bool Load(const char* path);

private:
    Mlp(const std::size_t* layer_sizes, std::size_t count, Rng& rng);

    std::vector<std::size_t> layer_sizes_;
    std::vector<Layer>       layers_;
};
