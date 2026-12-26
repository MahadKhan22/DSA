#include "BitboardSolver.h"

using namespace std;

string BitboardSolver::name() const {
    return "tier3";
}

void BitboardSolver::reset(unsigned int seed) {
    ProbabilitySolver::reset(seed);
    counts.assign(NUM_CELLS, 0);
    validBoards = 0;
}

// ---------------------------------------------------------------------
// choosing a shot
// ---------------------------------------------------------------------

int BitboardSolver::nextShot() {
    bool dfsWasUsed = countAllBoards();
    if (!dfsWasUsed) {
        return ProbabilitySolver::nextShot();   // early game: same as Tier 2
    }

    // find the cell with the biggest count
    int bestCell = -1;
    for (int cell = 0; cell < NUM_CELLS; cell++) {
        if (cellState[cell] != UNKNOWN) {
            continue;
        }
        if (bestCell == -1 || counts[cell] > counts[bestCell]) {
            bestCell = cell;
        } else if (counts[cell] == counts[bestCell] && weights[cell] > weights[bestCell]) {
            bestCell = cell;    // same count, so the Tier 2 weight decides
        }
    }
    return bestCell;
}

// This is where we switch from Tier 2 to the DFS.
bool BitboardSolver::countAllBoards() {
    findPossiblePlacements();
    if (estimateArrangements() >= DFS_LIMIT) {
        return false;
    }

    counts.assign(NUM_CELLS, 0);
    validBoards = 0;
    occupiedCells = Bitboard();     // start with an empty board
    placedShips.clear();
    dfs(0);                         // start with the first ship
    return true;
}

// ---------------------------------------------------------------------
// preparing the search
// ---------------------------------------------------------------------

// For every remaining ship, lists the positions where it could still be.
void BitboardSolver::findPossiblePlacements() {
    Bitboard blockedCells;      // a remaining ship can't be on a miss or a sunk ship
    hitCells = Bitboard();
    for (int cell = 0; cell < NUM_CELLS; cell++) {
        if (cellState[cell] == MISS || cellState[cell] == SUNK) {
            blockedCells.addCell(cell);
        }
        if (cellState[cell] == HIT) {
            hitCells.addCell(cell);
        }
    }

    possiblePlacements.clear();
    for (int length : shipsLeft) {
        vector<int> possible;
        for (int index : table.indexesByLength[length]) {
            const Bitboard& ship = table.placements[index].mask;
            if (ship.overlaps(blockedCells)) {
                continue;
            }
            // if every cell was already hit, the ship would have been reported as sunk
            if (ship.isCoveredBy(hitCells)) {
                continue;
            }
            possible.push_back(index);
        }
        possiblePlacements.push_back(possible);
    }
}

// Multiplies the number of possible positions of all remaining ships.
// Example: 30 positions for one ship and 50 for the other = 1500 arrangements.
double BitboardSolver::estimateArrangements() const {
    double arrangements = 1;
    for (const vector<int>& possible : possiblePlacements) {
        arrangements = arrangements * possible.size();
    }
    return arrangements;
}

// ---------------------------------------------------------------------
// the search (recursion and backtracking)
// ---------------------------------------------------------------------

// Tries every position for ship number shipNumber. For each one, it calls
// itself to place the next ship.
void BitboardSolver::dfs(int shipNumber) {
    // all ships are placed
    if (shipNumber == (int)shipsLeft.size()) {
        // the board is only valid if the ships explain every hit we made
        if (hitCells.isCoveredBy(occupiedCells)) {
            countThisBoard();
        }
        return;
    }

    for (int index : possiblePlacements[shipNumber]) {
        const Bitboard& ship = table.placements[index].mask;
        if (ship.overlaps(occupiedCells)) {
            continue;
        }

        // 1. place this ship
        occupiedCells.addShip(ship);
        placedShips.push_back(index);

        // 2. place the rest of the ships
        dfs(shipNumber + 1);

        // 3. take this ship off again, so we can try its next position (backtracking)
        occupiedCells.removeShip(ship);
        placedShips.pop_back();
    }
}

// We found a valid board, so add 1 to every cell that has a ship on it.
void BitboardSolver::countThisBoard() {
    validBoards++;
    for (int index : placedShips) {
        for (int cell : table.placements[index].cells) {
            counts[cell]++;
        }
    }
}

// ---------------------------------------------------------------------
// information for the benchmark and the GUI
// ---------------------------------------------------------------------

size_t BitboardSolver::memoryBytes() const {
    size_t total = ProbabilitySolver::memoryBytes();
    total += counts.size() * sizeof(double);
    for (const vector<int>& possible : possiblePlacements) {
        total += possible.size() * sizeof(int);
    }
    return total;
}

vector<double> BitboardSolver::getHeatmap() const {
    if (validBoards == 0) {
        return ProbabilitySolver::getHeatmap();     // DFS not used yet
    }
    return counts;
}

string BitboardSolver::statusText() const {
    if (validBoards == 0) {
        return "method: Tier 2 weights";
    }
    return "method: DFS, found " + to_string((int)validBoards) + " valid boards";
}
