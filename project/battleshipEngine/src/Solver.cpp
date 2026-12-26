#include "Solver.h"
#include "RandomSolver.h"
#include "HuntTargetSolver.h"
#include "ProbabilitySolver.h"
#include "BitboardSolver.h"

using namespace std;

void Solver::reset(unsigned int seed) {
    cellState.assign(NUM_CELLS, UNKNOWN);
    shipsLeft = FLEET;
    randomGenerator.seed(seed);
}

void Solver::feedback(int cell, const ShotResult& result) {
    if (!result.hit) {
        cellState[cell] = MISS;
        return;
    }

    cellState[cell] = HIT;

    if (result.sunk) {
        // mark the whole ship as sunk
        for (int sunkCell : result.sunkCells) {
            cellState[sunkCell] = SUNK;
        }

        // Remove ONE ship of this length from the list.
        // (We stop after the first one, because there are two ships of length 3.)
        int sunkLength = result.sunkCells.size();
        for (int i = 0; i < (int)shipsLeft.size(); i++) {
            if (shipsLeft[i] == sunkLength) {
                shipsLeft.erase(shipsLeft.begin() + i);
                break;
            }
        }
    }
}

vector<double> Solver::getHeatmap() const {
    return vector<double>();    // empty = this solver has no heatmap
}

int Solver::smallestShipLeft() const {
    int smallest = shipsLeft[0];
    for (int length : shipsLeft) {
        if (length < smallest) {
            smallest = length;
        }
    }
    return smallest;
}

int Solver::countShipsLeft(int length) const {
    int count = 0;
    for (int shipLength : shipsLeft) {
        if (shipLength == length) {
            count++;
        }
    }
    return count;
}

// ---------------------------------------------------------------------
// The list of solvers. To add a new solver, add it to all three functions.
// ---------------------------------------------------------------------

Solver* makeSolver(const string& key) {
    if (key == "random") return new RandomSolver();
    if (key == "hunt")   return new HuntTargetSolver(false);    // without parity
    if (key == "tier1")  return new HuntTargetSolver(true);     // with parity
    if (key == "tier2")  return new ProbabilitySolver();
    if (key == "tier3")  return new BitboardSolver();
    return nullptr;
}

vector<string> allSolverKeys() {
    return {"random", "hunt", "tier1", "tier2", "tier3"};
}

string prettySolverName(const string& key) {
    if (key == "random") return "Random (baseline)";
    if (key == "hunt")   return "Hunt/Target";
    if (key == "tier1")  return "T1 Hunt+Parity";
    if (key == "tier2")  return "T2 Probability";
    if (key == "tier3")  return "T3 Bitboard DFS";
    return key;
}
