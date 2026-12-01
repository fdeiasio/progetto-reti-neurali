#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "rl/features.hpp"
#include "qparams.hpp"

class TileCoder {
public:
    using Tiles = std::vector<std::size_t>;

    static Tiles Encode(const Features& f);
};
