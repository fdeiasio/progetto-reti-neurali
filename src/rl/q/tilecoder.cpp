#include <algorithm>

#include "tilecoder.hpp"

namespace {
constexpr auto kShifts = [] {
    std::array<std::array<float, kDims>, q::kTilings> s{};
    for (std::size_t t = 0; t < q::kTilings; t++)
        for (std::size_t d = 0; d < kDims; d++)
            s[t][d] = static_cast<float>((t * q::kShiftMul[d]) % q::kTilings) / q::kTilings;
    return s;
}();
}  // namespace

TileCoder::Tiles TileCoder::Encode(const Features& f) {
    Tiles tiles(q::kTilings);
    for (std::size_t t = 0; t < q::kTilings; t++) {
        std::size_t index = 0;
        for (std::size_t d = 0; d < kDims; d++) {
            const auto cell = std::min(static_cast<std::size_t>(f[d] * static_cast<float>(q::kTilesPerDim) + kShifts[t][d]), q::kTilesPerDim);
            index = index * (q::kTilesPerDim + 1) + cell;
        }
        tiles[t] = t * q::kTilesPerTiling + index;
    }
    return tiles;
}
