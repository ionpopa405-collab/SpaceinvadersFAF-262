#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "raylib.h"
#include "game_state.h"
#define star_count 75
#define bullet_count 50
#define hitbox_count 5
#define player_starting_lives 5
#define invinceble_time 1.5f
#define particle_count 600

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
short player_lives = player_starting_lives;
bool game_over = false;
float invinceble_timer = 0.0f;
int score = 0;
int best_score = 0;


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

typedef struct Particle {
    Vector2 pos;
    Vector2 vel;
    float life;      // cat mai traieste (secunde)
    float maxLife;
    float size;
    Color color;
    bool active;
} Particle;
Particle particles[particle_count] = {0};

static float RandFloat(float min, float max) {
    return min + (GetRandomValue(0, 10000) / 10000.0f) * (max - min);
}

void UpdateParticles(float dt) {
    for (int i = 0; i < particle_count; i++) {
        if (!particles[i].active) continue;
        particles[i].pos.x += particles[i].vel.x;
        particles[i].pos.y += particles[i].vel.y;
        particles[i].vel.x *= 0.95f;   // frecare, scanteile incetinesc
        particles[i].vel.y *= 0.95f;
        particles[i].life -= dt;
        if (particles[i].life <= 0) particles[i].active = false;
    }
}

void DrawParticles(void) {
    for (int i = 0; i < particle_count; i++) {
        if (!particles[i].active) continue;
        float alpha = particles[i].life / particles[i].maxLife;
        DrawRectangle((int)particles[i].pos.x, (int)particles[i].pos.y,
                      (int)particles[i].size, (int)particles[i].size,
                      Fade(particles[i].color, alpha));
    }
}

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

void SpawnSparks(float x, float y, int count, Color c1, Color c2) {
    for (int n = 0; n < count; n++) {
        for (int i = 0; i < particle_count; i++) {
            if (!particles[i].active) {
                float angle = RandFloat(0.0f, 2.0f * PI);
                float spd = RandFloat(1.0f, 6.0f);
                particles[i].pos = (Vector2){x, y};
                particles[i].vel = (Vector2){cosf(angle) * spd, sinf(angle) * spd};
                particles[i].maxLife = RandFloat(0.2f, 0.6f);
                particles[i].life = particles[i].maxLife;
                particles[i].size = RandFloat(2.0f, 4.0f);
                particles[i].color = (GetRandomValue(0, 1) == 0) ? c1 : c2;
                particles[i].active = true;
                break;
            }
        }
    }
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

void DamagePlayer(float hitX, float hitY) {
    if (invinceble_timer > 0 || game_over) return;

    player_lives--;
    invinceble_timer = invinceble_time;

    if (player_lives <= 0) {
        player_lives = 0;
        game_over = true;
        if (score > best_score) best_score = score;
        // explozie mare din mijlocul navei
        Rectangle body = playerHitboxes[2];
        SpawnSparks(body.x + body.width / 2, body.y + body.height / 2,
                    80, WHITE, SKYBLUE);
        SpawnSparks(body.x + body.width / 2, body.y + body.height / 2,
                    40, ORANGE, YELLOW);
    } else {
        // scantei mici in punctul loviturii
        SpawnSparks(hitX, hitY, 18, YELLOW, WHITE);
    }
}

void CheckBulletEnemyCollisions() {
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
                score += 10;
                SpawnSparks(enemies[j].enemy_x + 18, enemies[j].enemy_y + 16,
                            20, RED, ORANGE);
                break; // glontul e consumat, nu mai verifica alti inamici
            }
        }
    }
}

void CheckEnemyBulletPlayerCollisions() {
    if (invinceble_timer > 0 || game_over) return;

    for (int i = 0; i < enemy_bullet_count; i++) {
        if (!enemy_bullets[i].isActive) continue;

        Rectangle b = {
            enemy_bullets[i].enemy_bullet_x,
            enemy_bullets[i].enemy_bullet_y,
            4, 12
        };

        for (int h = 0; h < hitbox_count; h++) {
            if (CheckCollisionRecs(b, playerHitboxes[h])) {
                enemy_bullets[i].isActive = false;
                DamagePlayer(b.x + 2, b.y + 12);
                return;
            }
        }
    }
}

void CheckEnemyPlayerCollisions(void) {
    if (invinceble_timer > 0 || game_over) return;

    for (int j = 0; j < enemy_count; j++) {
        if (!enemies[j].isAlive) continue;

        Rectangle enemyRect = { enemies[j].enemy_x, enemies[j].enemy_y, 36, 32 };

        for (int h = 0; h < hitbox_count; h++) {
            if (CheckCollisionRecs(enemyRect, playerHitboxes[h])) {
                enemies[j].isAlive = false;
                SpawnSparks(enemies[j].enemy_x + 18, enemies[j].enemy_y + 16,
                            20, RED, ORANGE);
                DamagePlayer(enemies[j].enemy_x + 18, enemies[j].enemy_y + 16);
                return;
            }
        }
    }
}

void ResetGame(Rectangle *player) {
    Wave_Timer = 30.0f;
    Wave_Count = 1;
    Wave_Pause = 10.0f;
    Enemy_Speed = 2.0f;
    Enemy_Cooldown = 0.3f;
    Enemy_Timer = 0.0f;
    enemy_bullet_cooldown = 0.0f;

    for (int i = 0; i < enemy_count; i++) enemies[i].isAlive = false;
    for (int i = 0; i < enemy_bullet_count; i++) enemy_bullets[i].isActive = false;
    for (int i = 0; i < bullet_count; i++) bullets[i].isActive = false;
    for (int i = 0; i < particle_count; i++) particles[i].active = false;

    player->x = screenWidth / 2.0f - 25;
    player->y = screenHeight - 60.0f;

    player_lives = player_starting_lives;
    invinceble_timer = 0.0f;
    score = 0;
    game_over = false;
}

// Vieti in coltul din dreapta sus: patrate pline = vieti ramase, goale = vieti pierdute
void DrawLives(void) {
    const int size = 18;
    const int gap = 6;
    const int totalWidth = player_starting_lives * size + (player_starting_lives - 1) * gap;
    int startX = screenWidth - 20 - totalWidth;

    const char *label = "Lives";
    DrawText(label, screenWidth - 20 - MeasureText(label, 20), 20, 20, WHITE);

    for (int i = 0; i < player_starting_lives; i++) {
        int x = startX + i * (size + gap);
        if (i < player_lives) {
            DrawRectangle(x, 48, size, size, RED);
        } else {
            DrawRectangleLines(x, 48, size, size, DARKGRAY);
        }
    }
}

void DrawGameOverScreen(void) {
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.7f));

    const char *goText = "GAME OVER";
    DrawText(goText, (screenWidth - MeasureText(goText, 70)) / 2, screenHeight / 2 - 110, 70, RED);

    const char *scText = TextFormat("Score: %d", score);
    DrawText(scText, (screenWidth - MeasureText(scText, 30)) / 2, screenHeight / 2 - 10, 30, WHITE);

    const char *bsText = TextFormat("Best: %d", best_score);
    DrawText(bsText, (screenWidth - MeasureText(bsText, 24)) / 2, screenHeight / 2 + 30, 24, YELLOW);

    // text care palpaie
    if ((int)(GetTime() * 2) % 2 == 0) {
        const char *rsText = "Press R to restart";
        DrawText(rsText, (screenWidth - MeasureText(rsText, 28)) / 2, screenHeight / 2 + 90, 28, LIGHTGRAY);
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

    GameState state = STATE_MENU;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (IsKeyPressed(KEY_F11)) {
            ToggleBorderlessWindowed();
        }

        state = UpdateGameState(state, game_over);

        if (state == STATE_PLAYING && !game_over) {
            Wave_Timer -= dt;
            enemy_bullet_cooldown += dt;
            Enemy_Timer += dt;
            if (invinceble_timer > 0) invinceble_timer -= dt;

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

            if (IsKeyPressed(KEY_SPACE)) {
                FireBullet(player.x, player.y);
            }
            UpdateBullets();
            UpdateEnemies();
            UpdateEnemyBullets();
            CheckBulletEnemyCollisions();
            CheckEnemyBulletPlayerCollisions();
            CheckEnemyPlayerCollisions();
        } else if (game_over && IsKeyPressed(KEY_R)) {
            ResetGame(&player);
        }

        // particulele merg mereu, ca explozia sa se vada si pe ecranul de Game Over
        if (state != STATE_PAUSED) UpdateParticles(dt);

        const char *waveText = TextFormat("Wave %d Coming", Wave_Count + 1);
        int textWidth = MeasureText(waveText, 50);

        BeginDrawing();
        ClearBackground(BLACK);
        Draw_Star();

        // nava palpaie cat timp e imuna; dispare la game over
        bool showShip = !game_over &&
                        (invinceble_timer <= 0 || ((int)(invinceble_timer * 10) % 2 == 0));
        if (showShip) DrawPlayerShip(player.x, player.y, WHITE);
        // DrawPlayerHitboxes();

        DrawBullets();
        DrawEnemyBullets();
        DrawEnemy(RED);
        DrawParticles();

        DrawText(TextFormat("Wave %d: %.0f", Wave_Count, Wave_Timer), 20, 20, 20, WHITE);
        DrawText(TextFormat("Score: %d", score), 20, 50, 20, YELLOW);
        DrawLives();

        if (!game_over && Wave_Timer <= 0 && Wave_Count<3 && Wave_Pause > 0) {
            DrawText(waveText, (screenWidth - textWidth) / 2, (screenHeight - 50) / 2, 50, WHITE);
            DrawText(TextFormat("%.0f", Wave_Pause), screenWidth / 2 - 11, screenHeight / 2 + 40, 30, WHITE);
        }

        if (game_over) DrawGameOverScreen();
        if (state == STATE_MENU) DrawMenuScreen(screenWidth, screenHeight);
        if (state == STATE_PAUSED) DrawPauseScreen(screenWidth, screenHeight);
        EndDrawing();
    }
    free(enemies);
    free(enemy_bullets);
    UnloadTexture(spaceship);
    CloseWindow();
    return 0;
}
