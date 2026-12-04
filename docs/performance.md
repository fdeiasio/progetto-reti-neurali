# Performance

## Build flags

```make
OPTFLAGS  = -O3 -march=native -ffast-math
DBGFLAGS  = -g -fno-omit-frame-pointer      # readable perf call stacks
WARNFLAGS = -Wall -Wextra -Wpedantic -Werror
```

Compared with the original `-O2`: dq trains about 2.9× faster, q about 1.3× faster.

- `-ffast-math` lets GCC reorder float sums, so the inner loops of the network vectorise. Results are no longer bit-identical to an `-O2` build, so runs with different flags take different paths.
- `-march=native` enables AVX2/FMA. The binaries then only run on CPUs like the one that built them; drop it to build for another machine.

## Profiling

```
make perf q          # perf record -g, output in perf/q/perf.data
make perf dq         # stop it with Ctrl-C after a minute or two
perf report --no-children -i perf/dq/perf.data
perf annotate -i perf/dq/perf.data Layer::Forward
perf stat ./bin/train q      # counters: IPC, cache misses
```

Both agents run at about 3 instructions per cycle with moderate L1 misses: they are compute-bound, not memory-bound.

### Profile before optimisation

| dq | Self time | | q | Self time |
|---|---|---|---|---|
| `Layer::Forward` | 58.6% | | `TileCoder::Encode` | 30.4% |
| `Layer::Backward` | 29.4% | | `std::seed_seq::generate` (RNG per episode) | 16.9% |
| `AdamUpdate` | 7.9% | | `QAgent::QValues` | 16.3% |
| rest | < 5% | | `Lander::Update` | 6.5% |
| | | | malloc/free | ≈ 6% |

### Changes made

| Change | Where | Effect |
|---|---|---|
| `-O3 -march=native -ffast-math` | Makefile | `Forward` vectorised; dq ≈ 2.9× faster |
| SplitMix64 instead of `mt19937` + `seed_seq`: seeding is one assignment | `rng.*` | removes ≈ 18% of q |
| one-entry tile cache: each state encoded once instead of three times | `qagent.*` | most of `Encode`'s 30% |
| `Tiles` is a `std::array`, not a heap vector | `tilecoder.hpp` | removes most malloc/free |
| `Backward` skips neurons with zero gradient (5 of 6 outputs, inactive ReLUs) | `layer.cpp` | not measured separately |

q now trains 1M episodes in about 25 s (48 s originally). dq trains 250k episodes in about 5 min.

### Not done

- **Batched training.** dq does 32 separate matrix-vector passes per minibatch; one matrix-matrix pass would use cache and SIMD much better. The biggest remaining win, and the biggest change.
- **Weight layout for q.** `weights_[action][tile]` puts the 6 actions of a tile 3.7 MB apart; `[tile][action]` would put them in one cache line. Expected gain is modest, and it changes the file format.
- **Unused input gradient.** The first layer computes a gradient for the input features that nothing uses.

## The `-ffast-math` NaN bug

With `-O3 -march=native -ffast-math`, dq's weights turned to NaN after a while (4,928 of 4,934 in one saved file), and training then looked very fast because every episode ended immediately.

**Root cause.** For `sqrt(v / vc)` in Adam, `-ffinite-math-only` (part of `-ffast-math`) lets GCC replace the exact square root and divide with approximations:

```
x = v * (1/vc)
m = (x != 0)                 guard: sqrt(0) must be 0
r = rsqrt(x) & m             vrsqrtps
s ≈ x * r, one Newton step
p -= lr * mean * rcp(s + ε)  vrcpps + Newton step, no real divide
```

`vrsqrtps` treats a denormal input (below 1.18e-38) as 0 and returns infinity, but the guard compares `x != 0` exactly and lets it through. Then `inf · x = inf`, `rcp(−inf) = −0`, `−inf · −0 = NaN`, and the NaN spreads through the network on the next forward pass.

**How a variance becomes denormal.** A weight that always gets a zero gradient (for example one attached to a dead ReLU) has its Adam variance multiplied by β₂ = 0.999 every step. From about 1e-7 it takes ln(1e-31)/ln(0.999) ≈ 71,000 steps to go below 1.18e-38. An instrumented run found the first NaN at Adam step 71,321, in a weight whose variance had just reached 1.1751e-38.

**Why it depended on the link line.** Linking with `-ffast-math` adds `crtfastmath.o`, which turns on the CPU's flush-to-zero / denormals-are-zero modes at startup; denormals then read as exact 0 and the guard works. The Makefile links without `CXXFLAGS`, so those modes are off.

**Reproduction** (the Adam loop in isolation):

| Build | v = 1e-3 | v = 0 | v = 1e-39 |
|---|---|---|---|
| `-O2` | ok | ok | ok |
| `-O3 -march=native -ffast-math`, linked like the Makefile | ok | ok | **NaN** |
| same + `-fno-finite-math-only` | ok | ok | ok |
| same, linked with `-ffast-math` | ok | ok | ok |
| `-ffast-math -mrecip=none` | ok | ok | **NaN** |
| `sqrt(v / vc + 1e-30f)` | ok | ok | ok |

**Fix.** `kVarFloor = 1e-30f` inside the square root (`layer.cpp`) keeps its input normal, so Adam is safe under any flags. A full 250k run afterwards had 0 NaN weights. SGD has no square root and was never affected.
