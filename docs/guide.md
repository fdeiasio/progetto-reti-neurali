# Lunar Lander: project guide

A 2D lunar lander game and two reinforcement-learning agents that learn to land it:

- **q**: Q-learning with linear weights over tile coding ([qlearning.md](qlearning.md))
- **dq**: Double Deep Q-learning with a small neural network ([ddql.md](ddql.md))

Other documents:
- [performance.md](performance.md): build flags, profiling, speedups, and the `-ffast-math` NaN bug
- [report.md](report.md): the original tuning study of the q agent (historical, see its note)

## Build and run

| Command | What it does |
|---|---|
| `make` | builds `bin/game`, `bin/train`, `bin/eval`, `bin/watch` |
| `make game` | play with the keyboard: arrows rotate, space thrusts, space restarts after an episode |
| `make train [q\|dq]` | trains the agent and saves the best network to `weights/<agent>.bin` |
| `make eval [q\|dq]` | greedy success rate of the saved network on 20,000 test starts |
| `make watch [q\|dq]` | shows the saved agent playing (space restarts) |
| `make perf [q\|dq]` | trains under `perf record`, output in `perf/<agent>/perf.data` |
| `make clean` | removes `bin/`, `build/`, `perf/` |

The agent defaults to `q`. The build uses `-march=native`, so binaries only run on CPUs like the one that built them.

## Code layout

```
app/            one main per binary: game, train, eval, watch
src/shared/     math helpers, RNG, logger
src/game/       physics and win/loss rules (config.hpp holds every game constant)
src/render/     raylib window and drawing
src/rl/         what both agents share: actions, features, reward, evaluation
src/rl/q/       tile coder and Q-learning agent
src/rl/dq/      layer, MLP, replay buffer and DDQN agent
```

Dependencies point one way: `shared` ← `game` ← `rl` / `render` ← `app`. The game knows nothing about learning or drawing, and the agents know nothing about drawing.

Both agents expose the same interface, so the apps are templates over the agent type:

```cpp
AgentT agent;                                   // owns its own random streams
agent.ChooseAction(lander, epsilon);            // epsilon-greedy, used in training
agent.GreedyAction(lander);                     // used by eval, watch, validation
agent.Update(state, action, Reward, next, lr);  // one learning step
agent.Save(); agent.Load();                     // weights/<agent>.bin
AgentT::kMaxEpisodes, kReportEvery, Epsilon(e), Alpha(e)
```

## The environment the agents see

**Starts.** `RandomLander` places the lander at x in [200, 1720], y in [100, 400], at rest, upright, with 800 fuel.

**Episode end.** Won when it touches down on the pad (x in [1140, 1285]) with speed under 100 and tilt under 15°. Lost on any other touchdown or when it leaves the screen. When fuel runs out the engine stops working, so a lander that hovers until it is empty falls and crashes.

**Actions** (`actions.hpp`). Six inputs: nothing, thrust, left, right, thrust+left, thrust+right. An action is an index into `kActions`.

**Frame skip.** The agent decides every `kFrameSkip = 6` frames and holds the action in between. A landing takes about 60–70 decisions. A discount `γ` per frame becomes `γ^6` per decision (`kGammaSkip`).

**Features** (`features.cpp`). Five values, each rescaled to [0, 1] by `math::Warp` and bent with a square-root curve so resolution is finest near the landing limits:

| Feature | Range | Curve |
|---|---|---|
| landing offset: where it would touch down relative to the pad centre if the engine stayed off | ±1000 px | signed sqrt |
| height above the ground | 0–918 | sqrt |
| vx, vy | ±400 (`kMaxSpeed`) | signed sqrt |
| tilt | ±45° (`kMaxAngle`) | signed sqrt |

q uses them in [0, 1] (`Normalize`); dq uses them recentred to [-1, 1] (`NormalizeSigned`). Both agents must use the same features. Fuel was tested as a sixth feature: it stops dq's hover trap, but makes q's tile table 9× larger (204 MB), 4× slower to train and about 0.3 points worse, so it was not adopted (see [ddql.md](ddql.md)).

**Reward** (`reward.cpp`), per decision:

```
r = -0.03 · 6                        step cost: a faster landing is worth more
  + γ_skip · Φ(next) − Φ(prev)       potential-based shaping
  + 10 if won, −10 if lost
Φ = −(d + 0.5·v + 0.2·a)
```

- `d`: distance to the nearest edge of the pad (0 anywhere above the pad), divided by the screen width.
- `v`, `a`: how far speed and tilt are above the landing limits (0 below them), divided by their maximum.
- Φ is 0 on every winning landing and continuous everywhere.
- `γ_skip` is the discount of the agent being trained. Shaping only leaves the best policy unchanged if it uses the learner's own discount (Ng, Harada & Russell, 1999), and the two agents use different discounts (q 0.99, dq 0.998), so `Reward` takes it as an argument. Both alternatives were measured and break q: a shared γ of 0.998 (q 0.2%), and shaping without γ (q 25%).
- The step cost was raised from −0.01 to −0.03 to stop dq hovering until the fuel runs out. It costs q about 0.3 points (see [ddql.md](ddql.md)).

## Randomness

`Rng` (`shared/rng.hpp`) is SplitMix64, seeded from `kMasterSeed` (42) and a stream number. Each use has its own stream, so changing one (say, the batch size) never shifts the others:

| Stream | Used for |
|---|---|
| `kStreamPlay` | starts in the human game |
| `kStreamAgent` | exploration and tie-breaks |
| `kStreamInit` | dq's initial weights |
| `kStreamReplay` | dq's replay sampling |
| `kStreamTrain` | training starts |
| `kStreamValidation` | starts used to pick the best checkpoint |
| `kStreamTest` | starts used by `eval` and `watch` |

The same build and seed give the same run. Training, validation and test starts never overlap, so `make eval` is an honest score.

## Training, validation and test

`app/train.cpp` runs `kMaxEpisodes` episodes. Every `kReportEvery` episodes it:

1. scores the greedy policy on 2,000 validation starts (`SuccessRate` in `evaluate.hpp`);
2. saves the weights if that score ties or beats the best so far (a tie favours the later, more-trained network);
3. prints a line like

```
episode  42000  success  93.1%  validation  99.6%  epsilon 0.002  alpha 2.50e-04  saved
```

`success` is the training win rate over the last report window, with exploration on, so it is noisy and lower than the greedy score. The saved file is always the best network seen, not the last one, because DQN in particular wobbles between checkpoints.

`make eval` scores the saved network on 20,000 test starts.

## Results (seed 42)

| Agent | Test success | Training time |
|---|---|---|
| q | 99.70% | about 25 s for 1M episodes |
| dq | 99.8% before the reward change; it converges in about 20k episodes | about 5 min for 250k episodes |

The dq figure was measured before the step cost and potential changes. With the current reward, dq was validated on 16 seeds × 60k episodes (all 90–100%), but a full 250k run has not been re-measured.
