#include "raylib.h"
#include "constants.h"
#include "game.h"

int main(void)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "NEON ARCADE");
    SetExitKey(KEY_NULL); // Escape is used for pause/resume rather than exiting immediately.
    SetTargetFPS(TARGET_FPS);

    Game game = { 0 };
    GameInit(&game);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        GameUpdate(&game, dt);
        GameDraw(&game);
    }

    GameShutdown(&game);
    CloseWindow();
    return 0;
}
