// Shows the trained agent playing; restarts a moment after each episode ends
#include <cstdio>

#include "raylib.h"
#include "agent.hpp"
#include "rendering.hpp"

int main() {
    Rng    agent_rng = MakeRng(kStreamAgent);
    QAgent agent(agent_rng);
    if (!agent.Load()) {
        std::fprintf(stderr, "cannot load %s (run make train first)\n", kWeightsPath);
        return 1;
    }
    const AgentController controller(agent);

    const Renderer gameWindow;

    Rng    lander_rng = MakeRng(kStreamLander, 1'000'000);  // starts the training never used
    Lander lander     = RandomLander(lander_rng);
    int    pause      = 0;

    while (!gameWindow.ShouldClose()) {
        if (IsFinished(lander.status)) {
            if (++pause >= kMaxFps) {
                lander = RandomLander(lander_rng);
                pause  = 0;
            }
        } else {
            lander.Update(controller.GetInput(lander));
        }
        gameWindow.Draw(lander);
    }
}
