#include <cstring>

#include "rl/dq/dqagent.hpp"
#include "rl/q/qagent.hpp"
#include "rl/reward.hpp"
#include "rl/evaluate.hpp"
#include "shared/logger.hpp"

const RngFactory rngFactory{kMasterSeed};

constexpr int kValidationEpisodes = 2000;

template <class AgentT>
void Report(AgentT& agent, int episode, int& wins, float& best) {
    const float rate  = SuccessRate(agent, kStreamValidation, kValidationEpisodes);
    const bool  saved = rate >= best;
    if (saved) { 
        best = rate; 
        agent.Save(); 
    }

    logger::Info("episode %6d  success %5.1f%%  validation %5.1f%%  epsilon %.3f  alpha %.2e%s", 
        episode,100.0f * static_cast<float>(wins) / AgentT::kReportEvery, 100.0f * rate,
        static_cast<double>(AgentT::Epsilon(episode)), static_cast<double>(AgentT::Alpha(episode)),
        saved ? "  saved" : "");
    
    wins = 0;
}

template <class AgentT>
int Train() {
    Rng agentRng = rngFactory.Create(kStreamAgent);
    AgentT agent(agentRng);

    int   wins =  0;
    float best = -1;
    
    Rng starts = rngFactory.Create(kStreamTrain); 
    for (int episode = 1; episode <= AgentT::kMaxEpisodes; episode++) {
        Lander lander = RandomLander(starts);

        while (!lander.IsFinished()) {
            const Lander start = lander;
            
            const std::size_t action = agent.ChooseAction(lander, AgentT::Epsilon(episode));
            lander.Update(kActions[action], kFrameSkip);
            
            agent.Update(start, action, Reward, lander, AgentT::Alpha(episode));
        }

        wins += (lander.status == Status::Won);
        if (episode % AgentT::kReportEvery == 0) { Report(agent, episode, wins, best); }
    }
    
    return 0;
}

int main(int argc, char** argv) {
    const char* name = argc > 1 ? argv[1] : "q";
    if (std::strcmp(name, "q")  == 0) return Train<QAgent>();
    if (std::strcmp(name, "dq") == 0) return Train<DQAgent>();
    logger::Error("unknown agent '%s' (use q or dq)", name);
    return 1;
}
