# Three-Lane Runner

A C++17/OpenGL 3.3 core university endless runner with three lanes, obstacles,
coins, winter scenery, a pixel-font UI, limited mouse look, and speed-responsive
background music.

## Features

- Three-lane endless road rendered with OpenGL 3.3 core
- Time-based sinusoidal running speed and frame-rate-independent movement
- Smooth lane changes, jumping, and sliding with accurate player bounds
- Fair seeded obstacle rows that always leave at least one lane available
- Collectible rotating coins, score display, game over, and restart support
- Textured Kenney Holiday Kit scenery, procedural decorations, winter sky, and fog
- Responsive 5×7 pixel-font interface rendered without a font dependency
- Limited and smoothed first-person mouse look that does not affect collisions
- Looping background music whose pitch follows player speed, plus mute control
- RAII ownership for the window, OpenGL resources, models, textures, and audio

## Dependencies

You need:

- CMake 3.20 or newer
- Python 3 with Jinja2 (used by glad to generate the OpenGL 3.3 core loader)
- A C++17 compiler and a graphics driver with OpenGL 3.3 core support
- An internet connection for the first CMake configure

There are no manual library downloads. CMake's `FetchContent` obtains pinned versions
of GLFW, GLM, glad, tinyobjloader, stb, and miniaudio as zip archives. Their
extracted sources are stored in `deps/` so deleting `build/` does not remove the
dependency cache.

## Controls

- `A` / `D` or Left / Right Arrow: change lane
- `W` or Up Arrow: jump
- `S`, Down Arrow, or Left Ctrl: slide
- Mouse: limited first-person look
- `M`: toggle music mute
- `R`: restart after game over
- Escape: quit

## Build on Windows 10

Install Visual Studio 2022 with the **Desktop development with C++** workload, CMake,
Git, and Python 3. Install Jinja2 once with `python -m pip install --user Jinja2`.
From PowerShell in the repository root:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
./build/Debug/runner_game.exe
```

If you use the single-config Ninja generator, run `./build/runner_game.exe` instead.

## Build on Linux

On Ubuntu/Debian, install the compiler and GLFW's X11 build prerequisites:

```bash
sudo apt update
sudo apt install build-essential cmake git python3 python3-jinja2 xorg-dev
```

Then configure, compile, and run:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/runner_game
```

Other distributions need equivalent C++ build tools and X11 development packages.

## Slow or unstable network

Dependency archives remain in `deps/` after a successful download. If the initial
configure is interrupted, rerun `cmake -S . -B build`; completed dependencies are
reused. Once all dependencies are populated, CMake automatically avoids network
access. This behavior can also be requested explicitly:

```bash
cmake -S . -B build -DFETCHCONTENT_FULLY_DISCONNECTED_FRIENDLY=ON
```

Delete `deps/` only when a complete dependency download is intentionally required.

## Changing the running-speed formula

The two assignment constants are in `src/core/Config.h`:

```cpp
static constexpr float speedA = 0.5F;
static constexpr float speedB = 1.0F;
```

They are used by `v = a * t * (1 + sin(b * t))`. `speedA` controls the overall
speed growth scale, while `speedB` controls how often the speed rises and falls.
Edit the values and rebuild the project; no other source file needs to change.

## Project layout

```text
src/main.cpp           Program entry point
src/core/              Config, Game, and RAII Window classes
src/graphics/          Camera, shaders, meshes, textures, and model loading
src/world/             Player, track, obstacles, coins, decorations, and sky
src/systems/           Input, audio, spawning, scenery, and collision systems
src/ui/                Pixel-font overlay rendering
shaders/               OpenGL world, sky, and UI shaders
assets/models/         Holiday OBJ and MTL assets
assets/textures/       Shared model colormap
assets/audio/          Background music
docs/STUDY.md          Explanations of each implemented phase
CREDITS.md             Asset and third-party library licenses
```

