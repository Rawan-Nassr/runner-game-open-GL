#include "world/Sky.h"

#include <glad/gl.h>

Sky::Sky()
    : shader_("shaders/sky.vert", "shaders/sky.frag")
{
    // Core OpenGL requires a VAO even when the vertex shader generates positions
    // from gl_VertexID and no vertex buffer is needed.
    glGenVertexArrays(1, &vao_);
}

Sky::~Sky()
{
    if (vao_ != 0)
    {
        glDeleteVertexArrays(1, &vao_);
    }
}

void Sky::draw() const
{
    // Drawing first fills every color pixel. Disabling depth writes prevents the
    // full-screen triangle from blocking the 3D world drawn afterward.
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);
    shader_.use();
    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
}

