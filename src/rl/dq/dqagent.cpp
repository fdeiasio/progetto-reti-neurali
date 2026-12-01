#include <algorithm>
#include <cassert>

#include "dqagent.hpp"

DQAgent::DQAgent(Rng& rng)
    : online_({kDims, dq::kHiddenSize, dq::kHiddenSize, kNumActions}, rng)
    , rng_(rng)
{}

std::vector<float> DQAgent::QValues(const Lander& state) {
    Features input = Normalize(state);
    for (float& value : input) value = 2.0f * value - 1.0f;
    return online_.Forward(std::vector<float>(input.begin(), input.end()));
}

std::size_t DQAgent::GreedyAction(const Lander& state) {
    const auto q = QValues(state);
    return static_cast<std::size_t>(std::max_element(q.begin(), q.end()) - q.begin());
}

std::size_t DQAgent::ChooseAction(const Lander& state, float epsilon) {
    if (rng_.Uniform(0, 1) < epsilon) return rng_.UniformInt(0, kNumActions);
    return GreedyAction(state);
}

void DQAgent::Update(const Lander&, std::size_t, RewardFn, const Lander&, float) {
    assert(false && "DQAgent::Update not implemented yet");
}

bool DQAgent::Save(const char*) const {
    assert(false && "DQAgent::Save not implemented yet");
    return false;
}

bool DQAgent::Load(const char*) {
    return false;
}
