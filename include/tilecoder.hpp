#pragma once

#include <array>
#include <cstdint>

#include "config.hpp"
#include "core.hpp"

namespace detail {
constexpr uint32_t Pow(uint32_t base, int exp) {
    uint32_t result = 1;
    for (int i = 0; i < exp; i++) result *= base;
    return result;
}
}  // namespace detail

// Maps a lander state to the tiles it activates, one per tiling. The tiles are fixed,
// so an index always means the same region of state space. Q(s, a) is then the sum of
// weights[a][tile] over the active tiles (the weights live in the learner, not here).
class TileCoder {
public:
    static constexpr int kDims = 5;  // x, y, vx, vy, theta

    static constexpr uint32_t kTilesPerTiling = detail::Pow(kTilesPerDim + 1, kDims);
    static constexpr uint32_t kNumTiles = kTilings * kTilesPerTiling;

    using Features = std::array<float, kDims>;  // each in [0, 1]
    using Tiles    = std::array<uint32_t, kTilings>;  // indices in [0, kNumTiles)

    [[nodiscard]] static Features Normalize(const Lander& l);
    [[nodiscard]] static Tiles    Encode(const Features& f);
    [[nodiscard]] static Tiles    Encode(const Lander& l) { return Encode(Normalize(l)); }

    // Debug: print the features and, per tiling, the tile index and its cell in each dimension
    static void Print(const Lander& l);
};
