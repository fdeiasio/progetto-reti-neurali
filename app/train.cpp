#include <algorithm>
#include <cmath>
#include <cstdio>

#include "rl/agent.hpp"
#include "rl/params.hpp"
#include "rl/reward.hpp"

const RngFactory rngs{kMasterSeed};

int main() {
    Rng  agent_rng = rngs.Create(kStreamAgent);
    QAgent agent(agent_rng);

    int wins = 0;
    for (int episode = 1; episode <= kMaxEpisodes; episode++) {
        Rng lander_rng = rngs.Create(kStreamLander, episode);
        Lander lander  = RandomLander(lander_rng);

        while (!lander.IsFinished()) {
            const Lander start = lander;
            
            const std::size_t action = agent.ChooseAction(lander, Epsilon(episode));
            lander.Update(kActions[action], kFrameSkip);
            
            agent.Update(start, action, lander);
        }

        wins += (lander.status == Status::Won);

        if (episode % kReportEvery == 0) {
            std::printf("episode %6d  success %5.1f%%  epsilon %.3f\n", episode,
                        100.0f * static_cast<float>(wins) / kReportEvery, static_cast<double>(Epsilon(episode)));
            wins = 0;
            agent.Save();
        }
    }
    agent.Save();
}
