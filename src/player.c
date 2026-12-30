#include "player.h"
#include "constants.h"
#include <math.h>

static float ClampPaddleX(float x, float width)
{
    float minX = PLAYFIELD_LEFT;
    float maxX = PLAYFIELD_RIGHT - width;
    if (x < minX) return minX;
    if (x > maxX) return maxX;
    return x;
}

void PlayerInit(Player *player)
{
    player->rect = (Rectangle){
        .x = (SCREEN_WIDTH - PADDLE_WIDTH) * 0.5f,
        .y = PADDLE_Y,
        .width = PADDLE_WIDTH,
        .height = PADDLE_HEIGHT
    };
    player->speed = PADDLE_SPEED;
    player->lastMouseX = (float)GetMouseX();
    player->mouseActive = false;
    player->hitFlash = 0.0f;
}

void PlayerReset(Player *player)
{
    player->rect.x = (SCREEN_WIDTH - player->rect.width) * 0.5f;
    player->rect.y = PADDLE_Y;
    player->lastMouseX = (float)GetMouseX();
    player->mouseActive = false;
    player->hitFlash = 0.0f;
}

void PlayerUpdate(Player *player, float dt)
{
    float moveDir = 0.0f;
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        moveDir -= 1.0f;
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        moveDir += 1.0f;
    }

    float mouseX = (float)GetMouseX();
    if (fabsf(mouseX - player->lastMouseX) > 1.5f) {
        player->mouseActive = true;
        player->lastMouseX = mouseX;
    }

    if (moveDir != 0.0f) {
        // Keyboard input takes immediate priority over mouse tracking.
        player->mouseActive = false;
        player->rect.x += moveDir * player->speed * dt;
    } else if (player->mouseActive) {
        float targetX = mouseX - player->rect.width * 0.5f;
        player->rect.x = targetX;
    }

    player->rect.x = ClampPaddleX(player->rect.x, player->rect.width);

    if (player->hitFlash > 0.0f) {
        player->hitFlash -= dt * 4.5f;
        if (player->hitFlash < 0.0f) {
            player->hitFlash = 0.0f;
        }
    }
}

void PlayerDraw(const Player *player)
{
    Rectangle r = player->rect;

    // Layered translucent glow behind paddle.
    Rectangle outerGlow = { r.x - 10.0f, r.y - 8.0f, r.width + 20.0f, r.height + 16.0f };
    Rectangle innerGlow = { r.x - 4.0f,  r.y - 4.0f, r.width + 8.0f,  r.height + 8.0f };
    unsigned char glowAlpha = (unsigned char)(38 + (int)(player->hitFlash * 55.0f));
    DrawRectangleRounded(outerGlow, 0.8f, 8, (Color){ COL_CYAN.r, COL_CYAN.g, COL_CYAN.b, glowAlpha });
    DrawRectangleRounded(innerGlow, 0.7f, 8, (Color){ COL_BLUE.r, COL_BLUE.g, COL_BLUE.b, (unsigned char)(glowAlpha + 35) });

    // Base cyan-to-blue horizontal split gradient inside the rounded paddle.
    DrawRectangleRounded(r, PADDLE_CORNER_ROUND, 8, COL_BLUE);
    Rectangle leftHalf = { r.x, r.y, r.width * 0.58f, r.height };
    DrawRectangleRounded(leftHalf, PADDLE_CORNER_ROUND, 8, COL_CYAN);

    // Subtle bright top highlight bar for depth.
    Rectangle highlight = { r.x + 8.0f, r.y + 2.0f, r.width - 16.0f, 4.0f };
    unsigned char hiAlpha = (unsigned char)(175 + (int)(player->hitFlash * 80.0f));
    DrawRectangleRounded(highlight, 1.0f, 6, (Color){ 242, 248, 255, hiAlpha });

    // Crisp rim outline.
    Color borderCol = player->hitFlash > 0.0f ? COL_WHITE : (Color){ 195, 242, 255, 220 };
    DrawRectangleRoundedLinesEx(r, PADDLE_CORNER_ROUND, 8, 1.5f, borderCol);
}
