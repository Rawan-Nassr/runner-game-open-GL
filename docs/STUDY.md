# Project Study Notes

Phase 0 established the application shell, and Phase 1 verified the rendering path
with a temporary cube. Phase 2 replaces that test cube with a first-person camera
and a repeated three-lane road. Phase 3 adds forward movement, and Phase 4 adds
smooth left and right lane switching. Phase 5 adds jumping and sliding. Phase 6 adds
obstacle spawning and overlap detection for debugging. Phase 7 adds collectible coin
lines and a coin total. Phase 8 adds winter scenery, textured OBJ models, sky, and
fog. Phase 9 turns obstacle overlap into a game-over state and supports restarting
the run without recreating the rendering resources. Phase 10 adds limited mouse
look, and Phase 11 adds background music whose pitch follows player speed.

## Why these libraries?

- **GLFW** creates the native window, OpenGL context, and delivers input events.
- **glad** loads OpenGL function pointers for the requested OpenGL 3.3 core API.
- **GLM** provides the vectors and matrices used by the camera and track.
- **miniaudio** provides cross-platform music decoding and playback from one header.

`FetchContent` downloads these dependencies during CMake configuration. Version tags
are pinned so everyone on the team builds against the same library versions.

## Phase 8 asset loading

**tinyobjloader** parses Wavefront OBJ model files and their material data.
**stb_image** decodes texture image files into pixel data that OpenGL uploads to the
GPU.

## Ownership and RAII

`Game` directly owns `Window`. `Window` initializes GLFW and creates the native
window in its constructor; its destructor destroys the window and terminates GLFW.
This is RAII: a resource's lifetime follows the lifetime of a C++ object. If startup
fails, the constructor cleans up anything it acquired before throwing an exception.

Copying `Window` is forbidden because its GLFW handle has one owner. Otherwise two
objects could attempt to destroy the same handle.

## The frame loop

Every frame measures `deltaTime` with `std::chrono::steady_clock`. A steady clock is
used because wall-clock corrections cannot make it jump. Phase 3 multiplies speed by
`deltaTime` so movement does not depend on frame rate.

The loop updates the player, moves the camera, draws the track, presents it with
`swapBuffers()`, and lets GLFW process operating-system events with `pollEvents()`.
Pressing Escape sets GLFW's close flag, which ends the loop naturally.

## Phase 3 velocity

The forward speed follows this formula:

```text
v = a * t * (1 + sin(b * t))
```

`a` controls the speed scale, while `b` controls how often the speed rises and falls.
Speed becomes zero whenever `sin(b * t)` is `-1`, because the factor
`1 + sin(b * t)` is then zero.

Velocity describes how quickly position changes. Position describes where the
player is, or in this project, how far the player has traveled. Integration converts
velocity into position by accumulating movement over time. For a simple example, a
constant speed of 2 units per second adds 1 unit of distance during half a second.

The game performs this integration numerically each frame:

```text
distance += speed * deltaTime
```

Using `deltaTime` makes the result independent of frame rate. At 60 frames per
second, the game adds many small distances; at 30 frames per second, it adds fewer
but larger distances. Both cover approximately the same total distance over one
real-time second. A maximum step of 0.05 seconds prevents one lag spike from causing
an unusually large jump.

## Phase 1 transformation matrices

The **model matrix** places an object's local vertices in the world; for the test
cube it supplies the rotation. The **view matrix** represents the camera by moving
the world into camera space. The **projection matrix** applies perspective so more
distant objects appear smaller and maps visible coordinates into OpenGL's clip
space. The vertex shader applies them in the order `projection * view * model`.

## Phase 1 mesh buffers

A **VBO** stores vertex attributes such as position, normal, and color on the GPU.
An **EBO** stores indices so triangles can refer to vertices without repeating all
their attributes. A **VAO** records how those buffers and attributes are connected,
which lets drawing restore the complete mesh input layout with one binding.

## Phase 2 first-person camera

The **view matrix** converts world coordinates into camera coordinates. `glm::lookAt`
builds that matrix from the camera position, a point in the viewing direction, and
an up direction. With zero yaw and pitch offsets, the camera looks along negative Z,
which is also the road's forward direction.

The camera sits at `cameraEyeHeight` because a first-person view should represent the
player's eyes rather than the player's feet or the center of the road. This makes the
horizon and visible road surface feel natural even before a player model exists.

The **field of view**, or FOV, is the vertical angle visible through the perspective
projection. A larger FOV shows more of the scene but makes objects near the edges look
more stretched. Phase 2 uses 70 degrees and recalculates the projection with the
framebuffer aspect ratio whenever the window size changes.

## Phase 2 repeated road

The road is divided into equal-length segments. Drawing one segment behind the
player and the remaining visible segments ahead makes the road cover the complete
view. The segment-index calculation advances with the Phase 3 player distance,
creating an endless road without storing infinite geometry. Alternating road shades
make the segment boundaries visible.

## Phase 4 lane interpolation

Linear interpolation, usually called **lerp**, finds a value between a start and an
end. The formula is `start + (end - start) * progress`. For example, lerping from 0
to 10 with progress `0.25` gives `2.5`.

**Smoothstep** changes linear progress with `p * p * (3 - 2 * p)`. At progress
`0.25`, smoothstep produces `0.15625`, so the same 0-to-10 movement is only at
`1.5625`. At progress `0.5`, both produce `5`. Smoothstep advances slowly near the
start and end and faster in the middle, which removes abrupt lateral starts and
stops.

The player interpolates from the current lateral position toward a target lane
center instead of teleporting. This makes a lane switch readable and comfortable in
first person. If the direction changes during a switch, the new interpolation starts
from the current position, so no sideways jump occurs.

## Phase 4 input edges

`isKeyDown` remains true on every frame while a key is held. At 60 frames per second,
using it for lane changes could request many switches from one press.
`wasKeyPressed` is true only on the frame that changes from released to pressed, so
one physical press requests exactly one lane change. Holding the key does not repeat
the action.

## Phase 5 projectile motion

A jump begins with an upward velocity `v0`. Gravity subtracts downward speed as time
passes, described by `v = v0 - g * t`. The game applies the same idea in small frame
steps: it first subtracts `gravity * deltaTime` from vertical velocity and then adds
`verticalVelocity * deltaTime` to height. In short form, the position update is
`y = y0 + v * dt`.

At the top of the jump, vertical velocity has fallen to zero. Combining that fact
with the constant-gravity motion equations gives:

```text
maxHeight = jumpVelocity^2 / (2 * gravity)
```

With a jump velocity of 7 and gravity of 20, the theoretical maximum height is
`49 / 40`, or `1.225` world units above the road. Numerical frame steps produce a
close approximation, and landing clamps small below-ground overshoot back to zero.

## Phase 5 player states

`PlayerState` allows exactly one of `Running`, `Jumping`, or `Sliding` at a time. A
state machine makes allowed transitions explicit: jumping and sliding can start only
from Running, and each action returns to Running when it finishes.

Several independent flags such as `isJumping`, `isSliding`, and `isRunning` could
accidentally become true together and create contradictory behavior. One enum cannot
represent those invalid combinations, which keeps updates and future collision
bounds easier to reason about.

## Phase 6 AABB overlap

An axis-aligned bounding box, or **AABB**, stores minimum and maximum coordinates on
the X, Y, and Z axes. Two boxes overlap only if their numeric ranges overlap on all
three axes. For example, a player X range of `[-0.3, 0.3]` overlaps an obstacle X
range of `[-0.8, 0.8]`. If their Y and Z ranges also overlap, the complete boxes
collide. If the player's maximum Z were `-10.5` and the obstacle's minimum Z were
`-10.0`, there would be a gap on Z and therefore no collision.

Phase 6 uses overlap only to show `HIT` in the title. It does not stop the run or
apply a gameplay consequence.

## Fair rows and cleanup

Each generated row occupies one or two unique lanes. Because the track has three
lanes, at least one lane is always free. This guarantee prevents the random generator
from producing an unavoidable wall and keeps every row fair with the controls that
currently exist.

Obstacles behind the player can no longer be seen or reached. Despawning them avoids
keeping old meshes and collision boxes forever, so memory use and per-frame drawing
remain bounded during an endless run.

## Seeded pseudo-random generation

A pseudo-random generator produces a sequence of values from an initial **seed**.
Using the same seed produces the same row gaps, occupied lanes, and obstacle types,
which makes a bug reproducible during debugging. Changing the seed produces a
different deterministic sequence. The configuration can also use an operating-system
seed when a different sequence is preferred on every run.

## Phase 7 coin collection

Coins reuse the same AABB overlap function as obstacles. Each uncollected coin has a
small box around its visible disc. When that box overlaps the player's current box,
the coin is marked collected and the total increases. Marking it first prevents the
same coin from being counted again on the next frame.

Coins rotate around their vertical axis using elapsed time. Time-based rotation has
the same speed at different frame rates, while frame-count-based rotation would spin
faster on a computer that renders more frames each second. Rotation also makes a thin
disc remain visually noticeable as the camera approaches it.

## Phase 7 cylinder mesh

The coin begins as a cylinder whose axis points along Z, so its circular faces stand
upright toward the running direction. The mesh creates one center vertex and a ring
of 16 vertices for each circular face. Triangles connect each center to neighboring
ring vertices. A separate pair of vertices at every ring position forms the curved
rim with outward-facing normals.

Using separate face and rim vertices is important because the flat faces need Z-axis
normals while the rim needs radial normals. Sharing those vertices would blend the
normals and make the coin edge look incorrectly rounded into its faces.

## Phase 8 OBJ, MTL, and texture coordinates

An **OBJ** file stores vertex positions, optional vertex normals, texture coordinates
and faces. A face refers to indices in those lists. The loader triangulates faces so
OpenGL receives triangles, and it computes a flat face normal when the file does not
provide one.

An **MTL** file describes materials referenced by an OBJ. It can provide a diffuse
color and a `map_Kd` path to a diffuse texture. Material paths are resolved relative
to the material location, with `assets/textures/` checked for the shared Kenney
colormap. Missing files produce warnings and use a fallback diffuse color.

Texture coordinates, also called **UVs**, map a model vertex to a location in a 2D
image. `stb_image` decodes the image on the CPU. OpenGL then stores it in a texture,
creates smaller mipmap levels for distant rendering, and samples it in the fragment
shader. The sampled color is multiplied by the existing ambient and diffuse light.

## Phase 8 fog and sky

Distance fog measures how far each fragment is from the camera and blends its lit
color toward the horizon color between `fogStart` and `fogEnd`. New scenery is
created at the fully fogged distance, so it fades into view instead of visibly
popping into existence.

The sky is drawn first as a full-screen gradient. Depth writing is disabled during
that draw because the sky should fill color pixels without claiming any depth. Depth
testing and writing are restored afterward, allowing the track, gameplay objects,
and scenery to appear in front of the sky normally.

## Phase 9 game state machine

`GameState` has two mutually exclusive values: `Playing` and `GameOver`. While the
state is Playing, input can move the player and the normal update functions advance
movement, spawning, coin rotation, and scenery. The first obstacle overlap changes
the state to GameOver. Because the transition happens once, the result message is
also printed exactly once instead of being repeated every frame.

GameOver skips simulation updates but still polls input and renders the existing
scene. Skipping updates freezes the player, camera, obstacles, coins, and scenery at
the collision moment. Continuing to render gives the player a stable view of what
happened, while continued input processing allows `R` to restart and Escape to quit.

The `reset()` methods restore the per-run values inside `Player`, `SpawnManager`,
and `SceneryManager`. This is cleaner than recreating the whole game because each
class remains responsible for its own state. It also preserves shared models,
shaders, and GPU meshes while clearing dynamic obstacles, coins, and decorations,
so a restart has no leftover objects and does not reload assets.

## Phase 9 screen-space UI

An orthographic projection maps UI coordinates directly to framebuffer pixels. It
does not apply perspective, so a letter at the top-left keeps the same screen shape
regardless of the 3D camera. The projection is rebuilt when the framebuffer size
changes, and the text scale is derived from its height so the overlay remains
readable at different window sizes.

Alpha blending combines a source color with the color already on screen. The
game-over panel uses partial alpha, which darkens the frozen scene without hiding it
completely. UI rendering disables depth testing because the overlay must appear in
front of the 3D scene, then restores depth testing for the next frame.

The built-in pixel font stores each 5-by-7 character as seven five-bit rows. Every
set bit becomes a small quad made from two triangles. Because both the glyph data
and geometry construction are in the program, the overlay needs no font files or
additional text-rendering library.

## Phase 10 limited mouse look

GLFW reports cursor positions through a callback. Subtracting the previous position
from the new position produces a mouse delta: how far the mouse moved since the last
event. The first callback only establishes a reference position, because treating it
as movement would cause a large initial camera jump.

Yaw turns the view left or right around the vertical axis. Pitch turns it upward or
downward. Mouse deltas change target yaw and pitch offsets, which are clamped to the
small assignment limits before the camera smoothly approaches them. The offsets
only alter the view direction; the player's lane, position, bounds, and collision
tests remain unchanged. Optional recentering gradually returns the target offsets to
zero while the mouse is still.

## Phase 11 speed-responsive music

Digital audio is stored as samples measured at a sample rate, such as 48,000 sample
frames per second. Playback pitch changes how quickly those samples are consumed.
A pitch of `2.0` reads them about twice as quickly, raising the tone and shortening
the musical timing, similar to speeding up a tape. The runner maps player speed to a
bounded target pitch and smooths changes so small frame-to-frame speed differences
do not produce audible jitter.

`AudioManager` owns the miniaudio engine, music sound, and generated fallback data.
Keeping audio in one RAII class guarantees reverse-order cleanup, isolates missing
hardware or file failures from gameplay, and keeps Game focused on coordinating
state changes such as pause, restart, pitch updates, and mute input.

