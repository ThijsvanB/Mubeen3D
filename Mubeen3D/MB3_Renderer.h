#pragma once
#include "MB3_Viewport.h"
class MB3_Renderer {
private:
	MB3_Viewport MainViewport;

	GLuint VAO, VBO;
public:
	MB3_Renderer();
	~MB3_Renderer();

	void Init();

	void Render(HWND hwnd);

	void Destroy();
};