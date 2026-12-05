#pragma once

#include "game/core.hpp"

// gammaSkip: the agent's discount over one decision, which the shaping term must match
float Reward(const Lander& prev, const Lander& next, float gammaSkip);

using RewardFn = decltype(&Reward);
