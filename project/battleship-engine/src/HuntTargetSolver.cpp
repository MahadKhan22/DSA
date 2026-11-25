#include "HuntTargetSolver.h"
#include <cstdlib>

using namespace std;

HuntTargetSolver::HuntTargetSolver(bool useParity) {
    this->useParity = useParity;
    targetMode = false;
    firstHit = -1;
    orientation = 0;
    currentLmin = 2;
}

void HuntTargetSolver::reset(int n, const vector<int>& fleet, unsigned int seed) {
    Solver::reset(n, fleet, seed);
    targetMode = false;
    targets.clear();
    activeHits.clear();
    firstHit = -1;
    orientation = 0;
    currentLmin = smallestRemaining();
    rebuildHuntList();
}

// builds the hunt list from ALL unknown cells (not from the old hunt list!!)
// first version filtered the old list and it was wrong, see NOTES.md (parity bug)
void HuntTargetSolver::rebuildHuntList() {
    huntList.clear();
    for (int cell = 0; cell < n * n; cell++) {
        if (state[cell] != UNKNOWN) continue;
        if (useParity && currentLmin > 1) {
            int r = rowOf(cell, n), c = colOf(cell, n);
            if ((r + c) % currentLmin != 0) continue;
        }
        huntList.push_back(cell);
    }
    // safety net: if the pattern has nothing left (shouldnt really happen)
    // just allow every unknown cell
    if (huntList.empty()) {
        for (int cell = 0; cell < n * n; cell++)
            if (state[cell] == UNKNOWN) huntList.push_back(cell);
    }
    fisherYates(huntList, rng);
}

void HuntTargetSolver::pushIfUnknown(int r, int c, bool front) {
    if (!inside(r, c)) return;
    int cell = toIndex(r, c, n);
    if (state[cell] != UNKNOWN) return;
    if (front) targets.push_front(cell);   // O(1)
    else targets.push_back(cell);          // O(1)
}

void HuntTargetSolver::pushNeighbours(int cell) {
    int r = rowOf(cell, n), c = colOf(cell, n);
    pushIfUnknown(r - 1, c, false);
    pushIfUnknown(r + 1, c, false);
    pushIfUnknown(r, c - 1, false);
    pushIfUnknown(r, c + 1, false);
}

void HuntTargetSolver::rebuildTargetsFromHits() {
    targets.clear();
    orientation = 0;
    if (activeHits.empty()) return;
    firstHit = activeHits[0];
    for (int h : activeHits) pushNeighbours(h);
}

// once we know horizontal/vertical, throw away the cells that are not on
// the line through firstHit. O(size of deque) which is tiny (like 4 cells)
void HuntTargetSolver::keepOnlyLine() {
    int fr = rowOf(firstHit, n), fc = colOf(firstHit, n);
    deque<int> kept;
    for (int cell : targets) {
        int r = rowOf(cell, n), c = colOf(cell, n);
        if (orientation == 1 && r == fr) kept.push_back(cell);
        if (orientation == 2 && c == fc) kept.push_back(cell);
    }
    targets = kept;
}

int HuntTargetSolver::nextShot() {
    if (targetMode) {
        while (!targets.empty()) {
            int cell = targets.front();
            targets.pop_front();
            if (state[cell] == UNKNOWN) return cell;
        }
        // deque ran out but we still have hits that arent sunk.
        // this happens when two ships are side by side and we guessed the
        // wrong orientation. just try around every active hit again.
        rebuildTargetsFromHits();
        while (!targets.empty()) {
            int cell = targets.front();
            targets.pop_front();
            if (state[cell] == UNKNOWN) return cell;
        }
        // nothing at all around the hits?? go back to hunting
        targetMode = false;
    }

    // HUNT mode
    while (!huntList.empty()) {
        int cell = huntList.back();
        huntList.pop_back();
        if (state[cell] == UNKNOWN) return cell;   // could have been shot during target mode
    }
    rebuildHuntList();
    if (huntList.empty()) return 0;   // board is full, cant happen in a real game
    int cell = huntList.back();
    huntList.pop_back();
    return cell;
}

void HuntTargetSolver::feedback(int cell, const ShotResult& res) {
    Solver::feedback(cell, res);   // updates state[] and remaining
    if (res.alreadyShot || !res.hit) return;   // misses: deque just moves on to the next option

    if (res.sunk) {
        // remove the sunk ship's cells from the active hits
        vector<int> left;
        for (int h : activeHits) {
            bool inShip = false;
            for (int s : res.sunkCells) if (s == h) inShip = true;
            if (!inShip) left.push_back(h);
        }
        activeHits = left;

        if (activeHits.empty()) {
            targetMode = false;
            targets.clear();
            orientation = 0;
        } else {
            // we hit another ship while sinking this one, keep going on that one
            rebuildTargetsFromHits();
        }

        // dynamic parity: did the smallest ship just die?
        if (useParity) {
            int newL = smallestRemaining();
            if (newL != currentLmin && newL > 0) {
                currentLmin = newL;
                rebuildHuntList();   // O(V)
            }
        }
        return;
    }

    activeHits.push_back(cell);

    if (!targetMode) {
        // first hit on a new ship -> TARGET mode, push 4 neighbours
        targetMode = true;
        firstHit = cell;
        orientation = 0;
        targets.clear();
        pushNeighbours(cell);
        return;
    }

    int fr = rowOf(firstHit, n), fc = colOf(firstHit, n);
    int r = rowOf(cell, n), c = colOf(cell, n);

    if (orientation == 0) {
        if (r == fr && abs(c - fc) == 1) orientation = 1;
        else if (c == fc && abs(r - fr) == 1) orientation = 2;

        if (orientation == 0) {
            // hit isnt next to firstHit (happens after rebuildTargetsFromHits),
            // just treat it like a new hit
            pushNeighbours(cell);
            return;
        }
        keepOnlyLine();
        // also make sure the other end (other side of firstHit) is in the queue
        if (orientation == 1) {
            int dir = (c > fc) ? -1 : 1;
            pushIfUnknown(fr, fc + dir, false);
        } else {
            int dir = (r > fr) ? -1 : 1;
            pushIfUnknown(fr + dir, fc, false);
        }
    }

    // keep going in the same direction (away from firstHit). push_front so its next
    if (orientation == 1 && r == fr) {
        int dir = (c > fc) ? 1 : -1;
        pushIfUnknown(r, c + dir, true);
    } else if (orientation == 2 && c == fc) {
        int dir = (r > fr) ? 1 : -1;
        pushIfUnknown(r + dir, c, true);
    } else {
        // weird case: hit off the line. dont really know what to do, try around it
        pushNeighbours(cell);
    }
}

size_t HuntTargetSolver::memoryBytes() const {
    return huntList.capacity() * sizeof(int) + targets.size() * sizeof(int)
         + activeHits.capacity() * sizeof(int) + state.capacity() * sizeof(int);
}

string HuntTargetSolver::debugInfo() const {
    string s = targetMode ? "mode: TARGET" : "mode: HUNT";
    s += "  queue=" + to_string(targets.size());
    if (useParity) s += "  Lmin=" + to_string(currentLmin) + "  huntList=" + to_string(huntList.size());
    return s;
}
