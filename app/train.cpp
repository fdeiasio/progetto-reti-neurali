#include <cstdio>
#include <cstring>

#include "rl/dq/dqagent.hpp"
#include "rl/q/qagent.hpp"
#include "rl/reward.hpp"

constexpr int kReportEvery = 10000;  // episodes per progress line

const RngFactory rngs{kMasterSeed};

template <class AgentT>
int Train() {
    Rng    agent_rng = rngs.Create(kStreamAgent);
    AgentT agent(agent_rng);

    int wins = 0;
    for (int episode = 1; episode <= AgentT::kMaxEpisodes; episode++) {
        Rng lander_rng = rngs.Create(kStreamLander, episode);
        Lander lander  = RandomLander(lander_rng);

        while (!lander.IsFinished()) {
            const Lander start = lander;
            
            const std::size_t action = agent.ChooseAction(lander, AgentT::Epsilon(episode));
            lander.Update(kActions[action], kFrameSkip);
            
            agent.Update(start, action, Reward, lander, AgentT::Alpha(episode));
        }

        wins += (lander.status == Status::Won);

        if (episode % kReportEvery == 0) {
            std::printf("episode %6d  success %5.1f%%  epsilon %.3f\n", episode,
                        100.0f * static_cast<float>(wins) / kReportEvery, static_cast<double>(AgentT::Epsilon(episode)));
            wins = 0;
            agent.Save();
        }
    }
    agent.Save();
    return 0;
}

int main(int argc, char** argv) {
    const char* name = argc > 1 ? argv[1] : "q";
    if (std::strcmp(name, "q")  == 0) return Train<QAgent>();
    if (std::strcmp(name, "dq") == 0) return Train<DQAgent>();
    std::fprintf(stderr, "unknown agent '%s' (use q or dq)\n", name);
    return 1;
}
