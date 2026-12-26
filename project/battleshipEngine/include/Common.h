#ifndef COMMON_H
#define COMMON_H

#include <random>
#include <string>
#include <vector>
#include "Settings.h"

// =====================================================================
// Common.h
// Small things that almost every other file needs.
//
// We store a cell as ONE number from 0 to 99 instead of a row and a column:
//     cell = row * 10 + column
// Example: row 2, column 7 is cell 27.
// =====================================================================

// What a solver knows about one cell.
enum CellState {
    UNKNOWN,    // we have not shot here yet
    MISS,       // we shot here and it was water
    HIT,        // we shot here and hit a ship that is still floating
    SUNK        // this cell belongs to a ship that we already sank
};

// What the board tells the solver after a shot.
struct ShotResult {
    bool hit = false;               // did we hit a ship?
    bool sunk = false;              // did this shot sink the ship?
    int sunkShip = -1;              // which ship sank (its position in FLEET)
    std::vector<int> sunkCells;     // all the cells of the ship that sank
};

// Converting between a cell number and its row and column.
int toCell(int row, int col);
int rowOf(int cell);
int colOf(int cell);
bool isInsideBoard(int row, int col);

// Turns a cell number into a name like "A1" or "J10".
std::string cellName(int cell);

// Puts a list in random order (Fisher-Yates shuffle, O(n)).
void shuffleList(std::vector<int>& list, std::mt19937& randomGenerator);

// The current time in microseconds. Used to measure how fast a solver is.
double currentTimeInMicroseconds();

#endif
