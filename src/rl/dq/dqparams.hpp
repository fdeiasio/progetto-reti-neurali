#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

#include "rl/actions.hpp"
#include "rl/features.hpp"

// Hyperparameters of the double deep Q-learning agent. Placeholders: not tuned yet.
namespace dq {

// ========================== NETWORK ======================
inline constexpr std::size_t kHiddenSize = 64;

inline constexpr std::array<std::size_t, 4> kLayerSizes = {kDims, kHiddenSize, kHiddenSize, kNumActions};

// ========================== LEARNING =====================
inline constexpr float       kLearningRate     = 0.01f;
inline constexpr float       kHuberClip        = 1.0f;
inline constexpr std::size_t kBatchSize        = 32;
inline constexpr std::size_t kReplayCapacity   = 100000;
inline constexpr std::size_t kWarmupSize       = 5000;
inline constexpr std::size_t kTrainEvery       = 4;     // decisions per minibatch

inline float Alpha(int) { return kLearningRate; }

// ========================== EXPLORATION ==================
inline constexpr float kEpsilonStart    = 1.0f;
inline constexpr float kEpsilonMin      = 0.01f;
inline constexpr int   kEpsilonEpisodes = 30000;

inline float Epsilon(int episode) {
    const float progress = static_cast<float>(episode) / kEpsilonEpisodes;
    return std::max(kEpsilonMin, kEpsilonStart * std::pow(kEpsilonMin / kEpsilonStart, progress));
}

// ========================== TRAINING =====================
inline constexpr int         kMaxEpisodes = 50000;
inline constexpr int         kReportEvery = 500;  // episodes per progress line
inline constexpr const char* kWeightsPath = "weights/dqn.bin";

}  // namespace dq
