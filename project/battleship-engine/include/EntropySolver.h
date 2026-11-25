#ifndef ENTROPY_SOLVER_H
#define ENTROPY_SOLVER_H

#include "BitboardSolver.h"

// ---------------------------------------------------------------
// Tier 4: entropy lookahead.
// uses the Tier 3 counts to get p = P(ship on this cell).
// takes the top K cells by p (from a priority queue) and fires at the one
// with the highest Shannon entropy H(p) (= the one closest to p = 0.5).
//
// only done in the "late game", which we defined as: the Tier 3 counts
// came from the exact DFS (so p is an actual probability, not a sample).
// otherwise it behaves exactly like Tier 3.
// ---------------------------------------------------------------
class EntropySolver : public BitboardSolver {
public:
    EntropySolver() { entropyMoves = 0; lastH = 0; }

    std::string name() const override { return "tier4"; }
    void reset(int n, const std::vector<int>& fleet, unsigned int seed) override;
    int nextShot() override;
    std::string debugInfo() const override;

    // H(p) = -p log2 p - (1-p) log2 (1-p). public + static so the tests can check it
    static double entropy(double p);

protected:
    static const int TOP_K = 5;   // proposal said "top K", didnt give a number

private:
    int entropyMoves;
    double lastH;
};

#endif
