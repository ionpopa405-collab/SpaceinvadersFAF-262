#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "raylib.h"
#define star_count 75

const int screenWidth = 800;
const int screenHeight = 600;
float starposx[star_count];
float starposy[star_count];
float Wave_Timer=30.0f;
short Wave_Count=1;
float Wave_Pause=10.0f;
float Enemy_Speed=4.0f;
float Enemy_Cooldown=0.3f;
float Enemy_Timer=0.0f;
int enemy_count = 0;

typedef struct Enemy{
    float enemy_x;
    float enemy_y;
    short enemy_type;
    bool isAlive;
} Enemy;
Enemy *enemies;
void DrawPlayerShip(float x, float y, Color color) {
    DrawRectangle((int)x + 20, (int)y,      10, 8,  color); 
    DrawRectangle((int)x + 12, (int)y + 8,  26, 8,  color); 
    DrawRectangle((int)x+5,      (int)y + 16, 40, 14, color);
    DrawRectangle((int)x,      (int)y + 25, 10, 20, color); 
    DrawRectangle((int)x+40,      (int)y + 25, 10, 20, color);
    DrawRectangle((int)x-2,      (int)y + 33, 3, 12, color); 
    DrawRectangle((int)x+49,      (int)y + 33, 3, 12, color);
    DrawRectangle((int)x + 20, (int)y+25,      10, 12,  color);
}
void DrawEnemy() {
        for (int i=0; i<enemy_count; i++) {
        if(enemies[i].enemy_type==1 && enemies[i].isAlive==true) {
            enemies[i].enemy_y += Enemy_Speed;
            if(enemies[i].enemy_y>screenHeight) {
                enemies[i].isAlive=false;
            }
        DrawRectangle((int)enemies[i].enemy_x , (int)enemies[i].enemy_y,  50, 40,  RED); 
    }
    }
}
void Draw_Star() {
    for (int i = 0; i < star_count; i++) {
        starposy[i] += 3.0f;
        if (starposy[i] > screenHeight) {   
            starposy[i] = 0;
            starposx[i] = rand() % screenWidth;
        }
        int x = starposx[i] * GetScreenWidth() / screenWidth;
        int y = (int)(starposy[i] * GetScreenHeight() / screenHeight);

        DrawRectangle(x, y, 4, 4, WHITE);
    }
}



int main(void) {
    srand(time(NULL));
    for (int i = 0; i < star_count; i++) {
        int starpos_x=rand()%screenWidth;
        int starpos_y=rand()%screenHeight;
        starposx[i]=starpos_x;
        starposy[i]=starpos_y;
    }
    InitWindow(screenWidth, screenHeight, "Space Invaders");
    SetTargetFPS(60);

    Rectangle player = { screenWidth / 2.0f - 25, screenHeight - 60.0f, 50, 30 };
    float speed = 5.0f;

    while (!WindowShouldClose()) {
        Wave_Timer -= GetFrameTime();
        Enemy_Timer += GetFrameTime();
        if (IsKeyPressed(KEY_F11)) {
            ToggleBorderlessWindowed();
            //star_count = (star_count == 75) ? 150 : 75;
        }
        if (Wave_Timer <= 0 && Wave_Count<3) {
            Wave_Pause -= GetFrameTime();
            if (Wave_Pause <= 0) {
                Wave_Timer = 30.0f;
                Wave_Pause = 10.0f;
                Wave_Count++;
                Enemy_Speed += 1.0f;
                Enemy_Cooldown -= 0.1f;
            } else {
                Wave_Timer = 0;
            }
        }
        if(Enemy_Timer >= Enemy_Cooldown && Wave_Timer > 0 && Wave_Count<=3) {
    Enemy_Timer = 0.0f;
    Enemy *tmp = realloc(enemies, sizeof(Enemy) * (enemy_count + 1));
    if (tmp != NULL) {
        enemies = tmp;          
        enemy_count += 1;
        enemies[enemy_count-1].enemy_x = rand() % (screenWidth - 10);
        enemies[enemy_count-1].enemy_y = -30.0f;
        enemies[enemy_count-1].enemy_type = 1;
        enemies[enemy_count-1].isAlive = true;
    }
}
        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))  player.x -= speed;
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) player.x += speed;
        if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) player.y -= speed;
        if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) player.y += speed;

        if (player.x < 0) player.x = 0;
        if (player.x > screenWidth - player.width) player.x = screenWidth - player.width;
        if (player.y < 0) player.y = 0;
        if (player.y > screenHeight - player.height) player.y = screenHeight - player.height;
        const char *waveText = TextFormat("Wave %d Coming", Wave_Count + 1);
        int textWidth = MeasureText(waveText, 50);

        BeginDrawing();
        ClearBackground(BLACK);
        Draw_Star();
        DrawPlayerShip(player.x, player.y, GREEN);
        DrawEnemy();
        DrawText(TextFormat("Wave %d: %.0f", Wave_Count, Wave_Timer), 20, 20, 20, WHITE);
        if (Wave_Timer <= 0 && Wave_Count<3 && Wave_Pause > 0) {
            DrawText(TextFormat("Wave %d Coming", Wave_Count+1), (screenWidth - textWidth) / 2.0f, (screenHeight - 50) / 2.0f, 50, WHITE);
            DrawText(TextFormat("%.0f", Wave_Pause), screenWidth/ 2.0f-11, (screenHeight) / 2.0f+40, 30, WHITE);
        }
        EndDrawing();
    }
    free(enemies);
    CloseWindow();
    return 0;
}