#ifndef RANDOM_SOLVER_H
#define RANDOM_SOLVER_H

#include "Solver.h"

// =====================================================================
// Random solver (the baseline that we compare everything else to)
// Puts all 100 cells in random order at the start, then fires in that order.
// =====================================================================
class RandomSolver : public Solver {
public:
    std::string name() const override;
    void reset(unsigned int seed) override;
    int nextShot() override;
    size_t memoryBytes() const override;
    std::string statusText() const override;

private:
    std::vector<int> shuffledCells;
    int nextIndex = 0;              // our position in shuffledCells
};

#endif
