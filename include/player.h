#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include <stdbool.h>

typedef struct Player {
    Rectangle rect;
    float speed;
    float lastMouseX;
    bool mouseActive;
    float hitFlash;
} Player;

void PlayerInit(Player *player);
void PlayerReset(Player *player);
void PlayerUpdate(Player *player, float dt);
void PlayerDraw(const Player *player);

#endif // PLAYER_H
