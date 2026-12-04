# Guide: finishing the project

The game works (`make game`). What is left is an agent that learns to land:
tile coding turns the continuous state into a set of active tiles, and
Q-learning with linear weights over those tiles picks the action.

1. **Random starts.** *(done)* A new `Lander` starts from a random position
   (`RandomLander`), so the agent does not learn a single trajectory.
2. **Actions.** *(done)* `kActions` in `actions.hpp` lists the possible inputs
   (nothing, thrust, left, right, thrust+left, thrust+right), so an action is
   an index.
3. **Reward.** *(done)* `Reward(prev, next)` in `reward.hpp` scores one
   decision (`kFrameSkip` frames, see step 6): big positive reward for landing
   on the pad, big negative for any other finish, a small cost per step so a
   fast win is worth more, and potential-based shaping (closer to the pad,
   slower, more upright) in between. Constants are in `reward.cpp`.
4. **Tile coding.** *(done)* `TileCoder` maps a `Lander` to `kTilings`
   active tiles over the landing offset, height, vx, vy and theta. The landing
   offset is where the lander would touch down relative to the pad centre if
   the engine stayed off, so landing on the pad means "close to 0". Each
   feature goes through `math::Warp(v, lo, hi, curve)`, which rescales it to
   [0, 1] and bends it with a square-root curve (`Sqrt` for the height,
   `SignedSqrt` for the signed features), so the tiles are finest near the win
   thresholds. Speed and angle are capped in the physics (`kMaxSpeed`,
   `kMaxAngle`), and those caps are the ranges; the landing offset range is
   `kLandRange`.
5. **Q-learner.** *(done)* Weights `[action][tile]`. `Q(s, a)` is the sum of the
   weights of the active tiles. Choose actions epsilon-greedy and update with
   Q-learning: `w += alpha / kTilings * delta` on each active tile, where
   `delta = r + kGammaSkip * max Q(s', a') - Q(s, a)` (no `max` term when the
   episode ended). `QAgent::Update(state, action, reward, next, alpha)` takes
   the reward as a function pointer (`RewardFn`, called with the state and the
   next state), and `alpha` decays linearly (`Alpha()`).
6. **Training loop** *(done)* (`app/train.cpp`, `make train`). Run many
   episodes: reset, step the physics with the agent's action, learn, until the
   episode ends. The agent chooses an action every `kFrameSkip` frames and
   holds it in between (`lander.Update(input, kFrameSkip)`), which shortens the
   horizon; the discount per decision is `kGammaSkip = kGamma^kFrameSkip`.
   Epsilon decays exponentially (`Epsilon()`). The success rate is printed
   every `kReportEvery` episodes. `make eval` plays fixed episodes greedily
   and prints the success rate.
7. **Save and load.** *(done)* The weights are written to `kWeightsPath`
   (`weights/agent.bin`), so the game can load them.
8. **Watch.** *(done)* `make watch` shows the agent playing instead of the
   keyboard (space restarts), holding each action for `kFrameSkip` frames as
   in training.
9. **Tune.** Try the tile resolution (`kTilesPerDim`, `kMaxSpeed`, number of
   tilings), the warp curves and `kLandRange`, `kFrameSkip`, alpha, gamma,
   epsilon decay and the reward weights until the success rate is good; write down what you tried for the exam.

## Debugging

While playing, `R` toggles printing the reward of every step and `T` toggles
printing the active tiles.
