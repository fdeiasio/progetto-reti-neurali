#pragma once

#include <cstddef>
#include <cstdint>
#include <random>

enum RngStream {
    kStreamLander = 0,
    kStreamAgent  = 1,
};

// Generates the actual numbers: one independent sequence
class Rng {
public:
    Rng(uint32_t master, int stream, int salt);

    // Uniform float in [lo, hi)
    float Uniform(float lo, float hi);

    // Uniform integer in [lo, hi)
    std::size_t UniformInt(std::size_t lo, std::size_t hi);

private:
    std::mt19937 engine_;
};

// Holds the master seed and creates the generators: same seed, stream and salt, same sequence
class RngFactory {
public:
    explicit RngFactory(uint32_t master) : master_(master) {}

    // Generator for `stream` of the master seed, optionally varied by `salt`
    Rng Create(int stream, int salt = 0) const { return Rng{master_, stream, salt}; }

private:
    uint32_t master_;
};
