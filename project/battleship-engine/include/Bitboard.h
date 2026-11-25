#ifndef BITBOARD_H
#define BITBOARD_H

#include <cstdint>

// ---------------------------------------------------------------
// Bitboard = the whole board packed into 2 x 64-bit ints (128 bits).
// bit i = cell i. 1 = occupied, 0 = empty.
// so it works for boards up to 11x11 (121 cells). bigger boards -> Tier 3
// just falls back to Tier 2 (see BitboardSolver::nextShot and NOTES.md)
//
// everything here is O(1) since its always exactly 2 words.
// used in: PlacementTable (ship masks), BitboardSolver (DFS + Monte Carlo)
// ---------------------------------------------------------------

#define BB_WORDS 2
#define BB_MAX_CELLS (64 * BB_WORDS)

struct Bitboard {
    uint64_t w[BB_WORDS];

    Bitboard() { w[0] = 0; w[1] = 0; }

    void set(int i)  { w[i >> 6] |= (1ULL << (i & 63)); }
    bool test(int i) const { return (w[i >> 6] >> (i & 63)) & 1ULL; }
    bool any() const { return (w[0] | w[1]) != 0; }
    int count() const { return __builtin_popcountll(w[0]) + __builtin_popcountll(w[1]); }

    // fits check:  (board & ship) == 0
    Bitboard operator&(const Bitboard& o) const { Bitboard r; r.w[0] = w[0] & o.w[0]; r.w[1] = w[1] & o.w[1]; return r; }
    // place:       board | ship
    Bitboard operator|(const Bitboard& o) const { Bitboard r; r.w[0] = w[0] | o.w[0]; r.w[1] = w[1] | o.w[1]; return r; }
    // remove (backtrack): board ^ ship
    Bitboard operator^(const Bitboard& o) const { Bitboard r; r.w[0] = w[0] ^ o.w[0]; r.w[1] = w[1] ^ o.w[1]; return r; }
    Bitboard operator~() const { Bitboard r; r.w[0] = ~w[0]; r.w[1] = ~w[1]; return r; }

    Bitboard& operator|=(const Bitboard& o) { w[0] |= o.w[0]; w[1] |= o.w[1]; return *this; }
    Bitboard& operator^=(const Bitboard& o) { w[0] ^= o.w[0]; w[1] ^= o.w[1]; return *this; }
};

#endif
