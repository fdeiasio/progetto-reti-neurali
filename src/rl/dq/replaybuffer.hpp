#pragma once

#include <cstddef>
#include <vector>

#include "rl/features.hpp"
#include "shared/rng.hpp"

struct Transition {
    Features    state;
    std::size_t action;
    float       reward;
    Features    next_state;
    bool        done;
};

class ReplayBuffer {
public:
    ReplayBuffer(std::size_t capacity, Rng& rng) : capacity_(capacity), rng_(rng) { data_.reserve(capacity); }

    void Push(const Transition& transition) {
        if (data_.size() < capacity_) data_.push_back(transition);
        else                          data_[next_] = transition;
        next_ = (next_ + 1) % capacity_;
    }

    std::size_t Size() const { return data_.size(); }

    const Transition& Sample() { return data_[rng_.UniformInt(0, data_.size())]; }

private:
    std::size_t             capacity_;
    Rng&                    rng_;
    std::size_t             next_ = 0;
    std::vector<Transition> data_;
};
