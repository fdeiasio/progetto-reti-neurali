#include "rng.hpp"

Rng::Rng(int id, int salt) {
    std::seed_seq seed{static_cast<uint32_t>(kMasterSeed), static_cast<uint32_t>(id), static_cast<uint32_t>(salt)};
    engine_.seed(seed);
}

float Rng::Uniform(float lo, float hi) {
    return lo + (hi - lo) * static_cast<float>(engine_() >> 8) * (1.0f / 16777216.0f);
}

std::size_t Rng::UniformInt(std::size_t lo, std::size_t hi) {
    return lo + engine_() % (hi - lo);
}
