#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "player.h"
#include "ball.h"
#include "bricks.h"
#include "constants.h"
#include <stdbool.h>

typedef enum GameState {
    GAME_TITLE = 0,
    GAME_PLAYING,
    GAME_PAUSED,
    GAME_LIFE_LOST,
    GAME_WON,
    GAME_OVER
} GameState;

typedef struct Particle {
    Vector2 position;
    Vector2 velocity;
    float life;
    float maxLife;
    float size;
    Color color;
    bool active;
} Particle;

typedef struct FloatingScore {
    Vector2 position;
    float life;
    float maxLife;
    int value;
    Color color;
    bool active;
} FloatingScore;

typedef struct GameAudio {
    bool initialized;
    Sound paddleHit;
    Sound brickHit;
    Sound wallHit;
    Sound lifeLost;
    Sound win;
    Sound uiConfirm;
} GameAudio;

typedef struct Game {
    GameState state;
    GameState previousState;
    Player player;
    Ball ball;
    BrickGrid bricks;
    Particle particles[MAX_PARTICLES];
    FloatingScore floatingScores[MAX_FLOATING_SCORES];
    GameAudio audio;
    int score;
    int highScore;
    int lives;
    float elapsedTime;
    float stateTimer;
    float screenShake;
    float fadeAlpha;
    bool muted;
} Game;

void GameInit(Game *game);
void GameShutdown(Game *game);
void GameUpdate(Game *game, float dt);
void GameDraw(const Game *game);

#endif // GAME_H
