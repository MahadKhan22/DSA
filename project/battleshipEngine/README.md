# Battleship Search and Optimization Engine

DSA semester project. It's a C++ engine that plays Battleship automatically using 3 tiers of search algorithms and benchmarks them on the same set of random boards. It also has a small retro GUI (minesweeper style) for demoing.

---

## What's in here

| Program | What it does |
|---|---|
| `battleship_bench` | command line benchmark. Plays N games per solver and writes CSV files |
| `battleship_gui` | GUI. Step through a game shot by shot, plus a statistics tab |

Solvers (pass these names to `--solver`):

| key | tier | idea |
|---|---|---|
| `random` | baseline | Fisher-Yates shuffle, fire in order |
| `hunt` | T1 (part) | hunt/target with a deque, random hunting |
| `tier1` | T1 | hunt/target + dynamic parity filter |
| `tier2` | T2 | probability weights + priority queue |
| `tier3` | T3 | tier 2 weights early, then bitboard DFS backtracking |

---

## Setup

You need:
- a C++17 compiler (we used **g++ / MinGW-w64**)
- **CMake 3.16+** (only needed for the GUI. The benchmark can be built with just g++)
- internet the first time you build the GUI (CMake downloads raylib 5.5 automatically)

On Windows the easiest setup is MSYS2 (`pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake`) or WinLibs from winget.

### Option A: everything with CMake (recommended)

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build -j 8
```

If you only want the benchmark and don't want to download raylib:

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DBUILD_GUI=OFF
```

### Option B: just the benchmark, no CMake

```powershell
g++ -O2 -std=c++17 -static -Iinclude src/*.cpp app/main.cpp -o battleship_bench.exe
```

---

## Usage guide

### Benchmark

```powershell
./build/battleship_bench
```

This runs all 5 solvers × 10,000 games on 10x10 boards with seed 12345. The whole run takes under a minute or so. Tier 3 is the slowest because it does more work per move.

Options:

```
--solver LIST   random,hunt,tier1,tier2,tier3 or all        (default all)
--games N       games per solver                             (default 10000)
--seed S        base seed                                    (default 12345)
--show KEY      play 1 game with solver KEY and print the board after every shot
```

The default values are in `include/Settings.h`.

Examples:

```powershell
./build/battleship_bench --solver tier1,tier2 --games 2000
./build/battleship_bench --show tier1
```

Output:
- `results/games.csv`: one row per game (`solver, game, seed, shots, total_us, avg_us_per_move, mem_bytes`)
- `results/summary.csv`: mean and median shots, average µs per move, and average memory per solver
- the same summary is printed as a table in the terminal

Board number `k` always comes from seed `base + k`, so every solver plays exactly the same boards. That's the "seeded testing" part of the proposal.

### GUI

```powershell
./build/battleship_gui
```

**Game tab**
- pick a solver on the right (switching solver replays the same board with the new one)
- **Next guess** / **Next 10** / **Finish game** / **Auto** step through the game
- **Show ships** shows the hidden ships as little flags
- **Heatmap** colours unshot cells by the solver's weights. More red means more likely. Works for tier 2 and tier 3
- the smiley = new board (sunglasses when the game is solved). `<` `>` go to the previous/next board number
- the info box shows what the solver is doing (hunt/target mode, smallest ship left, whether tier 3 is using Tier 2 weights or the exact DFS, etc.)
- keys: `SPACE` next guess, `N` new board

**Statistics tab**
- choose games per solver with `-` / `+` and press **Run benchmark**. It runs in small chunks, so the window doesn't freeze
- click a row in the table to see that solver's bar chart of shot counts
- it uses the same seed as `battleship_bench`, so board #k in the GUI = game k in the CSV

---

## Folder layout (short version)

```
include/   headers (one class per file)
src/       engine code (solvers, board, harness)
app/       main.cpp for the command line benchmark
gui/       raylib gui
results/   csv output goes here
```

Every file is explained in `CODE_GUIDE.md`.
