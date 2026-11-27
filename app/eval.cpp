#include <cstdio>
#include <cstdlib>

#include "rl/agent.hpp"

constexpr int kEvalSalt     = 2000000;
constexpr int kEvalEpisodes = 2000;

const RngFactory rngs{kMasterSeed};

int main() {
    Rng agent_rng = rngs.Create(kStreamAgent);
    QAgent agent(agent_rng);
    if (!agent.Load()) {
        std::fprintf(stderr, "cannot load %s (run make train first)\n", kWeightsPath);
        return 1;
    }

    int wins = 0;
    for (int i = 0; i < kEvalEpisodes; i++) {
        Rng lander_rng = rngs.Create(kStreamLander, kEvalSalt + i);
        Lander lander = RandomLander(lander_rng);
        
        while (!lander.IsFinished()) {
            GameInput input = kActions[agent.GreedyAction(lander)];
            lander.Update(input, kFrameSkip);
        }
        
        wins += (lander.status == Status::Won);
    }

    std::printf("success %d/%d = %.1f%%\n", wins, kEvalEpisodes, 100.0 * wins / kEvalEpisodes);
}
