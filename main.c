#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "raylib.h"
#define star_count 75
#define bullet_count 50
#define hitbox_count 5

const int screenWidth = 800;
const int screenHeight = 600;
float starposx[star_count];
float starposy[star_count];
float Wave_Timer=30.0f;
short Wave_Count=1;
float Wave_Pause=10.0f;
float Enemy_Speed=2.0f;
float Enemy_Cooldown=0.3f;
float Enemy_Timer=0.0f;
float Enemy_Bullet_Speed=7.0f;
int enemy_count = 0;
short enemy_bullet_chance;
float enemy_bullet_cooldown = 0.0f;

typedef struct Enemy{
    float enemy_x;
    float enemy_y;
    short enemy_type;
    float bullet_x;
    float bullet_y;
    bool bulletisActive;
    bool isAlive;
} Enemy;
Enemy *enemies;

Texture2D spaceship;
void DrawPlayerShip(float x, float y, Color color) {
    Rectangle source = {
        0, 0,
        spaceship.width,
        spaceship.height
    };
    Rectangle destination = {
        x - 2, y,
        54, 45
    };
    DrawTexturePro(spaceship, source, destination,
                   (Vector2){0, 0}, 0.0f, color);
}
Rectangle playerHitboxes[hitbox_count];
void UpdatePlayerHitboxes(float x, float y) {
    x -= 2;
    playerHitboxes[0] = (Rectangle){
        x + 21.6f, y, 10.8f, 37
    };
    playerHitboxes[1] = (Rectangle){
        x + 12.96f, y + 8, 28.08f, 8
    };
    playerHitboxes[2] = (Rectangle){
        x + 5.4f, y + 16, 43.2f, 14
    };
    playerHitboxes[3] = (Rectangle){
        x, y + 25, 10.8f, 20
    };
    playerHitboxes[4] = (Rectangle){
        x + 43.2f, y + 25, 10.8f, 20
    };
}
void DrawPlayerHitboxes(void) {
    for (int i = 0; i < hitbox_count; i++) {
        DrawRectangleLinesEx(playerHitboxes[i], 1, RED);
    }
}

void DrawEnemy(Color color) {
    for (int i=0; i<enemy_count; i++) {
        if(enemies[i].enemy_type==1 && enemies[i].isAlive==true) {
            enemies[i].enemy_y += Enemy_Speed;
            if(enemies[i].enemy_y>screenHeight) {
                enemies[i].isAlive=false;
            }
            DrawRectangle((int)enemies[i].enemy_x + 8,  (int)enemies[i].enemy_y,      20, 4, color); // top of head
            DrawRectangle((int)enemies[i].enemy_x + 4,  (int)enemies[i].enemy_y + 4,  28, 4, color);
            DrawRectangle((int)enemies[i].enemy_x,      (int)enemies[i].enemy_y + 8,  36, 4, color); // widest row
            DrawRectangle((int)enemies[i].enemy_x,      (int)enemies[i].enemy_y + 12, 12, 4, color); // left of the eye gap
            DrawRectangle((int)enemies[i].enemy_x + 24, (int)enemies[i].enemy_y + 12, 12, 4, color); // right of the eye gap
            DrawRectangle((int)enemies[i].enemy_x,      (int)enemies[i].enemy_y + 16, 36, 4, color); // lower body
            DrawRectangle((int)enemies[i].enemy_x + 4,  (int)enemies[i].enemy_y + 20, 4, 8, color);  // tentacles
            DrawRectangle((int)enemies[i].enemy_x + 12, (int)enemies[i].enemy_y + 20, 4, 8, color);
            DrawRectangle((int)enemies[i].enemy_x + 20, (int)enemies[i].enemy_y + 20, 4, 8, color);
            DrawRectangle((int)enemies[i].enemy_x + 28, (int)enemies[i].enemy_y + 20, 4, 8, color);
            DrawRectangle((int)enemies[i].enemy_x + 8,  (int)enemies[i].enemy_y + 28, 4, 4, color);  // feet
            DrawRectangle((int)enemies[i].enemy_x + 24, (int)enemies[i].enemy_y + 28, 4, 4, color);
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

typedef struct Bullet {
    float bullet_x;
    float bullet_y;
    bool isActive;
} Bullet;

Bullet bullets[bullet_count] = {0};

float Bullet_Speed = 8.0f;

void FireBullet(float x, float y) {
    for (int i = 0; i < bullet_count; i++) {
        if (bullets[i].isActive == false) {
            bullets[i].bullet_x = x + 23;
            bullets[i].bullet_y = y - 12;
            bullets[i].isActive = true;
            break;
        }
    }
}

void UpdateBullets() {
    for (int i = 0; i < bullet_count; i++) {
        if (bullets[i].isActive == true) {
            bullets[i].bullet_y -= Bullet_Speed;

            if (bullets[i].bullet_y + 12 <= 0) {
                bullets[i].isActive = false;
            }
        }
    }
}

void DrawBullets() {
    for (int i = 0; i < bullet_count; i++) {
        if (bullets[i].isActive == true) {
            DrawRectangle((int)bullets[i].bullet_x,
                          (int)bullets[i].bullet_y,
                          4, 12, YELLOW);
        }
    }
}

void DrawEnemyBullets() {
    for (int i = 0; i < enemy_count; i++) {
        if (enemies[i].bulletisActive == true) {
            enemies[i].bullet_y += Enemy_Bullet_Speed;
            if (enemies[i].bullet_y > screenHeight) {
                enemies[i].bulletisActive = false;
            }
            DrawRectangle((int)enemies[i].bullet_x,
                          (int)enemies[i].bullet_y, 4, 12, BLUE);
        }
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
    spaceship = LoadTexture("../assets/spaceship.png");
    SetTextureFilter(spaceship, TEXTURE_FILTER_POINT);
    SetTargetFPS(60);

    Rectangle player = {
        screenWidth / 2.0f - 25,
        screenHeight - 60.0f,
        54, 45
    };
    float speed = 5.0f;

    while (!WindowShouldClose()) {
        Wave_Timer -= GetFrameTime();
        enemy_bullet_cooldown += GetFrameTime();
        Enemy_Timer += GetFrameTime();
        if (IsKeyPressed(KEY_F11)) {
            ToggleBorderlessWindowed();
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
        if (Enemy_Timer >= Enemy_Cooldown && Wave_Timer > 0 && Wave_Count<=3) {
            Enemy_Timer = 0.0f;
            Enemy *tmp = realloc(enemies, sizeof(Enemy) * (enemy_count + 1));
            if (tmp != NULL) {
                enemies = tmp;
                enemy_count += 1;
                enemies[enemy_count-1].enemy_x = rand() % (screenWidth - 10);
                enemies[enemy_count-1].enemy_y = -30.0f;
                enemies[enemy_count-1].enemy_type = 1;
                enemies[enemy_count-1].isAlive = true;
                enemies[enemy_count-1].bulletisActive = false;
            }
        }
        if (enemy_bullet_cooldown >= 0.5f) {
            enemy_bullet_cooldown = 0.0f;
            for (int i = 0; i < enemy_count; i++) {
                if (enemies[i].isAlive && !enemies[i].bulletisActive) {
                    enemy_bullet_chance = rand() % 100;
                    if (enemy_bullet_chance*Wave_Count > 80) {
                        enemies[i].bullet_x = enemies[i].enemy_x + 16; // Center of the enemy
                        enemies[i].bullet_y = enemies[i].enemy_y + 30; // Just below the enemy
                        enemies[i].bulletisActive = true;
                    }
                }
            }
        }
        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))  player.x -= speed;
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) player.x += speed;
        if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) player.y -= speed;
        if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) player.y += speed;
        UpdatePlayerHitboxes(player.x, player.y);
        if (player.x < 2)
            player.x = 2;
        if (player.x > screenWidth - 52)
            player.x = screenWidth - 52;
        if (player.y < 0)
            player.y = 0;
        if (player.y > screenHeight - player.height)
            player.y = screenHeight - player.height;

        // Update hitboxes after clamping so they match the drawn ship
        UpdatePlayerHitboxes(player.x, player.y);

        const char *waveText = TextFormat("Wave %d Coming", Wave_Count + 1);
        int textWidth = MeasureText(waveText, 50);
        if (IsKeyPressed(KEY_SPACE)) {
            FireBullet(player.x, player.y);
        }
        UpdateBullets();
        BeginDrawing();
        ClearBackground(BLACK);
        Draw_Star();
        DrawPlayerShip(player.x, player.y, WHITE);
        // DrawPlayerHitboxes();
        DrawBullets();
        DrawEnemyBullets();
        DrawEnemy(RED);
        DrawText(TextFormat("Wave %d: %.0f", Wave_Count, Wave_Timer), 20, 20, 20, WHITE);
        if (Wave_Timer <= 0 && Wave_Count<3 && Wave_Pause > 0) {
            DrawText(TextFormat("Wave %d Coming", Wave_Count+1), (screenWidth - textWidth) / 2.0f, (screenHeight - 50) / 2.0f, 50, WHITE);
            DrawText(TextFormat("%.0f", Wave_Pause), screenWidth/ 2.0f-11, (screenHeight) / 2.0f+40, 30, WHITE);
        }
        EndDrawing();
    }
    free(enemies);
    UnloadTexture(spaceship);
    CloseWindow();
    return 0;
}
