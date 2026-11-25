#include "Solver.h"
#include "RandomSolver.h"
#include "HuntTargetSolver.h"
#include "ProbabilitySolver.h"
#include "BitboardSolver.h"
#include "EntropySolver.h"

#include <algorithm>

using namespace std;

void Solver::reset(int n, const vector<int>& fleet, unsigned int seed) {
    this->n = n;
    state.assign(n * n, UNKNOWN);
    remaining = fleet;
    rng.seed(seed);
}

void Solver::feedback(int cell, const ShotResult& res) {
    if (res.alreadyShot) return;   // nothing new learned
    if (!res.hit) {
        state[cell] = MISS;
        return;
    }
    state[cell] = HIT;
    if (res.sunk) {
        for (int c : res.sunkCells) state[c] = SUNK;
        // remove ONE ship of that length from remaining (there are two 3's!)
        for (int i = 0; i < (int)remaining.size(); i++) {
            if (remaining[i] == res.sunkLength) {
                remaining.erase(remaining.begin() + i);
                break;
            }
        }
    }
}

int Solver::smallestRemaining() const {
    if (remaining.empty()) return 0;
    return *min_element(remaining.begin(), remaining.end());
}

int Solver::largestRemaining() const {
    if (remaining.empty()) return 0;
    return *max_element(remaining.begin(), remaining.end());
}

int Solver::countRemaining(int len) const {
    int k = 0;
    for (int x : remaining) if (x == len) k++;
    return k;
}

// ---------------- factory ----------------

Solver* makeSolver(const string& key) {
    if (key == "random") return new RandomSolver();
    if (key == "hunt")   return new HuntTargetSolver(false);
    if (key == "tier1")  return new HuntTargetSolver(true);
    if (key == "tier2")  return new ProbabilitySolver();
    if (key == "tier3")  return new BitboardSolver();
    if (key == "tier4")  return new EntropySolver();
    return nullptr;
}

vector<string> allSolverKeys() {
    return {"random", "hunt", "tier1", "tier2", "tier3", "tier4"};
}

string prettySolverName(const string& key) {
    if (key == "random") return "Random (baseline)";
    if (key == "hunt")   return "Hunt/Target";
    if (key == "tier1")  return "T1 Hunt+Parity";
    if (key == "tier2")  return "T2 Probability";
    if (key == "tier3")  return "T3 Bitboard DFS";
    if (key == "tier4")  return "T4 Entropy";
    return key;
}
