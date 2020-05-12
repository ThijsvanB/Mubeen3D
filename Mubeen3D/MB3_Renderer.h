#pragma once
#include <glm/gtc/matrix_transform.hpp>

#include "MB3_Viewport.h"
#include "MB3_Shaders.h"
#include "MB3_Normals.h"

class MB3_Renderer {
private:
	MB3_Viewport MainViewport;
	MB3_Shaders shaders;

	GLuint VAO, VBO, CBO, NBO, EBO;
	GLuint Matrix, ViewMatrix, ModelMatrix, Light;

	glm::mat4 MVP, Model, View;

public:
	MB3_Renderer();
	~MB3_Renderer();

	void Init();

	void Render(HWND hwnd);

	void Matrices();

	void Destroy();
};