#pragma once

#include <cstddef>
#include <vector>

#include "game/core.hpp"
#include "rl/reward.hpp"
#include "shared/rng.hpp"
#include "qparams.hpp"
#include "tilecoder.hpp"

class QAgent {
public:
    static constexpr int         kMaxEpisodes = q::kMaxEpisodes;
    static constexpr int         kReportEvery = q::kReportEvery;
    static constexpr const char* kWeightsPath = q::kWeightsPath;
    static float Alpha(int episode)   { return q::Alpha(episode); }
    static float Epsilon(int episode) { return q::Epsilon(episode); }

    QAgent() : weights_(kNumActions * q::kNumTiles, 0.0f) {}

    std::size_t GreedyAction(const Lander& state);
    std::size_t ChooseAction(const Lander& state, float epsilon);

    void Update(const Lander& state, std::size_t action, RewardFn reward, const Lander& next, float alpha);

    bool Save(const char* path = kWeightsPath) const;
    bool Load(const char* path = kWeightsPath);

private:
    const TileCoder::Tiles& TilesOf(const Lander& state);
    std::vector<float> QValues(const TileCoder::Tiles& tiles) const;
    float              QValue(const TileCoder::Tiles& tiles, std::size_t action) const;

    std::vector<float> weights_;
    Rng                rng_{kStreamAgent};

    // next state of one step is the state of the following one, so this saves two of three encodes
    Lander             cached_lander_;
    TileCoder::Tiles   cached_tiles_{};
};
