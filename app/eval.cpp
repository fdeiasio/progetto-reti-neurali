#include <cstdio>
#include <cstring>

#include "rl/dq/dqagent.hpp"
#include "rl/reward.hpp"
#include "rl/q/qagent.hpp"

constexpr int kEvalEpisodes = 20000;

const RngFactory rngs{kMasterSeed + 1};

template <class AgentT>
int Eval() {
    Rng    agent_rng = rngs.Create(kStreamAgent);
    AgentT agent(agent_rng);

    if (!agent.Load()) {
        std::fprintf(stderr, "cannot load %s (run make train first)\n", AgentT::kWeightsPath);
        return 1;
    }

    int wins = 0;
    for (int i = 0; i < kEvalEpisodes; i++) {
        Rng lander_rng = rngs.Create(kStreamLander, i);
        Lander lander  = RandomLander(lander_rng);

        while (!lander.IsFinished()) {
            GameInput input = kActions[agent.GreedyAction(lander)];
            lander.Update(input, kFrameSkip);
        }
        wins += (lander.status == Status::Won);
    }

    std::printf("success %d/%d = %.1f%%\n", wins, kEvalEpisodes, 100.0 * wins / kEvalEpisodes);
    return 0;
}

int main(int argc, char** argv) {
    const char* name = argc > 1 ? argv[1] : "q";
    if (std::strcmp(name, "q")  == 0) return Eval<QAgent>();
    if (std::strcmp(name, "dq") == 0) return Eval<DQAgent>();
    std::fprintf(stderr, "unknown agent '%s' (use q or dq)\n", name);
    return 1;
}
