#include "Board.h"

using namespace std;

Board::Board() : Board(10) {}

Board::Board(int n) {
    this->n = n;
    owner.assign(n * n, -1);
    shot.assign(n * n, false);
    shipsSunk = 0;
    shotsFired = 0;
}

bool Board::canPlace(int r, int c, int len, bool horiz) const {
    for (int k = 0; k < len; k++) {
        int rr = horiz ? r : r + k;
        int cc = horiz ? c + k : c;
        if (rr < 0 || rr >= n || cc < 0 || cc >= n) return false;
        if (owner[toIndex(rr, cc, n)] != -1) return false;   // overlap
    }
    return true;
}

void Board::placeShip(int r, int c, int len, bool horiz) {
    Ship s;
    s.length = len;
    s.hitsTaken = 0;
    int id = ships.size();
    for (int k = 0; k < len; k++) {
        int rr = horiz ? r : r + k;
        int cc = horiz ? c + k : c;
        int cell = toIndex(rr, cc, n);
        owner[cell] = id;
        s.cells.push_back(cell);
    }
    ships.push_back(s);
}

ShotResult Board::fire(int cell) {
    ShotResult res;
    if (cell < 0 || cell >= n * n) {
        // shouldnt happen. treat as a wasted shot
        res.alreadyShot = true;
        shotsFired++;
        return res;
    }
    shotsFired++;
    if (shot[cell]) {
        res.alreadyShot = true;
        // still counts as a shot, the solver wasted it
        return res;
    }
    shot[cell] = true;

    int id = owner[cell];
    if (id == -1) return res;   // miss

    res.hit = true;
    ships[id].hitsTaken++;
    if (ships[id].hitsTaken == ships[id].length) {
        // sunk!! we tell the solver which ship AND which cells
        // (see NOTES.md, the proposal didnt say how much info the solver gets)
        res.sunk = true;
        res.sunkShipId = id;
        res.sunkLength = ships[id].length;
        res.sunkCells = ships[id].cells;
        shipsSunk++;
    }
    return res;
}

void Board::print(ostream& out, bool showShips) const {
    out << "   ";
    for (int c = 0; c < n; c++) out << (c % 10) << " ";
    out << "\n";
    for (int r = 0; r < n; r++) {
        out << (r < 10 ? " " : "") << r << " ";
        for (int c = 0; c < n; c++) {
            int cell = toIndex(r, c, n);
            char ch = '.';
            if (shot[cell]) {
                if (owner[cell] == -1) ch = 'o';
                else if (ships[owner[cell]].hitsTaken == ships[owner[cell]].length) ch = '#';
                else ch = 'X';
            } else if (showShips && owner[cell] != -1) {
                ch = 'S';
            }
            out << ch << " ";
        }
        out << "\n";
    }
}
