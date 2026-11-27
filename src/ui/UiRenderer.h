#pragma once

#include "graphics/Shader.h"

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

#include <array>
#include <cstdint>
#include <string>

class UiRenderer final
{
public:
    UiRenderer();
    ~UiRenderer();

    // The VAO and VBO are unique OpenGL resources, so copying or moving the UI
    // renderer would make their ownership unclear.
    UiRenderer(const UiRenderer&) = delete;
    UiRenderer& operator=(const UiRenderer&) = delete;
    UiRenderer(UiRenderer&&) = delete;
    UiRenderer& operator=(UiRenderer&&) = delete;

    void drawPlaying(int coinCount, int framebufferWidth, int framebufferHeight);
    void drawGameOver(int coinCount, int framebufferWidth, int framebufferHeight);

private:
    using Glyph = std::array<std::uint8_t, 7>;

    static Glyph glyphFor(char character);
    static float textWidth(const std::string& text, float pixelSize);

    void begin(int framebufferWidth, int framebufferHeight);
    void end();
    void updateProjection(int framebufferWidth, int framebufferHeight);
    void drawText(
        const std::string& text,
        float x,
        float y,
        float pixelSize,
        const glm::vec3& color,
        float alpha = 1.0F);
    void drawRectangle(
        float x,
        float y,
        float width,
        float height,
        const glm::vec3& color,
        float alpha);

    Shader shader_;
    unsigned int vao_ = 0;
    unsigned int vbo_ = 0;
    int projectionWidth_ = 0;
    int projectionHeight_ = 0;
    glm::mat4 projection_{1.0F};
};
