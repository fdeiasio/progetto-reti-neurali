#include <cstring>

#include "rl/dq/dqagent.hpp"
#include "rl/reward.hpp"
#include "rl/evaluate.hpp"
#include "rl/q/qagent.hpp"
#include "shared/logger.hpp"

static const RngFactory rngFactory{kMasterSeed};

constexpr int kTestEpisodes = 20000;

template <class AgentT>
int Eval() {
    Rng agentRng = rngFactory.Create(kStreamAgent);
    AgentT agent(agentRng);
    if (!agent.Load()) {
        logger::Error("cannot load %s", AgentT::kWeightsPath);
        return 1;
    }

    const float rate = 100.0f * SuccessRate(agent, kStreamTest, kTestEpisodes);
    logger::Info("test success %.2f%% on %d episodes)", rate, kTestEpisodes);

    return 0;
}

int main(int argc, char** argv) {
    const char* name = argc > 1 ? argv[1] : "q";
    if (std::strcmp(name, "q")  == 0) { return Eval<QAgent>();  }
    if (std::strcmp(name, "dq") == 0) { return Eval<DQAgent>(); }
    logger::Error("unknown agent '%s' (use q or dq)", name);
    return 1;
}
