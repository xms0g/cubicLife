#include "cellMesh.h"
#include "glm/glm.hpp"

CellMesh::CellMesh(std::vector<float>& vertices) : BaseMesh(vertices, {}) {
}

GLuint CellMesh::ibo() const {
	return mIBO;
}

void CellMesh::setup() {
	// create vao
	glGenVertexArrays(1, &mVAO);
	glBindVertexArray(mVAO);

	// create buffers
	glGenBuffers(1, &mVBO);

	// bind the buffer to be used
	glBindBuffer(GL_ARRAY_BUFFER, mVBO);
	glBufferData(GL_ARRAY_BUFFER, mVertices.size() * sizeof(float), mVertices.data(), GL_STATIC_DRAW);

	// Set the vertex attribute pointers

	// vertex Positions
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), static_cast<void*>(nullptr));
	glEnableVertexAttribArray(0);

	// vertex Normals
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	// vertex texture coords
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	glBindVertexArray(0);
}

void CellMesh::setupInstancing(const GLsizeiptr count) {
	glBindVertexArray(mVAO);

	glGenBuffers(1, &mIBO);
	glBindBuffer(GL_ARRAY_BUFFER, mIBO);

	glBufferData(
		GL_ARRAY_BUFFER,
		count * sizeof(glm::vec4),
		nullptr,
		GL_DYNAMIC_DRAW
	);

	// float4: xyz = position, w = alive
	glEnableVertexAttribArray(3);

	glVertexAttribPointer(
		3,
		4,
		GL_FLOAT,
		GL_FALSE,
		sizeof(glm::vec4),
		nullptr
	);

	glVertexAttribDivisor(3, 1);

	glBindVertexArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void CellMesh::draw() {
	glBindVertexArray(mVAO);
	glDrawArrays(
		GL_TRIANGLES,
		0,
		36
	);
	glBindVertexArray(0);
}

void CellMesh::drawInstanced(const GLsizei count) {
	// draw mesh
	glBindVertexArray(mVAO);
	glDrawArraysInstanced(
		GL_TRIANGLES,
		0,
		36,
		count
	);
	glBindVertexArray(0);
}
