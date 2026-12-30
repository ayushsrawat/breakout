# NEON ARCADE

## Game Design & Implementation Specification

**Project:** Neon Arcade\
**Genre:** 2D brick-breaker / arcade\
**Language:** C17\
**Game library:** Raylib\
**Target platform:** Desktop (macOS first; keep the code portable to
Windows and Linux)\
**Initial resolution:** 1280 × 720\
**Target frame rate:** 60 FPS\
**Project status:** First playable version (MVP)

------------------------------------------------------------------------

## 1. Project vision

Build a small, polished, easy-to-play brick-breaker game inspired by the
classic Breakout arcade game.

The player controls a paddle near the bottom of the screen. A ball
bounces around the play area and destroys bricks when it hits them. The
player must keep the ball in play and clear all breakable bricks to win.

The game should be immediately understandable: no tutorial is required
beyond a short control hint on the title screen.

**The priority is a reliable, satisfying core game with an elegant neon
visual identity.** Avoid adding unnecessary systems that make the first
version difficult to finish.

## 2. Visual direction: Neon Arcade

Use a dark, modern arcade aesthetic.

### Colour palette

Suggested starting palette (these can be adjusted consistently during
implementation):

  Purpose                Colour
  ---------------------- -----------------------------------------
  Main background        Very dark navy, approximately `#080B18`
  Secondary background   `#10162A`
  Primary text           Near-white, approximately `#F2F5FF`
  Muted text             Cool grey, approximately `#8993AD`
  Cyan accent            `#35D9FF`
  Blue accent            `#477BFF`
  Purple accent          `#A66BFF`
  Pink accent            `#FF5CCF`
  Orange accent          `#FFAD55`
  Paddle                 Cyan / blue gradient effect
  Ball                   Bright white with a cyan glow

Use a restrained palette. Bricks can use a small set of neon colours,
with colours arranged by row. Avoid making every object a different
random colour.

### Overall appearance

-   Dark navy background, not pure black.
-   A subtle background gradient or faint decorative dots/grid.
-   Bricks should have rounded corners, a coloured fill, a brighter thin
    border, and a restrained glow.
-   Paddle should be clean, bright and easy to see.
-   Ball should be bright and visually distinct, with a subtle glow or
    short trail.
-   UI should be minimal, well-spaced and readable.
-   Use smooth transitions and restrained effects. Avoid excessive
    flashing or visual clutter.

### Rendering notes

Raylib's basic drawing functions are enough for the first playable
version. Build the game without requiring external art assets.

For glow, use layered translucent shapes (for example, draw a larger
low-alpha shape behind the main object). A GLSL shader may be introduced
during the polish phase, but the game must work without shaders.

Use a consistent coordinate system based on the 1280 × 720 logical game
area. If practical, support resizing while preserving the aspect ratio
and letterboxing. Otherwise, keep the initial window fixed at 1280 ×
720.

## 3. Gameplay and controls

### Objective

Destroy every breakable brick without allowing the ball to fall below
the paddle.

### Controls

  Input                       Action
  --------------------------- -----------------------------------------
  Left arrow / A              Move paddle left
  Right arrow / D             Move paddle right
  Mouse movement              Move paddle horizontally
  Space / Left mouse button   Launch ball when attached to paddle
  P / Escape                  Pause or resume during gameplay
  Enter / Space               Start or restart from the relevant menu

Mouse and keyboard paddle control should both work. Clamp the paddle so
it cannot move outside the play area.

### Core rules

-   The game begins on a title screen.
-   Starting a round places the ball just above the paddle.
-   The ball remains attached to the paddle until launched.
-   The player launches the ball with Space or a left mouse click.
-   The ball bounces off the left, right and top boundaries.
-   The ball bounces off the paddle and bricks.
-   A brick is removed when hit (all bricks are single-hit in the MVP).
-   Each destroyed brick increases the score.
-   If the ball crosses the bottom boundary, the player loses one life.
-   After losing a life, attach the ball to the paddle again and allow
    the player to launch it.
-   The player starts with **3 lives**.
-   When all bricks are destroyed, show the win screen.
-   When lives reach zero, show the game-over screen.

Do not add a bottom wall that causes the ball to bounce. The bottom is
the loss boundary.

## 4. MVP feature list

Implement these features in this order:

1.  Window creation and game loop.
2.  Title screen and basic UI.
3.  Paddle movement with keyboard and mouse.
4.  Ball attachment and launch.
5.  Ball movement and wall bouncing.
6.  Brick grid generation and rendering.
7.  Ball-paddle collision.
8.  Ball-brick collision and brick removal.
9.  Score tracking.
10. Lives and ball reset after losing a life.
11. Win and game-over states.
12. Pause and resume.
13. Basic sound effects, if suitable sounds can be included without
    delaying the core game.
14. Visual polish: glow, particles, ball trail, subtle screen
    transitions.

The MVP should remain small. Do not implement power-ups, multiple
levels, save files, online features, complex menus or advanced enemy
mechanics in this version.

## 5. Suggested initial layout

Use a centered playfield with enough room for the HUD.

Suggested dimensions and values:

-   Window: 1280 × 720.
-   Paddle: approximately 130 × 18 pixels.
-   Ball radius: approximately 9 pixels.
-   Paddle vertical position: around 640 pixels from the top.
-   Brick grid: 10 columns × 5 rows.
-   Brick size: approximately 96 × 25 pixels.
-   Horizontal and vertical brick gaps: approximately 10 pixels.
-   Top HUD: score on the left, lives on the right.
-   Brick grid: centered horizontally near the top third of the screen.

These are starting values, not rigid requirements. Keep spacing balanced
and ensure the playfield does not feel cramped.

## 6. Physics and collision requirements

Use a simple, understandable 2D physics model. No external physics
engine is needed.

### Ball movement

Represent the ball with:

-   Position (`Vector2`).
-   Velocity (`Vector2`).
-   Radius (`float`).

Update position using frame delta time:

`position += velocity * deltaTime`

Use `GetFrameTime()` and express speeds in pixels per second. Do not
make movement depend on frame rate.

### Initial ball speed

Start with a moderate speed, for example around 420--480 pixels per
second. Tune it so the game is playable and not frustrating.

### Wall collisions

-   Left wall: reverse horizontal velocity and correct the ball position
    so it is not left embedded in the wall.
-   Right wall: reverse horizontal velocity and correct position.
-   Top wall: reverse vertical velocity and correct position.
-   Bottom boundary: trigger life loss instead of bouncing.

### Paddle collision

Use circle-versus-rectangle collision (Raylib provides collision helpers
such as `CheckCollisionCircleRec`).

When the ball hits the paddle:

-   Ensure it is moving downward before applying a bounce.
-   Set its vertical velocity upward.
-   Change the horizontal direction based on where the ball hits the
    paddle.
-   A hit near the paddle centre should produce a mostly vertical
    bounce.
-   A hit near either edge should produce a more angled bounce.
-   Normalize the resulting direction and maintain a controlled ball
    speed.
-   Prevent near-horizontal or near-vertical pathological angles where
    the ball can become stuck in repetitive movement.

The bounce should feel responsive and predictable rather than perfectly
physically simulated.

### Brick collision

Use circle-versus-rectangle collision for the ball and each active
brick.

When a collision occurs:

-   Mark the brick inactive.
-   Increase score exactly once.
-   Reverse the appropriate velocity component based on the side of
    impact, or use a simple reliable collision response.
-   Avoid allowing the ball to destroy multiple bricks from one overlap
    unless that is an intentional result of separate contacts.

**Important:** Avoid repeatedly registering the same collision while the
ball remains overlapped with a brick. Correct the ball position or
otherwise ensure a single hit removes a brick only once.

### Delta time and stability

-   Use `GetFrameTime()` for updates.
-   Clamp unusually large delta-time values if needed (for example,
    after a window is dragged or the app is paused).
-   Consider splitting a frame's movement into smaller steps if fast
    ball movement causes tunnelling through bricks.
-   Keep collision handling straightforward and testable.

## 7. Game states

Use an explicit game-state enum. Suggested states:

``` c
typedef enum GameState {
    GAME_TITLE,
    GAME_PLAYING,
    GAME_PAUSED,
    GAME_LIFE_LOST,
    GAME_WON,
    GAME_OVER
} GameState;
```

You may simplify or adjust this enum if a separate life-lost state is
unnecessary. The important requirement is to avoid scattered boolean
flags that create contradictory states.

### Title screen

Show:

-   Game title: **NEON ARCADE**
-   A short subtitle such as "BREAK THE BRICKS. KEEP THE BALL ALIVE."
-   A clear "PRESS ENTER TO PLAY" prompt.
-   Controls hint: "Move: A/D or ←/→ or Mouse \| Launch: Space".
-   Subtle animated background details, if easy to implement.

### Playing screen

Show:

-   Score.
-   Remaining lives (simple icons or text).
-   The paddle, ball and bricks.
-   Optional short pause hint.

### Pause screen

-   Freeze gameplay physics.
-   Keep the game scene visible behind a subtle dark overlay.
-   Show "PAUSED" and a resume instruction.
-   P or Escape resumes the game.

### Win screen

-   Show "LEVEL CLEARED" or "YOU WIN".
-   Show final score.
-   Provide a restart instruction.

### Game-over screen

-   Show "GAME OVER".
-   Show final score.
-   Provide a restart instruction.

Restarting should reset score, lives, bricks, ball and paddle to their
initial values.

## 8. Code architecture

Use small modules with clear responsibilities. Do not over-engineer the
first game.

Suggested structure:

``` text
neon-arcade/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── include/
│   ├── game.h
│   ├── player.h
│   ├── ball.h
│   ├── bricks.h
│   └── constants.h
├── src/
│   ├── main.c
│   ├── game.c
│   ├── player.c
│   ├── ball.c
│   └── bricks.c
└── assets/
    ├── sounds/
    └── shaders/
```

It is acceptable to keep the first implementation in fewer files if that
makes the initial development easier, but keep responsibilities
separated and avoid one huge `main.c`.

### Responsibilities

-   `main.c`: initialize Raylib, run the main loop, shut down cleanly.
-   `game.c`: game state, initialization, update orchestration and
    drawing orchestration.
-   `player.c`: paddle state, input and movement.
-   `ball.c`: ball state, launch, movement and wall/paddle collision
    helpers.
-   `bricks.c`: brick grid initialization, drawing and collision
    handling.
-   `constants.h`: shared dimensions, colours and tuning constants.

Use headers for public declarations and keep implementation details
private where practical.

## 9. Build system

Use CMake and Raylib.

Requirements:

-   Provide a working `CMakeLists.txt`.
-   Prefer finding an installed Raylib package, with a clear documented
    alternative if Raylib must be built or fetched.
-   The project should build with a straightforward workflow such as:

``` bash
cmake -S . -B build
cmake --build build
```

-   Document the exact macOS setup and run commands in `README.md`.
-   Keep platform-specific setup notes for Windows/Linux brief and
    accurate if included.
-   Do not assume a particular package manager without documenting it.

## 10. Audio

Audio is part of the intended polish, but it should not block the MVP.

If audio assets are available and appropriately licensed, add subtle
sounds for:

-   Ball hitting paddle.
-   Ball hitting a brick.
-   Losing a life.
-   Winning.
-   UI selection or confirmation.

Keep volume restrained. Avoid harsh or repetitive sounds. If no suitable
audio files are available, make the game fully playable without audio
and document where sound assets can be added.

## 11. Polish ideas after the core game works

Only implement these after the core loop is stable:

-   Small particles when a brick breaks.
-   A short-lived ball trail.
-   Subtle glow around the ball, paddle and bricks.
-   Small scale or brightness animation when a brick is hit.
-   Smooth fade between title, gameplay and result screens.
-   Gentle background animation.
-   A brief screen shake on selected events, used sparingly.
-   A clean custom font, provided the font licence permits use.
-   A subtle pause overlay.

Keep effects lightweight and avoid distracting the player.

## 12. Quality requirements

The finished MVP must satisfy all of the following:

-   The game compiles and runs using the documented build steps.
-   No missing asset crashes; the core game should not depend on
    external assets.
-   Paddle movement works with both keyboard and mouse.
-   Paddle cannot leave the playfield.
-   Ball launches correctly and bounces off all three solid boundaries.
-   Ball bounces off the paddle and can be steered by paddle impact
    position.
-   Bricks disappear and score increases exactly once per brick.
-   Losing the ball reduces lives by exactly one.
-   The ball can be relaunched after losing a life.
-   The game ends correctly when all bricks are cleared.
-   Game over occurs when no lives remain.
-   Pause freezes gameplay and resume restores it.
-   Restart resets the entire game correctly.
-   Movement and physics remain consistent at different frame rates.
-   The code is readable, modular and free of avoidable compiler
    warnings.
-   The visual design is cohesive and legible.

## 13. Implementation instructions for the coding AI

Implement the game incrementally. Do not try to generate every feature
in one untested step.

Recommended sequence:

1.  Inspect the development environment and determine how Raylib is
    installed or should be installed.
2.  Create the project structure and CMake build.
3.  Implement a window with the background and title.
4.  Add paddle movement and verify both input methods.
5.  Add ball attachment, launch and wall bouncing.
6.  Add bricks and collision handling.
7.  Add score, lives, win, game-over and pause states.
8.  Build and run the complete MVP.
9.  Fix compiler warnings, runtime bugs and collision edge cases.
10. Add visual polish and optional sound.

After each major step, compile and test before continuing. Do not claim
that a feature works unless it has been implemented and, where possible,
tested.

### Coding standards

-   Use standard C17.
-   Use Raylib types and functions where appropriate.
-   Use descriptive names and small functions.
-   Initialize all structs and variables.
-   Avoid unnecessary global mutable state.
-   Avoid unnecessary dynamic allocation; a fixed-size brick array is
    sufficient.
-   Check return values where relevant.
-   Clean up loaded textures, sounds, fonts and other resources before
    closing.
-   Keep game logic separate from rendering.
-   Add comments for non-obvious collision and physics logic, not for
    every line.
-   Do not introduce a large framework or dependency for this small
    game.

## 14. Definition of done

Version 1 is complete when a player can:

1.  Open the game and see an attractive title screen.
2.  Start a game.
3.  Move the paddle using either mouse or keyboard.
4.  Launch the ball.
5.  Break all bricks while keeping the ball in play.
6.  Lose and relaunch balls until all three lives are used.
7.  Win by clearing all bricks, or reach game over by losing all lives.
8.  Restart and play again.

The result should feel like a small, polished arcade game: simple to
understand, responsive to control, visually coherent and fun to replay.

------------------------------------------------------------------------

**Keep the scope disciplined:** make the classic Breakout loop feel
excellent before adding features. A small finished game is the goal.
