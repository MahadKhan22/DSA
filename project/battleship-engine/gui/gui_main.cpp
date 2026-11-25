// =====================================================================
//  gui_main.cpp  -  the "simple GUI" from the deliverables section
//
//  minesweeper / windows 95 look because it was the easiest retro style to
//  draw with just rectangles lol. made with raylib (immediate mode, so the
//  whole screen gets redrawn every frame, no widgets/callbacks).
//
//  Game tab:  pick a solver, then step through a game shot by shot
//             (next guess / next 10 / finish / auto play). you can show the
//             hidden ships (as flags) and the solver's heatmap.
//  Stats tab: runs a mini benchmark of every solver on the same boards
//             (same seed as the command line tool so the numbers match)
//             and shows a table + histogram of shot counts.
//
//  keys: SPACE = next guess, N = new board, F12 = screenshot
//  run with --screenshot to save gui_screenshot.png and quit (used for the report)
// =====================================================================

#include "raylib.h"

#include <string>
#include <vector>
#include <cstdio>
#include <cstring>
#include <chrono>
#include <algorithm>

#include "Board.h"
#include "BoardGenerator.h"
#include "Solver.h"
#include "Benchmark.h"

using namespace std;

// ---------------- colors (win95 palette) ----------------
const Color C_FACE    = {192, 192, 192, 255};
const Color C_LIGHT   = {255, 255, 255, 255};
const Color C_SHADOW  = {128, 128, 128, 255};
const Color C_DARK    = {64, 64, 64, 255};
const Color C_TITLE   = {0, 0, 128, 255};
const Color C_TITLE2  = {16, 132, 208, 255};
const Color C_LED_ON  = {255, 0, 0, 255};
const Color C_LED_OFF = {70, 0, 0, 255};
const Color C_HIT     = {255, 0, 0, 255};
const Color C_SUNK    = {128, 0, 0, 255};
const Color C_MISSDOT = {0, 0, 128, 255};

const int WIN_W = 1040;
const int WIN_H = 700;
const int N = 10;                 // board size in the gui (always 10x10)
const unsigned int SEED = 12345;  // same default as battleship_bench

// =====================================================================
//  little drawing helpers
// =====================================================================

// raised = looks like a button, !raised = pushed in / sunken panel
void drawBevel(Rectangle r, bool raised, int t = 2, Color fill = C_FACE) {
    DrawRectangleRec(r, fill);
    Color tl = raised ? C_LIGHT : C_SHADOW;
    Color br = raised ? C_SHADOW : C_LIGHT;
    for (int i = 0; i < t; i++) {
        DrawLine(r.x + i, r.y + i, r.x + r.width - i, r.y + i, tl);                          // top
        DrawLine(r.x + i, r.y + i, r.x + i, r.y + r.height - i, tl);                         // left
        DrawLine(r.x + i, r.y + r.height - 1 - i, r.x + r.width - i, r.y + r.height - 1 - i, br); // bottom
        DrawLine(r.x + r.width - 1 - i, r.y + i, r.x + r.width - 1 - i, r.y + r.height - i, br);  // right
    }
}

void drawTextCentered(const char* txt, Rectangle r, int size, Color col) {
    int w = MeasureText(txt, size);
    DrawText(txt, r.x + (r.width - w) / 2, r.y + (r.height - size) / 2, size, col);
}

// immediate mode button. returns true on the frame it was clicked.
// `down` = draw it pushed in (for toggles / selected radio buttons)
bool button(Rectangle r, const char* txt, bool down = false, int fontSize = 18) {
    bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    bool pressing = hover && IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    bool sunk = down || pressing;
    drawBevel(r, !sunk, 2);
    Rectangle tr = r;
    if (sunk) { tr.x += 1; tr.y += 1; }   // text moves a bit when pressed, like real win95
    drawTextCentered(txt, tr, fontSize, BLACK);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// 7 segment display like the minesweeper counters
// bits: a=0 b=1 c=2 d=3 e=4 f=5 g=6
const int SEG_MASK[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};

void drawDigit(int d, int x, int y) {
    int w = 18, h = 34, t = 3;
    int m = SEG_MASK[d];
    Rectangle seg[7] = {
        {(float)x + t, (float)y, (float)w - 2 * t, (float)t},                    // a
        {(float)x + w - t, (float)y + t, (float)t, (float)h / 2 - t},            // b
        {(float)x + w - t, (float)y + h / 2, (float)t, (float)h / 2 - t},        // c
        {(float)x + t, (float)y + h - t, (float)w - 2 * t, (float)t},            // d
        {(float)x, (float)y + h / 2, (float)t, (float)h / 2 - t},                // e
        {(float)x, (float)y + t, (float)t, (float)h / 2 - t},                    // f
        {(float)x + t, (float)y + h / 2 - 1, (float)w - 2 * t, (float)t}         // g
    };
    for (int i = 0; i < 7; i++) DrawRectangleRec(seg[i], (m >> i) & 1 ? C_LED_ON : C_LED_OFF);
}

void drawCounter(int value, int x, int y) {
    if (value < 0) value = 0;
    if (value > 999) value = 999;
    drawBevel({(float)x, (float)y, 74, 44}, false, 1, BLACK);
    drawDigit(value / 100, x + 4, y + 5);
    drawDigit((value / 10) % 10, x + 28, y + 5);
    drawDigit(value % 10, x + 52, y + 5);
}

// the smiley button. mood 0 = normal, 1 = won (sunglasses), 2 = "oh" face while thinking
void drawSmiley(Rectangle r, int mood) {
    Vector2 c = {r.x + r.width / 2, r.y + r.height / 2};
    DrawCircleV(c, 15, YELLOW);
    DrawCircleLinesV(c, 15, BLACK);
    if (mood == 1) {
        DrawRectangle(c.x - 10, c.y - 6, 8, 5, BLACK);
        DrawRectangle(c.x + 2, c.y - 6, 8, 5, BLACK);
        DrawLine(c.x - 2, c.y - 5, c.x + 2, c.y - 5, BLACK);
    } else {
        DrawCircle(c.x - 5, c.y - 4, 2, BLACK);
        DrawCircle(c.x + 5, c.y - 4, 2, BLACK);
    }
    if (mood == 2) DrawCircleLines(c.x, c.y + 6, 3, BLACK);
    else DrawRing(c, 7, 8.5f, 20, 160, 12, BLACK);   // smile (angles go clockwise in raylib)
}

// the "mine" drawing we use for hits
void drawMine(float cx, float cy, float rad) {
    DrawLine(cx - rad - 4, cy, cx + rad + 4, cy, BLACK);
    DrawLine(cx, cy - rad - 4, cx, cy + rad + 4, BLACK);
    DrawLine(cx - rad, cy - rad, cx + rad, cy + rad, BLACK);
    DrawLine(cx - rad, cy + rad, cx + rad, cy - rad, BLACK);
    DrawCircle(cx, cy, rad, BLACK);
    DrawRectangle(cx - rad / 2, cy - rad / 2, 3, 3, WHITE);
}

void drawFlag(float x, float y, float s) {
    // little minesweeper flag, used for "show ships"
    DrawTriangle({x + s * 0.55f, y + s * 0.2f}, {x + s * 0.25f, y + s * 0.35f}, {x + s * 0.55f, y + s * 0.5f}, RED);
    DrawRectangle(x + s * 0.53f, y + s * 0.2f, 2, s * 0.5f, BLACK);
    DrawRectangle(x + s * 0.35f, y + s * 0.7f, s * 0.4f, 3, BLACK);
}

// "A1" style names for cells, like the real board game
string cellName(int cell) {
    char buf[8];
    snprintf(buf, sizeof(buf), "%c%d", 'A' + rowOf(cell, N), colOf(cell, N) + 1);
    return buf;
}

// =====================================================================
//  GAME TAB state
// =====================================================================
string curKey = "tier2";
Solver* solver = nullptr;
Board board;
int boardIndex = 0;
bool gameOver = false;
int lastShot = -1;
ShotResult lastRes;
double lastUs = 0;
int hitsSoFar = 0;
vector<string> shotLog;          // newest first
vector<string> history;          // finished games in this session
bool showShips = false, showHeat = false, autoPlay = false;
double autoTimer = 0;

// starts board #index with the current solver.
// the solver seed is the same formula as Benchmark::playOneGame, so the gui
// game plays out EXACTLY like row #index in results/games.csv
void startGame(int index) {
    boardIndex = index;
    board = makeBoardForGame(N, SEED, index);
    if (solver) delete solver;
    solver = makeSolver(curKey);
    solver->reset(N, STANDARD_FLEET, (SEED + index) * 7919u + 13u);
    gameOver = false;
    lastShot = -1;
    lastUs = 0;
    hitsSoFar = 0;
    shotLog.clear();
    autoPlay = false;
}

void doOneShot() {
    if (gameOver) return;
    auto t0 = chrono::steady_clock::now();
    int cell = solver->nextShot();
    auto t1 = chrono::steady_clock::now();
    ShotResult res = board.fire(cell);
    auto t2 = chrono::steady_clock::now();
    solver->feedback(cell, res);
    auto t3 = chrono::steady_clock::now();
    lastUs = chrono::duration<double, micro>(t1 - t0).count() + chrono::duration<double, micro>(t3 - t2).count();

    lastShot = cell;
    lastRes = res;
    if (res.hit) hitsSoFar++;

    char buf[96];
    snprintf(buf, sizeof(buf), "#%d  %s  %s%s%s", board.getShotsFired(), cellName(cell).c_str(),
             res.hit ? "HIT" : "miss", res.sunk ? " - sunk " : "", res.sunk ? shipName(res.sunkShipId).c_str() : "");
    shotLog.insert(shotLog.begin(), buf);
    if (shotLog.size() > 9) shotLog.pop_back();

    if (board.allSunk()) {
        gameOver = true;
        autoPlay = false;
        snprintf(buf, sizeof(buf), "board #%d  %-18s %d shots", boardIndex, prettySolverName(curKey).c_str(), board.getShotsFired());
        history.insert(history.begin(), buf);
        if (history.size() > 6) history.pop_back();
    }
}

// =====================================================================
//  STATS TAB state (benchmark that runs a little bit every frame so the
//  window doesnt freeze)
// =====================================================================
struct StatsRun {
    bool running = false;
    int gamesPerSolver = 200;
    int solverIdx = 0;
    int gameIdx = 0;
    Solver* s = nullptr;
    vector<vector<GameRecord>> recs;   // recs[solver index] = finished games
    int selected = 3;                  // which solver the histogram shows
    double startedAt = 0;
    double elapsed = 0;
};
StatsRun stats;
Benchmark statsBench(N, SEED);

void startStats() {
    stats.recs.assign(allSolverKeys().size(), vector<GameRecord>());
    stats.solverIdx = 0;
    stats.gameIdx = 0;
    if (stats.s) delete stats.s;
    stats.s = makeSolver(allSolverKeys()[0]);
    stats.running = true;
    stats.startedAt = GetTime();
}

void stepStats() {
    if (!stats.running) return;
    vector<string> keys = allSolverKeys();
    double frameStart = GetTime();
    // ~12 ms of games per frame, keeps it around 60fps
    while (GetTime() - frameStart < 0.012) {
        GameRecord r = statsBench.playOneGame(stats.s, stats.gameIdx);
        stats.recs[stats.solverIdx].push_back(r);
        stats.gameIdx++;
        if (stats.gameIdx >= stats.gamesPerSolver) {
            stats.gameIdx = 0;
            stats.solverIdx++;
            delete stats.s;
            stats.s = nullptr;
            if (stats.solverIdx >= (int)keys.size()) { stats.running = false; break; }
            stats.s = makeSolver(keys[stats.solverIdx]);
        }
    }
    stats.elapsed = GetTime() - stats.startedAt;
}

// =====================================================================
//  drawing the two tabs
// =====================================================================

void drawGameTab() {
    // ---------- left: the minesweeper-ish board ----------
    Rectangle outer = {20, 76, 484, 600};
    drawBevel(outer, true, 3);

    // counter strip
    Rectangle strip = {32, 88, 460, 60};
    drawBevel(strip, false, 2);
    drawCounter(board.getShotsFired(), 44, 96);
    drawCounter(5 - board.getShipsSunk(), 406, 96);
    DrawText("SHOTS", 50, 141 - 0, 10, C_DARK);
    DrawText("SHIPS LEFT", 410, 141, 10, C_DARK);

    Rectangle smile = {242, 96, 40, 44};
    bool smileHover = CheckCollisionPointRec(GetMousePosition(), smile);
    bool smileClick = button(smile, "", false);
    drawSmiley(smile, gameOver ? 1 : ((smileHover && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) || autoPlay ? 2 : 0));
    if (smileClick) startGame(boardIndex + 1);

    // grid
    int cellPx = 44;
    int gx = 42, gy = 172;
    drawBevel({(float)gx - 4, (float)gy - 4, (float)cellPx * N + 8, (float)cellPx * N + 8}, false, 3);

    vector<double> heat;
    double heatMax = 0;
    bool haveHeat = showHeat && solver && solver->getHeatmap(heat);
    if (haveHeat) {
        for (int i = 0; i < N * N; i++) if (!board.wasShot(i)) heatMax = max(heatMax, heat[i]);
    }

    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            int cell = toIndex(r, c, N);
            Rectangle cr = {(float)gx + c * cellPx, (float)gy + r * cellPx, (float)cellPx, (float)cellPx};
            float cx = cr.x + cellPx / 2.0f, cy = cr.y + cellPx / 2.0f;

            if (!board.wasShot(cell)) {
                Color fill = C_FACE;
                if (haveHeat && heatMax > 0) {
                    // gray -> orange -> red depending on weight
                    float t = (float)(heat[cell] / heatMax);
                    fill = {(unsigned char)(192 + 63 * t), (unsigned char)(192 - 80 * t), (unsigned char)(192 - 192 * t), 255};
                }
                drawBevel(cr, true, 3, fill);
                if (showShips && board.shipAt(cell) != -1) drawFlag(cr.x, cr.y, cellPx);
            } else {
                int sid = board.shipAt(cell);
                if (sid == -1) {
                    DrawRectangleRec(cr, {189, 189, 189, 255});
                    DrawRectangleLinesEx(cr, 1, C_SHADOW);
                    DrawCircle(cx, cy, 4, C_MISSDOT);
                } else {
                    const Ship& s = board.getShips()[sid];
                    bool sunk = s.hitsTaken == s.length;
                    DrawRectangleRec(cr, sunk ? C_SUNK : C_HIT);
                    DrawRectangleLinesEx(cr, 1, C_SHADOW);
                    drawMine(cx, cy, cellPx * 0.2f);
                }
            }
            if (cell == lastShot) DrawRectangleLinesEx(cr, 3, {255, 255, 0, 255});   // yellow box = last shot
        }
    }
    // row / col labels
    for (int i = 0; i < N; i++) {
        char b[4];
        snprintf(b, sizeof(b), "%c", 'A' + i);
        DrawText(b, 26, gy + i * cellPx + 16, 10, C_DARK);
        snprintf(b, sizeof(b), "%d", i + 1);
        DrawText(b, gx + i * cellPx + 18, gy + N * cellPx + 6, 10, C_DARK);
    }

    // ---------- right side: controls ----------
    int px = 520;
    DrawText("Solver", px, 80, 20, BLACK);
    vector<string> keys = allSolverKeys();
    for (int i = 0; i < (int)keys.size(); i++) {
        Rectangle br = {(float)px + (i % 2) * 254, (float)106 + (i / 2) * 36, 246, 32};
        if (button(br, prettySolverName(keys[i]).c_str(), keys[i] == curKey, 18)) {
            curKey = keys[i];
            startGame(boardIndex);   // replay the same board with the new solver
        }
    }

    int by = 228;
    if (button({(float)px, (float)by, 160, 36}, "Next guess")) doOneShot();
    if (button({(float)px + 168, (float)by, 160, 36}, "Next 10")) for (int i = 0; i < 10; i++) doOneShot();
    if (button({(float)px + 336, (float)by, 164, 36}, "Finish game")) while (!gameOver) doOneShot();
    by += 44;
    if (button({(float)px, (float)by, 160, 36}, autoPlay ? "Auto: ON" : "Auto: OFF", autoPlay)) autoPlay = !autoPlay;
    if (button({(float)px + 168, (float)by, 160, 36}, "Restart board")) startGame(boardIndex);
    if (button({(float)px + 336, (float)by, 164, 36}, "New board")) startGame(boardIndex + 1);
    by += 44;
    if (button({(float)px, (float)by, 160, 36}, "Show ships", showShips)) showShips = !showShips;
    if (button({(float)px + 168, (float)by, 160, 36}, "Heatmap", showHeat)) showHeat = !showHeat;
    if (button({(float)px + 336, (float)by, 80, 36}, "<")) startGame(max(0, boardIndex - 1));
    if (button({(float)px + 420, (float)by, 80, 36}, ">")) startGame(boardIndex + 1);

    // ---------- info box ----------
    Rectangle info = {(float)px, 368, 500, 150};
    drawBevel(info, false, 2, WHITE);
    char buf[200];
    int ty = 376;
    snprintf(buf, sizeof(buf), "Board #%d   (seed %u)", boardIndex, SEED + boardIndex);
    DrawText(buf, px + 8, ty, 18, BLACK); ty += 22;
    snprintf(buf, sizeof(buf), "Shots: %d   Hits: %d   Accuracy: %.0f%%", board.getShotsFired(), hitsSoFar,
             board.getShotsFired() ? 100.0 * hitsSoFar / board.getShotsFired() : 0.0);
    DrawText(buf, px + 8, ty, 18, BLACK); ty += 22;
    if (lastShot >= 0) {
        snprintf(buf, sizeof(buf), "Last: %s -> %s   (%.1f us)", cellName(lastShot).c_str(),
                 lastRes.sunk ? "SUNK!" : (lastRes.hit ? "HIT" : "miss"), lastUs);
        DrawText(buf, px + 8, ty, 18, lastRes.hit ? MAROON : BLACK);
    }
    ty += 24;
    // debug info can be long, split it on the " | " we put in it
    string dbg = solver ? solver->debugInfo() : "";
    size_t start = 0;
    for (int line = 0; line < 3 && start < dbg.size(); line++) {
        size_t bar = dbg.find(" | ", start);
        string part = dbg.substr(start, bar == string::npos ? string::npos : bar - start);
        DrawText(part.c_str(), px + 8, ty, 10, DARKGRAY);
        ty += 14;
        if (bar == string::npos) break;
        start = bar + 3;
    }
    if (gameOver) {
        snprintf(buf, sizeof(buf), "SOLVED in %d shots!", board.getShotsFired());
        DrawText(buf, px + 280, 376, 20, DARKGREEN);
    }

    // ---------- fleet status + shot log ----------
    Rectangle fleet = {(float)px, 526, 200, 150};
    drawBevel(fleet, false, 2, WHITE);
    DrawText("Fleet", px + 8, 532, 18, BLACK);
    for (int i = 0; i < (int)board.getShips().size(); i++) {
        const Ship& s = board.getShips()[i];
        bool sunk = s.hitsTaken == s.length;
        snprintf(buf, sizeof(buf), "%-10s (%d)", shipName(i).c_str(), s.length);
        int yy = 556 + i * 22;
        DrawText(buf, px + 8, yy, 18, sunk ? C_SHADOW : BLACK);
        if (sunk) DrawLine(px + 8, yy + 9, px + 8 + MeasureText(buf, 18), yy + 9, RED);   // cross it out
    }

    Rectangle logr = {(float)px + 208, 526, 292, 150};
    drawBevel(logr, false, 2, WHITE);
    DrawText("Shot log", px + 216, 532, 18, BLACK);
    for (int i = 0; i < (int)shotLog.size() && i < 7; i++) {
        DrawText(shotLog[i].c_str(), px + 216, 554 + i * 17, 10, i == 0 ? BLACK : DARKGRAY);
    }
}

void drawStatsTab() {
    vector<string> keys = allSolverKeys();
    char buf[200];

    // ---------- controls ----------
    DrawText("Games per solver:", 24, 86, 20, BLACK);
    if (button({214, 80, 32, 32}, "-") && !stats.running) stats.gamesPerSolver = max(50, stats.gamesPerSolver - 50);
    snprintf(buf, sizeof(buf), "%d", stats.gamesPerSolver);
    drawBevel({250, 80, 70, 32}, false, 2, WHITE);
    drawTextCentered(buf, {250, 80, 70, 32}, 20, BLACK);
    if (button({324, 80, 32, 32}, "+") && !stats.running) stats.gamesPerSolver = min(5000, stats.gamesPerSolver + 50);

    if (button({380, 80, 180, 32}, stats.running ? "Running..." : "Run benchmark", stats.running) && !stats.running) startStats();
    if (button({570, 80, 100, 32}, "Stop") && stats.running) {
        stats.running = false;
        if (stats.s) { delete stats.s; stats.s = nullptr; }
    }
    if (!stats.recs.empty()) {
        int done = 0;
        for (auto& v : stats.recs) done += v.size();
        int total = stats.gamesPerSolver * keys.size();
        snprintf(buf, sizeof(buf), "%d / %d games  (%.1fs)", done, total, stats.elapsed);
        DrawText(buf, 690, 88, 18, BLACK);
        // progress bar
        drawBevel({690, 108, 320, 10}, false, 1, WHITE);
        DrawRectangle(692, 110, (int)(316.0 * done / max(1, total)), 6, C_TITLE);
    }
    DrawText("same boards (seed 12345) as battleship_bench, so these match the csv for the first N games",
             24, 124, 10, C_DARK);

    // ---------- table ----------
    Rectangle tbl = {20, 142, 1000, 210};
    drawBevel(tbl, false, 2, WHITE);
    const char* heads[] = {"Solver", "Games", "Mean", "Median", "Std", "Min", "Max", "us/move", "Mem KB"};
    int colX[] = {32, 260, 350, 440, 540, 620, 700, 790, 910};
    for (int i = 0; i < 9; i++) DrawText(heads[i], colX[i], 150, 18, C_TITLE);
    DrawLine(28, 172, 1012, 172, C_SHADOW);

    for (int k = 0; k < (int)keys.size(); k++) {
        int yy = 180 + k * 28;
        Rectangle row = {24, (float)yy - 4, 992, 26};
        if (CheckCollisionPointRec(GetMousePosition(), row) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) stats.selected = k;
        if (k == stats.selected) DrawRectangleRec(row, {0, 0, 128, 40});

        DrawText(prettySolverName(keys[k]).c_str(), colX[0], yy, 18, BLACK);
        if (stats.recs.empty() || stats.recs[k].empty()) {
            DrawText("-", colX[1], yy, 18, C_SHADOW);
            continue;
        }
        Summary sm = Benchmark::summarize(keys[k], stats.recs[k]);
        snprintf(buf, sizeof(buf), "%d", sm.games);            DrawText(buf, colX[1], yy, 18, BLACK);
        snprintf(buf, sizeof(buf), "%.2f", sm.mean);           DrawText(buf, colX[2], yy, 18, BLACK);
        snprintf(buf, sizeof(buf), "%.1f", sm.median);         DrawText(buf, colX[3], yy, 18, BLACK);
        snprintf(buf, sizeof(buf), "%.2f", sm.stddev);         DrawText(buf, colX[4], yy, 18, BLACK);
        snprintf(buf, sizeof(buf), "%d", sm.minShots);         DrawText(buf, colX[5], yy, 18, BLACK);
        snprintf(buf, sizeof(buf), "%d", sm.maxShots);         DrawText(buf, colX[6], yy, 18, BLACK);
        snprintf(buf, sizeof(buf), "%.1f", sm.avgUsPerMove);   DrawText(buf, colX[7], yy, 18, BLACK);
        snprintf(buf, sizeof(buf), "%.1f", sm.avgMemBytes / 1024.0); DrawText(buf, colX[8], yy, 18, BLACK);
    }

    // ---------- histogram for the selected solver ----------
    Rectangle hist = {20, 362, 680, 316};
    drawBevel(hist, false, 2, WHITE);
    snprintf(buf, sizeof(buf), "Shots needed - %s   (click a row above to change)", prettySolverName(keys[stats.selected]).c_str());
    DrawText(buf, 30, 370, 18, BLACK);

    // buckets of 5 shots: 15-19, 20-24, ... 95-100
    const int B0 = 15, BW = 5, NB = 18;
    int bucket[NB] = {0};
    int maxB = 0;
    double mean = 0;
    if (!stats.recs.empty() && !stats.recs[stats.selected].empty()) {
        for (auto& r : stats.recs[stats.selected]) {
            int b = (r.shots - B0) / BW;
            if (b < 0) b = 0;
            if (b >= NB) b = NB - 1;
            bucket[b]++;
            mean += r.shots;
        }
        mean /= stats.recs[stats.selected].size();
        for (int i = 0; i < NB; i++) maxB = max(maxB, bucket[i]);
    }
    int ox = 60, oy = 640, hw = 620, hh = 230;
    DrawLine(ox, oy, ox + hw, oy, BLACK);
    DrawLine(ox, oy, ox, oy - hh, BLACK);
    float barW = (float)hw / NB;
    for (int i = 0; i < NB; i++) {
        float h = maxB ? (float)bucket[i] / maxB * (hh - 10) : 0;
        Rectangle bar = {ox + i * barW + 2, oy - h, barW - 4, h};
        if (h > 0) drawBevel(bar, true, 2, {0, 0, 160, 255});
        if (i % 2 == 0) {
            snprintf(buf, sizeof(buf), "%d", B0 + i * BW);
            DrawText(buf, ox + i * barW + 4, oy + 6, 10, C_DARK);
        }
    }
    if (maxB > 0) {
        float mx = ox + (mean - B0) / BW * barW;
        DrawLine(mx, oy, mx, oy - hh, RED);
        snprintf(buf, sizeof(buf), "mean %.1f", mean);
        DrawText(buf, mx + 4, oy - hh, 10, RED);
        snprintf(buf, sizeof(buf), "%d", maxB);
        DrawText(buf, ox - 30, oy - hh + 6, 10, C_DARK);
    } else {
        DrawText("no data yet - press Run benchmark", ox + 160, oy - 120, 18, C_SHADOW);
    }
    DrawText("shots", ox + hw - 30, oy + 18, 10, C_DARK);

    // ---------- games from the game tab ----------
    Rectangle hr = {710, 362, 310, 316};
    drawBevel(hr, false, 2, WHITE);
    DrawText("Games played in Game tab", 720, 370, 18, BLACK);
    if (history.empty()) DrawText("(none yet)", 720, 398, 10, C_SHADOW);
    for (int i = 0; i < (int)history.size(); i++) DrawText(history[i].c_str(), 720, 398 + i * 18, 10, BLACK);

    DrawText("Tips:", 720, 530, 18, BLACK);
    DrawText("- tier3/tier4 are ~100x slower per move,", 720, 554, 10, C_DARK);
    DrawText("  so the bar slows down when it gets there", 720, 568, 10, C_DARK);
    DrawText("- for the real 10,000 game numbers use", 720, 586, 10, C_DARK);
    DrawText("  battleship_bench (see README)", 720, 600, 10, C_DARK);
}

// =====================================================================
int main(int argc, char** argv) {
    bool screenshotMode = false;
    bool statsShot = false;   // --screenshot-stats: run a small benchmark first, screenshot the stats tab
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--screenshot") == 0) screenshotMode = true;
        if (strcmp(argv[i], "--screenshot-stats") == 0) { screenshotMode = true; statsShot = true; }
    }

    // HIGHDPI flag: without it, on laptops with windows display scaling (125%/150%)
    // the window got bigger but everything was drawn squished in the corner
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(WIN_W, WIN_H, "Battleship Solver - DSA Project");
    SetTargetFPS(60);

    startGame(0);
    int tab = 0;   // 0 = game, 1 = stats
    int frame = 0;

    if (screenshotMode) {
        // set up something interesting to look at
        for (int i = 0; i < 30; i++) doOneShot();
        showHeat = true;
        if (statsShot) {
            tab = 1;
            stats.gamesPerSolver = 100;
            startStats();
        }
    }

    while (!WindowShouldClose()) {
        // ---------- input / update ----------
        if (IsKeyPressed(KEY_SPACE) && tab == 0) doOneShot();
        if (IsKeyPressed(KEY_N) && tab == 0) startGame(boardIndex + 1);

        if (autoPlay && !gameOver) {
            autoTimer += GetFrameTime();
            while (autoTimer > 0.12) {   // about 8 shots a second
                autoTimer -= 0.12;
                doOneShot();
            }
        }
        stepStats();

        // ---------- draw ----------
        BeginDrawing();
        ClearBackground({0, 128, 128, 255});   // the teal win95 desktop color

        // window frame + title bar
        drawBevel({4, 4, WIN_W - 8.0f, WIN_H - 8.0f}, true, 2);
        DrawRectangleGradientH(8, 8, WIN_W - 16, 26, C_TITLE, C_TITLE2);
        DrawText("Battleship Search & Optimization Engine", 16, 12, 20, WHITE);

        // tabs
        if (button({12, 40, 120, 30}, "Game", tab == 0)) tab = 0;
        if (button({136, 40, 140, 30}, "Statistics", tab == 1)) tab = 1;
        DrawText("SPACE = next guess   N = new board   F12 = screenshot", 640, 48, 10, C_DARK);

        if (tab == 0) drawGameTab();
        else drawStatsTab();

        EndDrawing();

        if (IsKeyPressed(KEY_F12)) TakeScreenshot("gui_screenshot.png");

        frame++;
        // (screenshots can have a black border on scaled displays, thats a raylib thing)
        if (screenshotMode && frame >= 5 && !stats.running) {
            TakeScreenshot("gui_screenshot.png");
            break;
        }
    }

    if (solver) delete solver;
    if (stats.s) delete stats.s;
    CloseWindow();
    return 0;
}
