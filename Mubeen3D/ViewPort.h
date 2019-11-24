#include <Windows.h>
#include "GLCont.h"
#include "GLVPSetup.h"

HWND CreateViewPort(HWND hwndparent);

static LRESULT CALLBACK VPWndProc(HWND vphwnd, UINT umsg, WPARAM wparam, LPARAM lparam);