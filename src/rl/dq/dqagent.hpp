#pragma once

#include <cstddef>

#include "rl/actions.hpp"
#include "dqparams.hpp"
#include "rl/replaybuffer.hpp"
#include "rl/features.hpp"
#include "mlp.hpp"
#include "game/core.hpp"
#include "game/rng.hpp"

// ==== DEEP Q-LEARNER ====
class DQAgent {
public:
    static constexpr int         kMaxEpisodes = dq::kMaxEpisodes;
    static constexpr int         kReportEvery = dq::kReportEvery;
    static constexpr const char* kWeightsPath = dq::kWeightsPath;
    static float Alpha(int episode)   { return dq::Alpha(episode); }
    static float Epsilon(int episode) { return dq::Epsilon(episode); }

    explicit DQAgent(Rng& rng);
    DQAgent(const DQAgent&)            = delete;
    DQAgent& operator=(const DQAgent&) = delete;

    std::size_t GreedyAction(const Lander& state);
    std::size_t ChooseAction(const Lander& state, float epsilon);

    void Update(const Lander& state, std::size_t action, RewardFn reward, const Lander& next, float learning_rate);

    bool Save(const char* path = kWeightsPath) const;
    bool Load(const char* path = kWeightsPath);

private:
    void TrainBatch(float learning_rate);

    Rng          init_rng_;
    Rng          sample_rng_;
    Mlp          net_;
    ReplayBuffer buffer_;
    Rng&         rng_;
    std::size_t  steps_ = 0;
};
