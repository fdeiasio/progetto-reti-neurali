#pragma once

#include <cstddef>
#include <cstdint>
#include <random>

enum RngStream {
    kStreamLander = 0,
    kStreamAgent  = 1,
    kStreamInit   = 2,
    kStreamReplay = 3,
};

class Rng {
public:
    Rng(uint32_t master, int stream, int salt);

    float       Uniform(float lo, float hi);
    std::size_t UniformInt(std::size_t lo, std::size_t hi);
    float       Normal(float mu, float sigma);

private:
    // TODO: remove dependency from mt19937
    std::mt19937 engine_;
};

class RngFactory {
public:
    explicit RngFactory(uint32_t master) : master_(master) {}

    Rng Create(int stream, int salt = 0) const { return Rng{master_, stream, salt}; }

private:
    uint32_t master_;
};
