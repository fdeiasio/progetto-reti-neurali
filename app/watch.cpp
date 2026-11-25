#include <cstdio>
#include <cstdlib>

#include "raylib.h"
#include "rl/agent.hpp"
#include "render/rendering.hpp"

int main() {
    Rng    agent_rng = MakeRng(kStreamAgent);
    QAgent agent(agent_rng);
    if (!agent.Load()) {
        std::fprintf(stderr, "cannot load %s (run make train first)\n", kWeightsPath);
        exit(1);
    }

    const AgentController controller(agent);

    const Renderer gameWindow;

    Rng    lander_rng = MakeRng(kStreamLander, 1'000'000);
    Lander lander     = RandomLander(lander_rng);

    while (!gameWindow.ShouldClose()) {
        GameInput input = controller.GetInput(lander);

        if (lander.IsFinished() && IsKeyPressed(KEY_SPACE)) [[unlikely]] {
            lander = RandomLander(lander_rng);
            continue;
        }

        lander.Update(input);
        gameWindow.Draw(lander);
    }
}
