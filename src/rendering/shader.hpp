#pragma once
#include <string>
#include "glm/glm.hpp"
#include "glad/glad.h"

class Shader {
public:
    Shader(std::string_view vertexPath, std::string_view fragmentPath);

    ~Shader();

    [[nodiscard]]
	GLuint getId() const { return mID; };

    // use/activate the shader
    void activate() const;

    // utility uniform functions
    void setBool(std::string_view name, bool value) const;

    void setInt(std::string_view name, int value) const;

    void setFloat(std::string_view name, float value) const;

    void setVec2(std::string_view name, const glm::vec2& value) const;

    void setVec2(std::string_view name, float x, float y) const;

    void setVec3(std::string_view name, const glm::vec3& value) const;

    void setVec3(std::string_view name, float x, float y, float z) const;

    void setVec4(std::string_view name, const glm::vec4& value) const;

    void setVec4(std::string_view name, float x, float y, float z, float w) const;

    void setMat2(std::string_view name, const glm::mat2& mat) const;

    void setMat3(std::string_view name, const glm::mat3& mat) const;

    void setMat4(std::string_view name, const glm::mat4& mat) const;

private:
    static GLuint createShader(const std::string& source, GLuint type);

    GLuint linkShader(GLuint vertex, GLuint fragment);

    // the program ID
    GLuint mID{};
};