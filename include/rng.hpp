#pragma once

#include <cstddef>
#include <cstdint>
#include <random>

#include "config.hpp"

using Rng = std::mt19937;

enum RngStream : uint32_t {
    kStreamLander = 0,
    kStreamAgent  = 1, 
};

Rng MakeRng(uint32_t id, uint32_t salt = 0);
float Uniform(Rng& rng, float lo, float hi);
std::size_t UniformInt(Rng& rng, std::size_t lo, std::size_t hi);
