#include <algorithm>
#include <cmath>
#include <cstdio>

#include "tilecoder.hpp"

namespace {
// Clamps v to [lo, hi] and rescales it to [0, 1]
float Unit(float v, float lo, float hi) { return std::clamp((v - lo) / (hi - lo), 0.0f, 1.0f); }
}  // namespace

TileCoder::Features TileCoder::Normalize(const Lander& l) {
    return {
        Unit(l.x,                 0,          kWorldWidth),
        Unit(kGroundHeight - l.y, 0,          kGroundHeight),
        Unit(l.vx,                -kMaxSpeed, kMaxSpeed),
        Unit(l.vy,                -kMaxSpeed, kMaxSpeed),
        Unit(l.theta,             -kMaxAngle, kMaxAngle),
    };
}

TileCoder::Tiles TileCoder::Encode(const Features& f) {
    Tiles tiles{};
    for (std::size_t t = 0; t < kTilings; t++) {
        std::size_t index = 0;
        for (std::size_t d = 0; d < kDims; d++) {
            // odd multiples per dimension so the shifts do not line up
            const float shift = static_cast<float>((t * (2 * d + 1)) % kTilings) / static_cast<float>(kTilings);
            const auto  cell  = std::min(static_cast<std::size_t>(f[d] * static_cast<float>(kTilesPerDim) + shift), kTilesPerDim);
            index = index * (kTilesPerDim + 1) + cell;
        }
        tiles[t] = t * kTilesPerTiling + index;
    }
    return tiles;
}