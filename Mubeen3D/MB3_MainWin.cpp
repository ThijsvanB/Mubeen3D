#include "MB3_MainWin.h"

HWND CreateWin() {
	HINSTANCE hInst = GetModuleHandle(NULL);

	WNDCLASS wc = {};

	wc.lpszClassName = L"Main class";
	wc.lpfnWndProc = WndProc;
	wc.hInstance = hInst;

	RegisterClass(&wc);

	HWND hwnd = CreateWindowExW(NULL, wc.lpszClassName, L"Mubeen 3D",
		WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_MAXIMIZE,
		0, 0, 1920, 1080,
		NULL, NULL, hInst, NULL);

	return hwnd;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam) {
	static HDC hdc;
	static HGLRC hrc;
	switch (umsg) {
	case WM_PAINT:
		hdc = GetDC(hwnd);

		glClearColor(0.0f, 0.0f, 0.2f, 0.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		SwapBuffers(hdc);
		ReleaseDC(hwnd, hdc);
		break;
	case WM_CREATE:
		hdc = GetDC(hwnd);
		hrc = CreateGLContext(hwnd);
		wglMakeCurrent(hdc, hrc);

		ReleaseDC(hwnd, hdc);
		break;
	case WM_DESTROY:
		wglMakeCurrent(NULL, NULL);
		wglDeleteContext(hrc);
		ReleaseDC(hwnd, hdc);

		PostQuitMessage(0);
		break;
	}
	return DefWindowProcW(hwnd, umsg, wparam, lparam);
}