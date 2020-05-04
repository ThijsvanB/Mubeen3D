#include "MB3_Renderer.h"

MB3_Renderer::MB3_Renderer() {

}

MB3_Renderer::~MB3_Renderer() {

}

void MB3_Renderer::Init() {
	glClearColor(0.0f, 0.0f, 0.2f, 0.0f);
}

void MB3_Renderer::Render(HWND hwnd) {
	HDC hdc = GetDC(hwnd);

	glClear(GL_COLOR_BUFFER_BIT);

	SwapBuffers(hdc);

	ReleaseDC(hwnd, hdc);
}

void MB3_Renderer::Destroy() {

}