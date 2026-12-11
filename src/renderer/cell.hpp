#pragma once
#include <memory>
#include "glm/glm.hpp"

class Shader;
class CellMesh;
class Cell {
public:
	Cell();

	~Cell();

	[[nodiscard]]
	uint32_t vbo() const;

	void setupInstancing() const;

	void render(const glm::mat4& view, const glm::mat4& projection) const;

private:
	std::unique_ptr<CellMesh> mMesh;
	std::unique_ptr<Shader> mShader;
};


