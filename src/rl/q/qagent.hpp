#pragma once

#include <cstddef>
#include <vector>

#include "rl/actions.hpp"
#include "rl/features.hpp"
#include "qparams.hpp"
#include "tilecoder.hpp"
#include "game/core.hpp"
#include "game/rng.hpp"

// ==== Q-LEARNER ====
class QAgent {
public:
    static constexpr int         kMaxEpisodes = q::kMaxEpisodes;
    static constexpr int         kReportEvery = q::kReportEvery;
    static constexpr const char* kWeightsPath = q::kWeightsPath;
    static float Alpha(int episode)   { return q::Alpha(episode); }
    static float Epsilon(int episode) { return q::Epsilon(episode); }

    explicit QAgent(Rng& rng) 
        : weights_(kNumActions * q::kNumTiles, 0.0f)
        , rng_(rng) 
    {}

    std::size_t GreedyAction(const Lander& state);
    std::size_t ChooseAction(const Lander& state, float epsilon);

    void Update(const Lander& state, std::size_t action, RewardFn reward, const Lander& next, float alpha);

    bool Save(const char* path = kWeightsPath) const;
    bool Load(const char* path = kWeightsPath);

private:
    std::vector<float> QValues(const TileCoder::Tiles& tiles) const;
    float              QValue(const TileCoder::Tiles& tiles, std::size_t action) const;

    std::vector<float> weights_; 
    Rng&               rng_;
};
