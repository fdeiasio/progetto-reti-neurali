#include <algorithm>

#include "agent.hpp"

float QAgent::Q(const TileCoder::Tiles& tiles, std::size_t action) const {
    const float* w = &weights_[action * TileCoder::kNumTiles];
    float sum = 0;
    for (uint32_t tile : tiles) sum += w[tile];
    return sum;
}

std::size_t QAgent::Greedy(const TileCoder::Tiles& tiles) {
    std::array<float, kNumActions> q{};
    for (std::size_t a = 0; a < kNumActions; a++) q[a] = Q(tiles, a);
    const float best = *std::max_element(q.begin(), q.end());

    std::array<std::size_t, kNumActions> ties{};
    std::size_t n = 0;
    for (std::size_t a = 0; a < kNumActions; a++) if (q[a] == best) ties[n++] = a;
    return ties[std::min(n - 1, static_cast<std::size_t>(Uniform(rng_, 0, 1) * n))];
}

std::size_t QAgent::ChooseAction(const TileCoder::Tiles& tiles, float epsilon) {
    if (Uniform(rng_, 0, 1) < epsilon) {
        return std::min(kNumActions - 1, static_cast<std::size_t>(Uniform(rng_, 0, 1) * kNumActions));
    }
    return Greedy(tiles);
}

void QAgent::Update(const TileCoder::Tiles& tiles, std::size_t action, float reward,
                    const TileCoder::Tiles& next, bool done) {
    float target = reward;
    if (!done) target += kGamma * Q(next, Greedy(next));

    const float step = kAlpha / kTilings * (target - Q(tiles, action));
    float* w = &weights_[action * TileCoder::kNumTiles];
    for (uint32_t tile : tiles) w[tile] += step;
}
