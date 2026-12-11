#pragma once
#include <unordered_map>
#include "shader.hpp"

class Skybox;
class Cell;
class Renderer {
public:
    Renderer();

	~Renderer();

	[[nodiscard]]
	GLuint vbo() const;

    void render(const glm::mat4& view, const glm::mat4& projection) const;

private:
    std::unique_ptr<Skybox> mSkybox;
	std::unique_ptr<Cell> mCell;
};
