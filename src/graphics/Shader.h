#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

#include <string>

class Shader final
{
public:
    Shader(const std::string& vertexPath, const std::string& fragmentPath);
    ~Shader();

    // An OpenGL program has one owner. Copying would make two Shader objects delete
    // the same program, while moving safely transfers that single ownership.
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    void use() const;

    void setMat4(const std::string& name, const glm::mat4& value) const;
    void setVec3(const std::string& name, const glm::vec3& value) const;
    void setFloat(const std::string& name, float value) const;
    void setInt(const std::string& name, int value) const;
    void setBool(const std::string& name, bool value) const;

private:
    unsigned int programId_ = 0;
};

