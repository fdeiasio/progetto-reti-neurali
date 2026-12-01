#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>

// Hyperparameters of the double deep Q-learning agent. Placeholders: not tuned yet.
namespace dq {

// ========================== NETWORK ======================
inline constexpr std::size_t kHiddenSize = 64;

// ========================== LEARNING =====================
inline constexpr float kLearningRate = 0.001f;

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
inline constexpr const char* kWeightsPath = "weights/dqn.bin";

}  // namespace dq
