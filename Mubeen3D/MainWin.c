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
	HWND chwnd;
	switch (umsg)
	{
	case WM_CREATE:
		hdc = GetDC(hwnd);
		CreateGLCont(hdc, hrc, hwnd);
		chwnd = Createchild(hwnd);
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

HWND Createchild(HWND hwndparent) {
	WNDCLASS cwc = { 0 };

	cwc.lpszClassName = "child class";
	cwc.lpfnWndProc = Childproc;
	cwc.hbrBackground = CreateSolidBrush(RGB(100, 100, 100));

	RegisterClass(&cwc);

	HWND hwnd = CreateWindowW(cwc.lpszClassName, NULL,
		WS_CHILD | WS_VISIBLE,
		750, 520, 100, 100,
		hwndparent, (HMENU)1, NULL, NULL);

	return hwnd;
}

static LRESULT CALLBACK Childproc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam) {
	return DefWindowProc(hwnd, umsg, wparam, lparam);
}