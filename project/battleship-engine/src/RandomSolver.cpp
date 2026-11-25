#include "RandomSolver.h"

using namespace std;

void RandomSolver::reset(int n, const vector<int>& fleet, unsigned int seed) {
    Solver::reset(n, fleet, seed);
    order.clear();
    for (int i = 0; i < n * n; i++) order.push_back(i);
    fisherYates(order, rng);
    pos = 0;
}

int RandomSolver::nextShot() {
    // if pos runs past the end something is very wrong (all ships should be
    // sunk by then) but just return 0 instead of crashing
    if (pos >= (int)order.size()) return 0;
    return order[pos++];
}

string RandomSolver::debugInfo() const {
    return "random order, " + to_string(order.size() - pos) + " cells left";
}
