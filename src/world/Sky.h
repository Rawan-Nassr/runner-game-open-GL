#pragma once

#include "graphics/Shader.h"

class Sky final
{
public:
    Sky();
    ~Sky();

    Sky(const Sky&) = delete;
    Sky& operator=(const Sky&) = delete;

    void draw() const;

private:
    Shader shader_;
    unsigned int vao_ = 0;
};

