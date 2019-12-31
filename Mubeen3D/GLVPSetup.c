#include "GLVPSetup.h"

void InitVp(LPARAM lparam) {
	glClearColor(0.0f, 0.0f, 0.2f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Render(HDC g_hdc)
{
	DrawObj();

	SwapBuffers(g_hdc);
}