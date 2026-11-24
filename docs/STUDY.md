# Project Study Notes

Phase 0 established the application shell, and Phase 1 verified the rendering path
with a temporary cube. Phase 2 replaces that test cube with a first-person camera
and a repeated three-lane road. There is still no movement, lane switching,
obstacles, collision, or scoring system.

## Why these libraries?

- **GLFW** creates the native window, OpenGL context, and delivers input events.
- **glad** loads OpenGL function pointers for the requested OpenGL 3.3 core API.
- **GLM** provides the vectors and matrices used to transform the Phase 1 cube.

`FetchContent` downloads these dependencies during CMake configuration. Version tags
are pinned so everyone on the team builds against the same library versions.

## Future asset loading

**tinyobjloader** will parse Wavefront OBJ model files and their material data in a
later phase. **stb_image** will decode image files into pixel data that OpenGL can
use for textures. Both dependencies are available to the build but remain unused in
Phase 1.

## Ownership and RAII

`Game` directly owns `Window`. `Window` initializes GLFW and creates the native
window in its constructor; its destructor destroys the window and terminates GLFW.
This is RAII: a resource's lifetime follows the lifetime of a C++ object. If startup
fails, the constructor cleans up anything it acquired before throwing an exception.

Copying `Window` is forbidden because its GLFW handle has one owner. Otherwise two
objects could attempt to destroy the same handle.

## The frame loop

Every frame measures `deltaTime` with `std::chrono::steady_clock`. A steady clock is
used because wall-clock corrections cannot make it jump. Later simulation code can
multiply changes by `deltaTime` so movement does not depend on frame rate.

The Phase 1 loop clears the color and depth buffers, draws the rotating cube,
presents it with `swapBuffers()`, and lets GLFW process operating-system events with
`pollEvents()`. Pressing Escape sets GLFW's close flag, which ends the loop naturally.

## Reserved speed formula

`Config::speedA` and `Config::speedB` are both placeholders with value `1.0`. A later
phase may use them in the required velocity formula:

```text
v = a * t * (1 + sin(b * t))
```

The formula is documented but intentionally not implemented in Phase 0.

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
view. When movement is added in a later phase, the same segment-index calculation
can advance with the player, creating an endless road without storing infinite
geometry. Alternating road shades make the segment boundaries visible.

