#include "texture.hpp"
#include <stdexcept>
#include <format>
#include "image/stb_image.h"

unsigned int texture::load(std::string_view path) {
    GLuint textureID;

    int width, height, depth;
    unsigned char* data = stbi_load(path.data(), &width, &height, &depth, 0);

    if (!data) {
    	throw std::runtime_error(std::format("Texture failed to load at {}", path));
    }

    glGenTextures(1, &textureID);

    GLenum format{0};
    if (depth == 1)
        format = GL_RED;
    else if (depth == 3)
        format = GL_RGB;
    else if (depth == 4)
        format = GL_RGBA;

    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);

    return textureID;
}

unsigned int texture::loadCubemap(const std::vector<std::string>& faces) {
    GLuint textureID;

    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

    int width, height, depth;
    for (size_t i = 0; i < faces.size(); i++) {
        unsigned char* data = stbi_load(faces[i].data(), &width, &height, &depth, 0);

        if (!data) {
            throw std::runtime_error(std::format("Cubemap texture failed to load at {}", faces[i]));
        }

        stbi_set_flip_vertically_on_load(false);

        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);

        stbi_image_free(data);
    }

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    return textureID;
}