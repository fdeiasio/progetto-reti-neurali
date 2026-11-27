#pragma once

#include <cmath>

#include "game/config.hpp"
#include "params.hpp"
#include "game/core.hpp"

// Reward of one decision (kFrameSkip frames); potential-based shaping: gamma^k * phi(next) - phi(prev)
inline float Potential(const Lander& l) {
    const float d    = std::hypot(l.x - kPadCenter, l.y - kGroundHeight) / kWorldWidth;
    const float v    = std::hypot(l.vx, l.vy) / kMaxSpeed;
    const float a    = std::fabs(l.theta) / kMaxAngle;
    return -(kShapeDist * d + kShapeVel * v + kShapeAngle * a);
}

inline float Reward(const Lander& prev, const Lander& next) {
    float r = kRewardStep * kFrameSkip + kGammaSkip * Potential(next) - Potential(prev);
    if (next.status == Status::Won)       r += kRewardWin;
    else if (next.status == Status::Lost) r += kRewardCrash;
    return r;
}
