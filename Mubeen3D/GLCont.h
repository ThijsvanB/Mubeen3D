#include <gl/glew.h>
#include <gl/wglew.h>
#include <windows.h>

/*Create the gl context with flags*/
BOOL MUB_CreateGLCont(HDC hdc, HGLRC hrc, HWND hwndparent);

/*Create window for dummy context*/
HWND MUB_CreateDummyWindow(HWND hwndparent);

/*Window procedure for dummy window*/
static LRESULT CALLBACK MUB_DWndProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam);

/*Create Dummy context*/
BOOL MUB_CreateDummyCont(HDC hdc, HGLRC hrc);