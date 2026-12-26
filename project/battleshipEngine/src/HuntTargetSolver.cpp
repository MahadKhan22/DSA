#include "HuntTargetSolver.h"

using namespace std;

HuntTargetSolver::HuntTargetSolver(bool useParity) {
    this->useParity = useParity;
}

string HuntTargetSolver::name() const {
    if (useParity) {
        return "tier1";
    } else {
        return "hunt";
    }
}

void HuntTargetSolver::reset(unsigned int seed) {
    Solver::reset(seed);
    targetCells.clear();
    paritySpacing = smallestShipLeft();
    rebuildHuntCells();
}

// ---------------------------------------------------------------------
// choosing a shot
// ---------------------------------------------------------------------

int HuntTargetSolver::nextShot() {
    // TARGET mode: there is a hit to follow up on
    if (!targetCells.empty()) {
        return targetCells.front();
    }

    // HUNT mode: take the last cell of the list, but first throw away
    // cells that we already shot during target mode
    while (cellState[huntCells.back()] != UNKNOWN) {
        huntCells.pop_back();
    }
    return huntCells.back();
}

// ---------------------------------------------------------------------
// learning from the result
// ---------------------------------------------------------------------

void HuntTargetSolver::feedback(int cell, const ShotResult& result) {
    Solver::feedback(cell, result);     // updates cellState and shipsLeft
    rebuildTargetCells();

    // if the smallest ship just sank, we can hunt on a wider pattern
    if (useParity && !shipsLeft.empty() && smallestShipLeft() != paritySpacing) {
        paritySpacing = smallestShipLeft();
        rebuildHuntCells();
    }
}

// Makes the list of cells to hunt on, in random order.
void HuntTargetSolver::rebuildHuntCells() {
    huntCells.clear();
    for (int cell = 0; cell < NUM_CELLS; cell++) {
        if (cellState[cell] != UNKNOWN) {
            continue;
        }
        // with parity, skip the cells that are not on the pattern
        if (useParity && (rowOf(cell) + colOf(cell)) % paritySpacing != 0) {
            continue;
        }
        huntCells.push_back(cell);
    }
    shuffleList(huntCells, randomGenerator);
}

// Looks in all four directions around every unsunk hit.
// If there are no unsunk hits the list stays empty, which means HUNT mode.
void HuntTargetSolver::rebuildTargetCells() {
    targetCells.clear();
    for (int cell = 0; cell < NUM_CELLS; cell++) {
        if (cellState[cell] == HIT) {
            addTarget(cell, -1, 0);     // up
            addTarget(cell, 1, 0);      // down
            addTarget(cell, 0, -1);     // left
            addTarget(cell, 0, 1);      // right
        }
    }
}

// Adds the cell next to a hit, in the given direction.
void HuntTargetSolver::addTarget(int hitCell, int rowStep, int colStep) {
    int row = rowOf(hitCell) + rowStep;
    int col = colOf(hitCell) + colStep;
    if (!isInsideBoard(row, col) || cellState[toCell(row, col)] != UNKNOWN) {
        return;
    }

    // Look at the cell on the other side of the hit. If that is also a hit,
    // we have two hits in a line, so the ship probably continues this way.
    int oppositeRow = rowOf(hitCell) - rowStep;
    int oppositeCol = colOf(hitCell) - colStep;
    bool hitsInALine = isInsideBoard(oppositeRow, oppositeCol)
                       && cellState[toCell(oppositeRow, oppositeCol)] == HIT;

    if (hitsInALine) {
        targetCells.push_front(toCell(row, col));   // try this first
    } else {
        targetCells.push_back(toCell(row, col));    // try this later
    }
}

// ---------------------------------------------------------------------
// information for the benchmark and the GUI
// ---------------------------------------------------------------------

size_t HuntTargetSolver::memoryBytes() const {
    return huntCells.size() * sizeof(int)
         + targetCells.size() * sizeof(int)
         + cellState.size() * sizeof(CellState);
}

string HuntTargetSolver::statusText() const {
    string text;
    if (targetCells.empty()) {
        text = "mode: HUNT";
    } else {
        text = "mode: TARGET, " + to_string(targetCells.size()) + " cells to try";
    }
    if (useParity) {
        text += ", smallest ship left: " + to_string(paritySpacing);
    }
    return text;
}
