#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>

#include "qagent.hpp"

const TileCoder::Tiles& QAgent::TilesOf(const Lander& state) {
    if (std::memcmp(&state, &cached_lander_, sizeof state) != 0) {
        cached_lander_ = state;
        cached_tiles_  = TileCoder::Encode(Normalize(state));
    }
    return cached_tiles_;
}

std::vector<float> QAgent::QValues(const TileCoder::Tiles& tiles) const {
    std::vector<float> q(kNumActions, 0.0f);
    for (std::size_t a = 0; a < kNumActions; a++) {
        const float* w = &weights_[a * q::kNumTiles];
        for (std::size_t tile : tiles) q[a] += w[tile];
    }
    return q;
}

float QAgent::QValue(const TileCoder::Tiles& tiles, std::size_t action) const {
    const float* w = &weights_[action * q::kNumTiles];
    float value = 0.0f;
    for (std::size_t tile : tiles) value += w[tile];
    return value;
}

std::size_t QAgent::GreedyAction(const Lander& state) {
    const auto  q    = QValues(TilesOf(state));
    const float best = *std::max_element(q.begin(), q.end());

    std::vector<std::size_t> ties(kNumActions);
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
    const TileCoder::Tiles tiles = TilesOf(state);  // copy: TilesOf(next) overwrites the cache

    float target = reward(state, next, q::kGammaSkip);
    if (!next.IsFinished()) {
        const auto q = QValues(TilesOf(next));
        target += q::kGammaSkip * *std::max_element(q.begin(), q.end());
    }

    const float step = alpha / static_cast<float>(q::kTilings) * (target - QValue(tiles, action));
    float* w = &weights_[action * q::kNumTiles];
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
