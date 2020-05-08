#pragma once
#include "MB3_Viewport.h"
#include "MB3_Shaders.h"

class MB3_Renderer {
private:
	MB3_Viewport MainViewport;
	MB3_Shaders shaders;

	GLuint VAO, VBO;
public:
	MB3_Renderer();
	~MB3_Renderer();

	void Init();

	void Render(HWND hwnd);

	void Destroy();
};