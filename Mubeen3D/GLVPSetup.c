#include "GLVPSetup.h"

void InitVp(LPARAM lparam) {
	glEnable(GL_SCISSOR_TEST);
	glViewport(50, 100, 1552, 880);
	glScissor(50, 100, 1552, 880);
	glClearColor(0.0f, 0.0f, 0.2f, 0.0f);
}

void Render(HDC g_hdc)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	DrawObj();

	SwapBuffers(g_hdc);
}