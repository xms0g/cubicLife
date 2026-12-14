#include "renderer.hpp"
#include <stdexcept>
#include <iostream>
#include <format>
#include <SDL.h>
#include "glm/gtc/matrix_transform.hpp"
#include "glad/glad.h"
#include "image/stb_image.h"
#include "skybox.hpp"
#include "cell.hpp"
#include "../core/camera.hpp"
#include "../config/config.hpp"

Renderer::Renderer() {
	// glad: load all OpenGL function pointers
	if (!gladLoadGLLoader(SDL_GL_GetProcAddress)) {
		throw std::runtime_error("Failed to initialize GLAD");
	}

	// Tell stb_image.h to flip loaded texture's on the y-axis (before loading model).
	stbi_set_flip_vertically_on_load(true);

	// Configure global opengl state
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
	glFrontFace(GL_CCW);

	mCell = std::make_unique<Cell>();
	mSkybox = std::make_unique<Skybox>();

	std::cout << "OpenGL version: " << glGetString(GL_VERSION) << "\n";
	std::cout << "GLSL Version:: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << "\n";
	std::cout << "OpenGL Driver Vendor: " << glGetString(GL_VENDOR) << "\n";
	std::cout << "OpenGL Renderer: " << glGetString(GL_RENDERER) << "\n";
}

Renderer::~Renderer() = default;

GLuint Renderer::vbo() const {
	return mCell->vbo();
}

void Renderer::render(const Camera& cam) const {
	const glm::mat4 view = cam.viewMatrix();
	const glm::mat4 projection = glm::perspective(glm::radians(ZOOM), ASPECT, ZNEAR, ZFAR);

	const auto skyview = glm::mat4(glm::mat3(view));
	mSkybox->render(skyview, projection);

	mCell->render(view, projection);
}
