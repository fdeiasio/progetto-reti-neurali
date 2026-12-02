#pragma once

#include <cstddef>
#include <vector>

#include "game/core.hpp"

inline constexpr std::size_t kDims = 5;

using Features = std::vector<float>;

Features Normalize(const Lander& l);
Features NormalizeSigned(const Lander& l);
