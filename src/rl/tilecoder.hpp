#pragma once

#include <array>
#include <cstddef>

#include "game/config.hpp"
#include "params.hpp"
#include "game/core.hpp"

namespace detail {
constexpr std::size_t Pow(std::size_t base, std::size_t exp) {
    std::size_t result = 1;
    for (std::size_t i = 0; i < exp; i++) result *= base;
    return result;
}
}  // namespace detail

// Maps a lander state to the tiles it activates, one per tiling
class TileCoder {
public:
    static constexpr std::size_t kDims = 5;  // dx, height, vx, vy, theta

    static constexpr std::size_t kTilesPerTiling = detail::Pow(kTilesPerDim + 1, kDims);
    static constexpr std::size_t kNumTiles = kTilings * kTilesPerTiling;

    using Features = std::array<float, kDims>;  // each in [0, 1]
    using Tiles    = std::array<std::size_t, kTilings>;  // indices in [0, kNumTiles)

    static Features Normalize(const Lander& l);
    static Tiles    Encode(const Features& f);
    static Tiles    Encode(const Lander& l) { return Encode(Normalize(l)); }
};
