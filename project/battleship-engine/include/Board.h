#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <iostream>
#include "Common.h"

// one ship on the hidden board
struct Ship {
    int length;
    std::vector<int> cells;   // cell indices it covers
    int hitsTaken;
};

// ---------------------------------------------------------------
// Board = the hidden "answer" board. this is the referee basically.
// the solver never touches this directly, it only calls fire() through
// the benchmark harness (or the gui) and gets a ShotResult back.
// ---------------------------------------------------------------
class Board {
public:
    Board();
    Board(int n);

    int size() const { return n; }

    // can a ship of length len go at (r,c)? horiz = going right, else going down
    // used in: BoardGenerator.cpp when placing random ships
    bool canPlace(int r, int c, int len, bool horiz) const;

    // actually puts it there (doesnt check, call canPlace first!)
    // used in: BoardGenerator.cpp, tests
    void placeShip(int r, int c, int len, bool horiz);

    // shoot at a cell. returns hit/miss/sunk info.
    // used in: Benchmark::playOneGame, gui_main.cpp
    ShotResult fire(int cell);

    bool allSunk() const { return shipsSunk == (int)ships.size(); }
    int shipAt(int cell) const { return owner[cell]; }   // -1 = water
    bool wasShot(int cell) const { return shot[cell]; }
    const std::vector<Ship>& getShips() const { return ships; }
    int getShotsFired() const { return shotsFired; }
    int getShipsSunk() const { return shipsSunk; }

    // prints the board as text (for debugging and the --show flag)
    void print(std::ostream& out, bool showShips) const;

private:
    int n;
    std::vector<int> owner;   // which ship is on each cell, -1 if none
    std::vector<bool> shot;
    std::vector<Ship> ships;
    int shipsSunk;
    int shotsFired;
};

#endif
