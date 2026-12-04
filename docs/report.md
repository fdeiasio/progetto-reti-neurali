# Tuning report: from 99% towards 100% landing success

> **Historical.** This study was run on an earlier version of the q agent (mt19937 RNG, step cost −0.01, old potential, evaluation with `kEvalSalt`). Its best configuration K3 (32 tilings, α 0.2, impact speed instead of height) is no longer what the repo uses: the current q agent has 16 tilings, α 0.5 and the height feature, see [qlearning.md](qlearning.md). The method and the single-factor findings still apply.

## 1. Goal and method

**Goal:** raise the greedy success rate of the tile-coding Q-learning agent from ~99% to 100%, without changing the algorithm (Q-learning, linear weights over tile coding).

**Method (scientific method):**
1. *Baseline* and failure analysis, to form hypotheses.
2. *Hypothesis -> single-factor experiment*, everything else held fixed.
3. *Replication:* a first pass showed seed noise is large (see 3.1), so every later config is run on 4 training seeds (1, 2, 3, 42) and judged on the mean and the worst seed.
4. *Combine* the factors that helped, test the combination.

**Measurement.** Each run trains 1M episodes, then evaluates greedily on 200,000 held-out episodes (same lander seeds as `app/eval.cpp`, `kEvalSalt`). Failures are classified as out of bounds / too fast / too angled / off the pad.

**Harness.** Experiments ran on a copy of `src/` in the scratchpad where every parameter is a `-D` macro (the repo itself is unchanged). A train+eval driver replaces `app/train.cpp`+`app/eval.cpp` and runs the same loop.

## 2. Baseline and failure analysis

Seed 42 (the repo's setting): **98.78%**. Of 2444 failures, 1670 were "touched down too fast" (speed >= 100), 745 landed off the pad, 29 too angled, 0 out of bounds. Hypothesis from this: **the dominant failure is impact speed**, so features/values that help the agent judge speed at touchdown should matter most.

## 3. Results

### 3.1 Seed noise
Baseline over 4 seeds: 98.02 / 99.69 / 98.78 / 99.87 -> mean **99.09%**. Single-seed differences below ~1 point (first pass) and ~0.3 (later) are not meaningful. Single-seed round-1 numbers (one seed, indicative only): frame skip 3/4/8 = 96.4/98.2/99.0; alpha 0.05 = 95.5; gamma 0.98 = 20.4 (collapse); gamma 0.995 = 98.1; 3M episodes with slower decay = 97.7.

### 3.2 Multi-seed experiments (mean / worst seed over 4 seeds)

| Config | Mean | Worst | Verdict |
|---|---|---|---|
| Baseline (8 tilings, alpha 0.1) | 99.09 | 98.02 | |
| alpha 0.2 | 99.09 | 97.81 | no gain alone |
| 16 tilings | 99.44 | 99.07 | **more tilings help** |
| 4 tilings (1 seed) | 97.58 | - | worse |
| 16 tilings + alpha 0.2 (**B**) | 99.78 | 99.47 | **synergy** |
| B, alpha 0.15 / 0.4 | 99.69 / 98.79 | 99.41 / 98.34 | 0.2 best |
| 32 tilings + alpha 0.2 | 99.79 | 99.58 | same mean, better worst |
| B, frame skip 5 / 7 / 8 | 99.71 / 99.56 / 99.29 | | 6 is fine |
| B, gamma 0.992 / 0.985 | 99.60 / 76.2 | | 0.99 stays; 0.985 unstable |
| B, shaping vel 0.25 / 1.0 | 99.72 / 99.59 | | no effect (noise) |
| B, win/crash +-20 | 99.06 | 97.76 | worse |
| B, step cost 0.03 | 99.16 | 98.98 | worse |
| B, 2M episodes (slower decays) | 98.60 | 96.66 | **longer training hurt** |
| B, epsilon decay over 300k | 99.60 | 99.19 | worse |
| B, epsilon min 0.0001 | 99.79 | 99.75 | **most consistent** |
| B, alpha min 0.01 | 99.72 | 99.61 | no gain |
| B, 6 / 10 tiles per dim | 97.39 / 99.74 | 94.56 / 99.60 | 6 too coarse; 10 ~ 8 |
| B, land range 600 / 1500 | 99.56 / 99.30 | | 1000 is best |

### 3.3 Velocity features (hypothesis: impact speed is the cause of crashes)
`impact` = speed the lander would hit the ground with if the engine stayed off, `sqrt(vx^2 + vy^2 + 2*g*h)`.

| Config (on B) | Mean | Worst |
|---|---|---|
| F1: add total speed as 6th dimension | 99.68 | 99.53 |
| F2: add impact speed as 6th dimension | 99.65 | 99.40 |
| F3: **replace height with impact speed** (5 dims) | 99.76 | 99.35 |

Adding a 6th dimension did not help (more tiles to learn, same information). Replacing height with impact speed helped only once combined with the settings below.

### 3.4 Combinations (32 tilings, alpha 0.2, epsilon min 0.0001)

| Config | Mean | Worst | Per seed (1,2,3,42 order of completion) |
|---|---|---|---|
| K1 base of the combo | 99.50 | 98.88 | 98.88 99.47 99.83 99.82 |
| K2 + 10 tiles/dim | 99.57 | 99.34 | |
| K4 + alpha min 0.0001 | 99.51 | 99.26 | |
| **K3 + F3 (impact speed replaces height)** | **99.92** | **99.87** | 99.94 99.88 99.87 99.97 |

## 4. Best configuration found (K3)
`kTilings = 32`, `kAlphaStart = 0.2`, `kEpsilonMin = 0.0001`, and in `TileCoder::Normalize` the height feature replaced by the no-thrust impact speed (`Warp(impact, 0, sqrt(2*kMaxSpeed^2 + 2*kGravity*kGroundHeight), Sqrt)`). Everything else as in the repo. Mean **99.92%**, worst seed 99.87% (vs 99.09% / 98.02% baseline): failures cut by ~10x. **This is not 100%.**

## 5. Conclusions and caveats
- Capacity and learning rate mattered most (tilings x alpha); reward weights, gamma (0.99), frame skip (~6), land range and tile resolution were already near optimum.
- More episodes was *worse* (high alpha plus long training drifts), so the next lever is alpha decay, not training length.
- The velocity hypothesis was right only in the form "give the agent impact speed instead of height"; extra dimensions diluted learning.
- **Caveats:** K3 was selected on the same 4 seeds it is reported on, so 99.92% is slightly optimistic; I did not re-verify on fresh seeds. K3 was tested as one combination; the refinement round around it (10 tiles/dim, frame skip 5, alpha 0.15, 16 tilings) was aborted with no results. I did not check whether some start states are physically unwinnable, which would make 100% unreachable. K3 has since been applied to the repo (`params.hpp`, `tilecoder.cpp`) and verified with the real `make train` + `make eval` (seed 42, repo eval of 20k episodes): 19986/20000 = 99.93%. Training takes ~1.5 min; the weights file is ~4x larger.
- **Next steps:** confirm K3 on fresh seeds, finish the aborted refinement, and test an alpha schedule that decays faster than linear.
