#ifndef PLACEMENT_TABLE_H
#define PLACEMENT_TABLE_H

#include <map>
#include <vector>
#include "Bitboard.h"
#include "Common.h"

// One possible position of a ship.
struct Placement {
    int length = 0;
    std::vector<int> cells;     // the cells the ship would cover
    Bitboard mask;              // the same cells, as a bitboard
};

// =====================================================================
// PlacementTable = a list of every position where a ship could be on an
// empty board. We make it once per game, so the solvers can just loop over it.
//
// Number of positions:  length 5: 120,  length 4: 140,
//                       length 3: 160,  length 2: 180
// =====================================================================
class PlacementTable {
public:
    void build();
    size_t memoryBytes() const;

    std::vector<Placement> placements;              // every position
    std::map<int, std::vector<int>> indexesByLength;  // ship length -> indexes in placements

private:
    void addPlacement(int row, int col, int length, bool horizontal);
};

#endif
