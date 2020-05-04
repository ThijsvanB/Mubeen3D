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
	switch (umsg) {
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	}
	return DefWindowProcW(hwnd, umsg, wparam, lparam);
}