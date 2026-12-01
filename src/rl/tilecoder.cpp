#include <algorithm>
#include <cmath>

#include "tilecoder.hpp"

namespace {
constexpr auto kShifts = [] {
    std::array<std::array<float, kDims>, kTilings> s{};
    for (std::size_t t = 0; t < kTilings; t++)
        for (std::size_t d = 0; d < kDims; d++)
            s[t][d] = static_cast<float>((t * kShiftMul[d]) % kTilings) / kTilings;
    return s;
}();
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
    Tiles tiles(kTilings);
    for (std::size_t t = 0; t < kTilings; t++) {
        std::size_t index = 0;
        for (std::size_t d = 0; d < kDims; d++) {
            const auto cell = std::min(static_cast<std::size_t>(f[d] * static_cast<float>(kTilesPerDim) + kShifts[t][d]), kTilesPerDim);
            index = index * (kTilesPerDim + 1) + cell;
        }
        tiles[t] = t * kTilesPerTiling + index;
    }
    return tiles;
}
