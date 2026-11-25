# Guide: finishing the project

The game works (`make run`). What is left is an agent that learns to land:
tile coding turns the continuous state into a set of active tiles, and
Q-learning with linear weights over those tiles picks the action.

1. **Random starts.** *(done)* A new `Lander` starts from a random position
   (`RandomLander`), so the agent does not learn a single trajectory.
2. **Actions.** *(done)* `kActions` in `agent.hpp` lists the possible inputs
   (nothing, thrust, left, right, thrust+left, thrust+right), so an action is
   an index.
3. **Reward.** *(done)* `Reward(prev, next)` in `reward.hpp`: big positive
   reward for landing on the pad, big negative for any other finish, a small
   cost per step so a fast win is worth more, and potential-based shaping
   (closer to the pad, slower, more upright) in between. Constants are in
   `config.hpp`.
4. **Tile coding.** *(done)* `TileCoder` maps a `Lander` to `kTilings`
   active tiles over x, y, vx, vy and theta. Speed and angle are capped in the
   physics (`kMaxSpeed`, `kMaxAngle`), and those caps are the tile ranges.
5. **Q-learner.** Weights `[action][tile]`. `Q(s, a)` is the sum of the
   weights of the active tiles. Choose actions epsilon-greedy and update with
   Q-learning: `w += alpha / kTilings * delta` on each active tile, where
   `delta = r + gamma * max Q(s', a') - Q(s, a)` (no `max` term when the
   episode ended).
6. **Training loop** (`app/train.cpp`, `make train`). Run many episodes:
   reset, step the physics with the agent's action, learn, until the
   episode ends. Decay epsilon. Print the success rate every N episodes.
7. **Save and load.** Write the weights to a file, so the game can load them.
8. **Watch.** Add a mode to the game where the agent plays instead of the
   keyboard, to see the result.
9. **Tune.** Try the tile resolution (`kTilesPerDim`, `kMaxSpeed`, number of
   tilings), alpha, gamma, epsilon decay and the reward weights until the
   success rate is good; write down what you tried for the exam.

When step 6 exists, replace the `train` stub in the Makefile with a real
target that builds `app/train.cpp` with `src/core.cpp`, `src/rng.cpp` and
`src/tilecoder.cpp` (no raylib window).

## Debugging

While playing, `R` toggles printing the reward of every step and `T` toggles
printing the active tiles.
