#include "graphics/Shader.h"

#include <glad/gl.h>
#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

namespace
{
std::string readTextFile(const std::string& path)
{
    std::ifstream file(path);
    if (!file)
    {
        throw std::runtime_error("Could not open shader file: " + path);
    }

    // Reading through a stream preserves the shader exactly as written, including
    // line breaks that make compiler error line numbers useful.
    std::ostringstream contents;
    contents << file.rdbuf();
    return contents.str();
}

unsigned int compileShader(
    const unsigned int shaderType,
    const std::string& source,
    const std::string& path,
    const char* const readableType)
{
    const unsigned int shaderId = glCreateShader(shaderType);
    if (shaderId == 0)
    {
        throw std::runtime_error(
            std::string("OpenGL could not create the ") + readableType + " shader");
    }

    const char* const sourcePointer = source.c_str();
    glShaderSource(shaderId, 1, &sourcePointer, nullptr);
    glCompileShader(shaderId);

    int compilationSucceeded = 0;
    glGetShaderiv(shaderId, GL_COMPILE_STATUS, &compilationSucceeded);
    if (compilationSucceeded == GL_TRUE)
    {
        return shaderId;
    }

    int logLength = 0;
    glGetShaderiv(shaderId, GL_INFO_LOG_LENGTH, &logLength);
    std::vector<char> log(static_cast<std::size_t>(logLength > 0 ? logLength : 1));
    glGetShaderInfoLog(shaderId, logLength, nullptr, log.data());

    // Print the complete driver message before throwing so shader syntax and line
    // numbers remain visible even when the exception is caught in main.
    std::cerr << readableType << " shader compilation failed for " << path << ":\n"
              << log.data() << '\n';

    glDeleteShader(shaderId);
    throw std::runtime_error(std::string(readableType) + " shader compilation failed");
}
} // namespace

Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath)
{
    const std::string vertexSource = readTextFile(vertexPath);
    const std::string fragmentSource = readTextFile(fragmentPath);

    const unsigned int vertexShader =
        compileShader(GL_VERTEX_SHADER, vertexSource, vertexPath, "Vertex");

    unsigned int fragmentShader = 0;
    try
    {
        fragmentShader =
            compileShader(GL_FRAGMENT_SHADER, fragmentSource, fragmentPath, "Fragment");
    }
    catch (...)
    {
        // The constructor cannot rely on the destructor when construction fails,
        // so release the vertex shader before forwarding the original error.
        glDeleteShader(vertexShader);
        throw;
    }

    programId_ = glCreateProgram();
    if (programId_ == 0)
    {
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        throw std::runtime_error("OpenGL could not create a shader program");
    }

    glAttachShader(programId_, vertexShader);
    glAttachShader(programId_, fragmentShader);
    glLinkProgram(programId_);

    // Once linking finishes, the program owns the compiled result and the two
    // separate shader objects are no longer needed, even if linking failed.
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    int linkingSucceeded = 0;
    glGetProgramiv(programId_, GL_LINK_STATUS, &linkingSucceeded);
    if (linkingSucceeded != GL_TRUE)
    {
        int logLength = 0;
        glGetProgramiv(programId_, GL_INFO_LOG_LENGTH, &logLength);
        std::vector<char> log(static_cast<std::size_t>(logLength > 0 ? logLength : 1));
        glGetProgramInfoLog(programId_, logLength, nullptr, log.data());

        std::cerr << "Shader program linking failed:\n" << log.data() << '\n';

        glDeleteProgram(programId_);
        programId_ = 0;
        throw std::runtime_error("Shader program linking failed");
    }
}

Shader::~Shader()
{
    if (programId_ != 0)
    {
        glDeleteProgram(programId_);
    }
}

Shader::Shader(Shader&& other) noexcept
    : programId_(std::exchange(other.programId_, 0))
{
}

Shader& Shader::operator=(Shader&& other) noexcept
{
    if (this != &other)
    {
        if (programId_ != 0)
        {
            glDeleteProgram(programId_);
        }
        programId_ = std::exchange(other.programId_, 0);
    }
    return *this;
}

void Shader::use() const
{
    glUseProgram(programId_);
}

void Shader::setMat4(const std::string& name, const glm::mat4& value) const
{
    const int location = glGetUniformLocation(programId_, name.c_str());
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::setVec3(const std::string& name, const glm::vec3& value) const
{
    const int location = glGetUniformLocation(programId_, name.c_str());
    glUniform3fv(location, 1, glm::value_ptr(value));
}

void Shader::setFloat(const std::string& name, const float value) const
{
    const int location = glGetUniformLocation(programId_, name.c_str());
    glUniform1f(location, value);
}

void Shader::setInt(const std::string& name, const int value) const
{
    const int location = glGetUniformLocation(programId_, name.c_str());
    glUniform1i(location, value);
}

void Shader::setBool(const std::string& name, const bool value) const
{
    setInt(name, value ? 1 : 0);
}

