#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "raylib.h"

typedef enum GameState {
    STATE_MENU,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_GAME_OVER
} GameState;

// Returns the next state based on input and on whether the player has died
GameState UpdateGameState(GameState state, bool game_over);

void DrawMenuScreen(int width, int height);
void DrawPauseScreen(int width, int height);

#endif
