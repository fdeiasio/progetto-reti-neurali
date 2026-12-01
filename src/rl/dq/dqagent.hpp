#pragma once

#include <cstddef>
#include <vector>

#include "rl/actions.hpp"
#include "dqparams.hpp"
#include "rl/features.hpp"
#include "mlp.hpp"
#include "game/core.hpp"
#include "game/rng.hpp"

// ==== DOUBLE DEEP Q-LEARNER (skeleton: acting works, learning and saving are TODO) ====
class DQAgent {
public:
    static constexpr int         kMaxEpisodes = dq::kMaxEpisodes;
    static constexpr const char* kWeightsPath = dq::kWeightsPath;
    static float Alpha(int episode)   { return dq::Alpha(episode); }
    static float Epsilon(int episode) { return dq::Epsilon(episode); }

    explicit DQAgent(Rng& rng);

    std::size_t GreedyAction(const Lander& state);
    std::size_t ChooseAction(const Lander& state, float epsilon);

    void Update(const Lander& state, std::size_t action, RewardFn reward, const Lander& next, float alpha);

    bool Save(const char* path = kWeightsPath) const;
    bool Load(const char* path = kWeightsPath);

private:
    std::vector<float> QValues(const Lander& state);

    Mlp  online_;
    Rng& rng_;
};
