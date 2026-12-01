#pragma once

#include <array>
#include <cstddef>

#include "game/core.hpp"

inline constexpr std::size_t kDims = 5;

using Features = std::array<float, kDims>;

Features Normalize(const Lander& l);
