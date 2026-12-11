#pragma once
#include <vector>
#include "baseMesh.hpp"
#include "../texture.hpp"

class CellMesh final : public BaseMesh, public IDrawInstance {
public:
    explicit CellMesh(std::vector<float>& vertices);

	[[nodiscard]]
	GLuint ibo() const;

    // initializes all the buffer objects/arrays
    void setup() override;

    void setupInstancing(GLsizeiptr count);

    void draw() override;

    void drawInstanced(GLsizei count) override;

private:
    GLuint mIBO{};
};