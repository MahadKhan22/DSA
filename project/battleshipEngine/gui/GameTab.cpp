#include "GameTab.h"
#include "Drawing.h"

#include <algorithm>
#include <string>
#include <vector>

#include "Board.h"
#include "BoardGenerator.h"
#include "Solver.h"

using namespace std;

// ---------------------------------------------------------------------
// settings of this tab
// ---------------------------------------------------------------------

const int CELL_SIZE = 44;               // pixels
const int GRID_X = 42;                  // top left corner of the grid
const int GRID_Y = 172;
const int RIGHT_SIDE_X = 520;           // where the buttons on the right start
const float AUTO_PLAY_DELAY = 0.12;     // seconds between two shots

// ---------------------------------------------------------------------
// the game that is being shown
// ---------------------------------------------------------------------

string selectedSolver = "tier2";
Solver* solver = nullptr;
Board board;
int boardNumber = 0;

int hits = 0;
int lastShot = -1;                      // -1 = no shot yet
ShotResult lastResult;
double lastShotTime = 0;                // microseconds

bool showShips = false;
bool showHeatmap = false;
bool autoPlay = false;
float timeSinceLastShot = 0;            // for auto play

// ---------------------------------------------------------------------
// playing
// ---------------------------------------------------------------------

void startGame(int newBoardNumber) {
    boardNumber = newBoardNumber;
    board = makeBoardForGame(BASE_SEED, boardNumber);

    delete solver;      // the solver of the previous game
    solver = makeSolver(selectedSolver);
    solver->reset(solverSeedForGame(BASE_SEED, boardNumber));

    hits = 0;
    lastShot = -1;
    autoPlay = false;
}

void playOneShot() {
    if (board.allSunk()) {
        return;     // the game is over
    }

    double start = currentTimeInMicroseconds();
    int cell = solver->nextShot();
    lastShotTime = currentTimeInMicroseconds() - start;

    ShotResult result = board.fire(cell);

    start = currentTimeInMicroseconds();
    solver->feedback(cell, result);
    lastShotTime += currentTimeInMicroseconds() - start;

    lastShot = cell;
    lastResult = result;
    if (result.hit) {
        hits++;
    }
}

void updateGameTab(bool tabIsOpen) {
    if (tabIsOpen && IsKeyPressed(KEY_SPACE)) {
        playOneShot();
    }
    if (tabIsOpen && IsKeyPressed(KEY_N)) {
        startGame(boardNumber + 1);
    }

    if (board.allSunk()) {
        autoPlay = false;
    }
    if (autoPlay) {
        timeSinceLastShot += GetFrameTime();    // time since the previous frame
        if (timeSinceLastShot > AUTO_PLAY_DELAY) {
            timeSinceLastShot = 0;
            playOneShot();
        }
    }
}

// ---------------------------------------------------------------------
// drawing the left side: counters and grid
// ---------------------------------------------------------------------

void drawCounters() {
    drawBox(32, 88, 460, 60, false, COLOR_GRAY);
    drawLabel("Shots: " + to_string(board.getShotsFired()), 46, 108, 20);
    drawLabel("Ships left: " + to_string(board.getShipsLeft()), 350, 108, 20);

    // the smiley is also a button for the next board
    const int x = 242, y = 96, width = 40, height = 44;
    SmileyMood mood = SMILING;
    if (board.allSunk()) {
        mood = SUNGLASSES;
    } else if (autoPlay) {
        mood = SURPRISED;
    }
    bool clicked = button(x, y, width, height, "");
    drawSmiley(x + width / 2, y + height / 2, mood);
    if (clicked) {
        startGame(boardNumber + 1);
    }
}

// Mixes gray and orange. heat = 0 gives gray, heat = 1 gives full orange.
Color heatColor(double heat) {
    Color color;
    color.r = 192 + 63 * heat;
    color.g = 192 - 80 * heat;
    color.b = 192 - 192 * heat;
    color.a = 255;
    return color;
}

void drawCell(int cell, Color unshotColor) {
    int x = GRID_X + colOf(cell) * CELL_SIZE;
    int y = GRID_Y + rowOf(cell) * CELL_SIZE;
    int centerX = x + CELL_SIZE / 2;
    int centerY = y + CELL_SIZE / 2;
    int ship = board.shipAt(cell);      // -1 = water

    if (!board.wasShot(cell)) {
        // not shot yet
        drawBox(x, y, CELL_SIZE, CELL_SIZE, true, unshotColor);
        if (showShips && ship != -1) {
            drawFlag(centerX, centerY);
        }
    } else if (ship == -1) {
        // miss
        DrawRectangle(x, y, CELL_SIZE, CELL_SIZE, COLOR_DARK_EDGE);
        DrawRectangle(x + 1, y + 1, CELL_SIZE - 2, CELL_SIZE - 2, COLOR_GRAY);
        DrawCircle(centerX, centerY, 4, COLOR_BLUE);
    } else {
        // hit or sunk
        Color shipColor = COLOR_HIT;
        if (board.isSunk(ship)) {
            shipColor = COLOR_SUNK;
        }
        DrawRectangle(x, y, CELL_SIZE, CELL_SIZE, COLOR_DARK_EDGE);
        DrawRectangle(x + 1, y + 1, CELL_SIZE - 2, CELL_SIZE - 2, shipColor);
        drawMine(centerX, centerY);
    }

    // yellow frame around the last shot
    if (cell == lastShot) {
        Rectangle frame = {(float)x, (float)y, (float)CELL_SIZE, (float)CELL_SIZE};
        DrawRectangleLinesEx(frame, 3, COLOR_LAST_SHOT);
    }
}

void drawGrid() {
    // find the biggest heatmap value, so we can compare the others to it
    vector<double> heatmap;
    double biggestHeat = 0;
    if (showHeatmap) {
        heatmap = solver->getHeatmap();     // empty if this solver has none
    }
    for (int cell = 0; cell < (int)heatmap.size(); cell++) {
        if (!board.wasShot(cell)) {
            biggestHeat = max(biggestHeat, heatmap[cell]);
        }
    }

    for (int cell = 0; cell < NUM_CELLS; cell++) {
        Color unshotColor = COLOR_GRAY;
        if (biggestHeat > 0 && !board.wasShot(cell)) {
            unshotColor = heatColor(heatmap[cell] / biggestHeat);
        }
        drawCell(cell, unshotColor);
    }

    // letters for the rows and numbers for the columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        string rowLetter(1, 'A' + i);
        drawLabel(rowLetter, GRID_X - 14, GRID_Y + i * CELL_SIZE + 16, 10, COLOR_SMALL_TEXT);
        drawLabel(to_string(i + 1), GRID_X + i * CELL_SIZE + 18, GRID_Y + BOARD_SIZE * CELL_SIZE + 6, 10, COLOR_SMALL_TEXT);
    }
}

// ---------------------------------------------------------------------
// drawing the right side: buttons and information
// ---------------------------------------------------------------------

void drawSolverButtons() {
    drawLabel("Solver", RIGHT_SIDE_X, 80, 20);

    vector<string> keys = allSolverKeys();
    for (int i = 0; i < (int)keys.size(); i++) {
        // two buttons per row
        int x = RIGHT_SIDE_X + (i % 2) * 254;
        int y = 106 + (i / 2) * 36;
        bool isSelected = (keys[i] == selectedSolver);

        if (button(x, y, 246, 32, prettySolverName(keys[i]), isSelected)) {
            selectedSolver = keys[i];
            startGame(boardNumber);     // play the same board with the new solver
        }
    }
}

void drawControlButtons() {
    const int column1 = RIGHT_SIDE_X;
    const int column2 = RIGHT_SIDE_X + 168;
    const int column3 = RIGHT_SIDE_X + 336;

    // first row: playing
    if (button(column1, 228, 160, 36, "Next guess")) {
        playOneShot();
    }
    if (button(column2, 228, 160, 36, "Next 10")) {
        for (int i = 0; i < 10; i++) {
            playOneShot();
        }
    }
    if (button(column3, 228, 164, 36, "Finish game")) {
        while (!board.allSunk()) {
            playOneShot();
        }
    }

    // second row: auto play and choosing a board
    if (button(column1, 272, 160, 36, "Auto play", autoPlay)) {
        autoPlay = !autoPlay;
    }
    if (button(column2, 272, 160, 36, "Restart board")) {
        startGame(boardNumber);
    }
    if (button(column3, 272, 164, 36, "New board")) {
        startGame(boardNumber + 1);
    }

    // third row: what to show, and previous / next board
    if (button(column1, 316, 160, 36, "Show ships", showShips)) {
        showShips = !showShips;
    }
    if (button(column2, 316, 160, 36, "Heatmap", showHeatmap)) {
        showHeatmap = !showHeatmap;
    }
    if (button(column3, 316, 80, 36, "<") && boardNumber > 0) {
        startGame(boardNumber - 1);
    }
    if (button(column3 + 84, 316, 80, 36, ">")) {
        startGame(boardNumber + 1);
    }
}

void drawGameInfo() {
    const int x = RIGHT_SIDE_X + 8;
    drawBox(RIGHT_SIDE_X, 368, 500, 150, false, WHITE);

    int shots = board.getShotsFired();
    int accuracy = 0;
    if (shots > 0) {
        accuracy = 100 * hits / shots;
    }

    drawLabel("Board #" + to_string(boardNumber) + "   (seed " + to_string(BASE_SEED + boardNumber) + ")", x, 376, 18);
    drawLabel("Hits: " + to_string(hits) + "   Accuracy: " + to_string(accuracy) + "%", x, 400, 18);

    if (lastShot != -1) {
        string text = "Last shot: " + cellName(lastShot);
        if (lastResult.sunk) {
            text += " sank the " + FLEET_NAMES[lastResult.sunkShip];
        } else if (lastResult.hit) {
            text += " hit";
        } else {
            text += " missed";
        }
        text += "   (" + numberToText(lastShotTime, 1) + " us)";
        drawLabel(text, x, 424, 18);
    }

    drawLabel(solver->statusText(), x, 452, 10, COLOR_SMALL_TEXT);

    if (board.allSunk()) {
        drawLabel("SOLVED in " + to_string(shots) + " shots!", x, 480, 20, DARKGREEN);
    }
}

void drawFleet() {
    drawBox(RIGHT_SIDE_X, 526, 500, 150, false, WHITE);
    drawLabel("Fleet", RIGHT_SIDE_X + 8, 532, 18);

    for (int i = 0; i < (int)FLEET.size(); i++) {
        int x = RIGHT_SIDE_X + 8;
        int y = 554 + i * 20;
        string text = FLEET_NAMES[i] + " (" + to_string(FLEET[i]) + ")";

        if (board.isSunk(i)) {
            drawLabel(text + " - sunk", x, y, 18, COLOR_HIT);
        } else {
            drawLabel(text, x, y, 18);
        }
    }
}

void drawGameTab() {
    drawBox(20, 76, 484, 600, true, COLOR_GRAY);
    drawCounters();
    drawGrid();

    drawSolverButtons();
    drawControlButtons();
    drawGameInfo();
    drawFleet();
}
