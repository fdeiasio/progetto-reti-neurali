#include <algorithm>
#include <cstdint>
#include <cstdio>

#include "agent.hpp"
#include "reward.hpp"

int main() {
    Rng   agent_rng = MakeRng(kStreamAgent);
    QAgent agent(agent_rng);

    float epsilon = kEpsilonStart;
    int   wins    = 0;

    for (int episode = 1; episode <= kMaxEpisodes; episode++) {
        // Episode e always starts from the same lander
        Rng    rng    = MakeRng(kStreamLander, static_cast<std::uint32_t>(episode));
        Lander lander = RandomLander(rng);
        auto   tiles  = TileCoder::Encode(lander);

        while (!IsFinished(lander.status)) {
            const std::size_t action = agent.ChooseAction(tiles, epsilon);
            const Lander      prev   = lander;
            lander.Update(kActions[action]);

            const auto next = TileCoder::Encode(lander);
            agent.Update(tiles, action, Reward(prev, lander), next, IsFinished(lander.status));
            tiles = next;
        }

        wins += IsSuccess(lander.status);
        epsilon = std::max(kEpsilonMin, epsilon * kEpsilonDecay);

        if (episode % kReportEvery == 0) {
            std::printf("episode %6d  success %5.1f%%  epsilon %.3f\n", episode,
                        100.0f * static_cast<float>(wins) / kReportEvery, static_cast<double>(epsilon));
            wins = 0;
            agent.Save();
        }
    }
    agent.Save();
}
