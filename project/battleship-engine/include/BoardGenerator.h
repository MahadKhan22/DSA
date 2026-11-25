#ifndef BOARD_GENERATOR_H
#define BOARD_GENERATOR_H

#include <random>
#include <vector>
#include "Board.h"

// random board generator from section 2 of the proposal.
// places the fleet randomly with no overlaps (ships CAN touch each other,
// standard rules dont forbid that).
// used in: Benchmark.cpp (makeBoardForGame), tests
Board generateRandomBoard(int n, const std::vector<int>& fleet, std::mt19937& rng);

// the "seeded testing" part: board number k is always made from seed (baseSeed + k)
// so every solver plays the exact same boards.
// used in: Benchmark.cpp and gui_main.cpp (so board #7 in the gui = board #7 in the csv)
Board makeBoardForGame(int n, unsigned int baseSeed, int gameIndex);

#endif
