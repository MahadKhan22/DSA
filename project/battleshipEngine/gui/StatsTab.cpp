#include "StatsTab.h"
#include "Drawing.h"

#include <algorithm>
#include <string>
#include <vector>

#include "Benchmark.h"
#include "Solver.h"

using namespace std;

// ---------------------------------------------------------------------
// the benchmark that is being shown
// ---------------------------------------------------------------------

const vector<string> solverKeys = allSolverKeys();

int gamesPerSolver = GUI_GAMES_PER_SOLVER;
bool isRunning = false;
int currentSolver = 0;                  // which solver is playing now
int selectedRow = 3;                    // which solver the bar chart shows

// results[0] = all finished games of the first solver, and so on
vector<vector<GameRecord>> results(solverKeys.size());

// ---------------------------------------------------------------------
// running the benchmark
// ---------------------------------------------------------------------

void startBenchmark() {
    for (vector<GameRecord>& games : results) {
        games.clear();
    }
    currentSolver = 0;
    isRunning = true;
}

// Plays the next game. Goes to the next solver when this one is finished.
void playNextGame() {
    int gameNumber = results[currentSolver].size();

    Solver* solver = makeSolver(solverKeys[currentSolver]);
    results[currentSolver].push_back(playOneGame(solver, BASE_SEED, gameNumber));
    delete solver;

    if ((int)results[currentSolver].size() == gamesPerSolver) {
        currentSolver++;
        if (currentSolver == (int)solverKeys.size()) {
            isRunning = false;      // that was the last solver
        }
    }
}

// If we played all the games at once, the window would freeze. So in every
// frame we play games for about 0.012 seconds, and then draw the window again.
void updateStatsTab() {
    double frameStart = GetTime();
    while (isRunning && GetTime() - frameStart < 0.012) {
        playNextGame();
    }
}

// ---------------------------------------------------------------------
// drawing
// ---------------------------------------------------------------------

void drawBenchmarkControls() {
    drawLabel("Games per solver:", 24, 86, 20);
    if (button(214, 80, 32, 32, "-") && !isRunning) {
        gamesPerSolver = max(50, gamesPerSolver - 50);
    }
    drawBox(250, 80, 70, 32, false, WHITE);
    drawLabel(to_string(gamesPerSolver), 266, 87, 20);
    if (button(324, 80, 32, 32, "+") && !isRunning) {
        gamesPerSolver = min(5000, gamesPerSolver + 50);
    }

    if (button(380, 80, 180, 32, "Run benchmark", isRunning) && !isRunning) {
        startBenchmark();
    }

    if (isRunning) {
        int gamesDone = results[currentSolver].size();
        drawLabel("Running " + prettySolverName(solverKeys[currentSolver]) + ": "
                  + to_string(gamesDone) + " / " + to_string(gamesPerSolver), 580, 87, 18);
    }

    drawLabel("The boards are the same as in battleship_bench (base seed " + to_string(BASE_SEED) + ")",
              24, 124, 10, COLOR_SMALL_TEXT);
}

void drawTable() {
    // x position of every column
    const int solverX = 32, gamesX = 300, meanX = 430, medianX = 560, timeX = 700, memoryX = 860;

    drawBox(20, 142, 1000, 210, false, WHITE);
    drawLabel("Solver", solverX, 150, 18, COLOR_BLUE);
    drawLabel("Games", gamesX, 150, 18, COLOR_BLUE);
    drawLabel("Mean", meanX, 150, 18, COLOR_BLUE);
    drawLabel("Median", medianX, 150, 18, COLOR_BLUE);
    drawLabel("us/move", timeX, 150, 18, COLOR_BLUE);
    drawLabel("Memory (KB)", memoryX, 150, 18, COLOR_BLUE);

    for (int row = 0; row < (int)solverKeys.size(); row++) {
        int y = 180 + row * 28;

        // click a row to see its bar chart
        if (wasClicked(24, y - 4, 992, 26)) {
            selectedRow = row;
        }
        if (row == selectedRow) {
            DrawRectangle(24, y - 4, 992, 26, {200, 200, 230, 255});
        }

        drawLabel(prettySolverName(solverKeys[row]), solverX, y, 18);
        if (results[row].empty()) {
            continue;       // no results yet
        }
        Summary summary = summarize(solverKeys[row], results[row]);
        drawLabel(to_string(summary.games), gamesX, y, 18);
        drawLabel(numberToText(summary.meanShots, 2), meanX, y, 18);
        drawLabel(numberToText(summary.medianShots, 1), medianX, y, 18);
        drawLabel(numberToText(summary.timePerMove, 1), timeX, y, 18);
        drawLabel(numberToText(summary.memoryBytes / 1024, 1), memoryX, y, 18);
    }
}

// The bar chart shows how many games needed 0-4 shots, 5-9 shots, and so on.
void drawBarChart() {
    const int SHOTS_PER_BAR = 5;
    const int NUMBER_OF_BARS = NUM_CELLS / SHOTS_PER_BAR + 1;

    const int chartX = 50, chartBottom = 640, chartHeight = 220;
    const int barWidth = 940 / NUMBER_OF_BARS;

    drawBox(20, 362, 1000, 316, false, WHITE);
    drawLabel("Shots needed - " + prettySolverName(solverKeys[selectedRow])
              + "   (click a row above to change)", 30, 370, 18);

    const vector<GameRecord>& games = results[selectedRow];
    if (games.empty()) {
        drawLabel("No data yet, press Run benchmark", 340, 520, 18, COLOR_DARK_EDGE);
        return;
    }

    // count how many games belong to each bar
    vector<int> gamesInBar(NUMBER_OF_BARS, 0);
    for (const GameRecord& game : games) {
        int bar = game.shots / SHOTS_PER_BAR;
        gamesInBar[bar]++;
    }
    int tallest = *max_element(gamesInBar.begin(), gamesInBar.end());

    // draw the bars, the tallest one gets the full height
    for (int bar = 0; bar < NUMBER_OF_BARS; bar++) {
        int x = chartX + bar * barWidth;
        int height = chartHeight * gamesInBar[bar] / tallest;
        DrawRectangle(x + 2, chartBottom - height, barWidth - 4, height, COLOR_BLUE);

        if (gamesInBar[bar] > 0) {
            drawLabel(to_string(gamesInBar[bar]), x + 14, chartBottom - height - 14, 10);
        }
        drawLabel(to_string(bar * SHOTS_PER_BAR) + "+", x + 12, chartBottom + 6, 10, COLOR_SMALL_TEXT);
    }
    DrawLine(chartX, chartBottom, chartX + NUMBER_OF_BARS * barWidth, chartBottom, BLACK);
}

void drawStatsTab() {
    drawBenchmarkControls();
    drawTable();
    drawBarChart();
}
