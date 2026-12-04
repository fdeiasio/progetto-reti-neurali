#pragma once

#include <cstddef>

#include "game/core.hpp"
#include "rl/reward.hpp"
#include "shared/rng.hpp"
#include "dqparams.hpp"
#include "mlp.hpp"
#include "replaybuffer.hpp"

class DQAgent {
public:
    static constexpr int         kMaxEpisodes = dq::kMaxEpisodes;
    static constexpr int         kReportEvery = dq::kReportEvery;
    static constexpr const char* kWeightsPath = dq::kWeightsPath;
    static float Alpha(int episode)   { return dq::Alpha(episode); }
    static float Epsilon(int episode) { return dq::Epsilon(episode); }

    DQAgent();
    DQAgent(const DQAgent&)            = delete;
    DQAgent& operator=(const DQAgent&) = delete;

    std::size_t GreedyAction(const Lander& state);
    std::size_t ChooseAction(const Lander& state, float epsilon);

    void Update(const Lander& state, std::size_t action, RewardFn reward, const Lander& next, float learning_rate);

    bool Save(const char* path = kWeightsPath) const;
    bool Load(const char* path = kWeightsPath);

private:
    void TrainBatch(float learning_rate);
    const Transition& SampleTransition();

    Rng          init_rng_;
    Rng          sample_rng_;
    Mlp          net_;
    Mlp          target_;
    ReplayBuffer buffer_;
    ReplayBuffer wins_;
    ReplayBuffer crashes_;
    Rng          rng_{kStreamAgent};
    std::size_t  steps_ = 0;
};
