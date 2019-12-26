#include "GLVPSetup.h"

void Render(HDC g_hdc)
{
	glClearColor(0.0f, 0.0f, 0.2f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT);



	SwapBuffers(g_hdc);
}