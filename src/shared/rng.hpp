#pragma once

#include <cstddef>
#include <cstdint>

inline constexpr uint32_t kMasterSeed = 42;

// One independent sequence per use, so changing one never shifts the others
enum RngStream {
    kStreamPlay       = 0,
    kStreamAgent      = 1,
    kStreamInit       = 2,
    kStreamReplay     = 3,
    kStreamValidation = 4,
    kStreamTest       = 5,
    kStreamTrain      = 6,
};

// SplitMix64: seeding is one assignment (mt19937 + seed_seq cost ~18% of q training)
// Steele, Lea, Flood, "Fast Splittable Pseudorandom Number Generators", OOPSLA 2014;
// constants from https://prng.di.unimi.it/splitmix64.c
struct SplitMix64 {
    using result_type = uint64_t;
    static constexpr result_type min() { return 0; }
    static constexpr result_type max() { return UINT64_MAX; }

    result_type operator()() {
        uint64_t z = (state += 0x9E3779B97F4A7C15ull);
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
        return z ^ (z >> 31);
    }

    uint64_t state;
};

class Rng {
public:
    explicit Rng(RngStream stream);

    float       Uniform(float lo, float hi);
    std::size_t UniformInt(std::size_t lo, std::size_t hi);
    float       Normal(float mu, float sigma);

private:
    SplitMix64 engine_;
};
