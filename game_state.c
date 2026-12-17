#include "game_state.h"

GameState UpdateGameState(GameState state, bool game_over) {
    switch (state) {
        case STATE_MENU:
            if (IsKeyPressed(KEY_ENTER)) return STATE_PLAYING;
            break;
        case STATE_PLAYING:
            if (game_over) return STATE_GAME_OVER;
            if (IsKeyPressed(KEY_P)) return STATE_PAUSED;
            break;
        case STATE_PAUSED:
            if (IsKeyPressed(KEY_P)) return STATE_PLAYING;
            break;
        case STATE_GAME_OVER:
            // ResetGame() clears game_over when R is pressed
            if (!game_over) return STATE_PLAYING;
            break;
    }
    return state;
}

static void DrawCentered(const char *text, int width, int y, int size, Color color) {
    DrawText(text, (width - MeasureText(text, size)) / 2, y, size, color);
}

void DrawMenuScreen(int width, int height) {
    DrawRectangle(0, 0, width, height, Fade(BLACK, 0.7f));
    DrawCentered("SPACE INVADERS", width, height / 2 - 100, 60, GREEN);
    DrawCentered("Press ENTER to start", width, height / 2 + 20, 28, LIGHTGRAY);
    DrawCentered("Move: WASD / arrows   Shoot: SPACE   Pause: P", width, height / 2 + 80, 20, GRAY);
}

void DrawPauseScreen(int width, int height) {
    DrawRectangle(0, 0, width, height, Fade(BLACK, 0.5f));
    DrawCentered("PAUSED", width, height / 2 - 50, 60, WHITE);
    DrawCentered("Press P to resume", width, height / 2 + 30, 24, LIGHTGRAY);
}
