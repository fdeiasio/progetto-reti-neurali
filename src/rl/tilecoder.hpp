#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "params.hpp"
#include "game/core.hpp"
#include "game/math.hpp"

class TileCoder {
public:
    using Features = std::vector<float>; 
    using Tiles    = std::vector<std::size_t>; 

    static Features Normalize(const Lander& l);
    static Tiles    Encode(const Features& f);
    static Tiles    Encode(const Lander& l) { return Encode(Normalize(l)); }
};
