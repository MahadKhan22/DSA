#include "Common.h"
#include <chrono>

using namespace std;

int toCell(int row, int col) {
    return row * BOARD_SIZE + col;
}

int rowOf(int cell) {
    return cell / BOARD_SIZE;
}

int colOf(int cell) {
    return cell % BOARD_SIZE;
}

bool isInsideBoard(int row, int col) {
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
}

string cellName(int cell) {
    char rowLetter = 'A' + rowOf(cell);
    int colNumber = colOf(cell) + 1;
    return rowLetter + to_string(colNumber);
}

// Fisher-Yates: go from the end of the list to the start, and swap each
// item with a random item at or before it.
void shuffleList(vector<int>& list, mt19937& randomGenerator) {
    for (int i = (int)list.size() - 1; i > 0; i--) {
        int randomIndex = randomGenerator() % (i + 1);
        swap(list[i], list[randomIndex]);
    }
}

double currentTimeInMicroseconds() {
    auto timeNow = chrono::steady_clock::now().time_since_epoch();
    return chrono::duration<double, micro>(timeNow).count();
}
