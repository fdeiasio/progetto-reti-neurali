#include <algorithm>
#include <filesystem>

#include "dqagent.hpp"
#include "rl/reward.hpp"
#include "game/config.hpp"
#include "game/math.hpp"

DQAgent::DQAgent(Rng& rng)
    : init_rng_(kMasterSeed, kStreamInit, 0)
    , sample_rng_(kMasterSeed, kStreamReplay, 0)
    , net_(dq::kLayerSizes, init_rng_)
    , buffer_(dq::kReplayCapacity, sample_rng_)
    , rng_(rng)
{}

std::size_t DQAgent::GreedyAction(const Lander& state) {
    return math::Argmax(net_.Forward(NormalizeSigned(state)));
}

std::size_t DQAgent::ChooseAction(const Lander& state, float epsilon) {
    if (rng_.Uniform(0, 1) < epsilon) return rng_.UniformInt(0, kNumActions);
    else                              return GreedyAction(state);
}

void DQAgent::Update(const Lander& state, std::size_t action, RewardFn reward, const Lander& next, float learning_rate) {
    buffer_.Push({NormalizeSigned(state), action, reward(state, next), NormalizeSigned(next), next.IsFinished()});
    steps_++;

    if (buffer_.Size() >= dq::kWarmupSize && steps_ % dq::kTrainEvery == 0) TrainBatch(learning_rate);
}

void DQAgent::TrainBatch(float learning_rate) {
    net_.ZeroGrad();

    for (std::size_t i = 0; i < dq::kBatchSize; i++) {
        const Transition& t = buffer_.Sample();

        float target = t.reward;
        if (!t.done) {
            const std::vector<float> next_q = net_.Forward(t.next_state);
            target += kGammaSkip * *std::max_element(next_q.begin(), next_q.end());
        }

        const float q     = net_.Forward(t.state)[t.action];
        const float error = std::clamp(q - target, -dq::kHuberClip, dq::kHuberClip);

        std::vector<float> output_grad(kNumActions, 0.0f);
        output_grad[t.action] = error;
        net_.Backward(output_grad);
    }

    net_.SgdStep(learning_rate, dq::kBatchSize);
}

bool DQAgent::Save(const char* path) const {
    std::filesystem::create_directories(std::filesystem::path(path).parent_path());
    return net_.Save(path);
}

bool DQAgent::Load(const char* path) {
    return net_.Load(path);
}
