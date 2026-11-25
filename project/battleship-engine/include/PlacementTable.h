#ifndef PLACEMENT_TABLE_H
#define PLACEMENT_TABLE_H

#include <vector>
#include <map>
#include <random>
#include <cstdint>
#include "Bitboard.h"

// one possible spot for a ship (length + start + direction)
struct Placement {
    int length;
    std::vector<int> cells;   // the cells it covers
    Bitboard mask;            // same thing as a bitmask (only valid if n*n <= 128)
    uint64_t zobrist;         // random 64-bit number for Zobrist hashing (Tier 3)
};

// ---------------------------------------------------------------
// PlacementTable: every possible ship position, made ONCE at the start
// of a game ("saved ahead of time" in the proposal).
// for a 10x10: length 5 -> 120 spots, 4 -> 140, 3 -> 160, 2 -> 180
//
// used in: ProbabilitySolver (sliding window = looping these),
//          BitboardSolver (masks for DFS / Monte Carlo)
// ---------------------------------------------------------------
class PlacementTable {
public:
    void build(int n, const std::vector<int>& fleet, unsigned int seed);

    std::vector<Placement> all;
    std::map<int, std::vector<int>> byLength;      // length -> ids into all[]
    std::vector<std::vector<int>> coveringCell;    // cell -> ids of placements that cover it
    bool bitboardOk = false;                       // false if board too big for 128 bits

    size_t memoryBytes() const;
};

#endif
