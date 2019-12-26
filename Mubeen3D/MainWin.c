#include "MainWin.h"

HWND CreateMainWin(HINSTANCE hInst, LPCSTR title)
{
	WNDCLASS wc = {0};

	wc.hInstance = hInst;
	wc.lpszClassName = "Main class";
	wc.lpfnWndProc = MainWndProc;
	wc.style = CS_VREDRAW | CS_HREDRAW;

	RegisterClass(&wc);

	HWND hwnd = CreateWindowEx(0, wc.lpszClassName, title,
		WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_MAXIMIZE,
		0, 0, 1920, 1080,
		NULL, NULL, hInst, NULL);

	return hwnd;
}

LRESULT CALLBACK MainWndProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam)
{
	static HDC hdc, g_hdc;
	static HGLRC hrc;
	switch (umsg)
	{
	case WM_CREATE:
		hdc = GetDC(hwnd);
		CreateGLCont(hdc, hrc, hwnd);
		break;
	case WM_PAINT:
		InitVp(lparam);
		g_hdc = GetDC(hwnd);
		Render(g_hdc);
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	}
	return DefWindowProc(hwnd, umsg, wparam, lparam);
}
