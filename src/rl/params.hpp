#pragma once

#include <algorithm>
#include <cmath>

#include "game/config.hpp"

// Hyperparameters of the agent and its training: the values to tune.
// The game itself lives in config.hpp.

// ========================== TILE CODING ==================

// Each tiling has (kTilesPerDim + 1)^5 tiles, the extra one absorbs the shift
inline constexpr int kTilings     = 8;
inline constexpr int kTilesPerDim = 8;

// ========================== REWARD =======================

inline constexpr float kGamma = 0.99f;  // discount, also used by the shaping below

inline constexpr float kRewardWin   =  10;
inline constexpr float kRewardCrash = -10;  // any other way of finishing
// Must exceed (1 - kGamma) * worst potential (~0.008), or standing still pays
inline constexpr float kRewardStep  = -0.01f;

// potential = -(dist * d + vel * v + angle * a)
// d: distance to the pad / world width, v: speed / kMaxSpeed, a: |theta| / kMaxAngle
inline constexpr float kShapeDist  = 1;
inline constexpr float kShapeVel   = 0.5f;
inline constexpr float kShapeAngle = 0.2f;

// ========================== LEARNING =====================

// Split evenly over the active tiles; decays linearly to kAlphaMin over kAlphaEpisodes, then stays there
inline constexpr float kAlphaStart    = 0.1f;
inline constexpr float kAlphaMin      = 0.001f;
inline constexpr int   kAlphaEpisodes = 1000000;

// ========================== EXPLORATION ==================

// Epsilon decays exponentially to kEpsilonMin over kEpsilonEpisodes, then stays there
inline constexpr float kEpsilonStart    = 1.0f;
inline constexpr float kEpsilonMin      = 0.01f;
inline constexpr int   kEpsilonEpisodes = 400000;

// ========================== SCHEDULES ====================

inline float Epsilon(int episode) {
    const float progress = static_cast<float>(episode) / kEpsilonEpisodes;
    return std::max(kEpsilonMin, kEpsilonStart * std::pow(kEpsilonMin / kEpsilonStart, progress));
}

inline float Alpha(int episode) {
    const float progress = std::min(1.0f, static_cast<float>(episode) / kAlphaEpisodes);
    return kAlphaStart - (kAlphaStart - kAlphaMin) * progress;
}
