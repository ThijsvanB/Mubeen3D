#pragma once
#include <glm/gtc/matrix_transform.hpp>

#include "MB3_Viewport.h"
#include "MB3_Shaders.h"

class MB3_Renderer {
private:
	MB3_Viewport MainViewport;
	MB3_Shaders shaders;

	GLuint VAO, VBO, CBO, EBO, Matrix;

	glm::mat4 MVP;

public:
	MB3_Renderer();
	~MB3_Renderer();

	void Init();

	void Render(HWND hwnd);

	void Matrices();

	void Destroy();
};