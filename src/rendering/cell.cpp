#include "cell.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "shader.hpp"
#include "mesh/cellMesh.h"
#include "../config/config.hpp"

Cell::Cell() {
	std::vector<float> vertices;

	auto addFace = [&](glm::vec3 normal,
	                   const glm::vec3 a,
	                   const glm::vec3 b,
	                   const glm::vec3 c,
	                   const glm::vec3 d) {
		constexpr glm::vec2 uv[] = {
			{0.0f, 0.0f},
			{1.0f, 0.0f},
			{1.0f, 1.0f},
			{0.0f, 1.0f}
		};

		auto addVertex = [&](glm::vec3 position, const int index) {
			vertices.insert(
				vertices.end(), {
					position.x, position.y, position.z,
					normal.x, normal.y, normal.z,
					uv[index].x, uv[index].y
				});
		};

		// First triangle
		addVertex(a, 0);
		addVertex(b, 1);
		addVertex(c, 2);

		// Second triangle
		addVertex(a, 0);
		addVertex(c, 2);
		addVertex(d, 3);
	};

	// Front
	addFace({0, 0, 1},
	        {-0.5f, -0.5f, 0.5f},
	        {0.5f, -0.5f, 0.5f},
	        {0.5f, 0.5f, 0.5f},
	        {-0.5f, 0.5f, 0.5f});

	// Back
	addFace({0, 0, -1},
	        {0.5f, -0.5f, -0.5f},
	        {-0.5f, -0.5f, -0.5f},
	        {-0.5f, 0.5f, -0.5f},
	        {0.5f, 0.5f, -0.5f});

	// Right
	addFace({1, 0, 0},
	        {0.5f, -0.5f, 0.5f},
	        {0.5f, -0.5f, -0.5f},
	        {0.5f, 0.5f, -0.5f},
	        {0.5f, 0.5f, 0.5f});

	// Left
	addFace({-1, 0, 0},
	        {-0.5f, -0.5f, -0.5f},
	        {-0.5f, -0.5f, 0.5f},
	        {-0.5f, 0.5f, 0.5f},
	        {-0.5f, 0.5f, -0.5f});

	// Top
	addFace({0, 1, 0},
	        {-0.5f, 0.5f, 0.5f},
	        {0.5f, 0.5f, 0.5f},
	        {0.5f, 0.5f, -0.5f},
	        {-0.5f, 0.5f, -0.5f});

	// Bottom
	addFace({0, -1, 0},
	        {-0.5f, -0.5f, -0.5f},
	        {0.5f, -0.5f, -0.5f},
	        {0.5f, -0.5f, 0.5f},
	        {-0.5f, -0.5f, 0.5f});

	mMesh = std::make_unique<CellMesh>(vertices);
	mMesh->setup();

	mShader = std::make_unique<Shader>("shaders/cell.vert", "shaders/cell.frag");
}

Cell::~Cell() = default;

uint32_t Cell::vbo() const {
	return mMesh->ibo();
}

void Cell::setupInstancing() const {
	mMesh->setupInstancing(CELL_COUNT);
}

void Cell::render(const glm::mat4& view, const glm::mat4& projection) const {
	mShader->activate();
	mShader->setMat4("view", view);
	mShader->setMat4("projection", projection);
	mMesh->drawInstanced(CELL_COUNT);
}
