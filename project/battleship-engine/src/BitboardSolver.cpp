#include "BitboardSolver.h"
#include <algorithm>
#include <cstdio>

using namespace std;

BitboardSolver::BitboardSolver() {
    totalConfigs = 0;
    lastWasExact = false;
    nodes = 0;
    aborted = false;
    peakVisited = 0;
    exactMoves = mcMoves = fallbackMoves = abortedDfs = 0;
}

void BitboardSolver::reset(int n, const vector<int>& fleet, unsigned int seed) {
    ProbabilitySolver::reset(n, fleet, seed);   // builds placement table + tier 2 weights
    counts.assign(n * n, 0.0);
    totalConfigs = 0;
    lastWasExact = false;
    lastMethod = "-";
    peakVisited = 0;
    exactMoves = mcMoves = fallbackMoves = abortedDfs = 0;
    mcRng.seed(seed * 2654435761u + 17);
}

// sets up shipOrder, cand, cellsLeft, hitMask for this move
void BitboardSolver::prepareSearch() {
    shipOrder = remaining;
    sort(shipOrder.rbegin(), shipOrder.rend());   // largest -> smallest (like the proposal says)

    // blocked = cells a ship can NOT be on (misses + already sunk ships)
    Bitboard blocked;
    hitMask = Bitboard();
    for (int i = 0; i < n * n; i++) {
        if (state[i] == MISS || state[i] == SUNK) blocked.set(i);
        if (state[i] == HIT) hitMask.set(i);
    }

    int D = shipOrder.size();
    cand.assign(D, vector<int>());
    cellsLeft.assign(D + 1, 0);
    dupLength.assign(D, 0);
    for (int d = 0; d < D; d++) {
        for (int pid : table.byLength[shipOrder[d]]) {
            const Bitboard& m = table.all[pid].mask;
            if ((m & blocked).any()) continue;
            // if EVERY cell of this spot is already hit, the ship would have been
            // reported sunk -> it cant be here. (took us a while to notice this one)
            if (!(m & ~hitMask).any()) continue;
            cand[d].push_back(pid);
        }
        for (int e = 0; e < d; e++) if (shipOrder[e] == shipOrder[d]) dupLength[d] = 1;
    }
    for (int d = D - 1; d >= 0; d--) cellsLeft[d] = cellsLeft[d + 1] + shipOrder[d];
}

// ----------------- exact DFS -----------------

void BitboardSolver::dfs(int d, Bitboard& occ, uint64_t hash) {
    if (aborted) return;
    nodes++;
    if (nodes > NODE_BUDGET) { aborted = true; return; }

    // how many active hits are still not covered by a placed ship
    int uncovered = (hitMask & ~occ).count();

    if (d == (int)shipOrder.size()) {
        if (uncovered > 0) return;   // all ships placed but a hit is left over -> dead end
        // valid configuration! +1 to every square the ships cover
        totalConfigs += 1;
        for (int wi = 0; wi < BB_WORDS; wi++) {
            uint64_t bits = occ.w[wi];
            while (bits) {
                int b = __builtin_ctzll(bits);
                counts[wi * 64 + b] += 1;
                bits &= bits - 1;   // clear lowest set bit
            }
        }
        return;
    }

    // pruning: remaining ships dont have enough squares to cover the hits left
    if (uncovered > cellsLeft[d]) return;

    for (int pid : cand[d]) {
        const Bitboard& m = table.all[pid].mask;
        if ((occ & m).any()) continue;   // overlaps a ship we already placed, O(1)

        occ |= m;                        // place it, O(1)
        uint64_t h = hash ^ table.all[pid].zobrist;

        bool skip = false;
        // a duplicate state can only happen when this ship has the same length
        // as one we placed earlier (cruiser/sub swapped). so we only bother
        // hashing in that case, otherwise the hash table would get huge for nothing
        if (dupLength[d]) {
            if (!visited.insert(h).second) skip = true;   // already been here
        }
        if (!skip) dfs(d + 1, occ, h);

        occ ^= m;                        // undo (backtrack), O(1)
        if (aborted) return;
    }
}

bool BitboardSolver::runExact() {
    fill(counts.begin(), counts.end(), 0.0);
    totalConfigs = 0;
    nodes = 0;
    aborted = false;
    visited.clear();

    Bitboard occ;
    dfs(0, occ, 0);

    peakVisited = max(peakVisited, visited.size());
    if (aborted) abortedDfs++;
    if (aborted || totalConfigs == 0) return false;
    return true;
}

// ----------------- Monte Carlo -----------------
// each ship picks a random spot from ITS OWN valid list (independently),
// then we throw the sample away if ships overlap or a hit isnt covered.
// since every ship is uniform over its own list and we just reject bad
// combos, the accepted boards are uniform over all valid boards. (we checked
// this on paper, see NOTES.md)
bool BitboardSolver::runMonteCarlo() {
    fill(counts.begin(), counts.end(), 0.0);
    totalConfigs = 0;
    int accepted = 0;

    for (int attempt = 0; attempt < MC_MAX_ATTEMPTS && accepted < MC_SAMPLES; attempt++) {
        Bitboard occ;
        bool ok = true;
        for (int d = 0; d < (int)shipOrder.size(); d++) {
            if (cand[d].empty()) { ok = false; break; }
            int pid = cand[d][mcRng() % cand[d].size()];
            const Bitboard& m = table.all[pid].mask;
            if ((occ & m).any()) { ok = false; break; }
            occ |= m;
        }
        if (!ok) continue;
        if ((hitMask & ~occ).any()) continue;   // didnt explain all the hits

        accepted++;
        for (int wi = 0; wi < BB_WORDS; wi++) {
            uint64_t bits = occ.w[wi];
            while (bits) {
                int b = __builtin_ctzll(bits);
                counts[wi * 64 + b] += 1;
                bits &= bits - 1;
            }
        }
    }
    totalConfigs = accepted;
    return accepted >= MC_MIN_ACCEPTED;
}

bool BitboardSolver::computeCounts() {
    lastWasExact = false;
    if (!table.bitboardOk) { lastMethod = "tier2 fallback (board > 128 cells)"; return false; }

    prepareSearch();

    // rough size of the search tree = product of choices per ship
    double space = 1;
    for (auto& v : cand) space *= max((size_t)1, v.size());

    if (space < EXACT_SPACE_LIMIT) {
        bool ok = runExact();
#ifdef BB_DEBUG
        // compile with -DBB_DEBUG to see this, we used it to tune the limits
        fprintf(stderr, "space=%.3g ok=%d nodes=%lld configs=%.0f hits=%d ships=%d\n",
                space, ok ? 1 : 0, nodes, totalConfigs, hitMask.count(), (int)shipOrder.size());
#endif
        if (ok) {
            lastWasExact = true;
            lastMethod = "exact dfs";
            exactMoves++;
            return true;
        }
    }
    if (runMonteCarlo()) {
        lastMethod = "monte carlo";
        mcMoves++;
        return true;
    }
    lastMethod = "tier2 fallback";
    fallbackMoves++;
    return false;
}

int BitboardSolver::pickMaxCount() const {
    int best = -1;
    for (int i = 0; i < n * n; i++) {
        if (state[i] != UNKNOWN) continue;
        if (best == -1 || counts[i] > counts[best]) best = i;
        // tie -> use the tier 2 weight to decide (tiny bit smarter than just first one)
        else if (counts[i] == counts[best] && weight[i] > weight[best]) best = i;
    }
    return best;
}

int BitboardSolver::nextShot() {
    if (!computeCounts()) return ProbabilitySolver::nextShot();
    int best = pickMaxCount();
    if (best == -1 || counts[best] <= 0) return ProbabilitySolver::nextShot();
    return best;
}

size_t BitboardSolver::memoryBytes() const {
    size_t b = ProbabilitySolver::memoryBytes();
    b += counts.capacity() * sizeof(double);
    for (auto& v : cand) b += v.capacity() * sizeof(int);
    // unordered_set node ~ value + next pointer + bucket pointer, roughly 32 bytes each
    b += peakVisited * 32;
    return b;
}

bool BitboardSolver::getHeatmap(vector<double>& out) const {
    if (totalConfigs <= 0) return ProbabilitySolver::getHeatmap(out);
    out.assign(n * n, 0.0);
    for (int i = 0; i < n * n; i++) out[i] = (state[i] == UNKNOWN) ? counts[i] / totalConfigs : 0.0;
    return true;
}

string BitboardSolver::debugInfo() const {
    string s = "last: " + lastMethod;
    if (lastWasExact) s += " (" + to_string((long long)totalConfigs) + " boards, " + to_string(nodes) + " nodes)";
    else if (lastMethod == "monte carlo") s += " (" + to_string((long long)totalConfigs) + " samples)";
    s += "  | exact=" + to_string(exactMoves) + " mc=" + to_string(mcMoves) + " t2=" + to_string(fallbackMoves) + " dfsGaveUp=" + to_string(abortedDfs);
    return s;
}
