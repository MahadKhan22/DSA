#include "PlacementTable.h"
#include "Common.h"
#include <set>

using namespace std;

void PlacementTable::build(int n, const vector<int>& fleet, unsigned int seed) {
    all.clear();
    byLength.clear();
    coveringCell.assign(n * n, vector<int>());
    bitboardOk = (n * n <= BB_MAX_CELLS);

    mt19937_64 zrng(seed ^ 0x9E3779B97F4A7C15ULL);

    // only need each length once even though there are two 3's
    set<int> lengths(fleet.begin(), fleet.end());

    for (int len : lengths) {
        for (int horiz = 1; horiz >= 0; horiz--) {
            for (int r = 0; r < n; r++) {
                for (int c = 0; c < n; c++) {
                    // does it go off the board?
                    if (horiz && c + len > n) continue;
                    if (!horiz && r + len > n) continue;

                    Placement p;
                    p.length = len;
                    for (int k = 0; k < len; k++) {
                        int cell = horiz ? toIndex(r, c + k, n) : toIndex(r + k, c, n);
                        p.cells.push_back(cell);
                        if (bitboardOk) p.mask.set(cell);
                    }
                    // the two length-3 ships use the SAME placement list so the same
                    // spot gets the same zobrist number no matter which ship is on it.
                    // thats what makes the duplicate detection in Tier 3 work.
                    p.zobrist = zrng();

                    int id = all.size();
                    all.push_back(p);
                    byLength[len].push_back(id);
                    for (int cell : p.cells) coveringCell[cell].push_back(id);
                }
            }
        }
    }
}

size_t PlacementTable::memoryBytes() const {
    size_t b = 0;
    for (auto& p : all) b += sizeof(Placement) + p.cells.capacity() * sizeof(int);
    for (auto& v : coveringCell) b += v.capacity() * sizeof(int);
    return b;
}
