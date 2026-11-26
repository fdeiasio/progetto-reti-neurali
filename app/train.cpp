#include <algorithm>
#include <cmath>
#include <cstdio>

#include "rl/agent.hpp"
#include "rl/params.hpp"
#include "rl/reward.hpp"

int main() {
    const RngFactory rngs{kMasterSeed};
    Rng  agent_rng = rngs.Create(kStreamAgent);
    QAgent agent(agent_rng);

    int wins = 0;

    for (int episode = 1; episode <= kMaxEpisodes; episode++) {
        // Episode e always starts from the same lander
        Rng lander_rng = rngs.Create(kStreamLander, episode);
        Lander lander  = RandomLander(lander_rng);

        const float epsilon = Epsilon(episode);
        const float alpha   = Alpha(episode);

        while (!lander.IsFinished()) {
            const std::size_t action = agent.ChooseAction(lander, epsilon);
            const Lander      prev   = lander;
            lander.Update(kActions[action]);

            agent.Update(prev, action, Reward(prev, lander), lander, alpha);
        }

        wins += (lander.status == Status::Won);

        if (episode % kReportEvery == 0) {
            std::printf("episode %6d  success %5.1f%%  epsilon %.3f\n", episode,
                        100.0f * static_cast<float>(wins) / kReportEvery, static_cast<double>(epsilon));
            wins = 0;
            agent.Save();
        }
    }
    agent.Save();
}
