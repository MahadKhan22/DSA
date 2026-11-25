# Battleship Search and Optimization Engine

DSA semester project. It's a C++ engine that plays Battleship automatically using 4 tiers of search algorithms and benchmarks them on the same set of random boards. It also has a small retro GUI (minesweeper style) for demoing.

See `NOTES.md` for the project structure tree, the changes we made to the proposal, and the assumptions we had to make.

---

## What's in here

| Program | What it does |
|---|---|
| `battleship_bench` | command line benchmark. Plays N games per solver and writes CSV files |
| `battleship_gui` | GUI. Step through a game shot by shot, plus a statistics tab |
| `battleship_tests` | quick sanity tests (boards valid, heap correct, solvers never repeat a shot, etc.) |

Solvers (pass these names to `--solver`):

| key | tier | idea |
|---|---|---|
| `random` | baseline | Fisher-Yates shuffle, fire in order |
| `hunt` | T1 (part) | hunt/target with a deque, random hunting |
| `tier1` | T1 | hunt/target + dynamic parity filter |
| `tier2` | T2 | probability density matrix + indexed max-heap (decreaseKey) |
| `tier3` | T3 | bitboard DFS backtracking + Zobrist hashing + Monte Carlo |
| `tier4` | T4 | tier 3 + Shannon entropy pick among top K |

---

## Setup

You need:
- a C++17 compiler (we used **g++ / MinGW-w64**. MSVC or clang should also work)
- **CMake 3.16+** (only needed for the GUI. The benchmark can be built with just g++)
- internet the first time you build the GUI (CMake downloads raylib 5.5 automatically)

On Windows the easiest setup is MSYS2 (`pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake`) or WinLibs from winget.

### Option A: everything with CMake (recommended)

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build -j 8
```

(On Linux/mac just leave out the `-G` part.) The exes end up in `build/`.

If you only want the benchmark and don't want to download raylib:

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DBUILD_GUI=OFF
```

### Option B: just the benchmark, no CMake

```powershell
g++ -O2 -std=c++17 -static -Iinclude src/*.cpp app/main.cpp -o battleship_bench.exe
```

Tests:

```powershell
g++ -O2 -std=c++17 -static -Iinclude src/*.cpp tests/test_basic.cpp -o battleship_tests.exe
```

(`-static` is only there for Windows. Without it the exe sometimes picks up a different libstdc++ DLL from PATH and quits silently with no error.)

### Problems we ran into

- **raylib download fails with an SSL / certificate error** (status 60): some CMake builds on Windows can't verify GitHub's certificate. Download raylib yourself from https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz, unzip it somewhere, and point CMake at it:
  ```powershell
  cmake -S . -B build -G "MinGW Makefiles" -DFETCHCONTENT_SOURCE_DIR_RAYLIB=C:/path/to/raylib-5.5
  ```
- **"path too long" warnings from CMake**: put the project folder somewhere with a short path (like `C:\dev\battleship`).
- **The benchmark is really slow**: you probably built in Debug. CMake defaults to Release here, but if you build by hand use `-O2`.

---

## Usage guide

### Benchmark

```powershell
./build/battleship_bench
```

This runs all 6 solvers × 10,000 games on 10x10 boards with seed 12345. The fast tiers take a few seconds. Tier 3 and 4 take a few minutes each because they do a lot more work per move.

Options:

```
--solver LIST   random,hunt,tier1,tier2,tier3,tier4 or all  (default all)
--games N       games per solver                             (default 10000)
--size N        board is N x N                               (default 10)
--seed S        base seed                                    (default 12345)
--out DIR       where to put the csv files                   (default results)
--show KEY      play 1 game with solver KEY and print the board after every shot
--quiet         no progress bars
```

Examples:

```powershell
./build/battleship_bench --solver tier1,tier2 --games 2000
./build/battleship_bench --solver tier2 --size 15 --games 1000
./build/battleship_bench --show tier1
```

Output:
- `results/games.csv`: one row per game (`solver, game, seed, n, shots, total_us, avg_us_per_move, max_us_move, mem_bytes, valid`)
- `results/summary.csv`: mean / median / stddev / min / max shots, average µs per move, and average memory per solver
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
- **Heatmap** colours unshot cells by the solver's weights. More red means more likely. Works for tier 2/3/4
- the smiley = new board (sunglasses when the game is solved). `<` `>` go to the previous/next board number
- the info box shows the solver's internal state (hunt/target mode, Lmin, whether tier 3 used exact DFS or Monte Carlo, etc.)
- keys: `SPACE` next guess, `N` new board, `F12` saves a screenshot

**Statistics tab**
- choose games per solver with `-` / `+` and press **Run benchmark**. It runs in small chunks, so the window doesn't freeze
- click a row in the table to see that solver's histogram of shot counts
- it uses the same seed as `battleship_bench`, so board #k in the GUI = game k in the CSV

**Screenshots for the report**
- `battleship_gui --screenshot` plays 30 shots with the heatmap on, saves `gui_screenshot.png` and quits
- `battleship_gui --screenshot-stats` runs 100 games per solver, screenshots the Statistics tab and quits
- (on laptops with Windows display scaling the png can have a black border. That's a raylib thing, just crop it)

### Tests

```powershell
./build/battleship_tests
```

It should end with `ALL TESTS PASSED`.

---

## Folder layout (short version)

```
include/   headers (one class per file)
src/       engine code (solvers, board, harness)
app/       main.cpp for the command line benchmark
gui/       raylib gui
tests/     sanity tests
results/   csv output goes here
```

The full tree with classes and "who calls what" is in `NOTES.md`.
