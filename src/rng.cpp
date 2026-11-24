#include "rng.hpp"

Rng MakeRng(uint32_t id, uint32_t salt) {
    std::seed_seq seed{kMasterSeed, id, salt};
    return Rng{seed};
}

float Uniform(Rng& rng, float lo, float hi) {
    return lo + (hi - lo) * static_cast<float>(rng() >> 8) * (1.0f / 16777216.0f);
}
