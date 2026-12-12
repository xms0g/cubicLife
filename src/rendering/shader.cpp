#include "shader.hpp"
#include <sstream>
#include <stdexcept>
#include "../io/filesystem.hpp"

Shader::Shader(const std::string_view vertexPath, const std::string_view fragmentPath) {
    // 1. retrieve the vertex/fragment source code from filePath
    const std::string vertexCode = fs::readFile(vertexPath);
    const std::string fragmentCode = fs::readFile(fragmentPath);

    const char* vShaderCode = vertexCode.c_str();
    const char* fShaderCode = fragmentCode.c_str();

    // vertex shader
    const GLuint vertex = createShader(&vShaderCode, GL_VERTEX_SHADER);
    // fragment Shader
    const GLuint fragment = createShader(&fShaderCode, GL_FRAGMENT_SHADER);

    linkShader(vertex, fragment);

    // delete the shaders as they're linked into our program now and no longer necessary
    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

Shader::~Shader() {
    glDeleteProgram(mID);
}

void Shader::activate() const {
    glUseProgram(mID);
}

void Shader::setBool(const std::string_view name, const bool value) const {
    glUniform1i(glGetUniformLocation(mID, name.data()), static_cast<int>(value));
}

void Shader::setInt(const std::string_view name, const int value) const {
    glUniform1i(glGetUniformLocation(mID, name.data()), value);
}

void Shader::setFloat(const std::string_view name, const float value) const {
    glUniform1f(glGetUniformLocation(mID, name.data()), value);
}

void Shader::setVec2(const std::string_view name, const glm::vec2& value) const {
    glUniform2fv(glGetUniformLocation(mID, name.data()), 1, &value[0]);
}

void Shader::setVec2(const std::string_view name, const float x, const float y) const {
    glUniform2f(glGetUniformLocation(mID, name.data()), x, y);
}

void Shader::setVec3(const std::string_view name, const glm::vec3& value) const {
    glUniform3fv(glGetUniformLocation(mID, name.data()), 1, &value[0]);
}

void Shader::setVec3(const std::string_view name, const float x, const float y, const float z) const {
    glUniform3f(glGetUniformLocation(mID, name.data()), x, y, z);
}

void Shader::setVec4(const std::string_view name, const glm::vec4& value) const {
    glUniform4fv(glGetUniformLocation(mID, name.data()), 1, &value[0]);
}

void Shader::setVec4(const std::string_view name, const float x, const float y, const float z, const float w) const {
    glUniform4f(glGetUniformLocation(mID, name.data()), x, y, z, w);
}

void Shader::setMat2(const std::string_view name, const glm::mat2& mat) const {
    glUniformMatrix2fv(glGetUniformLocation(mID, name.data()), 1, GL_FALSE, &mat[0][0]);
}

void Shader::setMat3(const std::string_view name, const glm::mat3& mat) const {
    glUniformMatrix3fv(glGetUniformLocation(mID, name.data()), 1, GL_FALSE, &mat[0][0]);
}

void Shader::setMat4(const std::string_view name, const glm::mat4& mat) const {
    glUniformMatrix4fv(glGetUniformLocation(mID, name.data()), 1, GL_FALSE, &mat[0][0]);
}

GLuint Shader::createShader(const char** source, const GLuint type) {
    const GLuint shader = glCreateShader(type);

    glShaderSource(shader, 1, source, nullptr);
    glCompileShader(shader);

    // Check compile errors
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        std::string infoLog;
        GLint maxLength = 0;

        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &maxLength);
        infoLog.resize(maxLength);

        glGetShaderInfoLog(shader, maxLength, nullptr, infoLog.data());
        // The program is useless now. So delete it.
        glDeleteShader(shader);

        throw std::runtime_error(std::string("ERROR::SHADER_COMPILATION_ERROR:") + "\n" + infoLog);
    }

    return shader;
}

GLuint Shader::linkShader(const GLuint vertex, const GLuint fragment) {
    mID = glCreateProgram();

    glAttachShader(mID, vertex);
    glAttachShader(mID, fragment);

    glLinkProgram(mID);

    // Check linking errors
    GLint success;
    glGetProgramiv(mID, GL_LINK_STATUS, &success);

    if (!success) {
        std::string infoLog;
        GLint maxLength = 0;

        glGetProgramiv(mID, GL_INFO_LOG_LENGTH, &maxLength);
        infoLog.resize(maxLength);

        glGetProgramInfoLog(mID, maxLength, nullptr, infoLog.data());
        // The program is useless now. So delete it.
        glDeleteShader(mID);

        throw std::runtime_error(std::string("ERROR::PROGRAM_LINKING_ERROR:") + "\n" + infoLog);
    }

    return mID;
}