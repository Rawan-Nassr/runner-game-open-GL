#include "ui/UiRenderer.h"

#include <glad/gl.h>
#include <glm/ext/matrix_clip_space.hpp>

#include <algorithm>
#include <string>
#include <vector>

namespace
{
void appendQuad(
    std::vector<float>& vertices,
    const float left,
    const float top,
    const float right,
    const float bottom)
{
    // Two triangles form one independent pixel quad. Keeping only positions in the
    // dynamic buffer makes the built-in font small and easy to inspect.
    const float quad[] = {
        left, top,
        right, top,
        right, bottom,
        left, top,
        right, bottom,
        left, bottom};
    vertices.insert(vertices.end(), quad, quad + 12);
}
} // namespace

UiRenderer::UiRenderer()
    : shader_("shaders/ui.vert", "shaders/ui.frag")
{
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0,
        2,
        GL_FLOAT,
        GL_FALSE,
        static_cast<int>(2 * sizeof(float)),
        nullptr);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

UiRenderer::~UiRenderer()
{
    if (vbo_ != 0)
    {
        glDeleteBuffers(1, &vbo_);
    }
    if (vao_ != 0)
    {
        glDeleteVertexArrays(1, &vao_);
    }
}

void UiRenderer::drawPlaying(
    const int coinCount,
    const int framebufferWidth,
    const int framebufferHeight)
{
    if (framebufferWidth <= 0 || framebufferHeight <= 0)
    {
        return;
    }

    begin(framebufferWidth, framebufferHeight);

    const float pixelSize =
        std::max(2.0F, static_cast<float>(framebufferHeight) / 360.0F);
    const float margin = pixelSize * 5.0F;
    const std::string text = "COINS: " + std::to_string(coinCount);

    // The offset dark copy is a shadow rather than a second font style. It keeps
    // yellow pixels readable over both bright snow and the darker road.
    drawText(
        text,
        margin + pixelSize,
        margin + pixelSize,
        pixelSize,
        glm::vec3(0.05F, 0.04F, 0.02F),
        0.90F);
    drawText(
        text,
        margin,
        margin,
        pixelSize,
        glm::vec3(1.0F, 0.84F, 0.18F));

    end();
}

void UiRenderer::drawGameOver(
    const int coinCount,
    const int framebufferWidth,
    const int framebufferHeight)
{
    if (framebufferWidth <= 0 || framebufferHeight <= 0)
    {
        return;
    }

    begin(framebufferWidth, framebufferHeight);

    drawRectangle(
        0.0F,
        0.0F,
        static_cast<float>(framebufferWidth),
        static_cast<float>(framebufferHeight),
        glm::vec3(0.015F, 0.025F, 0.06F),
        0.76F);

    const float height = static_cast<float>(framebufferHeight);
    const float width = static_cast<float>(framebufferWidth);
    const float headingPixel = std::max(3.0F, height / 105.0F);
    const float scorePixel = std::max(2.0F, height / 175.0F);
    const float instructionPixel = std::max(1.0F, height / 270.0F);

    const std::string heading = "GAME OVER";
    const std::string score = "COINS: " + std::to_string(coinCount);
    const std::string instruction = "PRESS R TO RESTART - ESC TO QUIT";

    // Centering uses the font's exact six-pixel character advance. Vertical
    // positions and pixel sizes derive from framebuffer height, so the hierarchy
    // remains proportional after a resize or on a high-DPI display.
    drawText(
        heading,
        (width - textWidth(heading, headingPixel)) * 0.5F,
        height * 0.30F,
        headingPixel,
        glm::vec3(1.0F, 0.90F, 0.28F));
    drawText(
        score,
        (width - textWidth(score, scorePixel)) * 0.5F,
        height * 0.47F,
        scorePixel,
        glm::vec3(1.0F));
    drawText(
        instruction,
        (width - textWidth(instruction, instructionPixel)) * 0.5F,
        height * 0.61F,
        instructionPixel,
        glm::vec3(0.88F, 0.92F, 1.0F));

    end();
}

void UiRenderer::begin(
    const int framebufferWidth,
    const int framebufferHeight)
{
    updateProjection(framebufferWidth, framebufferHeight);

    // UI pixels must ignore world depth. Standard source-alpha blending lets the
    // dark game-over panel reveal the frozen scene underneath it.
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    shader_.use();
    shader_.setMat4("projection", projection_);
    glBindVertexArray(vao_);
}

void UiRenderer::end()
{
    glBindVertexArray(0);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}

void UiRenderer::updateProjection(
    const int framebufferWidth,
    const int framebufferHeight)
{
    if (framebufferWidth == projectionWidth_ &&
        framebufferHeight == projectionHeight_)
    {
        return;
    }

    projectionWidth_ = framebufferWidth;
    projectionHeight_ = framebufferHeight;

    // Top-left pixel coordinates are natural for text layout. Reversing the
    // orthographic bottom and top values makes Y increase downward on the screen.
    projection_ = glm::ortho(
        0.0F,
        static_cast<float>(framebufferWidth),
        static_cast<float>(framebufferHeight),
        0.0F,
        -1.0F,
        1.0F);
}

void UiRenderer::drawText(
    const std::string& text,
    const float x,
    const float y,
    const float pixelSize,
    const glm::vec3& color,
    const float alpha)
{
    std::vector<float> vertices;
    vertices.reserve(text.size() * 5U * 7U * 12U);

    float cursorX = x;
    for (const char character : text)
    {
        const Glyph glyph = glyphFor(character);
        for (std::size_t row = 0; row < glyph.size(); ++row)
        {
            for (int column = 0; column < 5; ++column)
            {
                const std::uint8_t mask =
                    static_cast<std::uint8_t>(1U << (4 - column));
                if ((glyph[row] & mask) == 0)
                {
                    continue;
                }

                const float left = cursorX + static_cast<float>(column) * pixelSize;
                const float top = y + static_cast<float>(row) * pixelSize;
                appendQuad(
                    vertices,
                    left,
                    top,
                    left + pixelSize,
                    top + pixelSize);
            }
        }
        cursorX += pixelSize * 6.0F;
    }

    if (vertices.empty())
    {
        return;
    }

    shader_.setVec3("uiColor", color);
    shader_.setFloat("uiAlpha", alpha);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(vertices.size() * sizeof(float)),
        vertices.data(),
        GL_DYNAMIC_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, static_cast<int>(vertices.size() / 2U));
}

void UiRenderer::drawRectangle(
    const float x,
    const float y,
    const float width,
    const float height,
    const glm::vec3& color,
    const float alpha)
{
    std::vector<float> vertices;
    vertices.reserve(12U);
    appendQuad(vertices, x, y, x + width, y + height);

    shader_.setVec3("uiColor", color);
    shader_.setFloat("uiAlpha", alpha);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(vertices.size() * sizeof(float)),
        vertices.data(),
        GL_DYNAMIC_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

float UiRenderer::textWidth(const std::string& text, const float pixelSize)
{
    if (text.empty())
    {
        return 0.0F;
    }
    return (static_cast<float>(text.size()) * 6.0F - 1.0F) * pixelSize;
}

UiRenderer::Glyph UiRenderer::glyphFor(const char character)
{
    // Each five-bit row describes one line of a 5x7 glyph. Bit patterns keep the
    // complete font in source code, so UI text needs no font file or text library.
    switch (character)
    {
    case 'A': return {0b01110, 0b10001, 0b10001, 0b11111, 0b10001, 0b10001, 0b10001};
    case 'B': return {0b11110, 0b10001, 0b10001, 0b11110, 0b10001, 0b10001, 0b11110};
    case 'C': return {0b01111, 0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b01111};
    case 'D': return {0b11110, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b11110};
    case 'E': return {0b11111, 0b10000, 0b10000, 0b11110, 0b10000, 0b10000, 0b11111};
    case 'F': return {0b11111, 0b10000, 0b10000, 0b11110, 0b10000, 0b10000, 0b10000};
    case 'G': return {0b01110, 0b10001, 0b10000, 0b10111, 0b10001, 0b10001, 0b01110};
    case 'H': return {0b10001, 0b10001, 0b10001, 0b11111, 0b10001, 0b10001, 0b10001};
    case 'I': return {0b11111, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100, 0b11111};
    case 'J': return {0b00111, 0b00010, 0b00010, 0b00010, 0b10010, 0b10010, 0b01100};
    case 'K': return {0b10001, 0b10010, 0b10100, 0b11000, 0b10100, 0b10010, 0b10001};
    case 'L': return {0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b10000, 0b11111};
    case 'M': return {0b10001, 0b11011, 0b10101, 0b10101, 0b10001, 0b10001, 0b10001};
    case 'N': return {0b10001, 0b11001, 0b10101, 0b10011, 0b10001, 0b10001, 0b10001};
    case 'O': return {0b01110, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01110};
    case 'P': return {0b11110, 0b10001, 0b10001, 0b11110, 0b10000, 0b10000, 0b10000};
    case 'Q': return {0b01110, 0b10001, 0b10001, 0b10001, 0b10101, 0b10010, 0b01101};
    case 'R': return {0b11110, 0b10001, 0b10001, 0b11110, 0b10100, 0b10010, 0b10001};
    case 'S': return {0b01111, 0b10000, 0b10000, 0b01110, 0b00001, 0b00001, 0b11110};
    case 'T': return {0b11111, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100, 0b00100};
    case 'U': return {0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01110};
    case 'V': return {0b10001, 0b10001, 0b10001, 0b10001, 0b10001, 0b01010, 0b00100};
    case 'W': return {0b10001, 0b10001, 0b10001, 0b10101, 0b10101, 0b10101, 0b01010};
    case 'X': return {0b10001, 0b10001, 0b01010, 0b00100, 0b01010, 0b10001, 0b10001};
    case 'Y': return {0b10001, 0b10001, 0b01010, 0b00100, 0b00100, 0b00100, 0b00100};
    case 'Z': return {0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b10000, 0b11111};
    case '0': return {0b01110, 0b10001, 0b10011, 0b10101, 0b11001, 0b10001, 0b01110};
    case '1': return {0b00100, 0b01100, 0b00100, 0b00100, 0b00100, 0b00100, 0b01110};
    case '2': return {0b01110, 0b10001, 0b00001, 0b00010, 0b00100, 0b01000, 0b11111};
    case '3': return {0b11110, 0b00001, 0b00001, 0b01110, 0b00001, 0b00001, 0b11110};
    case '4': return {0b00010, 0b00110, 0b01010, 0b10010, 0b11111, 0b00010, 0b00010};
    case '5': return {0b11111, 0b10000, 0b10000, 0b11110, 0b00001, 0b00001, 0b11110};
    case '6': return {0b01110, 0b10000, 0b10000, 0b11110, 0b10001, 0b10001, 0b01110};
    case '7': return {0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b01000, 0b01000};
    case '8': return {0b01110, 0b10001, 0b10001, 0b01110, 0b10001, 0b10001, 0b01110};
    case '9': return {0b01110, 0b10001, 0b10001, 0b01111, 0b00001, 0b00001, 0b01110};
    case ':': return {0b00000, 0b00100, 0b00100, 0b00000, 0b00100, 0b00100, 0b00000};
    case '-': return {0b00000, 0b00000, 0b00000, 0b01110, 0b00000, 0b00000, 0b00000};
    case '.': return {0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00110, 0b00110};
    case ' ': return {0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000};
    default:  return {0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000};
    }
}
