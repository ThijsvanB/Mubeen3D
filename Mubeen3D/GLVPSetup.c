#include "GLVPSetup.h"

void MUB_InitVp(LPARAM lparam) {
	glEnable(GL_SCISSOR_TEST);
	glViewport(50, 100, 1552, 880);
	glScissor(50, 100, 1552, 880);
	glClearColor(0.0f, 0.0f, 0.2f, 0.0f);

	gluPerspective(50.0f, 16 / 9, 0.1f, 100.f);
}

void MUB_Render(HDC g_hdc)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	MUB_DrawObj();

	SwapBuffers(g_hdc);
}