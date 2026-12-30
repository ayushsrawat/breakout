#include "game.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static void SpawnParticles(Game *game, Vector2 pos, Color color, int count, float speedMin, float speedMax)
{
    int spawned = 0;
    for (int i = 0; i < MAX_PARTICLES && spawned < count; i++) {
        Particle *p = &game->particles[i];
        if (p->active) continue;

        float angle = (float)GetRandomValue(0, 359) * ((float)M_PI / 180.0f);
        float speed = speedMin + ((float)GetRandomValue(0, 100) / 100.0f) * (speedMax - speedMin);
        float life = 0.28f + ((float)GetRandomValue(0, 100) / 100.0f) * 0.34f;

        p->position = pos;
        p->velocity = (Vector2){ cosf(angle) * speed, sinf(angle) * speed };
        p->life = life;
        p->maxLife = life;
        p->size = 2.5f + ((float)GetRandomValue(0, 100) / 100.0f) * 3.0f;
        p->color = color;
        p->active = true;
        spawned++;
    }
}

static void SpawnFloatingScore(Game *game, Vector2 pos, int value, Color color)
{
    for (int i = 0; i < MAX_FLOATING_SCORES; i++) {
        FloatingScore *fs = &game->floatingScores[i];
        if (fs->active) continue;

        fs->position = pos;
        fs->life = 0.72f;
        fs->maxLife = 0.72f;
        fs->value = value;
        fs->color = color;
        fs->active = true;
        break;
    }
}

static void ClearEffects(Game *game)
{
    for (int i = 0; i < MAX_PARTICLES; i++) {
        game->particles[i].active = false;
    }
    for (int i = 0; i < MAX_FLOATING_SCORES; i++) {
        game->floatingScores[i].active = false;
    }
    game->screenShake = 0.0f;
}

static Sound CreateToneSound(float startFreq, float endFreq, float durationSec, float volume)
{
    const unsigned int sampleRate = 44100;
    unsigned int frameCount = (unsigned int)(durationSec * (float)sampleRate);
    short *samples = (short *)RL_CALLOC(frameCount, sizeof(short));
    if (samples == NULL) {
        return (Sound){ 0 };
    }

    float phase = 0.0f;
    for (unsigned int i = 0; i < frameCount; i++) {
        float t = (float)i / (float)frameCount;
        float freq = startFreq + (endFreq - startFreq) * t;
        // Fast attack, smooth exponential release to avoid clicks.
        float env = (1.0f - t) * (1.0f - t);
        if (i < 160) {
            env *= (float)i / 160.0f;
        }
        phase += 2.0f * (float)M_PI * freq / (float)sampleRate;
        float value = sinf(phase) * env * volume;
        samples[i] = (short)(value * 32767.0f);
    }

    Wave wave = {
        .frameCount = frameCount,
        .sampleRate = sampleRate,
        .sampleSize = 16,
        .channels = 1,
        .data = samples
    };
    Sound sound = LoadSoundFromWave(wave);
    UnloadWave(wave);
    return sound;
}

static void AudioInit(GameAudio *audio)
{
    audio->initialized = false;
    InitAudioDevice();
    if (!IsAudioDeviceReady()) {
        return;
    }

    audio->paddleHit = CreateToneSound(290.0f, 430.0f, 0.075f, 0.24f);
    audio->brickHit  = CreateToneSound(520.0f, 760.0f, 0.09f,  0.22f);
    audio->wallHit   = CreateToneSound(210.0f, 165.0f, 0.05f,  0.14f);
    audio->lifeLost  = CreateToneSound(320.0f, 110.0f, 0.34f,  0.28f);
    audio->win       = CreateToneSound(440.0f, 880.0f, 0.42f,  0.26f);
    audio->uiConfirm = CreateToneSound(420.0f, 640.0f, 0.08f,  0.20f);
    audio->initialized = true;
}

static void AudioShutdown(GameAudio *audio)
{
    if (!audio->initialized) return;

    UnloadSound(audio->paddleHit);
    UnloadSound(audio->brickHit);
    UnloadSound(audio->wallHit);
    UnloadSound(audio->lifeLost);
    UnloadSound(audio->win);
    UnloadSound(audio->uiConfirm);
    CloseAudioDevice();
    audio->initialized = false;
}

static void PlaySfx(const Game *game, Sound sound)
{
    if (game->audio.initialized && !game->muted && sound.frameCount > 0) {
        PlaySound(sound);
    }
}

static void StartNewRound(Game *game)
{
    game->score = 0;
    game->lives = INITIAL_LIVES;
    game->stateTimer = 0.0f;
    game->fadeAlpha = 0.55f;
    ClearEffects(game);
    PlayerReset(&game->player);
    BallReset(&game->ball, &game->player);
    BricksInit(&game->bricks);
    game->state = GAME_PLAYING;
    PlaySfx(game, game->audio.uiConfirm);
}

static void UpdateEffects(Game *game, float dt)
{
    for (int i = 0; i < MAX_PARTICLES; i++) {
        Particle *p = &game->particles[i];
        if (!p->active) continue;

        p->life -= dt;
        if (p->life <= 0.0f) {
            p->active = false;
            continue;
        }
        p->position.x += p->velocity.x * dt;
        p->position.y += p->velocity.y * dt;
        p->velocity.x *= (1.0f - 2.6f * dt);
        p->velocity.y *= (1.0f - 2.6f * dt);
    }

    for (int i = 0; i < MAX_FLOATING_SCORES; i++) {
        FloatingScore *fs = &game->floatingScores[i];
        if (!fs->active) continue;

        fs->life -= dt;
        if (fs->life <= 0.0f) {
            fs->active = false;
            continue;
        }
        fs->position.y -= 44.0f * dt;
    }

    if (game->screenShake > 0.0f) {
        game->screenShake -= dt * 28.0f;
        if (game->screenShake < 0.0f) {
            game->screenShake = 0.0f;
        }
    }

    if (game->fadeAlpha > 0.0f) {
        game->fadeAlpha -= dt * 2.2f;
        if (game->fadeAlpha < 0.0f) {
            game->fadeAlpha = 0.0f;
        }
    }
}

void GameInit(Game *game)
{
    *game = (Game){ 0 };
    game->state = GAME_TITLE;
    game->previousState = GAME_TITLE;
    game->lives = INITIAL_LIVES;
    game->fadeAlpha = 0.45f;

    PlayerInit(&game->player);
    BallInit(&game->ball, &game->player);
    BricksInit(&game->bricks);
    AudioInit(&game->audio);
}

void GameShutdown(Game *game)
{
    AudioShutdown(&game->audio);
}

static void UpdatePlaying(Game *game, float dt)
{
    if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
        game->previousState = game->state;
        game->state = GAME_PAUSED;
        return;
    }

    PlayerUpdate(&game->player, dt);
    BricksUpdate(&game->bricks, dt);

    if (game->ball.attached) {
        BallAttachToPaddle(&game->ball, &game->player);
        if (IsKeyPressed(KEY_SPACE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            BallLaunch(&game->ball);
            PlaySfx(game, game->audio.paddleHit);
        }
        return;
    }

    // Substep ball movement to prevent tunnelling through bricks or paddle.
    float subDt = dt / (float)BALL_SUBSTEPS;
    bool hitWall = false;
    bool hitPaddle = false;
    bool lostBall = false;

    for (int step = 0; step < BALL_SUBSTEPS; step++) {
        game->ball.position.x += game->ball.velocity.x * subDt;
        game->ball.position.y += game->ball.velocity.y * subDt;

        if (BallResolveWallCollisions(&game->ball, &hitWall)) {
            lostBall = true;
            break;
        }

        if (BallResolvePaddleCollision(&game->ball, &game->player)) {
            hitPaddle = true;
            SpawnParticles(
                game,
                (Vector2){ game->ball.position.x, game->player.rect.y },
                COL_CYAN,
                8,
                70.0f,
                190.0f
            );
        }

        BrickHitResult hit = BricksResolveBallCollision(&game->bricks, &game->ball);
        if (hit.hit) {
            game->score += hit.points;
            if (game->score > game->highScore) {
                game->highScore = game->score;
            }
            game->screenShake = fminf(game->screenShake + 2.8f, 5.5f);
            SpawnParticles(game, hit.position, hit.color, 14, 90.0f, 260.0f);
            SpawnFloatingScore(game, hit.position, hit.points, hit.color);
            PlaySfx(game, game->audio.brickHit);

            if (game->bricks.remaining <= 0) {
                game->state = GAME_WON;
                game->fadeAlpha = 0.4f;
                SpawnParticles(game, game->ball.position, COL_CYAN, 28, 110.0f, 320.0f);
                SpawnParticles(game, game->ball.position, COL_PINK, 20, 90.0f, 280.0f);
                PlaySfx(game, game->audio.win);
                return;
            }
        }
    }

    BallRecordTrail(&game->ball);

    if (hitPaddle) {
        PlaySfx(game, game->audio.paddleHit);
    } else if (hitWall) {
        PlaySfx(game, game->audio.wallHit);
    }

    if (lostBall) {
        game->lives--;
        game->screenShake = 7.0f;
        SpawnParticles(
            game,
            (Vector2){ game->ball.position.x, PLAYFIELD_BOTTOM - 10.0f },
            COL_PINK,
            22,
            100.0f,
            280.0f
        );
        PlaySfx(game, game->audio.lifeLost);

        if (game->lives <= 0) {
            game->lives = 0;
            game->state = GAME_OVER;
            game->fadeAlpha = 0.45f;
        } else {
            game->state = GAME_LIFE_LOST;
            game->stateTimer = 0.65f;
        }
    }
}

void GameUpdate(Game *game, float dt)
{
    if (dt > MAX_DELTA_TIME) {
        dt = MAX_DELTA_TIME;
    }

    game->elapsedTime += dt;

    if (IsKeyPressed(KEY_M)) {
        game->muted = !game->muted;
    }

    UpdateEffects(game, dt);

    switch (game->state) {
        case GAME_TITLE:
            BricksUpdate(&game->bricks, dt);
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                StartNewRound(game);
            }
            break;

        case GAME_PLAYING:
            UpdatePlaying(game, dt);
            break;

        case GAME_PAUSED:
            if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
                game->state = game->previousState;
            }
            break;

        case GAME_LIFE_LOST:
            PlayerUpdate(&game->player, dt);
            game->stateTimer -= dt;
            if (game->stateTimer <= 0.0f) {
                BallReset(&game->ball, &game->player);
                game->state = GAME_PLAYING;
            }
            break;

        case GAME_WON:
        case GAME_OVER:
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                StartNewRound(game);
            }
            break;
    }
}

static void DrawCenteredText(const char *text, int y, int fontSize, Color color)
{
    int width = MeasureText(text, fontSize);
    DrawText(text, (SCREEN_WIDTH - width) / 2, y, fontSize, color);
}

static void DrawBackground(float time)
{
    ClearBackground(COL_BG_DARK);

    // Subtle vertical gradient tint toward secondary navy near the bottom.
    DrawRectangleGradientV(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, COL_BG_DARK, COL_BG_SECONDARY);

    // Faint drifting dot grid for neon arcade atmosphere.
    const int spacing = 48;
    int offsetY = (int)(fmodf(time * 8.0f, (float)spacing));
    for (int y = offsetY; y < SCREEN_HEIGHT; y += spacing) {
        for (int x = 24; x < SCREEN_WIDTH; x += spacing) {
            DrawCircle(x, y, 1.3f, (Color){ 115, 145, 220, 26 });
        }
    }

    // Playfield border frame (left, top, right — bottom intentionally open).
    Color frameGlow = { COL_CYAN.r, COL_CYAN.g, COL_CYAN.b, 38 };
    Color frameLine = { COL_CYAN.r, COL_CYAN.g, COL_CYAN.b, 140 };

    DrawLineEx((Vector2){ PLAYFIELD_LEFT, PLAYFIELD_TOP }, (Vector2){ PLAYFIELD_RIGHT, PLAYFIELD_TOP }, 5.0f, frameGlow);
    DrawLineEx((Vector2){ PLAYFIELD_LEFT, PLAYFIELD_TOP }, (Vector2){ PLAYFIELD_LEFT, PLAYFIELD_BOTTOM }, 5.0f, frameGlow);
    DrawLineEx((Vector2){ PLAYFIELD_RIGHT, PLAYFIELD_TOP }, (Vector2){ PLAYFIELD_RIGHT, PLAYFIELD_BOTTOM }, 5.0f, frameGlow);

    DrawLineEx((Vector2){ PLAYFIELD_LEFT, PLAYFIELD_TOP }, (Vector2){ PLAYFIELD_RIGHT, PLAYFIELD_TOP }, 1.8f, frameLine);
    DrawLineEx((Vector2){ PLAYFIELD_LEFT, PLAYFIELD_TOP }, (Vector2){ PLAYFIELD_LEFT, PLAYFIELD_BOTTOM }, 1.8f, frameLine);
    DrawLineEx((Vector2){ PLAYFIELD_RIGHT, PLAYFIELD_TOP }, (Vector2){ PLAYFIELD_RIGHT, PLAYFIELD_BOTTOM }, 1.8f, frameLine);

    // Subtle danger glow near the open bottom edge.
    DrawRectangleGradientV(
        (int)PLAYFIELD_LEFT,
        SCREEN_HEIGHT - 18,
        (int)(PLAYFIELD_RIGHT - PLAYFIELD_LEFT),
        18,
        (Color){ COL_PINK.r, COL_PINK.g, COL_PINK.b, 0 },
        (Color){ COL_PINK.r, COL_PINK.g, COL_PINK.b, 32 }
    );
}

static void DrawHUD(const Game *game)
{
    char scoreBuf[32];
    snprintf(scoreBuf, sizeof(scoreBuf), "SCORE  %05d", game->score);
    DrawText(scoreBuf, (int)PLAYFIELD_LEFT + 6, 20, 24, COL_TEXT_PRIMARY);

    if (game->highScore > 0) {
        char bestBuf[32];
        snprintf(bestBuf, sizeof(bestBuf), "BEST  %05d", game->highScore);
        DrawCenteredText(bestBuf, 23, 18, COL_TEXT_MUTED);
    }

    // Lives rendered as glowing mini-ball icons on the right.
    const char *livesLabel = "LIVES";
    int labelWidth = MeasureText(livesLabel, 18);
    int rightEdge = (int)PLAYFIELD_RIGHT - 8;
    int iconSpacing = 26;
    int startX = rightEdge - (INITIAL_LIVES - 1) * iconSpacing;
    DrawText(livesLabel, startX - labelWidth - 22, 23, 18, COL_TEXT_MUTED);

    for (int i = 0; i < INITIAL_LIVES; i++) {
        Vector2 pos = { (float)(startX + i * iconSpacing), 32.0f };
        if (i < game->lives) {
            DrawCircleV(pos, 11.5f, (Color){ COL_CYAN.r, COL_CYAN.g, COL_CYAN.b, 48 });
            DrawCircleV(pos, 6.8f, COL_TEXT_PRIMARY);
        } else {
            DrawCircleLinesV(pos, 6.5f, (Color){ COL_TEXT_MUTED.r, COL_TEXT_MUTED.g, COL_TEXT_MUTED.b, 100 });
        }
    }

    // Bottom subtle status hint for audio/pause.
    const char *hint = game->muted ? "P: Pause  |  M: Unmute" : "P: Pause  |  M: Mute";
    DrawText(hint, (int)PLAYFIELD_LEFT + 6, SCREEN_HEIGHT - 22, 13, (Color){ COL_TEXT_MUTED.r, COL_TEXT_MUTED.g, COL_TEXT_MUTED.b, 135 });
}

static void DrawEffects(const Game *game)
{
    for (int i = 0; i < MAX_PARTICLES; i++) {
        const Particle *p = &game->particles[i];
        if (!p->active) continue;

        float t = p->life / p->maxLife;
        unsigned char alpha = (unsigned char)(t * 235.0f);
        float size = p->size * (0.4f + 0.6f * t);
        DrawCircleV(p->position, size * 1.8f, (Color){ p->color.r, p->color.g, p->color.b, (unsigned char)(alpha / 4) });
        DrawCircleV(p->position, size, (Color){ p->color.r, p->color.g, p->color.b, alpha });
    }

    for (int i = 0; i < MAX_FLOATING_SCORES; i++) {
        const FloatingScore *fs = &game->floatingScores[i];
        if (!fs->active) continue;

        float t = fs->life / fs->maxLife;
        unsigned char alpha = (unsigned char)(t * 240.0f);
        char buf[16];
        snprintf(buf, sizeof(buf), "+%d", fs->value);
        int w = MeasureText(buf, 18);
        DrawText(buf, (int)fs->position.x - w / 2, (int)fs->position.y - 9, 18, (Color){ fs->color.r, fs->color.g, fs->color.b, alpha });
    }
}

static void DrawTitleOverlay(float time)
{
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){ 8, 11, 24, 175 });

    // Layered title glow.
    const char *title = "NEON ARCADE";
    int titleSize = 72;
    int titleW = MeasureText(title, titleSize);
    int titleX = (SCREEN_WIDTH - titleW) / 2;
    int titleY = 232;

    DrawText(title, titleX, titleY + 2, titleSize, (Color){ COL_CYAN.r, COL_CYAN.g, COL_CYAN.b, 55 });
    DrawText(title, titleX, titleY, titleSize, COL_TEXT_PRIMARY);

    DrawCenteredText("BREAK THE BRICKS. KEEP THE BALL ALIVE.", 322, 20, COL_TEXT_MUTED);

    float pulse = 0.65f + 0.35f * sinf(time * 4.0f);
    unsigned char promptAlpha = (unsigned char)(pulse * 255.0f);
    DrawCenteredText("PRESS ENTER TO PLAY", 412, 26, (Color){ COL_CYAN.r, COL_CYAN.g, COL_CYAN.b, promptAlpha });

    DrawCenteredText("Move: A/D or Arrows or Mouse   |   Launch: Space / Click", 495, 18, COL_TEXT_MUTED);
}

static void DrawPauseOverlay(void)
{
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){ 8, 11, 24, 165 });
    DrawCenteredText("PAUSED", 290, 56, COL_TEXT_PRIMARY);
    DrawCenteredText("Press P or Escape to Resume", 368, 22, COL_CYAN);
}

static void DrawResultOverlay(const Game *game, bool won)
{
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){ 8, 11, 24, 188 });

    const char *heading = won ? "LEVEL CLEARED" : "GAME OVER";
    Color accent = won ? COL_CYAN : COL_PINK;

    DrawCenteredText(heading, 242, 60, accent);

    char scoreBuf[48];
    snprintf(scoreBuf, sizeof(scoreBuf), "FINAL SCORE: %d", game->score);
    DrawCenteredText(scoreBuf, 332, 28, COL_TEXT_PRIMARY);

    char bestBuf[48];
    snprintf(bestBuf, sizeof(bestBuf), "BEST SCORE: %d", game->highScore);
    DrawCenteredText(bestBuf, 374, 20, COL_TEXT_MUTED);

    float pulse = 0.65f + 0.35f * sinf(game->elapsedTime * 4.0f);
    DrawCenteredText("PRESS ENTER TO PLAY AGAIN", 446, 24, (Color){ COL_TEXT_PRIMARY.r, COL_TEXT_PRIMARY.g, COL_TEXT_PRIMARY.b, (unsigned char)(pulse * 255.0f) });
}

void GameDraw(const Game *game)
{
    BeginDrawing();

    DrawBackground(game->elapsedTime);

    // Apply brief subtle screen shake using a 2D camera offset.
    Camera2D cam = { 0 };
    cam.zoom = 1.0f;
    if (game->screenShake > 0.0f) {
        cam.offset.x = (float)GetRandomValue(-100, 100) / 100.0f * game->screenShake;
        cam.offset.y = (float)GetRandomValue(-100, 100) / 100.0f * game->screenShake;
    }

    BeginMode2D(cam);
    BricksDraw(&game->bricks, game->elapsedTime);
    PlayerDraw(&game->player);
    if (game->state != GAME_LIFE_LOST) {
        BallDraw(&game->ball);
    }
    DrawEffects(game);
    EndMode2D();

    DrawHUD(game);

    if (game->state == GAME_PLAYING && game->ball.attached) {
        float pulse = 0.55f + 0.45f * sinf(game->elapsedTime * 5.0f);
        DrawCenteredText(
            "PRESS SPACE OR CLICK TO LAUNCH",
            568,
            18,
            (Color){ COL_TEXT_MUTED.r, COL_TEXT_MUTED.g, COL_TEXT_MUTED.b, (unsigned char)(pulse * 220.0f) }
        );
    } else if (game->state == GAME_TITLE) {
        DrawTitleOverlay(game->elapsedTime);
    } else if (game->state == GAME_PAUSED) {
        DrawPauseOverlay();
    } else if (game->state == GAME_WON) {
        DrawResultOverlay(game, true);
    } else if (game->state == GAME_OVER) {
        DrawResultOverlay(game, false);
    }

    if (game->fadeAlpha > 0.0f) {
        unsigned char a = (unsigned char)(game->fadeAlpha * 255.0f);
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){ COL_BG_DARK.r, COL_BG_DARK.g, COL_BG_DARK.b, a });
    }

    EndDrawing();
}
