#pragma once

#include <array>
#include <cstddef>

#include "params.hpp"
#include "game/core.hpp"
#include "game/math.hpp"

class TileCoder {
public:
    using Features = std::array<float, kDims>; 
    using Tiles    = std::array<std::size_t, kTilings>; 

    static Features Normalize(const Lander& l);
    static Tiles    Encode(const Features& f);
    static Tiles    Encode(const Lander& l) { return Encode(Normalize(l)); }
};
