#include <gl/glew.h>
#include <gl/wglew.h>
#include <windows.h>

/*Create the gl context with flags*/
BOOL CreateGLCont(HDC hdc, HGLRC hrc, HWND hwndparent);

/*Create window for dummy context*/
HWND CreateDummyWindow(HWND hwndparent);

/*Window procedure for dummy window*/
static LRESULT CALLBACK DWndProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam);

/*Create Dummy context*/
BOOL CreateDummyCont(HDC hdc, HGLRC hrc);