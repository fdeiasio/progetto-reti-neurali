#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>

#include "rl/actions.hpp"
#include "rl/features.hpp"
#include "shared/math.hpp"

namespace q {

// ========================== TILE CODING ==================
inline constexpr std::size_t kTilings         = 16;
inline constexpr std::size_t kTilesPerDim     = 8;
inline constexpr std::size_t kShiftMul[kDims] = {1, 3, 5, 7, 9};
inline constexpr std::size_t kTilesPerTiling  = math::Pow(kTilesPerDim + 1, kDims);
inline constexpr std::size_t kNumTiles        = kTilings * kTilesPerTiling;

// ========================== LEARNING =====================
inline constexpr float kGamma         = 0.99f;
inline constexpr float kGammaSkip     = math::Pow(kGamma, kFrameSkip);
inline constexpr float kAlphaStart    = 0.5f;
inline constexpr float kAlphaMin      = 0.001f;
inline constexpr int   kAlphaEpisodes = 1000000;

inline float Alpha(int episode) {
    const float progress = std::min(1.0f, static_cast<float>(episode) / kAlphaEpisodes);
    return kAlphaStart - (kAlphaStart - kAlphaMin) * progress;
}

// ========================== EXPLORATION ==================
inline constexpr float kEpsilonStart    = 1.0f;
inline constexpr float kEpsilonMin      = 0.001f;
inline constexpr int   kEpsilonEpisodes = 600000;

inline float Epsilon(int episode) {
    const float progress = static_cast<float>(episode) / kEpsilonEpisodes;
    return std::max(kEpsilonMin, kEpsilonStart * std::pow(kEpsilonMin / kEpsilonStart, progress));
}

// ========================== TRAINING =====================
inline constexpr int         kMaxEpisodes = 1000000;
inline constexpr int         kReportEvery = 10000;
inline constexpr const char* kWeightsPath = "weights/q.bin";

}  // namespace q
