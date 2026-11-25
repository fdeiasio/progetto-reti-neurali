#pragma once

#include <cstdint>
#include <random>

#include "config.hpp"

// All randomness goes through here so results are reproducible and portable:
// every stream is derived from kMasterSeed, and floats are built from raw
// engine bits (std::*_distribution differs between standard libraries).
using Rng = std::mt19937;

// Independent streams: add a new id here rather than sharing one Rng
enum RngStream : uint32_t {
    kStreamLander = 0,
    kStreamAgent  = 1,  // exploration and tie-breaking
};

// Stream `id`, optionally varied by `salt` (e.g. the episode number)
[[nodiscard]] Rng MakeRng(uint32_t id, uint32_t salt = 0);

// Uniform float in [lo, hi) from 24 raw bits
[[nodiscard]] float Uniform(Rng& rng, float lo, float hi);
