#include "EntropySolver.h"
#include <queue>
#include <cmath>
#include <cstdio>

using namespace std;

double EntropySolver::entropy(double p) {
    // log2(0) is -inf, but p*log(p) -> 0 as p -> 0, so just return 0 at the ends
    if (p <= 0.0 || p >= 1.0) return 0.0;
    return -p * log2(p) - (1 - p) * log2(1 - p);
}

void EntropySolver::reset(int n, const vector<int>& fleet, unsigned int seed) {
    BitboardSolver::reset(n, fleet, seed);
    entropyMoves = 0;
    lastH = 0;
}

int EntropySolver::nextShot() {
    if (!computeCounts()) return ProbabilitySolver::nextShot();

    if (!lastWasExact) {
        // early game: no exact probabilities yet, act like tier 3
        int best = pickMaxCount();
        if (best == -1 || counts[best] <= 0) return ProbabilitySolver::nextShot();
        return best;
    }

    // late game: priority queue of (p, cell), pop the top K
    priority_queue<pair<double, int>> pq;
    for (int i = 0; i < n * n; i++) {
        if (state[i] != UNKNOWN || counts[i] <= 0) continue;
        pq.push(make_pair(counts[i] / totalConfigs, i));
    }
    if (pq.empty()) return ProbabilitySolver::nextShot();

    int bestCell = -1;
    double bestH = -1, bestP = -1;
    for (int k = 0; k < TOP_K && !pq.empty(); k++) {
        double p = pq.top().first;
        int cell = pq.top().second;
        pq.pop();
        double h = entropy(p);
        // bigger entropy wins, if same entropy take the bigger p
        if (h > bestH + 1e-12 || (fabs(h - bestH) <= 1e-12 && p > bestP)) {
            bestH = h; bestP = p; bestCell = cell;
        }
    }
    entropyMoves++;
    lastH = bestH;
    return bestCell;
}

string EntropySolver::debugInfo() const {
    char buf[64];
    snprintf(buf, sizeof(buf), "  | entropy moves=%d lastH=%.3f", entropyMoves, lastH);
    return BitboardSolver::debugInfo() + buf;
}
