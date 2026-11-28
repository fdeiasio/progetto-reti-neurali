#include <algorithm>
#include <cmath>

#include "tilecoder.hpp"

namespace {
constexpr std::size_t kShiftMul[TileCoder::kDims] = {1, 3, 5, 7, 2};
}  // namespace

TileCoder::Features TileCoder::Normalize(const Lander& l) {
    const float h = kGroundHeight - l.y;

    const float landRange  = 1000;
    const float landTime   = (-l.vy + std::sqrt(l.vy * l.vy + 2 * kGravity * h)) / kGravity;
    const float landOffset = l.x + l.vx * landTime - kPadCenter;

    return {
        math::Warp(landOffset, -landRange,  landRange,     math::SignedSqrt),
        math::Warp(h,                   0,  kGroundHeight, math::Sqrt),
        math::Warp(l.vx,       -kMaxSpeed,  kMaxSpeed,     math::SignedSqrt),
        math::Warp(l.vy,       -kMaxSpeed,  kMaxSpeed,     math::SignedSqrt),
        math::Warp(l.theta,    -kMaxAngle,  kMaxAngle,     math::SignedSqrt),
    };
}

TileCoder::Tiles TileCoder::Encode(const Features& f) {
    Tiles tiles{};
    for (std::size_t t = 0; t < kTilings; t++) {
        std::size_t index = 0;
        for (std::size_t d = 0; d < kDims; d++) {
            const float shift = static_cast<float>((t * kShiftMul[d]) % kTilings) / static_cast<float>(kTilings);
            const auto  cell  = std::min(static_cast<std::size_t>(f[d] * static_cast<float>(kTilesPerDim) + shift), kTilesPerDim);
            index = index * (kTilesPerDim + 1) + cell;
        }
        tiles[t] = t * kTilesPerTiling + index;
    }
    return tiles;
}
