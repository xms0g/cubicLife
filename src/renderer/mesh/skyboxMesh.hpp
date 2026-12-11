#pragma once
#include <vector>
#include "IMesh.hpp"
#include "../texture.hpp"

class SkyboxMesh final : public IMesh {
public:
    SkyboxMesh(std::vector<float>& vertices, const std::vector<Texture>& textures);

    void setup() override;

    // render the mesh
    void draw() override;
};


