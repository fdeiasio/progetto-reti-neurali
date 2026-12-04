#pragma once

#include "game/core.hpp"
#include "rl/actions.hpp"
#include "shared/rng.hpp"

// Same starts on every call, so successive validations are comparable
template <class AgentT>
float SuccessRate(AgentT& agent, RngStream stream, int episodes) {
    Rng starts{stream};
    int wins = 0;
    for (int i = 0; i < episodes; i++) {
        Lander lander = RandomLander(starts);

        while (!lander.IsFinished()) lander.Update(kActions[agent.GreedyAction(lander)], kFrameSkip);
        wins += (lander.status == Status::Won);
    }
    return static_cast<float>(wins) / static_cast<float>(episodes);
}
