# Neon Arcade

A polished, Raylib-based Breakout / brick-breaker game written in C17 with a dark navy neon arcade aesthetic. No external art or audio assets are required—glow effects, particles, ball trail, and subtle synth sound effects are generated in code.

## Controls

| Input | Action |
|---|---|
| `A` / `D` or `←` / `→` | Move paddle horizontally |
| Mouse movement | Move paddle horizontally |
| `Space` / Left Click | Launch ball when attached to paddle |
| `P` / `Escape` | Pause / Resume |
| `M` | Mute / Unmute sound effects |
| `Enter` / `Space` | Start game / Restart from win or game-over screen |

## Building & Running

### macOS

Install Raylib (if not already installed):

```bash
brew install raylib cmake
```

Configure, build, and run:

```bash
cmake -S . -B build
cmake --build build
./build/neon_arcade
```

`CMakeLists.txt` checks for an installed `raylib` CMake package first, then `pkg-config`, and finally falls back to a vendored copy in `thirdparty/raylib` if present.

### Linux

Install CMake, a C17 compiler, and Raylib development headers (via your package manager or built from source), then run the same CMake commands above.

### Windows

Install CMake, a C17 compiler (MSVC or MinGW-w64), and Raylib (e.g. via vcpkg or the official Raylib installer), then configure with `-DCMAKE_PREFIX_PATH=<path-to-raylib>` if needed and build.

## Project Structure

```text
breakout/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── include/
│   ├── constants.h   # Dimensions, palette, and physics tuning constants
│   ├── player.h      # Paddle state and controls
│   ├── ball.h        # Ball state, launch, trail, and wall/paddle collision
│   ├── bricks.h      # Brick grid generation, updates, and collision
│   └── game.h        # Game state enum, effects, audio, and orchestration
└── src/
    ├── main.c        # Raylib window initialization and main loop
    ├── game.c        # State machine, HUD, overlays, particles, synth audio
    ├── player.c      # Paddle input and layered neon rendering
    ├── ball.c        # Ball movement, steering, clamping, and trail rendering
    └── bricks.c      # Brick layout, bounce resolution, and glowing bricks
```
