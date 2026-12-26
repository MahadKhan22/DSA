#include "PlacementTable.h"

using namespace std;

void PlacementTable::build() {
    placements.clear();
    indexesByLength.clear();

    for (int length : FLEET) {
        // the two ships of length 3 have the same positions, so do them only once
        if (indexesByLength.count(length) > 0) {
            continue;
        }
        for (int row = 0; row < BOARD_SIZE; row++) {
            for (int col = 0; col < BOARD_SIZE; col++) {
                addPlacement(row, col, length, true);
                addPlacement(row, col, length, false);
            }
        }
    }
}

// Adds one position to the table, unless the ship would stick out of the board.
void PlacementTable::addPlacement(int row, int col, int length, bool horizontal) {
    Placement placement;
    placement.length = length;

    for (int i = 0; i < length; i++) {
        if (!isInsideBoard(row, col)) {
            return;     // sticks out, so don't add it
        }
        int cell = toCell(row, col);
        placement.cells.push_back(cell);
        placement.mask.addCell(cell);

        if (horizontal) {
            col++;
        } else {
            row++;
        }
    }

    indexesByLength[length].push_back(placements.size());
    placements.push_back(placement);
}

size_t PlacementTable::memoryBytes() const {
    size_t total = 0;
    for (const Placement& placement : placements) {
        total += sizeof(Placement) + placement.cells.size() * sizeof(int);
    }
    return total;
}
