#pragma once

#include <array>
#include <cstddef>

#include "rl/features.hpp"
#include "qparams.hpp"

class TileCoder {
public:
    using Tiles = std::array<std::size_t, q::kTilings>;

    static Tiles Encode(const Features& f);
};
