#ifndef GAME_TAB_H
#define GAME_TAB_H

// =====================================================================
// GameTab = the "Game" tab. Shows one solver playing one board, shot by shot.
// =====================================================================

// Starts a game on this board number, with the solver that is selected now.
void startGame(int newBoardNumber);

// Call once per frame: handles the keyboard and auto play.
void updateGameTab(bool tabIsOpen);

// Call once per frame while the tab is open: draws everything.
void drawGameTab();

#endif
