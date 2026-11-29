#include "rng.hpp"

Rng::Rng(uint32_t master, int stream, int salt) {
    std::seed_seq seed{master, static_cast<uint32_t>(stream), static_cast<uint32_t>(salt)};
    engine_.seed(seed);
}

float Rng::Uniform(float lo, float hi) {
    return lo + (hi - lo) * static_cast<float>(engine_() >> 8) * (1.0f / 16777216.0f);
}

std::size_t Rng::UniformInt(std::size_t lo, std::size_t hi) {
    return lo + engine_() % (hi - lo);
}

float Rng::Normal(float mu, float sigma) {
    // TODO: implement it in a portable way
    std::normal_distribution<float> normal(mu, sigma);
    return normal(engine_);
}
