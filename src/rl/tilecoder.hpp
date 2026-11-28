#pragma once

#include <array>
#include <cstddef>

#include "params.hpp"
#include "game/core.hpp"
#include "game/math.hpp"

class TileCoder {
public:
    static constexpr std::size_t kDims = 5;  

    static constexpr std::size_t kTilesPerTiling = math::Pow(kTilesPerDim + 1, kDims);
    static constexpr std::size_t kNumTiles       = kTilings * kTilesPerTiling;

    using Features = std::array<float, kDims>; 
    using Tiles    = std::array<std::size_t, kTilings>; 

    static Features Normalize(const Lander& l);
    static Tiles    Encode(const Features& f);
    static Tiles    Encode(const Lander& l) { return Encode(Normalize(l)); }
};
