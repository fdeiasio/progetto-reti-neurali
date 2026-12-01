#include <cstdio>
#include <cstring>

#include "raylib.h"
#include "rl/dq/dqagent.hpp"
#include "rl/reward.hpp"
#include "rl/q/qagent.hpp"
#include "render/rendering.hpp"

const RngFactory rngs{kMasterSeed + 2};

template <class AgentT>
int Watch() {
    Rng    agent_rng = rngs.Create(kStreamAgent);
    AgentT agent(agent_rng);

    if (!agent.Load()) {
        std::fprintf(stderr, "cannot load %s (run make train first)\n", AgentT::kWeightsPath);
        return 1;
    }

    const Renderer gameWindow;
    Rng lander_rng = rngs.Create(kStreamLander);
    Lander lander  = RandomLander(lander_rng);
    
    GameInput input;
    int frame = 0;
    while (!gameWindow.ShouldClose()) {
        if (frame++ % kFrameSkip == 0)
            input = kActions[agent.GreedyAction(lander)];
        
        if (lander.IsFinished() && IsKeyPressed(KEY_SPACE)) [[unlikely]] {
            lander = RandomLander(lander_rng);
            continue;
        }
        
        lander.Update(input);
        gameWindow.Draw(lander);
    }
    return 0;
}

int main(int argc, char** argv) {
    const char* name = argc > 1 ? argv[1] : "q";
    if (std::strcmp(name, "q")  == 0) return Watch<QAgent>();
    if (std::strcmp(name, "dq") == 0) return Watch<DQAgent>();
    std::fprintf(stderr, "unknown agent '%s' (use q or dq)\n", name);
    return 1;
}
