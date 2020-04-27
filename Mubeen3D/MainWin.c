#include "MainWin.h"

HWND MUB_CreateMainWin(HINSTANCE hInst, LPCSTR title)
{
	WNDCLASS wc = {0};

	wc.hInstance = hInst;
	wc.lpszClassName = "Main class";
	wc.lpfnWndProc = MUB_MainWndProc;
	wc.style = CS_VREDRAW | CS_HREDRAW | CS_OWNDC;
	wc.hbrBackground = CreateSolidBrush(RGB(255, 255, 255));

	RegisterClass(&wc);

	HWND hwnd = CreateWindowEx(0, wc.lpszClassName, title,
		WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_MAXIMIZE | WS_CLIPCHILDREN | WS_CLIPSIBLINGS,
		0, 0, 0, 0,
		NULL, NULL, hInst, NULL);

	return hwnd;
}

struct Renderer render;

LRESULT CALLBACK MUB_MainWndProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam)
{
	HDC hdc, g_hdc;
	static HGLRC hrc;
	switch (umsg)
	{
	case WM_CREATE:
		hdc = GetDC(hwnd);
		MUB_CreateGLCont(hdc, hrc, hwnd);
		MUB_InitRnd(&render);
		break;
	case WM_PAINT:
		g_hdc = GetDC(hwnd);
		MUB_Render(&render, g_hdc);
		break;
	case WM_ERASEBKGND:
		return 1;
		break;
	case WM_DESTROY:
		wglMakeCurrent(NULL, NULL);
		wglDeleteContext(hrc);
		PostQuitMessage(0);
		break;
	}
	return DefWindowProc(hwnd, umsg, wparam, lparam);
}