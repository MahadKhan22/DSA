#include "Drawing.h"
#include <cstdio>

using namespace std;

void drawLabel(const string& text, int x, int y, int fontSize, Color color) {
    // raylib is written in C, so it needs c_str() instead of a C++ string
    DrawText(text.c_str(), x, y, fontSize, color);
}

// ---------------------------------------------------------------------
// boxes and buttons
// ---------------------------------------------------------------------

void drawBox(int x, int y, int width, int height, bool raised, Color fill) {
    const int EDGE = 2;     // thickness of the edges in pixels

    // A raised box has light on its top and left edges, and shadow on the
    // other two. A pushed in box is the other way around.
    Color topLeft = COLOR_DARK_EDGE;
    Color bottomRight = COLOR_LIGHT_EDGE;
    if (raised) {
        topLeft = COLOR_LIGHT_EDGE;
        bottomRight = COLOR_DARK_EDGE;
    }

    DrawRectangle(x, y, width, height, fill);
    DrawRectangle(x, y + height - EDGE, width, EDGE, bottomRight);      // bottom
    DrawRectangle(x + width - EDGE, y, EDGE, height, bottomRight);      // right
    DrawRectangle(x, y, width, EDGE, topLeft);                          // top
    DrawRectangle(x, y, EDGE, height, topLeft);                         // left
}

bool isMouseOver(int x, int y, int width, int height) {
    Vector2 mouse = GetMousePosition();
    return mouse.x >= x && mouse.x < x + width && mouse.y >= y && mouse.y < y + height;
}

bool wasClicked(int x, int y, int width, int height) {
    return isMouseOver(x, y, width, height) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool button(int x, int y, int width, int height, const string& text, bool stayPressed) {
    const int FONT_SIZE = 18;
    bool isHeldDown = isMouseOver(x, y, width, height) && IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    bool looksPressed = stayPressed || isHeldDown;

    drawBox(x, y, width, height, !looksPressed, COLOR_GRAY);

    // put the text in the middle of the button
    int textWidth = MeasureText(text.c_str(), FONT_SIZE);
    int textX = x + (width - textWidth) / 2;
    int textY = y + (height - FONT_SIZE) / 2;
    drawLabel(text, textX, textY, FONT_SIZE);

    return wasClicked(x, y, width, height);
}

// ---------------------------------------------------------------------
// pictures
// ---------------------------------------------------------------------

void drawSmiley(int centerX, int centerY, SmileyMood mood) {
    // head
    DrawCircle(centerX, centerY, 16, BLACK);
    DrawCircle(centerX, centerY, 15, YELLOW);

    // eyes
    if (mood == SUNGLASSES) {
        DrawRectangle(centerX - 10, centerY - 6, 8, 5, BLACK);
        DrawRectangle(centerX + 2, centerY - 6, 8, 5, BLACK);
        DrawLine(centerX - 10, centerY - 6, centerX + 10, centerY - 6, BLACK);
    } else {
        DrawCircle(centerX - 5, centerY - 4, 2, BLACK);
        DrawCircle(centerX + 5, centerY - 4, 2, BLACK);
    }

    // mouth
    if (mood == SURPRISED) {
        DrawCircleLines(centerX, centerY + 6, 3, BLACK);
    } else {
        // a smile is the bottom part of a ring, from 20 to 160 degrees
        Vector2 center = {(float)centerX, (float)centerY};
        DrawRing(center, 7, 8.5, 20, 160, 12, BLACK);
    }
}

void drawMine(int centerX, int centerY) {
    // spikes
    DrawLine(centerX - 12, centerY, centerX + 12, centerY, BLACK);
    DrawLine(centerX, centerY - 12, centerX, centerY + 12, BLACK);
    DrawLine(centerX - 8, centerY - 8, centerX + 8, centerY + 8, BLACK);
    DrawLine(centerX - 8, centerY + 8, centerX + 8, centerY - 8, BLACK);
    // body, with a small white shine
    DrawCircle(centerX, centerY, 8, BLACK);
    DrawRectangle(centerX - 4, centerY - 4, 3, 3, WHITE);
}

void drawFlag(int centerX, int centerY) {
    DrawRectangle(centerX - 10, centerY - 13, 12, 10, RED);     // flag
    DrawRectangle(centerX + 2, centerY - 13, 2, 22, BLACK);     // pole
    DrawRectangle(centerX - 6, centerY + 9, 18, 3, BLACK);      // base
}

// ---------------------------------------------------------------------

string numberToText(double number, int digitsAfterDot) {
    char text[50];
    snprintf(text, sizeof(text), "%.*f", digitsAfterDot, number);
    return text;
}
