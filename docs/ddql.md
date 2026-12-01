## 2. Implementation order

1. **Fix `Layer`** as above, with an SGD step `w -= lr * gw / batch`.
2. **`Mlp` / `QNet`** stacking the layers (5→64→64→6).
   - `Forward(x)` returns 6 Q-values.
   - `Backward(dq)` takes an output gradient that is zero except at the taken action, where it is `(q - y)` (Huber, i.e. clipped, for stability).
   - Add `CopyFrom(other)` for the target net, plus `Save`/`Load` with a small header holding the layer sizes (today's `QAgent::Load` only checks the float count).
3. **Optimizer.** Plain SGD first; plan on Adam, which DQN needs in practice. It is about 15 lines (`m`, `v` per parameter).
4. **`ReplayBuffer`.**
   - Ring buffer of `{features[5], action, reward, next_features[5], done}`, capacity around 100k.
   - Store features and the reward at insert time, not `Lander` objects, since `Reward(prev,next)` needs both.
   - Sample uniformly with its own RNG stream: add `kStreamReplay` and `kStreamInit` next to `kStreamAgent` so runs stay reproducible.
5. **Features.** Reuse `Normalize` from `features.hpp` (landing offset, height, vx, vy, theta). It already gives five values in [0,1]; recentre them to [-1,1] for the net.
6. **`DdqlAgent`** with the same public surface as `QAgent` (`ChooseAction`, `GreedyAction`, `Save`, `Load`), so `eval` and `watch` need almost no change. Update:
   - push the transition
   - after a 5–10k warm-up, train one minibatch of 32–64 every N decisions
   - sync the target net every C steps (hard) or with Polyak averaging, tau about 0.005
   - double-Q target, with the bootstrap term dropped when `done`:

   ```
   y = r + kGammaSkip * Q_target(s', argmax_a Q_online(s', a))
   ```
7. **`train` loop.** Same lander seeds and frame skip.
   - Cut episodes from 1M to roughly 20–50k, since a net update costs far more than a tile update.
   - Replace `Alpha(episode)` with a learning rate (constant or slowly decaying).
   - Keep the epsilon decay but refit its horizon.
   - Evaluate greedily every N episodes on held-out seeds, not the training success rate.

## 3. Test steps, in order

Each step checks the one before, so you never debug the agent and the maths together.

1. **Layer forward.** Hand-computed 2→2 case with fixed weights. ReLU zeroes negatives, the linear layer does not.
2. **Gradient check** (the most valuable test). Compare analytic `gw`, `gb` and `dx` with central finite differences, `(L(w+ε) − L(w−ε)) / 2ε`, on a small random net. Use a double-precision copy, or ε≈1e-3 with a relative error under about 1e-2 in float. Do it for the whole `Mlp`, not just one layer.
3. **Overfit one batch.** Fit 32 fixed (state, target) pairs. Loss should go to about 0; if not, backward or the optimizer is broken.
4. **Supervised distillation.** Sample a few hundred thousand lander states, label them with the existing tile-coder Q-values from `weights/agent.bin`, and regress the net onto them. This tests features, network size and learning rate against a known-good target, before RL noise is involved.
5. **Replay buffer and target net.** Ring wraparound, sampling bounds. After `CopyFrom`, outputs match exactly.
6. **Tiny RL sanity.** A narrow start range, to check it learns anything at all.
7. **Full run.** Several seeds (1, 2, 3, 42), report mean and worst as in `report.md`, using the same eval harness (`kEvalSalt`) so the comparison with 99.92% is fair.
8. **Ablations for the write-up.**
   - DQN vs DDQN, including mean max-Q on start states to show the overestimation
   - target sync interval
   - buffer size
   - network width

Add a `make test` target building one `app/test.cpp` with plain `assert`s.

## 4. Pitfalls specific to this project

- **Reward scale.** Rewards run ±10 with shaping terms of about 0.01–0.1. Use Huber loss or gradient clipping; don't rescale rewards without re-checking the shaping.
- **Terminal flag.** Crashes and landings must zero the bootstrap term, or the ±10 terminal values leak.
- **Training cost.** The tile coder trains 1M episodes in about 1.5 minutes; the net won't. Time one episode early and budget the run from it.
- **Instability.** `report.md` shows γ=0.985 collapsing the tabular agent and longer training hurting it. Expect the net to be at least as sensitive. Keep checkpoints and select by held-out eval, not the last episode.
- **Stream separation.** Don't share one `Rng` between replay sampling, init and exploration, or changing the batch size changes the exploration.

## Not checked

Nothing was compiled, and I did not read `rng.cpp` (assuming `Normal` works, per the last commit). The layer-bug list comes from reading only. The net may not reach 99.9%: a 32-tiling tile coder is very well suited to this 5-dimensional task, so treat "comparable" as a good result.
