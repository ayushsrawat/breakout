#include "ball.h"
#include <math.h>
#include <stddef.h>

static void ResetTrail(Ball *ball)
{
    ball->trailCount = 0;
    ball->trailHead = 0;
    for (int i = 0; i < BALL_TRAIL_LENGTH; i++) {
        ball->trail[i] = ball->position;
    }
}

void BallInit(Ball *ball, const Player *player)
{
    ball->radius = BALL_RADIUS;
    ball->speed = BALL_INITIAL_SPEED;
    ball->attached = true;
    ball->velocity = (Vector2){ 0.0f, 0.0f };
    BallAttachToPaddle(ball, player);
    ResetTrail(ball);
}

void BallReset(Ball *ball, const Player *player)
{
    ball->speed = BALL_INITIAL_SPEED;
    ball->attached = true;
    ball->velocity = (Vector2){ 0.0f, 0.0f };
    BallAttachToPaddle(ball, player);
    ResetTrail(ball);
}

void BallAttachToPaddle(Ball *ball, const Player *player)
{
    ball->position.x = player->rect.x + player->rect.width * 0.5f;
    ball->position.y = player->rect.y - ball->radius - 2.0f;
}

void BallLaunch(Ball *ball)
{
    if (!ball->attached) return;

    // Slight deterministic-random horizontal tilt so the opening shot feels lively.
    int sign = (GetRandomValue(0, 1) == 0) ? -1 : 1;
    float angleDeg = (float)GetRandomValue(16, 26) * (float)sign;
    float angleRad = angleDeg * (PI / 180.0f);

    ball->velocity.x = sinf(angleRad) * ball->speed;
    ball->velocity.y = -cosf(angleRad) * ball->speed;
    ball->attached = false;
    ResetTrail(ball);
}

void BallRecordTrail(Ball *ball)
{
    ball->trail[ball->trailHead] = ball->position;
    ball->trailHead = (ball->trailHead + 1) % BALL_TRAIL_LENGTH;
    if (ball->trailCount < BALL_TRAIL_LENGTH) {
        ball->trailCount++;
    }
}

void BallClampVelocity(Ball *ball)
{
    float mag = sqrtf(ball->velocity.x * ball->velocity.x + ball->velocity.y * ball->velocity.y);
    if (mag < 0.001f) return;

    float nx = ball->velocity.x / mag;
    float ny = ball->velocity.y / mag;

    // Avoid near-horizontal infinite loops between the side walls.
    if (fabsf(ny) < BALL_MIN_VY_RATIO) {
        float signY = (ny < 0.0f) ? -1.0f : 1.0f;
        float signX = (nx < 0.0f) ? -1.0f : 1.0f;
        ny = signY * BALL_MIN_VY_RATIO;
        nx = signX * sqrtf(1.0f - ny * ny);
    }

    // Avoid completely vertical dead-bounces where steering disappears.
    if (fabsf(nx) < 0.08f) {
        float signX = (nx < 0.0f) ? -1.0f : 1.0f;
        float signY = (ny < 0.0f) ? -1.0f : 1.0f;
        nx = signX * 0.08f;
        ny = signY * sqrtf(1.0f - nx * nx);
    }

    ball->velocity.x = nx * ball->speed;
    ball->velocity.y = ny * ball->speed;
}

bool BallResolveWallCollisions(Ball *ball, bool *hitWall)
{
    bool bounced = false;

    if (ball->position.x - ball->radius <= PLAYFIELD_LEFT) {
        ball->position.x = PLAYFIELD_LEFT + ball->radius;
        if (ball->velocity.x < 0.0f) {
            ball->velocity.x = -ball->velocity.x;
        }
        bounced = true;
    } else if (ball->position.x + ball->radius >= PLAYFIELD_RIGHT) {
        ball->position.x = PLAYFIELD_RIGHT - ball->radius;
        if (ball->velocity.x > 0.0f) {
            ball->velocity.x = -ball->velocity.x;
        }
        bounced = true;
    }

    if (ball->position.y - ball->radius <= PLAYFIELD_TOP) {
        ball->position.y = PLAYFIELD_TOP + ball->radius;
        if (ball->velocity.y < 0.0f) {
            ball->velocity.y = -ball->velocity.y;
        }
        bounced = true;
    }

    if (hitWall != NULL && bounced) {
        *hitWall = true;
    }

    // Bottom edge is the loss boundary (never bounces).
    return (ball->position.y - ball->radius > PLAYFIELD_BOTTOM);
}

bool BallResolvePaddleCollision(Ball *ball, Player *player)
{
    if (ball->velocity.y <= 0.0f) return false;
    if (!CheckCollisionCircleRec(ball->position, ball->radius, player->rect)) return false;

    // Push ball cleanly above the paddle to prevent sticking or double bounces.
    ball->position.y = player->rect.y - ball->radius - 0.5f;

    float paddleCenterX = player->rect.x + player->rect.width * 0.5f;
    float halfWidth = player->rect.width * 0.5f;
    float offset = (ball->position.x - paddleCenterX) / halfWidth;
    if (offset < -1.0f) offset = -1.0f;
    if (offset > 1.0f)  offset = 1.0f;

    float bounceAngleRad = offset * (BALL_MAX_ANGLE_DEG * (PI / 180.0f));
    ball->velocity.x = sinf(bounceAngleRad) * ball->speed;
    ball->velocity.y = -cosf(bounceAngleRad) * ball->speed;
    BallClampVelocity(ball);

    player->hitFlash = 1.0f;
    return true;
}

void BallDraw(const Ball *ball)
{
    // Short fading neon trail (drawn oldest -> newest).
    if (!ball->attached && ball->trailCount > 1) {
        for (int i = 0; i < ball->trailCount; i++) {
            int idx = (ball->trailHead - ball->trailCount + i + BALL_TRAIL_LENGTH) % BALL_TRAIL_LENGTH;
            float t = (float)(i + 1) / (float)ball->trailCount;
            float r = ball->radius * (0.28f + 0.62f * t);
            unsigned char alpha = (unsigned char)(t * t * 95.0f);
            DrawCircleV(ball->trail[idx], r, (Color){ COL_CYAN.r, COL_CYAN.g, COL_CYAN.b, alpha });
        }
    }

    // Layered translucent glow.
    DrawCircleV(ball->position, ball->radius * 2.35f, (Color){ COL_CYAN.r, COL_CYAN.g, COL_CYAN.b, 32 });
    DrawCircleV(ball->position, ball->radius * 1.55f, (Color){ COL_CYAN.r, COL_CYAN.g, COL_CYAN.b, 78 });

    // Bright white core with a subtle specular dot.
    DrawCircleV(ball->position, ball->radius, COL_TEXT_PRIMARY);
    DrawCircleV(
        (Vector2){ ball->position.x - ball->radius * 0.28f, ball->position.y - ball->radius * 0.28f },
        ball->radius * 0.34f,
        COL_WHITE
    );
}
