#include "RandomSolver.h"

using namespace std;

string RandomSolver::name() const {
    return "random";
}

void RandomSolver::reset(unsigned int seed) {
    Solver::reset(seed);

    shuffledCells.clear();
    for (int cell = 0; cell < NUM_CELLS; cell++) {
        shuffledCells.push_back(cell);
    }
    shuffleList(shuffledCells, randomGenerator);
    nextIndex = 0;
}

int RandomSolver::nextShot() {
    int cell = shuffledCells[nextIndex];
    nextIndex++;
    return cell;
}

size_t RandomSolver::memoryBytes() const {
    return shuffledCells.size() * sizeof(int);
}

string RandomSolver::statusText() const {
    int cellsLeft = shuffledCells.size() - nextIndex;
    return "random order, " + to_string(cellsLeft) + " cells left";
}
