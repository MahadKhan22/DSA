# Project Notes

This file has three parts:
1. **Project structure**: tree of files and classes, plus who calls what
2. **Corrections / improvements to the proposal**: places where the proposal was wrong or incomplete, and what we did about it
3. **Liberties taken**: things the proposal didn't specify, so we picked something

Our benchmark results (and how they compare to the numbers claimed in the proposal) are at the end.

---

## 1. Project structure

```
battleship-engine/
├── CMakeLists.txt              build: engine lib + bench + tests + gui (raylib via FetchContent)
├── README.md                   setup + usage
├── NOTES.md                    this file
├── app/
│   └── main.cpp                CLI: arg parsing, runs Benchmark, --show mode
├── gui/
│   └── gui_main.cpp            raylib GUI (Game tab + Statistics tab)
├── tests/
│   └── test_basic.cpp          asserts for boards, heap, solvers, entropy, DFS vs MC
├── results/                    csv output (games.csv, summary.csv)
│   └── summary_10000_games.csv our full run (the table in section 4)
├── include/                    (headers, one per class)
└── src/                        (implementations)
```

### Classes and data structures

```
Common.h
├── enum CellState { UNKNOWN, MISS, HIT, SUNK }      what a solver knows about a cell
├── struct ShotResult                                 what Board::fire() returns
├── STANDARD_FLEET = {5,4,3,3,2}
└── fisherYates(vector<int>&, mt19937&)               O(V) shuffle   (used by RandomSolver, HuntTargetSolver)

Board  (Board.h/.cpp)                                 the hidden "referee" board
├── struct Ship { length, cells, hitsTaken }
├── canPlace(), placeShip()                           used by BoardGenerator
├── fire(cell) -> ShotResult                          used by Benchmark::playOneGame, GUI
└── print()                                           used by --show

BoardGenerator.h/.cpp
├── generateRandomBoard(n, fleet, rng)                random non-overlapping fleet
└── makeBoardForGame(n, baseSeed, k)                  board k = seed (base + k)   (Benchmark, GUI, tests)

Solver  (abstract, Solver.h/.cpp)
│   state[], remaining[], rng                         shared knowledge
│   reset(), nextShot()=0, feedback(), memoryBytes(), getHeatmap(), debugInfo()
│   makeSolver(key)  <- factory used by main.cpp, Benchmark, GUI, tests
│
├── RandomSolver                    "random"   baseline
│       vector<int> order (Fisher-Yates shuffled)
│
├── HuntTargetSolver(useParity)     "hunt" (false) / "tier1" (true)
│       vector<int> huntList        shuffled parity cells, popped from the back
│       deque<int>  targets         target queue, push_front = "shoot next"
│       vector<int> activeHits      hits not yet part of a sunk ship
│       rebuildHuntList()           O(V) pass when Lmin changes
│
└── ProbabilitySolver               "tier2"
    │   PlacementTable table        every ship position, precomputed
    │   vector<char> alive          placement still possible?
    │   vector<double> weight       density matrix W(r,c)
    │   IndexedMaxHeap heap         max-heap with decreaseKey
    │   fullRecompute()             after hits/sinks
    │   incrementalMiss()           after a plain miss: only the cells within L-1 in that row/col
    │
    └── BitboardSolver              "tier3"   (inherits so Tier 2 weights are the fallback)
        │   vector<vector<int>> cand        valid placements per remaining ship
        │   Bitboard hitMask                active hits as a bitmask
        │   unordered_set<uint64_t> visited Zobrist hash table
        │   dfs()                           backtracking: AND = fits, OR = place, XOR = undo
        │   runMonteCarlo()                 rejection sampling of whole boards
        │   computeCounts()                 picks exact DFS / Monte Carlo / Tier 2 fallback
        │
        └── EntropySolver           "tier4"
                priority_queue<pair<double,int>>   top K cells by p
                entropy(p)                         H(p) = -p log2 p - (1-p) log2(1-p)

IndexedMaxHeap  (IndexedMaxHeap.h/.cpp)               used by ProbabilitySolver
├── heap[], pos[], key[]                              pos[] gives O(1) lookup -> O(log V) decreaseKey
├── build()                                           O(V) bottom-up heapify
└── decreaseKey() / increaseKey() / changeKey()

Bitboard  (Bitboard.h)                                uint64_t w[2] = 128 bits
└── & | ^ ~ |= ^=, set, test, any, count              all O(1)

PlacementTable  (PlacementTable.h/.cpp)
├── struct Placement { length, cells, mask, zobrist }
├── all[], byLength[len], coveringCell[cell]
└── build(n, fleet, seed)                             once per game

Benchmark  (Benchmark.h/.cpp)                         the simulation harness
├── struct GameRecord                                 one CSV row
├── struct Summary                                    mean/median/stddev/min/max/µs/mem
├── playOneGame(solver, k)                            used by runSolver, GUI stats tab, tests
├── runSolver(key, games, csv, progress)              used by main.cpp
└── summarize / writeCsv* / printSummaryTable
```

### Game loop (the same in the CLI, GUI and tests)

```
Board b = makeBoardForGame(n, seed, k)
solver->reset(n, fleet, solverSeed)
while (!b.allSunk()):
    cell = solver->nextShot()          <- timed
    res  = b.fire(cell)                <- NOT timed (it's the referee)
    solver->feedback(cell, res)        <- timed
```

---

## 2. Corrections and improvements to the proposal

### 2.1 Parity filter: rebuild from all unknown cells, don't filter the old list (bug in the proposal)
The proposal says that when Lmin goes from 2 to 3, the solver "does an O(V) pass over its remaining unvisited squares and drops any coordinate where (row + col) % 3 != 0". If that pass is over the old hunt list (which only has `(r+c) % 2 == 0` cells), the result is `(r+c) % 6 == 0`. That pattern is too sparse and can miss a length-3 ship completely. The pass has to go over **all** unshot cells and keep the ones where `(r+c) % Lmin == 0`. That's what `HuntTargetSolver::rebuildHuntList()` does. Still O(V).

(The 50 → 34 → 25 → 20 counts in the proposal are correct for a fresh 10x10 grid. We checked.)

### 2.2 Hunt/target needs to handle adjacent ships
The proposal says that once a second hit gives the orientation, the perpendicular squares are dropped and the solver fires along the line "until the ship sinks". When two ships touch, this goes wrong in two ways:
- the line runs into the *other* ship, so after the sunk message there are still unsunk hits left
- both ends of the line miss without a sink (the hits were actually two parallel ships), so the deque runs empty

Fixes: we keep a list of `activeHits`. After a sink we remove that ship's cells, and if any hits are left we stay in target mode and refill the deque from the neighbours of every remaining hit. We do the same thing if the deque ever runs empty while hits remain.

### 2.3 decreaseKey needs a custom heap
`std::priority_queue` has no decreaseKey. We wrote `IndexedMaxHeap` with a `pos[]` array, which gives O(1) lookup and O(log V) decreaseKey, plus an O(V) bottom-up `build()`.

### 2.4 Incremental Tier 2 update: only subtract placements that were still valid
The proposal's idea (a miss only affects cells within L_max - 1 in the same row and column) is correct. But you can't just subtract the weight of every placement through the miss. If a placement already contained an older miss, it was never counted, and subtracting it again makes weights wrong or even negative. We keep an `alive[]` flag per placement and only subtract placements that were still alive, then mark them dead.

The incremental update is only valid when there are **no active hits**. With hits, the multiplier changes the weights all over the board, so we do a full recompute plus O(V) heapify. In practice a full recompute is only about 600 placements × 4 cells, so the incremental version is more of a DSA demo than a big speedup.

### 2.5 A fully hit placement is impossible (missing constraint, affects Tier 2 and 3)
If every cell of a placement is already HIT and the game never said "sunk", then that ship can't be there, because it would have been sunk. The proposal doesn't mention this. We exclude those placements in both `ProbabilitySolver::fullRecompute()` and `BitboardSolver::prepareSearch()`.

### 2.6 Zobrist memoization: what it can and can't skip
The proposal says to store visited board hashes and skip "branches it has already checked". If you skip a branch, its configurations are **not counted**, so in general this gives wrong probabilities (you'd need to store and re-add the subtree's counts instead). It's only safe here because of how the duplicates arise:
- ships are placed in a fixed order (largest first), so the only way to reach the same state twice is by swapping the two length-3 ships
- every board with both 3-ships has exactly one "twin", so skipping twins halves **every** count equally, and the normalized probabilities stay the same

So we only hash at depths where the ship just placed has the same length as an earlier one, which keeps the hash table small. The Zobrist key belongs to the placement (not to the ship), so both orders XOR to the same hash. We tested that exact DFS and a 400k-sample Monte Carlo agree to within about 0.2% per cell (test [5] in `test_basic.cpp`).

*Possible further improvement (not done):* symmetry breaking, i.e. forcing the second 3-ship's placement index to be bigger than the first one's. That removes the duplicates with no hash table at all. We kept Zobrist because it's in the proposal.

Also, hash collisions (64-bit) could wrongly skip a branch. The chance is negligible, but it's there.

### 2.7 Monte Carlo sampling has to be uniform
The proposal doesn't say how to sample. The obvious approach (place ships one by one, each choosing among the spots still free) is **biased**: it over-samples boards where the later ships had few options. We pick each ship independently and uniformly from its own valid list (avoiding misses and sunk cells), then reject the whole sample if ships overlap or a hit isn't covered. That gives uniform samples over all valid boards.

### 2.8 When does the "late game" exact DFS start?
The proposal says to switch to exact DFS "once enough misses have narrowed down the board" but doesn't say how to decide. We estimate the tree size as the product of valid placements per ship. We measured (with `-DBB_DEBUG`) that the DFS always finishes when this estimate is below about 1e5, and never finishes within budget above about 1e6. So we use `EXACT_SPACE_LIMIT = 3e5` plus a hard `NODE_BUDGET = 300,000` nodes as a safety net. If the DFS goes over budget, we use Monte Carlo for that move.

### 2.9 Bitboards limit board size to 11x11
`uint64_t[2]` is 128 bits, so it only fits up to 121 cells. That conflicts with the "scale to N × N" goal. For bigger boards, Tier 3 and 4 automatically fall back to Tier 2 behaviour (the CLI prints a note). To support bigger boards you'd change `BB_WORDS` in `Bitboard.h`, but then the operations are no longer exactly 2 words.

### 2.10 Entropy needs real probabilities
`H(p)` needs p to be an actual probability. The Tier 2 weights aren't probabilities (dividing by their sum doesn't give P(ship on cell)). So Tier 4 uses the Tier 3 counts: `p = configs covering cell / total configs`. Entropy is only used when those counts come from the exact DFS. In the early game it acts like Tier 3.

The claim that this "cuts down the worst-case number of moves" isn't guaranteed. In Battleship you have to *hit* all 17 cells. A shot at p = 0.5 gives more information, but it hits less often than a shot at p = 0.9. In our results Tier 4 is slightly *worse* than Tier 3 on average (44.98 vs 44.51), and its worst case isn't better either (72 vs 71). See the results section.

### 2.11 Small stuff
- The proposal mentions measuring compute "space", but doesn't say how. We added `memoryBytes()` per solver (a rough size of its main containers, including peak hash table size for Tier 3) and it goes into the CSV.
- We report mean, median, **stddev, min and max**, not just mean and median, because Tier 4's whole argument is about the worst case.
- Timing excludes `Board::fire()` (the referee) and only measures the solver.

---

## 3. Liberties taken (the proposal didn't specify these)

| Thing | What we chose | Why |
|---|---|---|
| How much the solver learns when a ship sinks | It's told which ship sank **and its cells** | Tier 2/3 need to know which cells are "already-sunk ships" (the proposal says so). Standard rules only announce the name. Telling the cells is a common simplification and makes every solver a bit better (including hunt/target) |
| Ships touching | Allowed (only overlap is forbidden) | Standard rules |
| Hit multiplier in Tier 2 | `30^(number of hits covered)` | The proposal just says "large". We tried a few values and 30 was fine |
| Top K for Tier 4 | K = 5 | Not specified |
| When Tier 4 uses entropy | Only when the Tier 3 counts are exact | The proposal says "late game" |
| Monte Carlo size | up to 2000 accepted samples / 30000 attempts per move, needs at least 100 or it falls back to Tier 2 | Accuracy vs speed trade-off |
| DFS limits | EXACT_SPACE_LIMIT = 3e5, NODE_BUDGET = 300k | Measured, see 2.8 |
| Random numbers | `std::mt19937` with `rng() % k` (not `uniform_int_distribution`) | The distribution classes differ between compilers, so the "same boards" guarantee would break between g++ and MSVC. The tiny modulo bias doesn't matter here |
| Solver seed | `(baseSeed + k) * 7919 + 13`, different from the board seed | So the random solver's shuffle isn't correlated with the board generator |
| Tie breaking | Heap: smaller cell index wins. Tier 3: Tier 2 weight breaks ties | Deterministic results |
| Ship order in DFS | Largest to smallest, as in the proposal | It also prunes better |
| "Hunt" without parity | Added as a separate solver (`hunt`) | So the benchmark shows how much parity alone helps |
| GUI library | raylib 5.5 (downloaded by CMake) | Simple, one library, works on Windows/Linux/mac. Retro look drawn with rectangles (win95/minesweeper style). The stats tab runs a smaller benchmark (default 200 games); the 10,000 game numbers come from the CLI |
| Board size in GUI | Fixed 10x10 | The GUI is for the demo; scaling is tested in the CLI (`--size`) |
| Default seed | 12345 | Any number works |
| Summary paper | Not included | It's a write-up deliverable, not code. The CSVs are what it should be based on |

---

## 4. Our results

10,000 games per solver, 10x10, seed 12345, g++ 16 `-O2`, on a normal laptop. Command: `battleship_bench` (all defaults). Every solver played exactly the same 10,000 boards, and there were 0 invalid games (no repeated shots, every game finished).

| solver | mean | median | stddev | min | max | µs / move | mem (KB) |
|---|---|---|---|---|---|---|---|
| random | 95.43 | 97 | 4.84 | 61 | 100 | 0.09 | 0.5 |
| hunt | 59.72 | 59 | 14.92 | 22 | 100 | 0.11 | 0.9 |
| tier1 | 50.95 | 51 | 8.79 | 22 | 78 | 0.12 | 0.7 |
| tier2 | 44.17 | 44 | 8.87 | 21 | 69 | 4.3 | 54.8 |
| tier3 | 44.51 | 44 | 9.12 | 21 | 71 | 584 | 250.7 |
| tier4 | 44.98 | 44 | 8.95 | 20 | 72 | 527 | 250.6 |

(Timings will be different on your machine, but the shot counts should come out exactly the same with the same seed and compiler.)

### Compared to the proposal's claims
- **Random median 96–97**: matches (97).
- **Tier 1 median 62–64**: we got **51**, which is quite a bit better. The main reason is the "solver is told the sunk ship's cells" choice (section 3). Target mode stops as soon as a ship sinks and doesn't waste shots around it. The 62–64 figure is closer to hunt/target with parity when the solver *isn't* told which cells sank.
- **Each tier improves on the last**: true for random → hunt → tier1 → tier2. **Not true for tier 2 → 3 → 4.** Tier 3 is about the same as Tier 2 (slightly worse on average, same median) while being about 100× slower per move.

### Why Tier 3 doesn't beat Tier 2 (it's not a bug)
We were suspicious too, so we checked that Tier 3's probabilities are correct: exact DFS and a 400k-sample Monte Carlo agree to within about 0.002 per cell (test [5]). The reasons we think it doesn't help:
1. In hunt mode, Tier 2's per-ship density already ranks cells almost the same way as the true joint probability. Overlaps between the remaining ships change the numbers a bit, but they rarely change which cell is on top.
2. In target mode, Tier 2's ×30 multiplier is a very aggressive "finish the ship you hit" rule. The true posterior is more balanced, but finishing ships fast is actually good, because every sink gives extra information (the sunk cells), which Tier 2's heuristic indirectly takes advantage of.
3. Greedy "highest probability" is myopic for both tiers, so having exact numbers doesn't help much.

This is a useful result for the report: more exact modelling ≠ fewer shots. A fair conclusion is that Tier 2 is the best trade-off (≈44 shots at 4 µs per move).

### Why Tier 4 is slightly worse
See 2.10. Entropy picks "informative" cells instead of "likely hit" cells, but the game only ends after 17 hits, so the informative shots that miss are partly wasted. If we had more time we'd try a mixed score such as `p + λ·H(p)`, or a real one-step lookahead (expected remaining configurations after the shot).

### Scaling (`--size`)
Tiers 1 and 2 work on any N. Tiers 3 and 4 use bitboards and fall back to Tier 2 above 11x11 (see 2.9).
