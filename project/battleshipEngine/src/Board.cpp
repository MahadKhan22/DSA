#include "Board.h"
#include <iostream>

using namespace std;

Board::Board() {
    shipOnCell.assign(NUM_CELLS, -1);
    shotAtCell.assign(NUM_CELLS, false);
    shotsFired = 0;
    shipsLeft = 0;
}

// ---------------------------------------------------------------------
// placing ships
// ---------------------------------------------------------------------

bool Board::canPlaceShip(int row, int col, int length, bool horizontal) const {
    for (int i = 0; i < length; i++) {
        // the ship must stay on the board...
        if (!isInsideBoard(row, col)) {
            return false;
        }
        // ...and must not overlap another ship
        if (shipOnCell[toCell(row, col)] != -1) {
            return false;
        }
        // move to the next cell of the ship
        if (horizontal) {
            col++;
        } else {
            row++;
        }
    }
    return true;
}

void Board::placeShip(int row, int col, int length, bool horizontal) {
    int shipNumber = ships.size();

    Ship ship;
    ship.length = length;
    for (int i = 0; i < length; i++) {
        int cell = toCell(row, col);
        ship.cells.push_back(cell);
        shipOnCell[cell] = shipNumber;

        if (horizontal) {
            col++;
        } else {
            row++;
        }
    }
    ships.push_back(ship);
    shipsLeft++;
}

// ---------------------------------------------------------------------
// shooting
// ---------------------------------------------------------------------

ShotResult Board::fire(int cell) {
    ShotResult result;      // starts as a miss
    shotsFired++;
    shotAtCell[cell] = true;

    int shipNumber = shipOnCell[cell];
    if (shipNumber == -1) {
        return result;      // water, so it stays a miss
    }

    result.hit = true;
    ships[shipNumber].hitsTaken++;

    if (isSunk(shipNumber)) {
        result.sunk = true;
        result.sunkShip = shipNumber;
        result.sunkCells = ships[shipNumber].cells;
        shipsLeft--;
    }
    return result;
}

// ---------------------------------------------------------------------
// asking about the board
// ---------------------------------------------------------------------

bool Board::allSunk() const {
    return shipsLeft == 0;
}

bool Board::isSunk(int ship) const {
    return ships[ship].hitsTaken == ships[ship].length;
}

bool Board::wasShot(int cell) const {
    return shotAtCell[cell];
}

int Board::shipAt(int cell) const {
    return shipOnCell[cell];
}

int Board::getShotsFired() const {
    return shotsFired;
}

int Board::getShipsLeft() const {
    return shipsLeft;
}

const vector<Ship>& Board::getShips() const {
    return ships;
}

// .  not shot yet      o  miss
// X  hit               #  sunk ship
// S  hidden ship (only when showShips is true)
void Board::print(bool showShips) const {
    cout << "  ";
    for (int col = 0; col < BOARD_SIZE; col++) {
        cout << " " << col + 1;
    }
    cout << "\n";

    for (int row = 0; row < BOARD_SIZE; row++) {
        cout << (char)('A' + row) << " ";
        for (int col = 0; col < BOARD_SIZE; col++) {
            int cell = toCell(row, col);
            int ship = shipOnCell[cell];
            char symbol = '.';

            if (shotAtCell[cell]) {
                if (ship == -1) {
                    symbol = 'o';
                } else if (isSunk(ship)) {
                    symbol = '#';
                } else {
                    symbol = 'X';
                }
            } else if (showShips && ship != -1) {
                symbol = 'S';
            }
            cout << " " << symbol;
        }
        cout << "\n";
    }
}
