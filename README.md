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

The project vendors raylib 6.2.0 in `thirdparty/raylib`, so no system Raylib installation is required.

### Linux

Install CMake, a C17 compiler, and Raylib development headers (via your package manager or built from source), then run the same CMake commands above.

### Windows

Install CMake, a C17 compiler (MSVC or MinGW-w64), and Raylib (e.g. via vcpkg or the official Raylib installer), then configure with `-DCMAKE_PREFIX_PATH=<path-to-raylib>` if needed and build.

### Web (WebAssembly)

Install the [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html) and activate it (`source emsdk_env.sh`), then build:

```bash
emcmake cmake -S . -B build-web -DCMAKE_BUILD_TYPE=Release
cmake --build build-web
```

When building with Emscripten, CMake automatically fetches and builds Raylib 6.2 for the web platform (`PLATFORM=Web`) and uses `web/shell.html` as the HTML wrapper, outputting:

- `build-web/neon_arcade.html`
- `build-web/neon_arcade.js`
- `build-web/neon_arcade.wasm`

To test locally (browsers block loading `.wasm` directly over `file://`):

```bash
python3 -m http.server -d build-web 8000
```

Then open `http://localhost:8000/neon_arcade.html`.

#### GitHub Pages

A workflow is included at `.github/workflows/pages.yml` that builds the WebAssembly target and deploys it to GitHub Pages on every push to `main`. To enable it:

1. Push these changes to GitHub.
2. In your repository settings, go to **Settings → Pages**.
3. Under **Build and deployment → Source**, select **GitHub Actions**.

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
