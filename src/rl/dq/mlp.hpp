#pragma once

#include <cstddef>
#include <vector>

#include "layer.hpp"
#include "game/rng.hpp"

class Mlp {
public:
    Mlp(const std::vector<std::size_t>& layer_sizes, Rng& rng);

    std::vector<float> Forward(const std::vector<float>& input);
    void Backward(const std::vector<float>& output_grad);

    void ZeroGrad();
    void SgdStep(float learning_rate, std::size_t batch_size);

private:
    std::vector<Layer> layers_;
};
