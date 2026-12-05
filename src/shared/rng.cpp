#include <cmath>

#include "rng.hpp"

Rng::Rng(RngStream stream)
    : engine_{(uint64_t{kMasterSeed} << 32) ^ (uint64_t{static_cast<uint32_t>(stream)} << 24)} {}

float Rng::Uniform(float lo, float hi) {
    return lo + (hi - lo) * static_cast<float>(engine_() >> 40) * (1.0f / 16777216.0f);
}

std::size_t Rng::UniformInt(std::size_t lo, std::size_t hi) {
    return lo + engine_() % (hi - lo);
}

float Rng::Normal(float mu, float sigma) {
    const float u1 = 1.0f - Uniform(0, 1);
    const float u2 = Uniform(0, 1);
    return mu + sigma * std::sqrt(-2.0f * std::log(u1)) * std::cos(6.2831853f * u2);
}
