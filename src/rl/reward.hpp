#pragma once

#include "game/core.hpp"
#include "game/math.hpp"

inline constexpr int   kFrameSkip = 6;
inline constexpr float kGamma     = 0.99f;
inline constexpr float kGammaSkip = math::Pow(kGamma, kFrameSkip);

float Reward(const Lander& prev, const Lander& next);
