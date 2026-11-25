#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <string>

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

namespace {
struct Header {
    uint32_t actions;
    uint32_t tiles;
};
}  // namespace

void QAgent::Save(const char* path) const {
    std::filesystem::create_directories(std::filesystem::path(path).parent_path());
    // write then rename: a reader never sees a half-written file
    const std::string tmp = std::string(path) + ".tmp";
    if (FILE* f = std::fopen(tmp.c_str(), "wb")) {
        const Header h{kNumActions, TileCoder::kNumTiles};
        std::fwrite(&h, sizeof h, 1, f);
        std::fwrite(weights_.data(), sizeof(float), weights_.size(), f);
        std::fclose(f);
        std::rename(tmp.c_str(), path);
    }
}

bool QAgent::Load(const char* path) {
    FILE* f = std::fopen(path, "rb");
    if (!f) return false;

    Header h{};
    std::vector<float> loaded(weights_.size());
    const bool ok = std::fread(&h, sizeof h, 1, f) == 1
                 && h.actions == kNumActions && h.tiles == TileCoder::kNumTiles
                 && std::fread(loaded.data(), sizeof(float), loaded.size(), f) == loaded.size();
    std::fclose(f);

    if (ok) weights_ = std::move(loaded);
    return ok;
}
