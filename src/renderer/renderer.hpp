#pragma once
#include <unordered_map>
#include "shader.hpp"
#include "skybox.hpp"
#include "window.hpp"
#include "gui.hpp"
#include "mesh/cellMesh.h"


class Window;
class Gui;
class Renderer {
public:
    Renderer();

    std::unique_ptr<Window>& window() {
        return mWindow;
    }

    std::unique_ptr<Gui>& gui() {
        return mGui;
    }

	[[nodiscard]] GLuint vbo() const {
		return mPointVBO;
	}

    void render(const glm::mat4& view, const glm::mat4& projection) const;

    void clear(float r, float g, float b, float a);

private:
    std::unique_ptr<Window> mWindow;
    std::unique_ptr<Gui> mGui;
    std::unique_ptr<Skybox> mSkybox;
	std::unique_ptr<Shader> cellShader;
	GLuint mPointVAO = 0;
	GLuint mPointVBO = 0;
};
