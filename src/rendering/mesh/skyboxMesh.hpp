#pragma once
#include <vector>
#include "baseMesh.hpp"
#include "../texture.hpp"

class SkyboxMesh final : public BaseMesh, public IDraw {
public:
    SkyboxMesh(std::vector<float>& vertices, const std::vector<Texture>& textures);

	~SkyboxMesh() override;

    void setup() override;

    // render the mesh
    void draw() override;
};


