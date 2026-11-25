// =====================================================================
// test_basic.cpp - quick sanity tests. no test framework, just asserts
// and prints. run:  battleship_tests
//
// checks:
//   1. boards have 17 ship squares, no overlaps, same seed = same board
//   2. IndexedMaxHeap gives the same answer as a brute force max
//   3. every solver finishes every game without repeating a cell
//   4. entropy function values
//   5. tier 3 exact DFS and monte carlo roughly agree (catches dfs bugs)
// =====================================================================

#include <iostream>
#include <cstdlib>
#include <cmath>
#include <random>
#include <set>

#include "BoardGenerator.h"
#include "IndexedMaxHeap.h"
#include "Solver.h"
#include "Benchmark.h"
#include "EntropySolver.h"

using namespace std;

int failures = 0;
#define CHECK(cond, msg) do { if (!(cond)) { cout << "  FAIL: " << msg << "\n"; failures++; } } while (0)

void testBoards() {
    cout << "[1] board generator\n";
    for (int g = 0; g < 2000; g++) {
        Board b = makeBoardForGame(10, 999, g);
        int shipCells = 0;
        set<int> seen;
        for (auto& s : b.getShips()) {
            for (int c : s.cells) {
                CHECK(seen.count(c) == 0, "overlapping ships on board " << g);
                seen.insert(c);
                shipCells++;
            }
        }
        CHECK(shipCells == 17, "board " << g << " has " << shipCells << " ship cells");
    }
    // same seed -> same board
    Board a = makeBoardForGame(10, 5, 3), b = makeBoardForGame(10, 5, 3);
    for (int i = 0; i < 100; i++) CHECK(a.shipAt(i) == b.shipAt(i), "seeded boards differ");
    // bigger board works too
    Board big = makeBoardForGame(20, 1, 0);
    CHECK(big.getShips().size() == 5, "20x20 board missing ships");
}

void testHeap() {
    cout << "[2] indexed max heap\n";
    mt19937 rng(1);
    vector<double> keys(100);
    for (auto& k : keys) k = rng() % 1000;
    IndexedMaxHeap h;
    h.build(keys);
    for (int step = 0; step < 5000; step++) {
        int item = rng() % 100;
        double nk = (double)(rng() % 1000);
        keys[item] = nk;
        h.changeKey(item, nk);
        // brute force max (ties -> smaller id, same rule as the heap)
        int best = 0;
        for (int i = 1; i < 100; i++) if (keys[i] > keys[best]) best = i;
        CHECK(h.top() == best, "heap top wrong at step " << step);
        if (h.top() != best) break;
    }
}

void testSolvers() {
    cout << "[3] all solvers finish games correctly\n";
    Benchmark bench(10, 777);
    for (auto& key : allSolverKeys()) {
        Solver* s = makeSolver(key);
        int gamesToRun = (key == "tier3" || key == "tier4") ? 30 : 300;
        for (int g = 0; g < gamesToRun; g++) {
            GameRecord r = bench.playOneGame(s, g);
            CHECK(r.valid, key << " game " << g << " invalid (repeated a cell or didnt finish)");
            CHECK(r.shots >= 17 && r.shots <= 100, key << " weird shot count " << r.shots);
            if (!r.valid) break;
        }
        delete s;
        cout << "    " << key << " ok\n";
    }
    // a non-10x10 board too
    Benchmark bench12(12, 3);
    for (auto& key : allSolverKeys()) {
        Solver* s = makeSolver(key);
        GameRecord r = bench12.playOneGame(s, 0);
        CHECK(r.valid, key << " failed on 12x12");
        delete s;
    }
}

void testEntropy() {
    cout << "[4] entropy\n";
    CHECK(fabs(EntropySolver::entropy(0.5) - 1.0) < 1e-9, "H(0.5) should be 1");
    CHECK(EntropySolver::entropy(0.0) == 0.0, "H(0) should be 0");
    CHECK(EntropySolver::entropy(1.0) == 0.0, "H(1) should be 0");
    CHECK(fabs(EntropySolver::entropy(0.2) - EntropySolver::entropy(0.8)) < 1e-9, "H should be symmetric");
}

// subclass just so we can reach the protected stuff
struct PeekSolver : public BitboardSolver {
    double maxDiffExactVsMC() {
        prepareSearch();
        if (!runExact()) return -1;
        vector<double> ex = counts;
        double et = totalConfigs;
        vector<double> acc(n * n, 0);
        double tot = 0;
        for (int rep = 0; rep < 50; rep++) {
            runMonteCarlo();
            for (int i = 0; i < n * n; i++) acc[i] += counts[i];
            tot += totalConfigs;
        }
        double worst = 0;
        for (int i = 0; i < n * n; i++) worst = max(worst, fabs(ex[i] / et - acc[i] / tot));
        return worst;
    }
};

void testExactVsMonteCarlo() {
    cout << "[5] tier 3 exact dfs vs monte carlo\n";
    Board b = makeBoardForGame(10, 12345, 0);
    PeekSolver s;
    s.reset(10, STANDARD_FLEET, 1);
    // play 30 shots so the board is narrowed down enough for the exact dfs
    for (int i = 0; i < 30 && !b.allSunk(); i++) {
        int c = s.nextShot();
        ShotResult r = b.fire(c);
        s.feedback(c, r);
    }
    double d = s.maxDiffExactVsMC();
    if (d < 0) cout << "    (dfs too big at this point, skipped)\n";
    else {
        cout << "    max |p_exact - p_mc| = " << d << "\n";
        CHECK(d < 0.02, "exact and monte carlo disagree too much");
    }
}

int main() {
    testBoards();
    testHeap();
    testSolvers();
    testEntropy();
    testExactVsMonteCarlo();
    if (failures == 0) cout << "\nALL TESTS PASSED\n";
    else cout << "\n" << failures << " FAILURES\n";
    return failures == 0 ? 0 : 1;
}
