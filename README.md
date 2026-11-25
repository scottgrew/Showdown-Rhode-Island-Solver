# Rhode Island Hold'em solver

A C++20 program that learns a strategy for Rhode Island Hold'em, a two-player
poker game used in game-theory research, with Monte Carlo counterfactual regret
minimization.

## Results

Exploitability, the chips per hand a perfect opponent wins against the
strategy (0 means it cannot be beaten): 0.094 ± 0.001.

Averaged over 5 seeds, each about 5½ minutes of training (409.6M iterations)
on 16 threads. The game has 6,632,705 deal nodes.

## Method

```mermaid
flowchart LR
    A[Game rules] --> B[Card grouping] --> C[Training] --> D[Strategy]
    D --> E[Best response] --> F[Exploitability]
```

- **Card grouping** merges hands that play identically. The grouping training
  uses may also merge a few hands that play differently in the full game.
- **Training** is Monte Carlo CFR: self-play that shifts toward actions it
  regrets not taking, on lock-free tables shared by all threads.
- **Best response** finds the strongest counter-strategy in one pass over the
  game tree; its winnings are the exploitability.

## Build and run

Needs CMake 3.20+, a C++20 compiler, curl and unzip. Catch2 is fetched when
CMake configures, and `make test` downloads a strategy from CMU that the tests
use.

```sh
make test       # build, fetch the test strategy, run the tests
make bench      # training speed and thread scaling
make headline   # exploitability over 5 seeds, about 30 minutes
.build/release/cfr_measure --train 1600000 run.bin run.log 1 16   # train: seed 1, 16 threads
.build/release/cfr_measure run.bin   # exploitability of a saved strategy
.build/release/cfr_play run.bin      # play against a saved strategy
```

CI runs `make test` with Clang on macOS and GCC on Ubuntu.

MIT license.
