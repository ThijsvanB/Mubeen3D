#include <gl/glew.h>
#include <gl/wglew.h>
#include <windows.h>

BOOL CreateGLCont(HDC hdc, HGLRC hrc, HWND hwndparent);

HWND CreateDummyWindow(HWND hwndparent);

static LRESULT CALLBACK DWndProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam);

BOOL CreateDummyCont(HDC hdc, HGLRC hrc);