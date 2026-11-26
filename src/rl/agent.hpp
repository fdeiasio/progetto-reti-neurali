#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "game/config.hpp"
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

// ==== Q-LEARNER ====
class QAgent {
public:
    explicit QAgent(Rng& rng) 
        : weights_(kNumActions * TileCoder::kNumTiles, 0.0f)
        , rng_(rng) 
    {}

    std::size_t GreedyAction(const Lander& state);
    std::size_t ChooseAction(const Lander& state, float epsilon);

    void Update(const Lander& state, std::size_t action, float reward, const Lander& next, float alpha);

    bool Save(const char* path = kWeightsPath) const;
    bool Load(const char* path = kWeightsPath);

private:
    // Value of every action for the given active tiles
    std::array<float, kNumActions> QValues(const TileCoder::Tiles& tiles) const;

    std::vector<float> weights_; 
    Rng&               rng_;
};

// ==== AGENT ====
class AgentController : public Controller {
public:
    explicit AgentController(QAgent& agent) : agent_(agent) {}

    GameInput GetInput(const Lander& lander) const override {
        return kActions[agent_.GreedyAction(lander)];
    }

private:
    QAgent& agent_;
};
