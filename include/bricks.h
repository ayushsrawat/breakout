#ifndef BRICKS_H
#define BRICKS_H

#include "raylib.h"
#include "constants.h"
#include "ball.h"
#include <stdbool.h>

typedef struct Brick {
    Rectangle rect;
    Color color;
    int points;
    bool active;
    float spawnTimer;
} Brick;

typedef struct BrickGrid {
    Brick items[BRICK_COUNT];
    int remaining;
} BrickGrid;

typedef struct BrickHitResult {
    bool hit;
    int points;
    Color color;
    Vector2 position;
} BrickHitResult;

void BricksInit(BrickGrid *grid);
void BricksUpdate(BrickGrid *grid, float dt);
BrickHitResult BricksResolveBallCollision(BrickGrid *grid, Ball *ball);
void BricksDraw(const BrickGrid *grid, float time);

#endif // BRICKS_H
