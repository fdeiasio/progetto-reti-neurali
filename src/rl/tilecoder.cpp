#include <algorithm>
#include <cstdio>

#include "tilecoder.hpp"

namespace {
float Unit(float v, float lo, float hi) { return std::clamp((v - lo) / (hi - lo), 0.0f, 1.0f); }
}  // namespace

TileCoder::Features TileCoder::Normalize(const Lander& l) {
    return {
        Unit(l.x,     0,          kWorldWidth),
        Unit(l.y,     0,          kGroundHeight),
        Unit(l.vx,    -kMaxSpeed, kMaxSpeed),
        Unit(l.vy,    -kMaxSpeed, kMaxSpeed),
        Unit(l.theta, -kMaxAngle, kMaxAngle),
    };
}

TileCoder::Tiles TileCoder::Encode(const Features& f) {
    Tiles tiles{};
    for (int t = 0; t < kTilings; t++) {
        uint32_t index = 0;
        for (int d = 0; d < kDims; d++) {
            // odd multiples per dimension so the shifts do not line up
            const float shift = static_cast<float>((t * (2 * d + 1)) % kTilings) / kTilings;
            const int   cell  = std::min(static_cast<int>(f[d] * kTilesPerDim + shift), kTilesPerDim);
            index = index * (kTilesPerDim + 1) + static_cast<uint32_t>(cell);
        }
        tiles[t] = static_cast<uint32_t>(t) * kTilesPerTiling + index;
    }
    return tiles;
}