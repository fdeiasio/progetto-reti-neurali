#include <algorithm>
#include <filesystem>

#include "dqagent.hpp"
#include "shared/math.hpp"

DQAgent::DQAgent()
    : initRng_(kStreamInit)
    , sampleRng_(kStreamReplay)
    , net_(dq::kLayerSizes, initRng_)
    , target_(net_)
    , buffer_(dq::kReplayCapacity, sampleRng_)
    , wins_(dq::kTerminalCapacity, sampleRng_)
    , crashes_(dq::kTerminalCapacity, sampleRng_)
{}

std::size_t DQAgent::GreedyAction(const Lander& state) {
    return math::Argmax(net_.Forward(NormalizeSigned(state)));
}

std::size_t DQAgent::ChooseAction(const Lander& state, float epsilon) {
    if (rng_.Uniform(0, 1) < epsilon) return rng_.UniformInt(0, kNumActions);
    else                              return GreedyAction(state);
}

void DQAgent::Update(const Lander& state, std::size_t action, RewardFn reward, const Lander& next, float learningRate) {
    const Transition transition{NormalizeSigned(state), action, reward(state, next, dq::kGammaSkip), NormalizeSigned(next), next.IsFinished()};
    buffer_.Push(transition);
    if (next.status == Status::Won)  wins_.Push(transition);
    if (next.status == Status::Lost) crashes_.Push(transition);

    if (buffer_.Size() < dq::kWarmupSize) return;

    steps_++;
    if (steps_ % dq::kTrainEvery == 0)      TrainBatch(learningRate);
    if (steps_ % dq::kTargetSyncEvery == 0) target_ = net_;
}

const Transition& DQAgent::SampleTransition() {
    const float roll = sampleRng_.Uniform(0, 1);
    if (roll < dq::kWinFraction && wins_.Size() >= dq::kTerminalMinSize) return wins_.Sample();
    if (roll < dq::kWinFraction + dq::kCrashFraction && crashes_.Size() >= dq::kTerminalMinSize) return crashes_.Sample();
    return buffer_.Sample();
}

void DQAgent::TrainBatch(float learningRate) {
    net_.ZeroGrad();

    for (std::size_t i = 0; i < dq::kBatchSize; i++) {
        const Transition& t = SampleTransition();

        float target = t.reward;
        if (!t.done) {
            const std::size_t bestNext = math::Argmax(net_.Forward(t.nextState));
            target += dq::kGammaSkip * target_.Forward(t.nextState)[bestNext];
        }

        const float q     = net_.Forward(t.state)[t.action];
        const float error = std::clamp(q - target, -dq::kHuberClip, dq::kHuberClip);

        std::vector<float> outputGrad(kNumActions, 0.0f);
        outputGrad[t.action] = error;
        net_.Backward(outputGrad);
    }

    net_.AdamStep(learningRate, dq::kBatchSize);
}

bool DQAgent::Save(const char* path) const {
    std::filesystem::create_directories(std::filesystem::path(path).parent_path());
    return net_.Save(path);
}

bool DQAgent::Load(const char* path) {
    return net_.Load(path);
}
