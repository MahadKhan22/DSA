#ifndef BITBOARD_SOLVER_H
#define BITBOARD_SOLVER_H

#include <unordered_set>
#include "ProbabilitySolver.h"
#include "Bitboard.h"

// ---------------------------------------------------------------
// Tier 3: place ALL remaining ships together (so overlaps between the
// remaining ships are handled, which Tier 2 ignores).
//
// every move:
//   1. estimate how big the search is (product of #choices per ship)
//   2. small enough -> exact DFS backtracking over bitboards, with Zobrist
//      hashing to skip duplicate states (the two length-3 ships)
//      if the DFS goes over NODE_BUDGET we give up on it this move
//   3. otherwise / gave up -> Monte Carlo: sample random valid boards
//   4. if Monte Carlo couldnt find enough valid boards -> use Tier 2 weights
//
// inherits from ProbabilitySolver so the Tier 2 weights are always up to
// date and ready as a fallback.
// ---------------------------------------------------------------
class BitboardSolver : public ProbabilitySolver {
public:
    BitboardSolver();

    std::string name() const override { return "tier3"; }
    void reset(int n, const std::vector<int>& fleet, unsigned int seed) override;
    int nextShot() override;
    size_t memoryBytes() const override;
    bool getHeatmap(std::vector<double>& out) const override;
    std::string debugInfo() const override;

protected:
    // results of the last computeCounts()
    std::vector<double> counts;   // counts[cell] = how many configs (or samples) put a ship there
    double totalConfigs;
    bool lastWasExact;
    std::string lastMethod;       // "exact" / "monte carlo" / "tier2 fallback" (for gui)

    // fills counts/totalConfigs. returns false if we should just use Tier 2.
    // used in: BitboardSolver::nextShot and EntropySolver::nextShot
    bool computeCounts();

    // picks the unknown cell with the biggest count
    int pickMaxCount() const;

    // tuning knobs (we picked these by trial and error, see NOTES.md)
    static constexpr double EXACT_SPACE_LIMIT = 3e5;   // try exact dfs if product of choices < this
    static constexpr long long NODE_BUDGET   = 300000; // max dfs nodes per move before giving up
    static const int MC_SAMPLES       = 2000;          // accepted samples we want
    static const int MC_MAX_ATTEMPTS  = 30000;         // give up sampling after this many tries
    static const int MC_MIN_ACCEPTED  = 100;           // less than this -> not trustworthy, use tier 2

protected:
    // per-move search stuff (protected so the test can poke at it)
    std::vector<int> shipOrder;                // remaining ship lengths, biggest first
    std::vector<std::vector<int>> cand;        // cand[d] = placement ids for ship d that dont touch a miss/sunk cell
    std::vector<int> cellsLeft;                // cellsLeft[d] = total length of ships d..end
    std::vector<char> dupLength;               // dupLength[d] = ship d has the same length as an earlier ship
    Bitboard hitMask;                          // active (unsunk) hits
    std::unordered_set<uint64_t> visited;      // zobrist hashes of states we've already expanded
    long long nodes;
    bool aborted;
    size_t peakVisited;
    std::mt19937 mcRng;

    // stats for the gui
    int exactMoves, mcMoves, fallbackMoves, abortedDfs;

    void prepareSearch();
    bool runExact();
    void dfs(int d, Bitboard& occ, uint64_t hash);
    bool runMonteCarlo();
};

#endif
