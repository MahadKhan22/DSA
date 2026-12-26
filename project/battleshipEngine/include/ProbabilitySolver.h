#ifndef PROBABILITY_SOLVER_H
#define PROBABILITY_SOLVER_H

#include <queue>
#include "PlacementTable.h"
#include "Solver.h"

// =====================================================================
// Tier 2: Probability
//
// Before every shot, give each cell a weight: the number of ways a remaining
// ship could cover that cell. Then fire at the cell with the biggest weight.
//
// Positions that cover a hit count much more (HIT_MULTIPLIER), so the solver
// automatically finishes a ship after hitting it. That is why this solver
// doesn't need separate hunt and target modes.
// =====================================================================
class ProbabilitySolver : public Solver {
public:
    std::string name() const override;
    void reset(unsigned int seed) override;
    int nextShot() override;
    void feedback(int cell, const ShotResult& result) override;
    size_t memoryBytes() const override;
    std::vector<double> getHeatmap() const override;
    std::string statusText() const override;

protected:      // "protected" and not "private", because Tier 3 uses these too
    PlacementTable table;
    std::vector<double> weights;        // one weight for every cell

    // A max-heap of (weight, -cell). The biggest weight is always on top.
    // The cell number is negative so that, when two weights are equal, the
    // cell with the smaller number comes first.
    std::priority_queue<std::pair<double, int>> bestCells;

    void recomputeWeights();
    void addWeightOfPlacement(const Placement& placement);
};

#endif
