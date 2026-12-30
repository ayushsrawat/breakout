#ifndef CONSTANTS_H
#define CONSTANTS_H

#include "raylib.h"

// Logical screen dimensions (16:9)
#define SCREEN_WIDTH        1280
#define SCREEN_HEIGHT       720
#define TARGET_FPS          60
#define MAX_DELTA_TIME      0.05f

// Playfield bounds
#define HUD_HEIGHT          64.0f
#define PLAYFIELD_TOP       64.0f
#define PLAYFIELD_LEFT      40.0f
#define PLAYFIELD_RIGHT     (SCREEN_WIDTH - 40.0f)
#define PLAYFIELD_BOTTOM    ((float)SCREEN_HEIGHT)

// Paddle tuning
#define PADDLE_WIDTH        130.0f
#define PADDLE_HEIGHT       18.0f
#define PADDLE_Y            640.0f
#define PADDLE_SPEED        760.0f
#define PADDLE_CORNER_ROUND 0.55f

// Ball tuning
#define BALL_RADIUS         9.0f
#define BALL_INITIAL_SPEED  460.0f
#define BALL_MAX_SPEED      640.0f
#define BALL_SPEED_STEP     6.0f
#define BALL_MIN_VY_RATIO   0.28f
#define BALL_MAX_ANGLE_DEG  65.0f
#define BALL_TRAIL_LENGTH   12
#define BALL_SUBSTEPS       4

// Brick grid layout
#define BRICK_COLS          10
#define BRICK_ROWS          5
#define BRICK_WIDTH         96.0f
#define BRICK_HEIGHT        26.0f
#define BRICK_GAP_X         12.0f
#define BRICK_GAP_Y         12.0f
#define BRICK_START_Y       122.0f
#define BRICK_TOTAL_WIDTH   (BRICK_COLS * BRICK_WIDTH + (BRICK_COLS - 1) * BRICK_GAP_X)
#define BRICK_START_X       ((SCREEN_WIDTH - BRICK_TOTAL_WIDTH) * 0.5f)
#define BRICK_COUNT         (BRICK_COLS * BRICK_ROWS)
#define BRICK_POINTS        100

// Gameplay rules
#define INITIAL_LIVES       3

// Visual effects
#define MAX_PARTICLES       128
#define MAX_FLOATING_SCORES 16

// Neon Arcade palette
#define COL_BG_DARK         (Color){ 8,   11,  24,  255 } // #080B18
#define COL_BG_SECONDARY    (Color){ 16,  22,  42,  255 } // #10162A
#define COL_TEXT_PRIMARY    (Color){ 242, 245, 255, 255 } // #F2F5FF
#define COL_TEXT_MUTED      (Color){ 137, 147, 173, 255 } // #8993AD
#define COL_CYAN            (Color){ 53,  217, 255, 255 } // #35D9FF
#define COL_BLUE            (Color){ 71,  123, 255, 255 } // #477BFF
#define COL_PURPLE          (Color){ 166, 107, 255, 255 } // #A66BFF
#define COL_PINK            (Color){ 255, 92,  207, 255 } // #FF5CCF
#define COL_ORANGE          (Color){ 255, 173, 85,  255 } // #FFAD55
#define COL_WHITE           (Color){ 255, 255, 255, 255 }

#endif // CONSTANTS_H
