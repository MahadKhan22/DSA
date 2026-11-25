#include "ProbabilitySolver.h"
#include <cmath>

using namespace std;

ProbabilitySolver::ProbabilitySolver() {
    activeHitCount = 0;
    fullRecalcs = 0;
    incrementalUpdates = 0;
}

void ProbabilitySolver::reset(int n, const vector<int>& fleet, unsigned int seed) {
    Solver::reset(n, fleet, seed);
    table.build(n, fleet, seed);
    alive.assign(table.all.size(), 1);
    fullRecalcs = 0;
    incrementalUpdates = 0;
    fullRecompute();
}

// the "sliding window count" from the proposal. we dont literally slide a
// window, we loop over the precomputed placements which is the same thing.
// cost ~ (number of placements) * L  = about 600 * 4 on a 10x10. cheap.
void ProbabilitySolver::fullRecompute() {
    fullRecalcs++;
    weight.assign(n * n, 0.0);

    activeHitCount = 0;
    for (int i = 0; i < n * n; i++) if (state[i] == HIT) activeHitCount++;

    for (int pid = 0; pid < (int)table.all.size(); pid++) {
        const Placement& p = table.all[pid];
        bool ok = true;
        int hitsCovered = 0;
        for (int c : p.cells) {
            if (state[c] == MISS || state[c] == SUNK) { ok = false; break; }
            if (state[c] == HIT) hitsCovered++;
        }
        alive[pid] = ok;
        if (!ok) continue;
        // all cells already hit but no "sunk" message -> impossible spot
        // (we dont mark it dead in alive[] because a later miss cant change that anyway)
        if (hitsCovered == p.length) continue;

        int k = countRemaining(p.length);   // e.g. 2 if both 3-ships are still alive
        if (k == 0) continue;

        double w = k * pow(HIT_MULTIPLIER, hitsCovered);
        for (int c : p.cells) {
            if (state[c] == UNKNOWN) weight[c] += w;   // already-shot cells never get weight
        }
    }

    // build the heap. shot cells get -1 so they're always at the bottom
    vector<double> keys(n * n);
    for (int i = 0; i < n * n; i++) keys[i] = (state[i] == UNKNOWN) ? weight[i] : -1.0;
    heap.build(keys);   // O(V)
}

// a miss at `cell` kills every placement going through it. those placements
// only cover cells in the same row/col within (L-1) of the miss, so only those
// cells lose weight. we subtract and call decreaseKey on them.
//
// IMPORTANT: only subtract placements that were still alive! a placement that
// already had another miss in it was never counted, subtracting it again would
// make weights wrong (we had negative weights before we fixed this lol)
void ProbabilitySolver::incrementalMiss(int cell) {
    incrementalUpdates++;
    for (int pid : table.coveringCell[cell]) {
        if (!alive[pid]) continue;
        alive[pid] = 0;
        const Placement& p = table.all[pid];
        int k = countRemaining(p.length);
        if (k == 0) continue;
        for (int c : p.cells) {
            if (state[c] != UNKNOWN) continue;
            weight[c] -= k;   // no hits around so the multiplier is just 1
            heap.decreaseKey(c, weight[c]);
        }
    }
    weight[cell] = 0;
    heap.decreaseKey(cell, -1.0);   // shot cell goes to the bottom
}

int ProbabilitySolver::nextShot() {
    int best = heap.top();
    if (state[best] != UNKNOWN) {
        // shouldnt happen, but just in case pick any unknown cell
        for (int i = 0; i < n * n; i++) if (state[i] == UNKNOWN) return i;
    }
    return best;
}

void ProbabilitySolver::feedback(int cell, const ShotResult& res) {
    Solver::feedback(cell, res);
    if (res.alreadyShot) return;
    if (!res.hit && activeHitCount == 0) {
        incrementalMiss(cell);
    } else {
        // hit or sunk (or a miss while targeting): the multipliers change
        // everywhere so just redo it. still cheap.
        fullRecompute();
    }
}

size_t ProbabilitySolver::memoryBytes() const {
    return table.memoryBytes() + alive.capacity() + weight.capacity() * sizeof(double)
         + heap.memoryBytes() + state.capacity() * sizeof(int);
}

bool ProbabilitySolver::getHeatmap(vector<double>& out) const {
    out = weight;
    return true;
}

string ProbabilitySolver::debugInfo() const {
    return "full recalcs=" + to_string(fullRecalcs) + "  incremental=" + to_string(incrementalUpdates)
         + "  activeHits=" + to_string(activeHitCount);
}
