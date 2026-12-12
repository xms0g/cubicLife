#pragma once
#include <vector>
#include <string>
#include <string_view>
#include "glad/glad.h"

struct Texture {
    GLuint id;
    std::string name;
    std::string path;
};

namespace texture {
GLuint load(std::string_view path);

GLuint loadCubemap(const std::vector <std::string>& faces);
}
