#ifndef COMMON_H
#define COMMON_H

// ---------------------------------------------------------------
// Common.h
// small stuff that basically every other file needs.
// we decided to store cells as a single int index (r * n + c)
// instead of a (row, col) pair everywhere because its easier to
// put in vectors/heaps/bitboards. helper functions below convert.
// ---------------------------------------------------------------

#include <vector>
#include <string>
#include <random>

// what the SOLVER knows about a cell. (the Board knows the real ships,
// solvers only get these states back from shots)
enum CellState {
    UNKNOWN = 0,   // not shot yet
    MISS    = 1,   // shot, water
    HIT     = 2,   // shot, hit a ship that is NOT sunk yet ("active hit")
    SUNK    = 3    // part of a ship that has been sunk
};

// what Board::fire() gives back after a shot.
// used in: Board.cpp (creates it), every solver's feedback(), Benchmark.cpp, gui
struct ShotResult {
    bool hit = false;
    bool sunk = false;
    int sunkShipId = -1;         // index into the fleet (0 = carrier ... 4 = destroyer)
    int sunkLength = 0;
    std::vector<int> sunkCells;  // all the cells of the ship that just sunk
    bool alreadyShot = false;    // solver fired at the same cell twice (shouldnt happen, its a bug if it does)
};

// standard fleet from the proposal: 5 + 4 + 3 + 3 + 2 = 17 squares
const std::vector<int> STANDARD_FLEET = {5, 4, 3, 3, 2};

// names just for printing / the gui
inline std::string shipName(int id) {
    switch (id) {
        case 0: return "Carrier";
        case 1: return "Battleship";
        case 2: return "Cruiser";
        case 3: return "Submarine";
        case 4: return "Destroyer";
    }
    return "Ship" + std::to_string(id);
}

// index helpers
inline int toIndex(int r, int c, int n) { return r * n + c; }
inline int rowOf(int cell, int n) { return cell / n; }
inline int colOf(int cell, int n) { return cell % n; }

// Fisher-Yates shuffle. we wrote our own instead of std::shuffle because
// (1) the proposal specifically talks about it and (2) std::shuffle can give
// different orders on different compilers even with the same seed.
// runs in O(V) where V = size of the vector.
// used in: RandomSolver (baseline order), HuntTargetSolver (hunt list order)
inline void fisherYates(std::vector<int>& v, std::mt19937& rng) {
    for (int i = (int)v.size() - 1; i > 0; i--) {
        int j = rng() % (i + 1);   // tiny modulo bias, doesnt matter for us
        int tmp = v[i];
        v[i] = v[j];
        v[j] = tmp;
    }
}

#endif
