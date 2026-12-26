#ifndef BITBOARD_SOLVER_H
#define BITBOARD_SOLVER_H

#include "Bitboard.h"
#include "ProbabilitySolver.h"

// =====================================================================
// Tier 3: Bitboard DFS
//
// Tier 2 looks at each ship separately. Tier 3 tries EVERY way to place all
// the remaining ships together, and counts how often each cell has a ship.
// Then it fires at the cell with the biggest count.
//
// Early in the game there are billions of ways, which is too slow. So:
//   too many arrangements  -> use the Tier 2 weights
//   fewer than DFS_LIMIT   -> use the DFS
//
// It is a child of ProbabilitySolver, so it already has the Tier 2 weights.
// =====================================================================
class BitboardSolver : public ProbabilitySolver {
public:
    std::string name() const override;
    void reset(unsigned int seed) override;
    int nextShot() override;
    size_t memoryBytes() const override;
    std::vector<double> getHeatmap() const override;
    std::string statusText() const override;

private:
    std::vector<double> counts;     // for every cell: how many valid boards have a ship here
    double validBoards = 0;         // how many valid boards the DFS found (0 = DFS not used yet)

    // Counts all valid boards with the DFS, and fills counts and validBoards.
    // Returns false (and does nothing) if there are still too many arrangements.
    bool countAllBoards();

    // possiblePlacements[0] = the positions that are still possible for the first
    // remaining ship, possiblePlacements[1] = for the second remaining ship, ...
    std::vector<std::vector<int>> possiblePlacements;

    Bitboard hitCells;              // the hits that don't belong to a sunk ship
    Bitboard occupiedCells;         // the cells taken by the ships the DFS has placed
    std::vector<int> placedShips;   // the positions the DFS has chosen so far

    void findPossiblePlacements();
    double estimateArrangements() const;
    void dfs(int shipNumber);
    void countThisBoard();
};

#endif
