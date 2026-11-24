#include "graphics/Texture.h"

#include <glad/gl.h>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <iostream>
#include <stdexcept>
#include <utility>

Texture::Texture(const std::string& path, const bool flipVertically)
{
    // OBJ UV coordinates use a bottom-left convention while image rows usually
    // begin at the top. Flipping during load keeps the shader and mesh data simple.
    stbi_set_flip_vertically_on_load(flipVertically ? 1 : 0);

    int width = 0;
    int height = 0;
    int channelCount = 0;
    unsigned char* pixels =
        stbi_load(path.c_str(), &width, &height, &channelCount, 0);
    if (pixels == nullptr)
    {
        std::cerr << "Warning: texture could not be loaded: " << path
                  << " (" << stbi_failure_reason() << ")\n";
        throw std::runtime_error("Texture load failed");
    }

    unsigned int format = GL_RGB;
    if (channelCount == 1)
    {
        format = GL_RED;
    }
    else if (channelCount == 4)
    {
        format = GL_RGBA;
    }

    glGenTextures(1, &textureId_);
    glBindTexture(GL_TEXTURE_2D, textureId_);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        static_cast<int>(format),
        width,
        height,
        0,
        format,
        GL_UNSIGNED_BYTE,
        pixels);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glBindTexture(GL_TEXTURE_2D, 0);
    stbi_image_free(pixels);
}

Texture::~Texture()
{
    if (textureId_ != 0)
    {
        glDeleteTextures(1, &textureId_);
    }
}

Texture::Texture(Texture&& other) noexcept
    : textureId_(std::exchange(other.textureId_, 0))
{
}

Texture& Texture::operator=(Texture&& other) noexcept
{
    if (this != &other)
    {
        if (textureId_ != 0)
        {
            glDeleteTextures(1, &textureId_);
        }
        textureId_ = std::exchange(other.textureId_, 0);
    }
    return *this;
}

void Texture::bind(const unsigned int unit) const
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, textureId_);
}

