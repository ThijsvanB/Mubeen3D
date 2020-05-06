#pragma once
#include <gl/glew.h>
#include <gl/wglew.h>

class MB3_Viewport
{
private:
	int xpos, ypos, width, height;

public:
	MB3_Viewport();
	~MB3_Viewport();

	void Set(int x, int y, int w, int h);

	void Draw();

	void Destroy();
};

