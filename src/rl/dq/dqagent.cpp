#include <algorithm>
#include <filesystem>

#include "dqagent.hpp"
#include "shared/math.hpp"

DQAgent::DQAgent()
    : init_rng_(kStreamInit)
    , sample_rng_(kStreamReplay)
    , net_(dq::kLayerSizes, init_rng_)
    , target_(net_)
    , buffer_(dq::kReplayCapacity, sample_rng_)
    , wins_(dq::kTerminalCapacity, sample_rng_)
    , crashes_(dq::kTerminalCapacity, sample_rng_)
{}

std::size_t DQAgent::GreedyAction(const Lander& state) {
    return math::Argmax(net_.Forward(NormalizeSigned(state)));
}

std::size_t DQAgent::ChooseAction(const Lander& state, float epsilon) {
    if (rng_.Uniform(0, 1) < epsilon) return rng_.UniformInt(0, kNumActions);
    else                              return GreedyAction(state);
}

void DQAgent::Update(const Lander& state, std::size_t action, RewardFn reward, const Lander& next, float learning_rate) {
    const Transition transition{NormalizeSigned(state), action, reward(state, next, dq::kGammaSkip), NormalizeSigned(next), next.IsFinished()};
    buffer_.Push(transition);
    if (next.status == Status::Won)  wins_.Push(transition);
    if (next.status == Status::Lost) crashes_.Push(transition);

    if (buffer_.Size() < dq::kWarmupSize) return;

    steps_++;
    if (steps_ % dq::kTrainEvery == 0)      TrainBatch(learning_rate);
    if (steps_ % dq::kTargetSyncEvery == 0) target_ = net_;
}

const Transition& DQAgent::SampleTransition() {
    const float roll = sample_rng_.Uniform(0, 1);
    if (roll < dq::kWinFraction && wins_.Size() >= dq::kTerminalMinSize) return wins_.Sample();
    if (roll < dq::kWinFraction + dq::kCrashFraction && crashes_.Size() >= dq::kTerminalMinSize) return crashes_.Sample();
    return buffer_.Sample();
}

void DQAgent::TrainBatch(float learning_rate) {
    net_.ZeroGrad();

    for (std::size_t i = 0; i < dq::kBatchSize; i++) {
        const Transition& t = SampleTransition();

        float target = t.reward;
        if (!t.done) {
            const std::size_t best_next = math::Argmax(net_.Forward(t.next_state));
            target += dq::kGammaSkip * target_.Forward(t.next_state)[best_next];
        }

        const float q     = net_.Forward(t.state)[t.action];
        const float error = std::clamp(q - target, -dq::kHuberClip, dq::kHuberClip);

        std::vector<float> output_grad(kNumActions, 0.0f);
        output_grad[t.action] = error;
        net_.Backward(output_grad);
    }

    net_.AdamStep(learning_rate, dq::kBatchSize);
}

bool DQAgent::Save(const char* path) const {
    std::filesystem::create_directories(std::filesystem::path(path).parent_path());
    return net_.Save(path);
}

bool DQAgent::Load(const char* path) {
    return net_.Load(path);
}
