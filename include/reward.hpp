#pragma once

#include <cmath>

#include "config.hpp"
#include "core.hpp"

// Potential-based shaping: reward gamma * phi(next) - phi(prev)
[[nodiscard]] inline float Potential(const Lander& l) {
    const float padX = (kWinStart + kWinEnd) / 2;
    const float d    = std::hypot(l.x - padX, l.y - kGroundHeight) / kWorldWidth;
    const float v    = std::hypot(l.vx, l.vy) / kMaxSpeed;
    const float a    = std::fabs(l.theta) / kMaxAngle;
    return -(kShapeDist * d + kShapeVel * v + kShapeAngle * a);
}

[[nodiscard]] inline float Reward(const Lander& prev, const Lander& next) {
    float r = kRewardStep + kGamma * Potential(next) - Potential(prev);
    if (IsSuccess(next.status))   r += kRewardWin;
    else if (IsFinished(next.status)) r += kRewardCrash;
    return r;
}
