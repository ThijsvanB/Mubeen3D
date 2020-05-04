#pragma once
#include <gl/glew.h>
#include <gl/wglew.h>

class MB3_Renderer {
public:
	MB3_Renderer();
	~MB3_Renderer();

	void Init();

	void Render(HWND hwnd);

	void Destroy();
};