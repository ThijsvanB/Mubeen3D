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

MB3_Renderer Renderer;

LRESULT CALLBACK WndProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam) {
	static HDC hdc;
	static HGLRC hrc;
	switch (umsg) {
	case WM_PAINT:
		Renderer.Render(hwnd);
		break;
	case WM_CREATE:
		hdc = GetDC(hwnd);
		hrc = CreateGLContext(hwnd);
		wglMakeCurrent(hdc, hrc);

		ReleaseDC(hwnd, hdc);

		Renderer.Init();
		break;
	case WM_DESTROY:
		Renderer.Destroy();

		wglMakeCurrent(NULL, NULL);
		wglDeleteContext(hrc);
		ReleaseDC(hwnd, hdc);

		PostQuitMessage(0);
		break;
	}
	return DefWindowProcW(hwnd, umsg, wparam, lparam);
}