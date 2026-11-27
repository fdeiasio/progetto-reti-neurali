#include <algorithm>
#include <cstdio>
#include <filesystem>

#include "agent.hpp"

std::array<float, kNumActions> QAgent::QValues(const TileCoder::Tiles& tiles) const {
    std::array<float, kNumActions> q{};
    for (std::size_t a = 0; a < kNumActions; a++) {
        const float* w = &weights_[a * TileCoder::kNumTiles];
        for (std::size_t tile : tiles) q[a] += w[tile];
    }
    return q;
}

std::size_t QAgent::GreedyAction(const Lander& state) {
    const auto  q    = QValues(TileCoder::Encode(state));
    const float best = *std::max_element(q.begin(), q.end());

    std::array<std::size_t, kNumActions> ties{};
    std::size_t n = 0;
    for (std::size_t a = 0; a < kNumActions; a++) if (q[a] == best) ties[n++] = a;
    return ties[rng_.UniformInt(0, n)];
}

std::size_t QAgent::ChooseAction(const Lander& state, float epsilon) {
    if (rng_.Uniform(0, 1) < epsilon) {
        return rng_.UniformInt(0, kNumActions);
    }
    return GreedyAction(state);
}

void QAgent::Update(const Lander& state, std::size_t action, RewardFn reward, const Lander& next, float alpha) {
    const auto tiles = TileCoder::Encode(state);

    float target = reward(state, next);
    if (!next.IsFinished()) {
        const auto q = QValues(TileCoder::Encode(next));
        target += kGammaSkip * *std::max_element(q.begin(), q.end());
    }

    const float step = alpha / static_cast<float>(kTilings) * (target - QValues(tiles)[action]);
    float* w = &weights_[action * TileCoder::kNumTiles];
    for (std::size_t tile : tiles) w[tile] += step;
}

bool QAgent::Save(const char* path) const {
    std::filesystem::create_directories(std::filesystem::path(path).parent_path());

    FILE* f = std::fopen(path, "wb");
    if (!f) return false;

    const std::size_t written = std::fwrite(weights_.data(), sizeof(float), weights_.size(), f);
    std::fclose(f);
    return written == weights_.size();
}

bool QAgent::Load(const char* path) {
    FILE* f = std::fopen(path, "rb");
    if (!f) return false;

    const std::size_t read = std::fread(weights_.data(), sizeof(float), weights_.size(), f);
    std::fclose(f);
    return read == weights_.size();
}
