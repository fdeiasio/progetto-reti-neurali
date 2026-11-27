#include <cstdio>

#include "raylib.h"
#include "rl/agent.hpp"
#include "render/rendering.hpp"

const RngFactory rngs{kMasterSeed};

int main() {
    Rng agent_rng = rngs.Create(kStreamAgent);
    QAgent agent(agent_rng);
    if (!agent.Load()) {
        std::fprintf(stderr, "cannot load %s (run make train first)\n", kWeightsPath);
        return 1;
    }

    const Renderer gameWindow;

    Rng lander_rng = rngs.Create(kStreamLander, 1'000'000);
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
}
