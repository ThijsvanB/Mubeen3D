#include "MainWin.h"

HWND CreateMainWin(HINSTANCE hInst, LPCSTR title)
{
	WNDCLASS wc = {0};

	wc.hInstance = hInst;
	wc.lpszClassName = "Main class";
	wc.lpfnWndProc = MainWndProc;
	wc.style = CS_VREDRAW | CS_HREDRAW | CS_OWNDC;
	wc.hbrBackground = CreateSolidBrush(RGB(255, 255, 255));

	RegisterClass(&wc);

	HWND hwnd = CreateWindowEx(0, wc.lpszClassName, title,
		WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_MAXIMIZE | WS_CLIPCHILDREN | WS_CLIPSIBLINGS,
		0, 0, 1920, 1080,
		NULL, NULL, hInst, NULL);

	return hwnd;
}

LRESULT CALLBACK MainWndProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam)
{
	static HDC hdc, g_hdc;
	static HGLRC hrc;
	HWND ohwnd;
	RECT rect;
	switch (umsg)
	{
	case WM_CREATE:
		hdc = GetDC(hwnd);
		CreateGLCont(hdc, hrc, hwnd);
		ohwnd = CreateObjTree(hwnd);
		break;
	case WM_PAINT:
		InitVp(lparam);
		g_hdc = GetDC(hwnd);
		Render(g_hdc);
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

HWND CreateObjTree(HWND parent) {
	WNDCLASS owc = { 0 };

	owc.style = CS_VREDRAW | CS_HREDRAW | CS_OWNDC;
	owc.lpfnWndProc = ObjProc;
	owc.lpszClassName = "ObjClass";

	RegisterClass(&owc);

	HWND hwnd = CreateWindowEx(0, owc.lpszClassName, " ",
		WS_VISIBLE | WS_CHILD,
		0, 0, 500, 500,
		parent, NULL, NULL, NULL);

	return hwnd;
}

static LRESULT CALLBACK ObjProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam) {
	return DefWindowProc(hwnd, umsg, wparam, lparam);
}