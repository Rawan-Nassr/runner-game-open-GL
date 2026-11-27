cmake_minimum_required(VERSION 3.20)

project(
    RunnerGame
    VERSION 0.1.0
    DESCRIPTION "Phase 11 scaffold for a three-lane OpenGL endless runner"
    LANGUAGES C CXX
)

# C++17 is required explicitly so every supported compiler uses the same language
# rules. Extensions are disabled because compiler-specific syntax would make this
# university project harder to build on another machine.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# Keep downloaded and extracted dependencies outside the generated build tree. This
# allows a clean build directory to be recreated without repeating network work.
set(
    FETCHCONTENT_BASE_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/deps"
    CACHE PATH
    "Persistent FetchContent dependency cache"
    FORCE
)

# When all pinned sources are already present, disconnected mode prevents CMake from
# contacting the network. Disable this option only when intentionally refreshing the
# dependency cache.
option(
    FETCHCONTENT_FULLY_DISCONNECTED_FRIENDLY
    "Reuse a complete deps directory without network access"
    ON
)

set(_runner_dependency_sentinels
    "${FETCHCONTENT_BASE_DIR}/glfw-src/CMakeLists.txt"
    "${FETCHCONTENT_BASE_DIR}/glm-src/CMakeLists.txt"
    "${FETCHCONTENT_BASE_DIR}/glad-src/cmake/CMakeLists.txt"
    "${FETCHCONTENT_BASE_DIR}/tinyobjloader-src/CMakeLists.txt"
    "${FETCHCONTENT_BASE_DIR}/stb-src/stb_image.h"
    "${FETCHCONTENT_BASE_DIR}/miniaudio-src/miniaudio.h"
)

set(_runner_dependencies_populated TRUE)
foreach(_sentinel IN LISTS _runner_dependency_sentinels)
    if(NOT EXISTS "${_sentinel}")
        set(_runner_dependencies_populated FALSE)
        break()
    endif()
endforeach()

if(FETCHCONTENT_FULLY_DISCONNECTED_FRIENDLY AND _runner_dependencies_populated)
    set(FETCHCONTENT_FULLY_DISCONNECTED ON)
    message(STATUS "Using the populated dependency cache at ${FETCHCONTENT_BASE_DIR}")
endif()

# These options make archive downloads tolerate slow connections while still
# reporting a connection that has stopped transferring data.
set(_runner_download_options
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    TLS_VERIFY TRUE
    TIMEOUT 300
    INACTIVITY_TIMEOUT 60
)

# The dependencies are pinned to release tags. Pinning makes a future rebuild use
# the same code instead of silently changing when an upstream default branch moves.
# Tests, examples, and documentation are disabled because this project only needs
# the libraries themselves.
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

# On Linux, selecting the X11 backend keeps the prerequisites aligned with the
# simple xorg-dev setup documented in the README. XWayland also makes this usable
# on the common Wayland desktops without pulling in a second set of build tools.
if(UNIX AND NOT APPLE)
    set(GLFW_BUILD_X11 ON CACHE BOOL "" FORCE)
    set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
endif()

FetchContent_Declare(
    glfw
    URL https://github.com/glfw/glfw/archive/refs/tags/3.4.zip
    ${_runner_download_options}
)

set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLM_BUILD_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    glm
    URL https://github.com/g-truc/glm/archive/refs/tags/1.0.1.zip
    ${_runner_download_options}
)

# glad 2 generates only the OpenGL entry points requested below. SOURCE_SUBDIR
# selects glad's CMake integration without treating its repository root as a
# normal dependency project.
FetchContent_Declare(
    glad
    URL https://github.com/Dav1dde/glad/archive/refs/tags/v2.0.8.zip
    ${_runner_download_options}
    SOURCE_SUBDIR cmake
)

# tinyobjloader provides Wavefront OBJ and MTL parsing for the scenery models. The
# release candidate tag is pinned so its public API cannot change unexpectedly.
FetchContent_Declare(
    tinyobjloader
    URL https://github.com/tinyobjloader/tinyobjloader/archive/refs/tags/v2.0.0rc13.zip
    ${_runner_download_options}
)

# stb has no release tags, so it is pinned to a specific commit. It is a header
# collection rather than a compiled library; stb_image.h decodes scenery textures.
FetchContent_Declare(
    stb
    URL https://github.com/nothings/stb/archive/6b5799bae8a1fe3792691ef4b72ae26434c3e799.zip
    ${_runner_download_options}
)

# Version 0.11.26 is pinned to keep the single-header audio API reproducible. The
# unused source subdirectory tells FetchContent to populate the archive without
# building miniaudio as a separate library because AudioManager owns its one
# MINIAUDIO_IMPLEMENTATION translation unit.
FetchContent_Declare(
    miniaudio
    URL https://github.com/mackron/miniaudio/archive/refs/tags/0.11.26.zip
    ${_runner_download_options}
    SOURCE_SUBDIR _runner_header_only
)

FetchContent_MakeAvailable(glfw glm glad tinyobjloader stb miniaudio)

# An interface target carries stb's include directory without compiling source.
# Linking it makes stb_image.h available to the texture implementation.
add_library(stb_image INTERFACE)
target_include_directories(stb_image SYSTEM INTERFACE "${stb_SOURCE_DIR}")

add_library(miniaudio_header INTERFACE)
target_include_directories(
    miniaudio_header
    SYSTEM INTERFACE "${miniaudio_SOURCE_DIR}"
)

# Request exactly the API promised by the application: desktop OpenGL 3.3 core.
# REPRODUCIBLE keeps the generated loader stable between machines.
glad_add_library(glad_gl_core_33 STATIC REPRODUCIBLE API gl:core=3.3)

add_executable(runner_game
    src/main.cpp
    src/core/Config.cpp
    src/core/Game.cpp
    src/core/Window.cpp
    src/graphics/Camera.cpp
    src/graphics/Mesh.cpp
    src/graphics/MeshFactory.cpp
    src/graphics/ModelLoader.cpp
    src/graphics/Shader.cpp
    src/graphics/Texture.cpp
    src/systems/Collision.cpp
    src/systems/AudioManager.cpp
    src/systems/InputHandler.cpp
    src/systems/SceneryManager.cpp
    src/systems/SpawnManager.cpp
    src/ui/UiRenderer.cpp
    src/world/Coin.cpp
    src/world/Decoration.cpp
    src/world/Obstacle.cpp
    src/world/Player.cpp
    src/world/Sky.cpp
    src/world/Track.cpp
)

target_include_directories(runner_game PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")

target_link_libraries(runner_game PRIVATE
    glfw
    glm::glm
    glad_gl_core_33
    tinyobjloader
    stb_image
    miniaudio_header
)

# miniaudio uses platform threads and dynamic library loading on Unix backends.
find_package(Threads REQUIRED)
target_link_libraries(runner_game PRIVATE Threads::Threads ${CMAKE_DL_LIBS})

# Warnings are useful teaching feedback, but they are not promoted to errors:
# third-party and compiler versions can legitimately differ across student PCs.
if(MSVC)
    target_compile_options(runner_game PRIVATE /W4 /permissive-)
else()
    target_compile_options(runner_game PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Shader files are runtime data rather than C++ source. Copying the complete shader
# directory beside the executable gives every generator and build configuration the
# same relative path at runtime.
add_custom_command(
    TARGET runner_game
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
            "$<TARGET_FILE_DIR:runner_game>/shaders"
    COMMENT "Copying shaders beside the runner executable"
)

# Models, materials, and textures are runtime data. Keeping the directory layout
# beside the executable also preserves relative OBJ and MTL references.
add_custom_command(
    TARGET runner_game
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:runner_game>/assets"
    COMMENT "Copying assets beside the runner executable"
)

