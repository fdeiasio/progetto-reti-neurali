#include <algorithm>
#include <cmath>
#include <cstdio>

#include "tilecoder.hpp"

namespace {
// Clamps v to [lo, hi], rescales it to [0, 1], then applies `warp`, a monotonic map of [0, 1] onto itself
template <typename Fn>
float Warp(float v, float lo, float hi, Fn warp) {
    return warp(std::clamp((v - lo) / (hi - lo), 0.0f, 1.0f));
}

// Linear within `scale` of `center`, logarithmic beyond: the resolution near the
// target is set by `scale`, not by the range. Both in [0, 1] units.
auto AsinhAround(float center, float scale) {
    return [=](float u) {
        const float lo = std::asinh(-center / scale);
        const float hi = std::asinh((1 - center) / scale);
        return (std::asinh((u - center) / scale) - lo) / (hi - lo);
    };
}
}  // namespace

TileCoder::Features TileCoder::Normalize(const Lander& l) {
    const float padCentre    = (kWinStart + kWinEnd) / 2;
    const float padHalfWidth = (kWinEnd - kWinStart) / 2;
    return {
        Warp(l.x,                  0,          kWorldWidth,    AsinhAround(padCentre / kWorldWidth, padHalfWidth / kWorldWidth)),
        Warp(kGroundHeight - l.y,  0,          kGroundHeight,  AsinhAround(0, kLanderHeight / kGroundHeight)),
        Warp(l.vx,                 -kMaxSpeed, kMaxSpeed,      AsinhAround(0.5f, kVelThreshold / 2 / (2 * kMaxSpeed))),
        Warp(l.vy,                 -kMaxSpeed, kMaxSpeed,      AsinhAround(0.5f, kVelThreshold / 2 / (2 * kMaxSpeed))),
        Warp(l.theta,              -kMaxAngle, kMaxAngle,      AsinhAround(0.5f, kAngleThreshold / 2 / (2 * kMaxAngle))),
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