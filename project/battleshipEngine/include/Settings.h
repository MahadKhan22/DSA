#ifndef SETTINGS_H
#define SETTINGS_H

#include <string>
#include <vector>

// =====================================================================
// Settings.h
// Every number we might want to change is in this one file.
// After changing something here, rebuild the project
// with cmake --build build -j 8 
// =====================================================================

// ---------- the game ----------

const int BOARD_SIZE = 10;                          // 10 rows and 10 columns
const int NUM_CELLS = BOARD_SIZE * BOARD_SIZE;      // 100 cells

// Length of every ship, and its name. Both lists must have the same number of items.
const std::vector<int> FLEET = {5, 4, 3, 3, 2};
const std::vector<std::string> FLEET_NAMES = {"Carrier", "Battleship", "Cruiser", "Submarine", "Destroyer"};

// ---------- the benchmark ----------

const unsigned int BASE_SEED = 12345;       // game number g is made from the seed (BASE_SEED + g)
const int GAMES_PER_SOLVER = 10000;         // used by the command line benchmark
const int GUI_GAMES_PER_SOLVER = 200;       // used by the Statistics tab of the GUI

// ---------- the solvers ----------

// Tier 2: a ship position that covers a hit counts 30 times more.
// If it covers two hits it counts 30 * 30 times more, and so on.
const double HIT_MULTIPLIER = 30.0;

// Tier 3: use the DFS only when the estimated number of ship
// arrangements is smaller than this. Before that, use the Tier 2 weights.
const double DFS_LIMIT = 100000;

#endif
