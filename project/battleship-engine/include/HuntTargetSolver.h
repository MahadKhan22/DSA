#ifndef HUNT_TARGET_SOLVER_H
#define HUNT_TARGET_SOLVER_H

#include <deque>
#include "Solver.h"

// Tier 1 parts 2 + 3: Hunt/Target with a deque, + (optional) dynamic parity.
//
//  useParity = false  ->  "hunt"  : hunt mode fires at random cells
//  useParity = true   ->  "tier1" : hunt mode only fires at cells where
//                                   (row + col) % Lmin == 0
//
// we kept both as one class because the target part is exactly the same,
// only the hunt list is different. that way the benchmark shows how much
// the parity filter alone helps.
class HuntTargetSolver : public Solver {
public:
    HuntTargetSolver(bool useParity);

    std::string name() const override { return useParity ? "tier1" : "hunt"; }
    void reset(int n, const std::vector<int>& fleet, unsigned int seed) override;
    int nextShot() override;
    void feedback(int cell, const ShotResult& res) override;
    size_t memoryBytes() const override;
    std::string debugInfo() const override;

private:
    bool useParity;
    bool targetMode;

    std::vector<int> huntList;   // shuffled hunt candidates, we pop from the back
    std::deque<int> targets;     // target mode queue (front = shoot next)
    std::vector<int> activeHits; // hits that dont belong to a sunk ship yet

    int firstHit;                // the hit that started target mode
    int orientation;             // 0 = dont know yet, 1 = horizontal, 2 = vertical
    int currentLmin;             // smallest ship still alive (for parity)

    // helpers (all only used inside HuntTargetSolver.cpp)
    void rebuildHuntList();              // O(V) pass, used at reset + when Lmin changes
    void pushNeighbours(int cell);       // pushes up/down/left/right to back of deque
    void rebuildTargetsFromHits();       // backup plan when the deque runs dry
    void keepOnlyLine();                 // removes perpendicular cells once orientation is known
    void pushIfUnknown(int r, int c, bool front);
};

#endif
