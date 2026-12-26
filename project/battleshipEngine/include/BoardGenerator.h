#ifndef BOARD_GENERATOR_H
#define BOARD_GENERATOR_H

#include "Board.h"

// Makes the random board for game number gameNumber.
// The same seed and game number always give the same board, so every solver
// plays exactly the same boards.
Board makeBoardForGame(unsigned int baseSeed, int gameNumber);

// The seed for the solver's own random choices in this game. It is different
// from the board's seed, so the solver's choices are not related to the board.
unsigned int solverSeedForGame(unsigned int baseSeed, int gameNumber);

#endif
