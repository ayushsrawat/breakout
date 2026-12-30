#include "raylib.h"
#include "constants.h"
#include "game.h"

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

static void UpdateDrawFrame(void *arg)
{
    Game *game = (Game *)arg;
    float dt = GetFrameTime();
    GameUpdate(game, dt);
    GameDraw(game);
}

int main(void)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "NEON ARCADE");
    SetExitKey(KEY_NULL); // Escape is used for pause/resume rather than exiting immediately.

    Game game = { 0 };
    GameInit(&game);

#if defined(PLATFORM_WEB)
    // 0 FPS lets the browser drive frames via requestAnimationFrame.
    emscripten_set_main_loop_arg(UpdateDrawFrame, &game, 0, 1);
#else
    SetTargetFPS(TARGET_FPS);
    while (!WindowShouldClose()) {
        UpdateDrawFrame(&game);
    }
#endif

    GameShutdown(&game);
    CloseWindow();
    return 0;
}
