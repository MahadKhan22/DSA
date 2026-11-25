#ifndef PROBABILITY_SOLVER_H
#define PROBABILITY_SOLVER_H

#include "Solver.h"
#include "PlacementTable.h"
#include "IndexedMaxHeap.h"

// ---------------------------------------------------------------
// Tier 2: probability density matrix + priority queue
//
// weight W(r,c) = how many valid placements of the remaining ships cover (r,c).
// placements that go through unsunk hits get multiplied by HIT_MULTIPLIER
// for every hit they cover, so hunting and targeting are the same calculation.
// we always fire at the top of the heap (biggest W).
//
// update rules (feedback):
//   - miss AND no active hits  -> incremental update (only cells within L-1 in
//                                 that row/col change), decreaseKey on each one
//   - anything else (hit/sunk) -> full recompute + O(V) heapify
// ---------------------------------------------------------------
class ProbabilitySolver : public Solver {
public:
    ProbabilitySolver();

    std::string name() const override { return "tier2"; }
    void reset(int n, const std::vector<int>& fleet, unsigned int seed) override;
    int nextShot() override;
    void feedback(int cell, const ShotResult& res) override;
    size_t memoryBytes() const override;
    bool getHeatmap(std::vector<double>& out) const override;
    std::string debugInfo() const override;

protected:
    // protected because Tier 3 and 4 inherit from this and reuse the
    // placement table + fall back to these weights in the early game
    PlacementTable table;
    std::vector<char> alive;      // alive[pid] = placement still possible (no miss/sunk cell in it)
    std::vector<double> weight;   // the density matrix W (flattened)
    IndexedMaxHeap heap;
    int activeHitCount;

    int fullRecalcs;
    int incrementalUpdates;

    void fullRecompute();          // used after hits/sunk, and at reset
    void incrementalMiss(int cell);// used after a plain miss in hunt mode

    static constexpr double HIT_MULTIPLIER = 30.0;   // "large weight multiplier", we picked 30 (see NOTES.md)
};

#endif
