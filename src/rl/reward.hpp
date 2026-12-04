#pragma once

#include "game/core.hpp"

// gamma_skip: the agent's discount over one decision, which the shaping term must match
float Reward(const Lander& prev, const Lander& next, float gamma_skip);

using RewardFn = decltype(&Reward);
