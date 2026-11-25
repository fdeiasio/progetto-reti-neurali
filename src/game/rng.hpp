#pragma once

#include <cstddef>
#include <cstdint>
#include <random>

#include "config.hpp"

enum RngStream {
    kStreamLander = 0,
    kStreamAgent  = 1,
};

class Rng {
public:
    // Stream `id` of the master seed, optionally varied by `salt`
    explicit Rng(int id, int salt = 0);

    // Uniform float in [lo, hi)
    float Uniform(float lo, float hi);

    // Uniform integer in [lo, hi)
    std::size_t UniformInt(std::size_t lo, std::size_t hi);

private:
    std::mt19937 engine_;
};
