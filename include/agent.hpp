#pragma once

#include <array>
#include <cstddef>

#include "config.hpp"
#include "core.hpp"


// ==== ACTIONS ====
// An action is an index into this table
inline constexpr std::array<GameInput, 6> kActions = {{
    {false, false, false},  // nothing
    {false, false, true },  // thrust
    {true,  false, false},  // left
    {false, true,  false},  // right
    {true,  false, true },  // thrust + left
    {false, true,  true },  // thrust + right
}};
inline constexpr std::size_t kNumActions = kActions.size();

// ==== AGENT ====
class AgentController : public Controller {

};
