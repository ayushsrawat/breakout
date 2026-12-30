#include "bricks.h"
#include <math.h>

static Color RowColor(int row)
{
    static const Color palette[BRICK_ROWS] = {
        { 255, 92,  207, 255 }, // Pink
        { 166, 107, 255, 255 }, // Purple
        { 71,  123, 255, 255 }, // Blue
        { 53,  217, 255, 255 }, // Cyan
        { 255, 173, 85,  255 }  // Orange
    };
    return palette[row % BRICK_ROWS];
}

void BricksInit(BrickGrid *grid)
{
    grid->remaining = BRICK_COUNT;

    int index = 0;
    for (int row = 0; row < BRICK_ROWS; row++) {
        Color color = RowColor(row);
        for (int col = 0; col < BRICK_COLS; col++) {
            Brick *b = &grid->items[index++];
            b->rect = (Rectangle){
                .x = BRICK_START_X + (float)col * (BRICK_WIDTH + BRICK_GAP_X),
                .y = BRICK_START_Y + (float)row * (BRICK_HEIGHT + BRICK_GAP_Y),
                .width = BRICK_WIDTH,
                .height = BRICK_HEIGHT
            };
            b->color = color;
            b->points = BRICK_POINTS;
            b->active = true;
            // Staggered subtle entrance animation.
            b->spawnTimer = 0.0f - (float)(row * 0.045f + col * 0.015f);
        }
    }
}

void BricksUpdate(BrickGrid *grid, float dt)
{
    for (int i = 0; i < BRICK_COUNT; i++) {
        if (grid->items[i].active && grid->items[i].spawnTimer < 1.0f) {
            grid->items[i].spawnTimer += dt * 4.0f;
            if (grid->items[i].spawnTimer > 1.0f) {
                grid->items[i].spawnTimer = 1.0f;
            }
        }
    }
}

BrickHitResult BricksResolveBallCollision(BrickGrid *grid, Ball *ball)
{
    BrickHitResult result = { 0 };

    for (int i = 0; i < BRICK_COUNT; i++) {
        Brick *brick = &grid->items[i];
        if (!brick->active) continue;

        if (!CheckCollisionCircleRec(ball->position, ball->radius, brick->rect)) {
            continue;
        }

        // Find the closest point on the brick rectangle to determine impact normal.
        float closestX = fmaxf(brick->rect.x, fminf(ball->position.x, brick->rect.x + brick->rect.width));
        float closestY = fmaxf(brick->rect.y, fminf(ball->position.y, brick->rect.y + brick->rect.height));
        float dx = ball->position.x - closestX;
        float dy = ball->position.y - closestY;

        float overlapLeft   = (ball->position.x + ball->radius) - brick->rect.x;
        float overlapRight  = (brick->rect.x + brick->rect.width) - (ball->position.x - ball->radius);
        float overlapTop    = (ball->position.y + ball->radius) - brick->rect.y;
        float overlapBottom = (brick->rect.y + brick->rect.height) - (ball->position.y - ball->radius);

        float minOverlapX = (overlapLeft < overlapRight) ? overlapLeft : overlapRight;
        float minOverlapY = (overlapTop < overlapBottom) ? overlapTop : overlapBottom;

        if (fabsf(dx) > 0.001f && fabsf(dy) > 0.001f) {
            // Corner contact: pick the smaller penetration axis to resolve cleanly.
            if (minOverlapX < minOverlapY) {
                ball->velocity.x = -ball->velocity.x;
                ball->position.x += (overlapLeft < overlapRight) ? -minOverlapX : minOverlapX;
            } else {
                ball->velocity.y = -ball->velocity.y;
                ball->position.y += (overlapTop < overlapBottom) ? -minOverlapY : minOverlapY;
            }
        } else if (minOverlapX < minOverlapY) {
            ball->velocity.x = -ball->velocity.x;
            ball->position.x += (overlapLeft < overlapRight) ? -minOverlapX : minOverlapX;
        } else {
            ball->velocity.y = -ball->velocity.y;
            ball->position.y += (overlapTop < overlapBottom) ? -minOverlapY : minOverlapY;
        }

        // Gradually increase ball speed up to the configured cap.
        if (ball->speed < BALL_MAX_SPEED) {
            ball->speed += BALL_SPEED_STEP;
            if (ball->speed > BALL_MAX_SPEED) {
                ball->speed = BALL_MAX_SPEED;
            }
        }
        BallClampVelocity(ball);

        brick->active = false;
        grid->remaining--;

        result.hit = true;
        result.points = brick->points;
        result.color = brick->color;
        result.position = (Vector2){
            brick->rect.x + brick->rect.width * 0.5f,
            brick->rect.y + brick->rect.height * 0.5f
        };
        break;
    }

    return result;
}

void BricksDraw(const BrickGrid *grid, float time)
{
    for (int i = 0; i < BRICK_COUNT; i++) {
        const Brick *brick = &grid->items[i];
        if (!brick->active) continue;

        float scale = brick->spawnTimer;
        if (scale <= 0.0f) continue;

        Rectangle r = brick->rect;
        if (scale < 1.0f) {
            // Ease-out pop-in on round start.
            float eased = 1.0f - (1.0f - scale) * (1.0f - scale);
            float cx = r.x + r.width * 0.5f;
            float cy = r.y + r.height * 0.5f;
            r.width *= eased;
            r.height *= eased;
            r.x = cx - r.width * 0.5f;
            r.y = cy - r.height * 0.5f;
        }

        Color c = brick->color;

        // Restrained outer neon glow.
        float pulse = 0.85f + 0.15f * sinf(time * 2.2f + (float)i * 0.31f);
        unsigned char glowAlpha = (unsigned char)(30.0f * pulse);
        Rectangle glowRect = { r.x - 4.0f, r.y - 4.0f, r.width + 8.0f, r.height + 8.0f };
        DrawRectangleRounded(glowRect, 0.38f, 6, (Color){ c.r, c.g, c.b, glowAlpha });

        // Dark tinted neon fill.
        Color fillColor = {
            (unsigned char)(c.r * 0.28f + 10),
            (unsigned char)(c.g * 0.28f + 14),
            (unsigned char)(c.b * 0.28f + 26),
            235
        };
        DrawRectangleRounded(r, 0.28f, 6, fillColor);

        // Top gloss stripe.
        Rectangle sheen = { r.x + 6.0f, r.y + 3.0f, r.width - 12.0f, r.height * 0.28f };
        DrawRectangleRounded(sheen, 0.6f, 4, (Color){ c.r, c.g, c.b, 85 });

        // Bright thin neon border.
        Color border = {
            (unsigned char)((int)c.r + ((255 - (int)c.r) / 3)),
            (unsigned char)((int)c.g + ((255 - (int)c.g) / 3)),
            (unsigned char)((int)c.b + ((255 - (int)c.b) / 3)),
            235
        };
        DrawRectangleRoundedLinesEx(r, 0.28f, 6, 1.8f, border);
    }
}
