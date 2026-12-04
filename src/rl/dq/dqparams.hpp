#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

#include "rl/actions.hpp"
#include "rl/features.hpp"
#include "shared/math.hpp"

namespace dq {

// ========================== NETWORK ======================
inline constexpr std::size_t kHiddenSize = 64;

inline constexpr std::array<std::size_t, 4> kLayerSizes = {kDims, kHiddenSize, kHiddenSize, kNumActions};

// ========================== LEARNING =====================
// Landing takes ~70 decisions: 0.99 (per frame) hides the win reward that far out and the agent learns to hover
inline constexpr float       kGamma            = 0.998f;
inline constexpr float       kGammaSkip        = math::Pow(kGamma, kFrameSkip);
inline constexpr float       kLearningRate     = 0.0003f;
inline constexpr float       kHuberClip        = 1.0f;
inline constexpr std::size_t kBatchSize        = 32;
inline constexpr std::size_t kReplayCapacity   = 300000;
inline constexpr std::size_t kWarmupSize       = 5000;
inline constexpr std::size_t kTrainEvery       = 4;
inline constexpr std::size_t kTargetSyncEvery  = 4000;

inline constexpr float       kAdamBeta1        = 0.9f;
inline constexpr float       kAdamBeta2        = 0.999f;
inline constexpr float       kAdamEpsilon      = 1e-8f;

inline constexpr std::size_t kTerminalCapacity = 20000;
inline constexpr std::size_t kTerminalMinSize  = 50;
inline constexpr float       kWinFraction      = 0.125f;
inline constexpr float       kCrashFraction    = 0.125f;

// ========================== EXPLORATION ==================
inline constexpr float kEpsilonStart    = 1.0f;
inline constexpr float kEpsilonMin      = 0.001f;
inline constexpr int   kEpsilonEpisodes = 40000;

inline float Epsilon(int episode) {
    const float progress = static_cast<float>(episode) / kEpsilonEpisodes;
    return std::max(kEpsilonMin, kEpsilonStart * std::pow(kEpsilonMin / kEpsilonStart, progress));
}

// ========================== TRAINING =====================
inline constexpr int         kMaxEpisodes = 250000;
inline constexpr int         kReportEvery = 1000;
inline constexpr const char* kWeightsPath = "weights/dq.bin";

inline float Alpha(int episode) {
    const float progress = static_cast<float>(episode) / kMaxEpisodes;
    return kLearningRate * std::max(0.1f, 1.0f - progress);
}

}  // namespace dq
