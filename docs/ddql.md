# dq: Double Deep Q-learning

Code: `src/rl/dq/`. Parameters: `dqparams.hpp`. The shared environment (features, reward, frame skip) is described in [guide.md](guide.md).

## How it works

**Network** (`layer.cpp`, `mlp.cpp`). A fully connected 5 → 64 → 64 → 6 network (4,934 parameters), ReLU on the hidden layers, linear output: one Q-value per action. Weights start from a normal distribution with standard deviation `sqrt(1 / fan_in)`, biases at 0. The file format starts with the layer sizes, so `Load` rejects a file from a different architecture.

**Experience** (`replaybuffer.hpp`). Every transition `(features, action, reward, next features, done)` goes into a 300k ring buffer. Transitions that end an episode also go into a win buffer or a crash buffer (20k each). Rewards and features are computed when the transition is stored.

**Training** (`dqagent.cpp`). After a warmup of 5,000 transitions, every 4th decision trains one minibatch of 32:

- each sample comes from the win buffer with probability 12.5%, the crash buffer 12.5%, otherwise the main buffer (the small buffers are used once they hold 50 transitions);
- Double DQN target: the online network picks the next action, the target network scores it

  ```
  y = r + γ_skip · Q_target(s', argmax_a Q_online(s', a))      (y = r if the episode ended)
  ```

- the error `Q(s, a) − y` is clipped to ±1 (Huber loss) and back-propagated through the taken action only;
- Adam (β₁ 0.9, β₂ 0.999, ε 1e-8), learning rate 3e-4 decaying linearly to 3e-5 at episode 225k;
- the target network is a full copy of the online network every 4,000 decisions.

`SgdStep` is kept in `Layer`/`Mlp` as an alternative to `AdamStep`. With the current learning rate SGD does not learn (0% after 34k episodes); it would need its own tuning, around 1e-2.

**Exploration.** ε decays exponentially from 1.0 to 0.001 over 40k episodes. Greedy ties go to the first action (no random tie-break).

## Parameters

| Parameter | Value | Why |
|---|---|---|
| `kGamma` | **0.998** per frame (0.988 per decision) | below this the agent learns to hover, see below |
| `kLearningRate` | 3e-4, linear decay to 10% | constant LR learned and then collapsed |
| `kBatchSize` | 32 | |
| `kReplayCapacity` | 300,000 | 10k learned on fewer seeds |
| `kWarmupSize` | 5,000 | removing it made 2 of 16 seeds fail |
| `kTrainEvery` | 4 | |
| `kTargetSyncEvery` | 4,000 | soft updates did not help |
| `kHuberClip` | 1 | essential |
| win / crash fraction | 12.5% / 12.5% | essential |
| `kMaxEpisodes` | 250,000 | it converges in about 20k |
| `kReportEvery` | 1,000 | |

## Making it learn reliably

### 1. Instability between checkpoints

With the original settings (γ 0.99), the training printout oscillated between 87% and 93%. Scoring 45 checkpoints of one run on the same 20,000 starts showed the policy itself jumping between 83% and 99% within 3,000 episodes.

Four textbook fixes were tried together, on one seed: soft target updates (τ = 0.001), an exponential LR decay to 1e-5, batch 64, win/crash share 5% each, and a 1M replay buffer. The spread across checkpoints did not change (sd 3.4 before, 4.4 after), so all four were reverted. What fixed the *symptom* was saving the best checkpoint by validation score (see guide.md); what fixed the *cause* was the discount below.

### 2. Ablation: what the network needs

Each component was removed in turn (2 seeds, 80k episodes, mean validation score from episode 40k):

| Removed | Seed 42 | Seed 7 | Verdict |
|---|---|---|---|
| nothing (baseline) | 91.8% | 0.0% | |
| Double DQN | 94.5% | 0.0% | same as baseline |
| warmup | 0.0% | 95.0% | same as baseline |
| large replay (10k) | 93.4% | 0.3% | same as baseline |
| LR decay | 84.0% | 19.9% (peaked at 65%, collapsed) | keep |
| win/crash buffers | 0.0% | 0.0% | essential |
| Huber clip | 0.0% | 0.0% | essential |
| target network | 0.0% | 0.0% | essential |

The real finding was that the **baseline itself failed on seed 7**. On 6 more seeds it learned on 3, failed on 2 and half-worked on 1. Removing the three "removable" parts at once learned on only 2 of 6, so nothing was removed.

### 3. The hover trap

Every failed run ended in the same place: the lander hovers until the fuel runs out, then falls. About 95% of episodes end with an empty tank, after about 250 decisions instead of about 70.

**Cause: the discount was too short.** At γ = 0.99 per frame, one decision is discounted by 0.99⁶ ≈ 0.94. A landing is about 70 decisions away, where the +10 is worth under 1% of its value. Early in training almost every touchdown crashes (worth about −10), so "go down" looks worse than "hover", and once the agent hovers it never collects the landings that would correct the estimate. The agent also cannot see its fuel, so the crash at the end of a hover is averaged into every hover state.

**Fix: dq gets its own γ = 0.998.** 60k-episode runs, mean validation over the second half:

| Setting | Seeds that learn |
|---|---|
| γ 0.99 | 3 of 6 |
| γ 0.995 | 5 of 5 (94–97%) |
| **γ 0.998** | **13 of 13** (95.7–99.8%) |
| γ 0.999 | 4 of 7 |
| γ 0.998 for the learning target only, shaping left at 0.99 | 4 of 8 |

The last row is why `Reward` takes the agent's own discount.

With the γ fix, removals were tested again: win/crash buffers (0 of 4 learn), Double DQN (3 of 4), LR decay (4 of 5), 10k replay (3 of 5), warmup (5 of 5 in the test, but 14 of 16 once removed from the project). All were kept.

### 4. The remaining collapses

After the switch to SplitMix64 and the other changes, a 16-seed check found 3 hover collapses again (seeds 9, 11 and 42; seeds 9 and 42 first reached 95–99%). The four requested checks, each on 16 seeds × 60k episodes, "held" meaning the mean of the last 10 validation scores stayed ≥ 90%:

| Version | Held | Hover collapses | q (test) |
|---|---|---|---|
| code at that point | 13 of 16 | 3 (9, 11, 42) | 99.82% |
| + `-fno-finite-math-only` | 13 of 16 | 3 (2, 10, 42) | — |
| potential 0 on every winning landing | 14 of 16 | 2 | 99.83% |
| + fuel as a dq input | 15 of 16 | 0 | 99.54–99.71% if shared with q |
| **+ step cost −0.03 (current)** | **16 of 16** | **0** | **99.49–99.70%** |
| + fuel cost 0.02 per thrust frame | 16 of 16 | 0 | 98.98% |

- **The compiler flag is not the cause:** with it, three seeds still collapse, just different ones.
- **Every collapse is the hover trap:** played greedily, the final networks run out of fuel in 60–100% of episodes and take 216–258 decisions.
- **Fuel as an input** works for dq, but features must be the same for both agents, and q pays 9× the memory, 4× the time and about 0.3 points.
- **A step cost of −0.03** makes hovering clearly worse than landing; it is one constant and the result is 16 of 16. It was adopted.

## Pitfalls

- **Terminal flag.** The bootstrap term must be dropped when the episode ends, or the ±10 leak into every value.
- **Seeds.** One seed proves nothing: a broken setup can learn on one seed, and a good one can fail on another. Judge changes on 16 seeds.
- **The training printout is noisy** (±1% from sampling alone, with exploration on). Judge by validation or `eval`.
- **Denormals and `-ffast-math`.** See [performance.md](performance.md): without the floor in Adam's square root the weights turn to NaN after about 71k Adam steps.
