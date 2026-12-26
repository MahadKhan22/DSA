#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include "Common.h"

// One ship on the board.
struct Ship {
    int length = 0;
    int hitsTaken = 0;
    std::vector<int> cells;     // the cells this ship covers
};

// =====================================================================
// Board = the hidden board with the real ships on it.
// It works like a referee: a solver never looks at it directly. The solver
// only gets a ShotResult back after each shot.
// =====================================================================
class Board {
public:
    Board();    // makes an empty board

    // ---------- placing ships ----------
    // (row, col) is the first cell of the ship. A horizontal ship goes right
    // from there, a vertical ship goes down.
    bool canPlaceShip(int row, int col, int length, bool horizontal) const;
    void placeShip(int row, int col, int length, bool horizontal);

    // ---------- shooting ----------
    ShotResult fire(int cell);

    // ---------- asking about the board ----------
    bool allSunk() const;
    bool isSunk(int ship) const;
    bool wasShot(int cell) const;
    int shipAt(int cell) const;             // which ship is here, or -1 for water
    int getShotsFired() const;
    int getShipsLeft() const;
    const std::vector<Ship>& getShips() const;

    // Prints the board as text. Used by the --show option.
    void print(bool showShips) const;

private:
    std::vector<int> shipOnCell;    // for every cell: which ship is on it, -1 = water
    std::vector<bool> shotAtCell;   // for every cell: have we shot it?
    std::vector<Ship> ships;
    int shotsFired;
    int shipsLeft;
};

#endif
