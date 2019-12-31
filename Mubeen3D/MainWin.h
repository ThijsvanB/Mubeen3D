#include "GLCont.h"
#include "GLVPSetup.h"

/*Main Window function*/
HWND CreateMainWin(HINSTANCE hInst, LPCSTR title);

/*Main Window procedure*/
static LRESULT CALLBACK MainWndProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam);

HWND Createchild(HWND hwndparent);

static LRESULT CALLBACK Childproc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam);