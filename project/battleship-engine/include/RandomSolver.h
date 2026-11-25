#ifndef RANDOM_SOLVER_H
#define RANDOM_SOLVER_H

#include "Solver.h"

// Tier 1 part 1: random guessing (BASELINE)
// put every cell in a vector, Fisher-Yates shuffle it once (O(V)),
// then just fire in that order. never repeats a cell.
class RandomSolver : public Solver {
public:
    std::string name() const override { return "random"; }
    void reset(int n, const std::vector<int>& fleet, unsigned int seed) override;
    int nextShot() override;
    size_t memoryBytes() const override { return order.capacity() * sizeof(int); }
    std::string debugInfo() const override;

private:
    std::vector<int> order;
    int pos = 0;
};

#endif
