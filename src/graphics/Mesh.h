#pragma once

#include <glm/vec3.hpp>
#include <glm/vec2.hpp>

#include <vector>

struct Vertex final
{
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec3 color;
    glm::vec2 textureCoordinates{0.0F, 0.0F};
};

class Mesh final
{
public:
    Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    ~Mesh();

    // VAO, VBO, and EBO names refer to unique GPU resources. Moving transfers their
    // ownership; copying is disabled to prevent double deletion.
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    void draw() const;

private:
    void release();

    unsigned int vao_ = 0;
    unsigned int vbo_ = 0;
    unsigned int ebo_ = 0;
    int indexCount_ = 0;
};

