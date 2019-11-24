#include <Windows.h>
#include "GLCont.h"
#include "GLVPSetup.h"

/*Create the viewport with the opengl context*/
HWND CreateViewPort(HWND hwndparent);

/*Viewport procedure*/
static LRESULT CALLBACK VPWndProc(HWND vphwnd, UINT umsg, WPARAM wparam, LPARAM lparam);