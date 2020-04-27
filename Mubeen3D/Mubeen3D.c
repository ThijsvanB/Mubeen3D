/*Mubeen3D.c contains the "Main" function, which startsup the app*/

#include "MainWin.h"

/*Main function*/
int main(int agrc, char** argv)
{
	/*Setup the main window. All the drawing is done in the window procedure*/
	HINSTANCE hInst = GetModuleHandle(NULL);

	HWND hwnd = MUB_CreateMainWin(hInst, "Mubeen3D");


	/*The Main message loop*/
	MSG msg = { 0 };
	while (GetMessage(&msg, NULL, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	/*Close the app*/
	return 0;
}