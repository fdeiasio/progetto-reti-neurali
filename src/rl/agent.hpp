#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "params.hpp"
#include "game/core.hpp"
#include "game/rng.hpp"
#include "tilecoder.hpp"

// ==== ACTIONS ====
inline constexpr std::array<GameInput, 6> kActions = {{
    {false, false, false},  // nothing
    {false, false, true },  // thrust
    {true,  false, false},  // left
    {false, true,  false},  // right
    {true,  false, true },  // thrust + left
    {false, true,  true },  // thrust + right
}};
inline constexpr std::size_t kNumActions = kActions.size();

using RewardFn = float (*)(const Lander& prev, const Lander& next);

// ==== Q-LEARNER ====
class QAgent {
public:
    explicit QAgent(Rng& rng) 
        : weights_(kNumActions * TileCoder::kNumTiles, 0.0f)
        , rng_(rng) 
    {}

    std::size_t GreedyAction(const Lander& state);
    std::size_t ChooseAction(const Lander& state, float epsilon);

    void Update(const Lander& state, std::size_t action, RewardFn reward, const Lander& next, float alpha);

    bool Save(const char* path = kWeightsPath) const;
    bool Load(const char* path = kWeightsPath);

private:
    std::array<float, kNumActions> QValues(const TileCoder::Tiles& tiles) const;

    std::vector<float> weights_; 
    Rng&               rng_;
};
