#include "skybox.hpp"
#include <string>
#include <vector>
#include "shader.hpp"
#include "texture.hpp"
#include "mesh/skyboxMesh.hpp"
#include "../io/filesystem.hpp"

using namespace std::literals;

Skybox::Skybox() {
    mShader = std::make_unique<Shader>("shaders/skybox.vert", "shaders/skybox.frag");

	const std::vector faces = {
    	fs::resolvePath("assets/skybox/right.jpg"sv),
    	fs::resolvePath("assets/skybox/left.jpg"sv),
		fs::resolvePath("assets/skybox/top.jpg"sv),
        fs::resolvePath("assets/skybox/bottom.jpg"sv),
        fs::resolvePath("assets/skybox/front.jpg"sv),
        fs::resolvePath("assets/skybox/back.jpg"sv)
    };

    std::vector<Texture> textures = {{.id = texture::loadCubemap(faces), .name = "skybox", .path = "skybox.jpg"}};

    std::vector vertices = {
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        -1.0f,  1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f,  1.0f
};

    mShader->activate();
    mShader->setInt(textures[0].name, 0);

    mMesh = std::make_unique<SkyboxMesh>(vertices, textures);
    mMesh->setup();
}

Skybox::~Skybox() = default;

void Skybox::render(const glm::mat4& view, const glm::mat4& projection) const {
    mShader->activate();
    mShader->setMat4("view", view);
    mShader->setMat4("projection", projection);

    mMesh->draw();
}
