#pragma once
#include <unordered_map>
#include "shader.hpp"
#include "skybox.hpp"

class Renderer {
public:
    Renderer();

	[[nodiscard]] GLuint vbo() const {
		return mPointVBO;
	}

    void render(const glm::mat4& view, const glm::mat4& projection) const;

private:
    std::unique_ptr<Skybox> mSkybox;
	std::unique_ptr<Shader> cellShader;
	GLuint mPointVAO = 0;
	GLuint mPointVBO = 0;
};
