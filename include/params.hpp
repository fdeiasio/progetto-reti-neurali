#pragma once

// Hyperparameters of the agent and its training: the values to tune.
// The game itself lives in config.hpp.

// ========================== TILE CODING ==================

// Each tiling has (kTilesPerDim + 1)^5 tiles, the extra one absorbs the shift
inline constexpr int kTilings     = 8;
inline constexpr int kTilesPerDim = 8;

// ========================== REWARD =======================

inline constexpr float kGamma = 0.99f;  // discount, also used by the shaping below

inline constexpr float kRewardWin   =  100;
inline constexpr float kRewardCrash = -100;  // any other way of finishing
// Must exceed (1 - kGamma) * worst potential (~0.08), or standing still pays
inline constexpr float kRewardStep  = -0.1f;

// potential = -(dist * d + vel * v + angle * a)
// d: distance to the pad / world width, v: speed / kMaxSpeed, a: |theta| / kMaxAngle
inline constexpr float kShapeDist  = 10;
inline constexpr float kShapeVel   = 5;
inline constexpr float kShapeAngle = 2;

// ========================== LEARNING =====================

// Split evenly over the active tiles
inline constexpr float kAlpha = 0.1f;

// ========================== EXPLORATION ==================

inline constexpr float kEpsilonStart = 1.0f;
inline constexpr float kEpsilonMin   = 0.05f;
inline constexpr float kEpsilonDecay = 0.9995f;  // per episode
