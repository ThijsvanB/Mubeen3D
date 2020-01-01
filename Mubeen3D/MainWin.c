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
		0, 0, 1920, 1080,
		NULL, NULL, hInst, NULL);

	return hwnd;
}

LRESULT CALLBACK MUB_MainWndProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam)
{
	static HDC hdc, g_hdc;
	static HGLRC hrc;
	HWND ohwnd;
	RECT rect;
	switch (umsg)
	{
	case WM_CREATE:
		hdc = GetDC(hwnd);
		MUB_CreateGLCont(hdc, hrc, hwnd);
		break;
	case WM_PAINT:
		MUB_InitVp(lparam);
		g_hdc = GetDC(hwnd);
		MUB_Render(g_hdc);
		break;
	case WM_ERASEBKGND:
		return 1;
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	}
	return DefWindowProc(hwnd, umsg, wparam, lparam);
}