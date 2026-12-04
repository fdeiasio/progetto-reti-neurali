#include <cstring>

#include "raylib.h"
#include "rl/dq/dqagent.hpp"
#include "rl/reward.hpp"
#include "rl/q/qagent.hpp"
#include "render/rendering.hpp"
#include "shared/logger.hpp"

const RngFactory rngFactory{kMasterSeed};

template <class AgentT>
int Watch() {
    Rng agentRng = rngFactory.Create(kStreamAgent);
    AgentT agent(agentRng);
    if (!agent.Load()) {
        logger::Error("cannot load %s (run make train first)", AgentT::kWeightsPath);
        return 1;
    }

    const Renderer gameWindow;
    
    Rng landerRng = rngFactory.Create(kStreamTest);
    Lander lander = RandomLander(landerRng);
    
    GameInput input;
    int frame = 0;
    while (!gameWindow.ShouldClose()) {
        if (frame++ % kFrameSkip == 0)
            input = kActions[agent.GreedyAction(lander)];
        
        if (lander.IsFinished() && IsKeyPressed(KEY_SPACE)) [[unlikely]] {
            lander = RandomLander(landerRng);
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
    logger::Error("unknown agent '%s' (use q or dq)", name);
    return 1;
}
