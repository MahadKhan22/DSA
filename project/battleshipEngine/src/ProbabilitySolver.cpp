#include "ProbabilitySolver.h"

using namespace std;

string ProbabilitySolver::name() const {
    return "tier2";
}

void ProbabilitySolver::reset(unsigned int seed) {
    Solver::reset(seed);
    table.build();
    recomputeWeights();
}

int ProbabilitySolver::nextShot() {
    int negativeCell = bestCells.top().second;
    return -negativeCell;
}

void ProbabilitySolver::feedback(int cell, const ShotResult& result) {
    Solver::feedback(cell, result);     // updates cellState and shipsLeft
    recomputeWeights();
}

// Calculates the weight of every cell from scratch.
void ProbabilitySolver::recomputeWeights() {
    weights.assign(NUM_CELLS, 0);
    for (const Placement& placement : table.placements) {
        addWeightOfPlacement(placement);
    }

    // put every cell that we can still shoot into an empty heap
    bestCells = priority_queue<pair<double, int>>();
    for (int cell = 0; cell < NUM_CELLS; cell++) {
        if (cellState[cell] == UNKNOWN) {
            bestCells.push(make_pair(weights[cell], -cell));
        }
    }
}

// If a ship could be at this position, adds to the weight of the cells it covers.
void ProbabilitySolver::addWeightOfPlacement(const Placement& placement) {
    double weight = countShipsLeft(placement.length);   // 0 if those ships are all sunk
    int hitsCovered = 0;

    for (int cell : placement.cells) {
        if (cellState[cell] == MISS || cellState[cell] == SUNK) {
            return;     // a remaining ship can't be here
        }
        if (cellState[cell] == HIT) {
            hitsCovered++;
            weight = weight * HIT_MULTIPLIER;
        }
    }

    // If every cell was already hit, the ship would have been reported as sunk.
    // It wasn't, so there is no ship at this position.
    if (hitsCovered == placement.length) {
        return;
    }

    for (int cell : placement.cells) {
        if (cellState[cell] == UNKNOWN) {
            weights[cell] += weight;
        }
    }
}

// ---------------------------------------------------------------------
// information for the benchmark and the GUI
// ---------------------------------------------------------------------

size_t ProbabilitySolver::memoryBytes() const {
    return table.memoryBytes()
         + weights.size() * sizeof(double)
         + bestCells.size() * sizeof(pair<double, int>)
         + cellState.size() * sizeof(CellState);
}

vector<double> ProbabilitySolver::getHeatmap() const {
    return weights;
}

string ProbabilitySolver::statusText() const {
    int biggestWeight = bestCells.top().first;
    return "biggest weight: " + to_string(biggestWeight);
}
