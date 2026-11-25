#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

#include "config.hpp"
#include "core.hpp"
#include "rng.hpp"
#include "tilecoder.hpp"

// ==== ACTIONS ====
// An action is an index into this table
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
    explicit QAgent(Rng& rng) : weights_(kNumActions * TileCoder::kNumTiles, 0.0f), rng_(rng) {}

    [[nodiscard]] float Q(const TileCoder::Tiles& tiles, std::size_t action) const;

    // Ties are broken at random
    [[nodiscard]] std::size_t Greedy(const TileCoder::Tiles& tiles);
    [[nodiscard]] std::size_t ChooseAction(const TileCoder::Tiles& tiles, float epsilon);

    // `done`: next is terminal
    void Update(const TileCoder::Tiles& tiles, std::size_t action, float reward,
                const TileCoder::Tiles& next, bool done);

    void Save(const char* path = kWeightsPath) const;
    [[nodiscard]] bool Load(const char* path = kWeightsPath);

private:
    std::vector<float> weights_;  // [action][tile]
    Rng&               rng_;
};

// ==== AGENT ====
class AgentController : public Controller {
public:
    explicit AgentController(QAgent& agent) : agent_(agent) {}

    [[nodiscard]] GameInput GetInput(const Lander& lander) const override {
        return kActions[agent_.Greedy(TileCoder::Encode(lander))];
    }

private:
    QAgent& agent_;
};
