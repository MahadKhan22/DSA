// =====================================================================
// gui_main.cpp - opens the window and switches between the two tabs
//
// We use the raylib library for the window. It redraws the whole window
// about 60 times per second. Each time is called a "frame".
// =====================================================================

#include "Drawing.h"
#include "GameTab.h"
#include "StatsTab.h"

enum Tab { GAME_TAB, STATS_TAB };

int main() {
    // smooth edges, and the right size on laptops with display scaling
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Battleship Solver - DSA Project");
    SetTargetFPS(60);

    startGame(0);
    Tab openTab = GAME_TAB;

    while (!WindowShouldClose()) {
        // ---------- update ----------
        updateGameTab(openTab == GAME_TAB);
        updateStatsTab();

        // ---------- draw ----------
        BeginDrawing();
        ClearBackground(COLOR_DESKTOP);

        // window background and title bar
        drawBox(4, 4, WINDOW_WIDTH - 8, WINDOW_HEIGHT - 8, true, COLOR_GRAY);
        DrawRectangle(8, 8, WINDOW_WIDTH - 16, 26, COLOR_BLUE);
        drawLabel("Battleship Search & Optimization Engine", 16, 12, 20, WHITE);
        drawLabel("SPACE = next guess   N = new board", 790, 48, 10, COLOR_SMALL_TEXT);

        // tab buttons
        if (button(12, 40, 120, 30, "Game", openTab == GAME_TAB)) {
            openTab = GAME_TAB;
        }
        if (button(136, 40, 140, 30, "Statistics", openTab == STATS_TAB)) {
            openTab = STATS_TAB;
        }

        if (openTab == GAME_TAB) {
            drawGameTab();
        } else {
            drawStatsTab();
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
