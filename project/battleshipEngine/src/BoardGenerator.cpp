#include "BoardGenerator.h"

using namespace std;

Board makeBoardForGame(unsigned int baseSeed, int gameNumber) {
    mt19937 randomGenerator(baseSeed + gameNumber);
    Board board;

    for (int length : FLEET) {
        // keep trying random positions until the ship fits
        bool placed = false;
        while (!placed) {
            bool horizontal = (randomGenerator() % 2 == 0);
            int row = randomGenerator() % BOARD_SIZE;
            int col = randomGenerator() % BOARD_SIZE;

            if (board.canPlaceShip(row, col, length, horizontal)) {
                board.placeShip(row, col, length, horizontal);
                placed = true;
            }
        }
    }
    return board;
}

// The numbers 7919 and 13 are not special. They just mix up the seed.
unsigned int solverSeedForGame(unsigned int baseSeed, int gameNumber) {
    return (baseSeed + gameNumber) * 7919 + 13;
}
