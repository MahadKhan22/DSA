#ifndef HUNT_TARGET_SOLVER_H
#define HUNT_TARGET_SOLVER_H

#include <deque>
#include "Solver.h"

// =====================================================================
// Tier 1: Hunt and Target
//
// HUNT mode:   no unsunk hits, so fire at random cells to find a ship.
// TARGET mode: we hit something, so fire at the cells around the hit.
//
// This class is used for two solvers:
//   "hunt"  (useParity = false): hunts on every cell
//   "tier1" (useParity = true):  hunts only on a checkerboard pattern
//
// Parity: if the smallest ship left has length 2, every ship must touch a
// cell where (row + col) % 2 == 0. So we only need to hunt on those cells.
// When the smallest ship left has length 3 we use (row + col) % 3, and so on.
// =====================================================================
class HuntTargetSolver : public Solver {
public:
    HuntTargetSolver(bool useParity);

    std::string name() const override;
    void reset(unsigned int seed) override;
    int nextShot() override;
    void feedback(int cell, const ShotResult& result) override;
    size_t memoryBytes() const override;
    std::string statusText() const override;

private:
    bool useParity;
    int paritySpacing = 2;          // length of the smallest ship left

    std::vector<int> huntCells;     // cells for HUNT mode, in random order
    std::deque<int> targetCells;    // cells for TARGET mode, best one at the front

    void rebuildHuntCells();
    void rebuildTargetCells();
    void addTarget(int hitCell, int rowStep, int colStep);
};

#endif
