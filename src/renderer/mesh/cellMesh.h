#pragma once
#include <vector>
#include "glm/glm.hpp"
#include "IMesh.hpp"
#include "../texture.hpp"

class CellMesh final : public IMesh {
public:
    explicit CellMesh(std::vector<float>& vertices);

    // initializes all the buffer objects/arrays
    void setup() override;

    void setupInstancing(std::vector<glm::mat4>& modelMatrices);

    // render the mesh
    void draw() override;

private:
    std::vector<glm::mat4> mModelMatrices;
    GLuint mIBO{};
};