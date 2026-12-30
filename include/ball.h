#ifndef BALL_H
#define BALL_H

#include "raylib.h"
#include "player.h"
#include "constants.h"
#include <stdbool.h>

typedef struct Ball {
    Vector2 position;
    Vector2 velocity;
    float radius;
    float speed;
    bool attached;
    Vector2 trail[BALL_TRAIL_LENGTH];
    int trailCount;
    int trailHead;
} Ball;

void BallInit(Ball *ball, const Player *player);
void BallReset(Ball *ball, const Player *player);
void BallAttachToPaddle(Ball *ball, const Player *player);
void BallLaunch(Ball *ball);
void BallRecordTrail(Ball *ball);
void BallClampVelocity(Ball *ball);
bool BallResolveWallCollisions(Ball *ball, bool *hitWall);
bool BallResolvePaddleCollision(Ball *ball, Player *player);
void BallDraw(const Ball *ball);

#endif // BALL_H
