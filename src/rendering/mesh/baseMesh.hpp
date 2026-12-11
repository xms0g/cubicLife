#pragma once
#include <vector>
#include "glad/glad.h"
#include "../texture.hpp"

class IDraw {
public:
	virtual ~IDraw() = default;

	virtual void draw() = 0;
};

class IDrawInstance {
public:
	virtual ~IDrawInstance() = default;

	virtual void drawInstanced(GLsizei count) = 0;
};

class BaseMesh {
public:
    BaseMesh(std::vector<float>& vertices, std::vector<Texture> textures) :
            mVertices(std::move(vertices)),
            mTextures(std::move(textures)) {}

    virtual ~BaseMesh() {
        glDeleteVertexArrays(1, &mVAO);
    	glDeleteBuffers(1, &mVBO);

        for (auto& texture: mTextures) {
            glDeleteTextures(1, &texture.id);

        }
    }

    virtual void setup() = 0;

protected:
    GLuint mVAO{};
    GLuint mVBO{};
    // mesh Data
    std::vector<float> mVertices;
    std::vector<Texture> mTextures;
};
