#include "BoardGenerator.h"
#include "Common.h"

using namespace std;

Board generateRandomBoard(int n, const vector<int>& fleet, mt19937& rng) {
    // keep trying until the whole fleet fits. on a 10x10 this basically
    // never needs a restart but on tiny boards (like 5x5) it can get stuck
    // with a bad early placement so we restart the whole board after too many tries
    while (true) {
        Board b(n);
        bool failed = false;
        for (int i = 0; i < (int)fleet.size() && !failed; i++) {
            int len = fleet[i];
            int tries = 0;
            while (true) {
                bool horiz = rng() % 2 == 0;
                // we use rng() % k instead of uniform_int_distribution on purpose,
                // the distribution class is implemented differently in gcc vs msvc
                // so the boards would be different on different compilers
                int r = rng() % n;
                int c = rng() % n;
                if (b.canPlace(r, c, len, horiz)) {
                    b.placeShip(r, c, len, horiz);
                    break;
                }
                tries++;
                if (tries > 1000) { failed = true; break; }
            }
        }
        if (!failed) return b;
    }
}

Board makeBoardForGame(int n, unsigned int baseSeed, int gameIndex) {
    mt19937 rng(baseSeed + gameIndex);
    return generateRandomBoard(n, STANDARD_FLEET, rng);
}
