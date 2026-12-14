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
float enemy_bullet_cooldown = 0.0f;
int enemy_bullet_count = 0;

typedef struct Enemy{
    float enemy_x;
    float enemy_y;
    short enemy_type;
    bool isAlive;
} Enemy;
Enemy *enemies = NULL;
typedef struct EnemyBullet {
    float enemy_bullet_x;
    float enemy_bullet_y;
    bool isActive;
} EnemyBullet;
EnemyBullet *enemy_bullets = NULL;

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


void SpawnEnemy(void) {
    int slot = -1;
    for (int i = 0; i < enemy_count; i++) {
        if (!enemies[i].isAlive) {
            slot = i;
            break;
        }
    }
    if (slot == -1) {
        Enemy *tmp = realloc(enemies, sizeof(Enemy) * (enemy_count + 1));
        if (tmp == NULL) return;
        enemies = tmp;
        slot = enemy_count++;
    }
    enemies[slot].enemy_x = rand() % (screenWidth - 36); // enemy is 36 px wide
    enemies[slot].enemy_y = -30.0f;
    enemies[slot].enemy_type = 1;
    enemies[slot].isAlive = true;
}

void UpdateEnemies(void) {
    for (int i = 0; i < enemy_count; i++) {
        if (enemies[i].isAlive) {
            enemies[i].enemy_y += Enemy_Speed;
            if (enemies[i].enemy_y > screenHeight) {
                enemies[i].isAlive = false;
            }
        }
    }
}

void DrawEnemy(Color color) {
    for (int i=0; i<enemy_count; i++) {
        if(enemies[i].enemy_type==1 && enemies[i].isAlive==true) {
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
void FireEnemyBullet(float x, float y) {
    int slot = -1;
    for (int i = 0; i < enemy_bullet_count; i++) {
        if (!enemy_bullets[i].isActive) {
            slot = i;
            break;
        }
    }
    if (slot == -1) {
        EnemyBullet *tmp = realloc(enemy_bullets, sizeof(EnemyBullet) * (enemy_bullet_count + 1));
        if (tmp == NULL) return;
        enemy_bullets = tmp;
        slot = enemy_bullet_count++;
    }
    enemy_bullets[slot].enemy_bullet_x = x;
    enemy_bullets[slot].enemy_bullet_y = y;
    enemy_bullets[slot].isActive = true;
}

void UpdateEnemyBullets() {
    for (int i = 0; i < enemy_bullet_count; i++) {
        if (enemy_bullets[i].isActive == true) {
            enemy_bullets[i].enemy_bullet_y += Enemy_Bullet_Speed;
            if (enemy_bullets[i].enemy_bullet_y > screenHeight) {
                enemy_bullets[i].isActive = false;
            }
        }
    }
}

void DrawEnemyBullets() {
    for (int i = 0; i < enemy_bullet_count; i++) {
        if (enemy_bullets[i].isActive == true) {
            DrawRectangle((int)enemy_bullets[i].enemy_bullet_x,
                          (int)enemy_bullets[i].enemy_bullet_y, 4, 12, BLUE);
        }
    }
}

void CheckBulletEnemyCollisions(void) {
    for (int i = 0; i < bullet_count; i++) {
        if (!bullets[i].isActive) continue;

        Rectangle bulletRect = {
            bullets[i].bullet_x,
            bullets[i].bullet_y,
            4, 12
        };

        for (int j = 0; j < enemy_count; j++) {
            if (!enemies[j].isAlive) continue;

            Rectangle enemyRect = {
                enemies[j].enemy_x,
                enemies[j].enemy_y,
                36, 32
            };

            if (CheckCollisionRecs(bulletRect, enemyRect)) {
                bullets[i].isActive = false;
                enemies[j].isAlive = false;
                break; // glontul e consumat, nu mai verifica alti inamici
            }
        }
    }
}

int main(void) {
    srand(time(NULL));
    for (int i = 0; i < star_count; i++) {
        starposx[i] = rand() % screenWidth;
        starposy[i] = rand() % screenHeight;
    }
    InitWindow(screenWidth, screenHeight, "Space Invaders");
    spaceship = LoadTexture("assets/spaceship.png");
    if (spaceship.id == 0) {
        CloseWindow();
        return 1;
    }
    SetTextureFilter(spaceship, TEXTURE_FILTER_POINT);
    SetTargetFPS(60);

    Rectangle player = {
        screenWidth / 2.0f - 25,
        screenHeight - 60.0f,
        54, 45
    };
    float speed = 5.0f;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        Wave_Timer -= dt;
        enemy_bullet_cooldown += dt;
        Enemy_Timer += dt;
        if (IsKeyPressed(KEY_F11)) {
            ToggleBorderlessWindowed();
        }
        if (Wave_Timer <= 0 && Wave_Count<3) {
            Wave_Pause -= dt;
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
            SpawnEnemy();
        }
        if (enemy_bullet_cooldown >= 0.5f) {
            enemy_bullet_cooldown = 0.0f;
            for (int i = 0; i < enemy_count; i++) {
                if (enemies[i].isAlive == true && enemies[i].enemy_y > 0) {
                    int chance = rand() % 101;
                    if (chance * Wave_Count > 80) {
                        FireEnemyBullet(enemies[i].enemy_x + 16,  // center of the enemy
                                        enemies[i].enemy_y + 30); // just below the enemy
                    }
                }
            }
        }
        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))  player.x -= speed;
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) player.x += speed;
        if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) player.y -= speed;
        if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) player.y += speed;
        if (player.x < 2)
            player.x = 2;
        if (player.x > screenWidth - 52)
            player.x = screenWidth - 52;
        if (player.y < 0)
            player.y = 0;
        if (player.y > screenHeight - player.height)
            player.y = screenHeight - player.height;

        UpdatePlayerHitboxes(player.x, player.y);

        const char *waveText = TextFormat("Wave %d Coming", Wave_Count + 1);
        int textWidth = MeasureText(waveText, 50);
        if (IsKeyPressed(KEY_SPACE)) {
            FireBullet(player.x, player.y);
        }
        UpdateBullets();
        UpdateEnemies();
        UpdateEnemyBullets();
        CheckBulletEnemyCollisions();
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
            DrawText(waveText, (screenWidth - textWidth) / 2, (screenHeight - 50) / 2, 50, WHITE);
            DrawText(TextFormat("%.0f", Wave_Pause), screenWidth / 2 - 11, screenHeight / 2 + 40, 30, WHITE);
        }
        EndDrawing();
    }
    free(enemies);
    free(enemy_bullets);
    UnloadTexture(spaceship);
    CloseWindow();
    return 0;
}