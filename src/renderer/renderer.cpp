#include "renderer.hpp"
#include <stdexcept>
#include <iostream>
#include <format>
#include <SDL.h>
#include "glad/glad.h"
#include "glm/gtc/matrix_transform.hpp"
#include "image/stb_image.h"
#include "../config/config.hpp"

Renderer::Renderer() {
	mWindow = std::make_unique<Window>();
	mWindow->init("CAEngine");

	// glad: load all OpenGL function pointers
	if (!gladLoadGLLoader(SDL_GL_GetProcAddress)) {
		throw std::runtime_error("Failed to initialize GLAD");
	}

	mGui = std::make_unique<Gui>(mWindow->nativeHandle(), mWindow->glContext());
	// Tell stb_image.h to flip loaded texture's on the y-axis (before loading model).
	stbi_set_flip_vertically_on_load(true);

	// Configure global opengl state
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_PROGRAM_POINT_SIZE);
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
	glFrontFace(GL_CCW);

	glGenVertexArrays(1, &mPointVAO);
	glGenBuffers(1, &mPointVBO);

	glBindVertexArray(mPointVAO);
	glBindBuffer(GL_ARRAY_BUFFER, mPointVBO);

	glBufferData(
		GL_ARRAY_BUFFER,
		CELL_COUNT * sizeof(glm::vec4),
		nullptr,
		GL_DYNAMIC_DRAW
	);

	glEnableVertexAttribArray(0);

	glVertexAttribPointer(
		0,
		4,
		GL_FLOAT,
		GL_FALSE,
		sizeof(glm::vec4),
		nullptr
	);

	glBindVertexArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	cellShader = std::make_unique<Shader>("shaders/cell.vert", "shaders/cell.frag");

	mSkybox = std::make_unique<Skybox>();

	std::cout << "OpenGL version: " << glGetString(GL_VERSION) << "\n";
	std::cout << "GLSL Version:: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << "\n";
	std::cout << "OpenGL Driver Vendor: " << glGetString(GL_VENDOR) << "\n";
	std::cout << "OpenGL Renderer: " << glGetString(GL_RENDERER) << "\n";
}

void Renderer::render(const glm::mat4& view, const glm::mat4& projection) const {
	auto skyview = glm::mat4(glm::mat3(view));
	mSkybox->render(skyview, projection);

	cellShader->activate();
	cellShader->setMat4("view", view);
	cellShader->setMat4("projection", projection);

	glBindBuffer(GL_ARRAY_BUFFER, mPointVBO);
	glBindVertexArray(mPointVAO);
	glDrawArrays(GL_POINTS, 0, CELL_COUNT);
	glBindVertexArray(0);
}

void Renderer::clear(float r, float g, float b, float a) {
	glClearColor(r, g, b, a);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
