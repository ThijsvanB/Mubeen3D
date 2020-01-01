/*Mubeen3D.c contains the "Main" function, which startsup the app*/

/*The GUI init functions*/
#include "GUI.h"

/*Main function*/
int main(int agrc, char argv[])
{
	/*Get the handle for the gui*/
	HINSTANCE hInst = GetModuleHandle(NULL);

	/*Initialize the GUI*/
	MUB_CreateGUI(hInst);

	/*The Main loop*/
	MSG msg = { 0 };
	while (GetMessage(&msg, NULL, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	return 0;
}