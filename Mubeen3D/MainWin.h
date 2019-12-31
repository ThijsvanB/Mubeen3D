#include "GLCont.h"
#include "GLVPSetup.h"

/*Main Window function*/
HWND CreateMainWin(HINSTANCE hInst, LPCSTR title);

/*Main Window procedure*/
static LRESULT CALLBACK MainWndProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam);

HWND CreateObjTree(HWND parent);

static LRESULT CALLBACK ObjProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam);

