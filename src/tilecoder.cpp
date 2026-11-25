#include <algorithm>
#include <cstdio>

#include "tilecoder.hpp"

namespace {
float Unit(float v, float lo, float hi) { return std::clamp((v - lo) / (hi - lo), 0.0f, 1.0f); }
}  // namespace

TileCoder::Features TileCoder::Normalize(const Lander& l) {
    return {
        Unit(l.x,     0,                 kWorldWidth),
        Unit(l.y,     0,                 kGroundHeight),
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
            // Tiling t is shifted by a fraction of a tile; odd multiples per dimension
            // (1, 3, 5, ...) keep the shifts of different dimensions from lining up
            const float shift = static_cast<float>((t * (2 * d + 1)) % kTilings) / kTilings;
            const int   cell  = std::min(static_cast<int>(f[d] * kTilesPerDim + shift), kTilesPerDim);
            index = index * (kTilesPerDim + 1) + static_cast<uint32_t>(cell);
        }
        tiles[t] = static_cast<uint32_t>(t) * kTilesPerTiling + index;
    }
    return tiles;
}

void TileCoder::Print(const Lander& l) {
    const Features f     = Normalize(l);
    const Tiles    tiles = Encode(f);

    std::printf("features  x=%.3f y=%.3f vx=%.3f vy=%.3f theta=%.3f\n", f[0], f[1], f[2], f[3], f[4]);
    for (int t = 0; t < kTilings; t++) {
        // Undo the mixed-radix index: the last dimension is the least significant digit
        uint32_t rest = tiles[t] % kTilesPerTiling;
        uint32_t cell[kDims];
        for (int d = kDims - 1; d >= 0; d--) {
            cell[d] = rest % (kTilesPerDim + 1);
            rest   /= kTilesPerDim + 1;
        }
        std::printf("tiling %d  tile %6u  cells x=%u y=%u vx=%u vy=%u theta=%u\n",
                    t, tiles[t], cell[0], cell[1], cell[2], cell[3], cell[4]);
    }
}
