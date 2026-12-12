#pragma once
#include <unordered_map>
#include "shader.hpp"

class Camera;
class Skybox;
class Cell;
class Renderer {
public:
    Renderer();

	~Renderer();

	[[nodiscard]]
	GLuint vbo() const;

    void render(const Camera& cam) const;

private:
    std::unique_ptr<Skybox> mSkybox;
	std::unique_ptr<Cell> mCell;
};
