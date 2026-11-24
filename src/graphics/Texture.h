#pragma once

#include <string>

class Texture final
{
public:
    explicit Texture(const std::string& path, bool flipVertically = true);
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;

    void bind(unsigned int unit) const;

private:
    unsigned int textureId_ = 0;
};

