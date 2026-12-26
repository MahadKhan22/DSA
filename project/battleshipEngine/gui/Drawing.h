#ifndef DRAWING_H
#define DRAWING_H

#include <string>
#include "raylib.h"

// =====================================================================
// Drawing.h
// Small drawing functions that both tabs use: panels, buttons and pictures.
//
// Positions are in pixels. (0, 0) is the TOP left corner of the window.
// x goes to the right and y goes DOWN.
// =====================================================================

// Size of the window
const int WINDOW_WIDTH = 1040;
const int WINDOW_HEIGHT = 700;

// Colors are {red, green, blue, opacity}, each from 0 to 255
const Color COLOR_GRAY = {192, 192, 192, 255};
const Color COLOR_LIGHT_EDGE = {255, 255, 255, 255};
const Color COLOR_DARK_EDGE = {128, 128, 128, 255};
const Color COLOR_SMALL_TEXT = {64, 64, 64, 255};
const Color COLOR_BLUE = {0, 0, 128, 255};
const Color COLOR_DESKTOP = {0, 128, 128, 255};
const Color COLOR_HIT = {255, 0, 0, 255};
const Color COLOR_SUNK = {128, 0, 0, 255};
const Color COLOR_LAST_SHOT = {255, 255, 0, 255};

// Writes text with its top left corner at (x, y).
void drawLabel(const std::string& text, int x, int y, int fontSize, Color color = BLACK);

// A box with 3D edges. raised = true looks like a button, false looks pushed in.
void drawBox(int x, int y, int width, int height, bool raised, Color fill);

// Draws a button and returns true if it was clicked right now.
// With stayPressed = true the button looks pushed in (for things that are switched on).
bool button(int x, int y, int width, int height, const std::string& text, bool stayPressed = false);

// Is the mouse inside this area? / Was this area clicked right now?
bool isMouseOver(int x, int y, int width, int height);
bool wasClicked(int x, int y, int width, int height);

// Pictures. (centerX, centerY) is the middle of the picture.
enum SmileyMood { SMILING, SURPRISED, SUNGLASSES };
void drawSmiley(int centerX, int centerY, SmileyMood mood);
void drawMine(int centerX, int centerY);    // for hits
void drawFlag(int centerX, int centerY);    // for "Show ships"

// Turns a number into text with a fixed number of digits after the dot.
// Example: numberToText(44.256, 1) gives "44.3"
std::string numberToText(double number, int digitsAfterDot);

#endif
