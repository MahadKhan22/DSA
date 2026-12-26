#ifndef BITBOARD_H
#define BITBOARD_H

#include <cstdint>

// =====================================================================
// Bitboard = a yes/no answer for all 100 cells, stored as bits.
//
// One uint64_t has 64 bits, which is not enough for 100 cells, so we use two.
// Cells 0 to 63 are in bits[0] and the other cells are in bits[1].
//
// Why? To check if two ships overlap we don't have to compare their cells one
// by one. Two AND operations compare the whole board at once, so it is O(1).
// =====================================================================
struct Bitboard {
    uint64_t bits[2] = {0, 0};

    // Turns on the bit of one cell.
    void addCell(int cell) {
        uint64_t one = 1;
        bits[cell / 64] |= (one << (cell % 64));
    }

    // AND: do the two boards have any cell in common?
    bool overlaps(const Bitboard& other) const {
        return (bits[0] & other.bits[0]) != 0 || (bits[1] & other.bits[1]) != 0;
    }

    // OR: put a ship on this board.
    void addShip(const Bitboard& ship) {
        bits[0] |= ship.bits[0];
        bits[1] |= ship.bits[1];
    }

    // XOR: take the ship off again (used when the DFS goes back a step).
    void removeShip(const Bitboard& ship) {
        bits[0] ^= ship.bits[0];
        bits[1] ^= ship.bits[1];
    }

    // Is every cell of this board also on the other board?
    // (this AND NOT other) keeps only the cells that the other board doesn't have.
    bool isCoveredBy(const Bitboard& other) const {
        return (bits[0] & ~other.bits[0]) == 0 && (bits[1] & ~other.bits[1]) == 0;
    }
};

#endif
