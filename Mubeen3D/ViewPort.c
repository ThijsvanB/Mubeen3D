#include "ViewPort.h"

HWND CreateViewPort(HWND hwndparent)
{
	WNDCLASS vpwc = { 0 };

	vpwc.lpfnWndProc = VPWndProc;
	vpwc.lpszClassName = "VPClass";

	RegisterClass(&vpwc);

	HWND vphwnd = CreateWindowEx(0, vpwc.lpszClassName, "",
		WS_VISIBLE | WS_CHILD,
		50, 50, 1280, 720,
		hwndparent, (HMENU)1, NULL, NULL);

	return vphwnd;
}

LRESULT CALLBACK VPWndProc(HWND vphwnd, UINT umsg, WPARAM wparam, LPARAM lparam)
{
	static HDC hdc, g_hdc;
	static HGLRC hrc;
	switch (umsg)
	{
	case WM_CREATE:
		hdc = GetDC(vphwnd);
		CreateGLCont(hdc, hrc, vphwnd);
		break;
	case WM_PAINT:
		g_hdc = GetDC(vphwnd);
		Render(g_hdc);
		break;
	}
	return DefWindowProc(vphwnd, umsg, wparam, lparam);
}
