#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "layer.hpp"
#include "shared/rng.hpp"

class Mlp {
public:
    template <std::size_t N>
    Mlp(const std::array<std::size_t, N>& layerSizes, Rng& rng) : Mlp(layerSizes.data(), N, rng) {}

    std::vector<float> Forward(const std::vector<float>& input);
    void Backward(const std::vector<float>& outputGrad);

    void ZeroGrad();
    void AdamStep(float learningRate, std::size_t batchSize);
    void SgdStep(float learningRate, std::size_t batchSize);

    bool Save(const char* path) const;
    bool Load(const char* path);

private:
    Mlp(const std::size_t* layerSizes, std::size_t count, Rng& rng);

    std::vector<std::size_t> layerSizes_;
    std::vector<Layer>       layers_;
};
