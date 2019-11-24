/*Mubeen3D.c contains the "Main" function, which startsup the app*/

/*Things to make windows.h window work*/
#pragma comment(linker, "/subsystem:windows /ENTRY:mainCRTStartup")

/*The GUI init functions*/
#include "GUI.h"

/*Main function*/
int main(int agrc, char argv[])
{
	/*Get the handle for the window*/
	HINSTANCE hInst = GetModuleHandle(NULL);

	/*Initialize the GUI*/
	CreateGUI(hInst);

	/*The Main loop*/
	MSG msg = { 0 };
	while (GetMessage(&msg, NULL, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	return 0;
}