#include "GUI.h"

void MUB_CreateGUI(struct GUI* gui, HINSTANCE hInst)
{
	/*Create the Main Window*/
	HWND hwnd = MUB_CreateMainWin(hInst, "Mubeen3D");
}

void MUB_CalcSizes(struct GUI* gui, int winx, int winy) {
	if (winx / winy == 16 / 9) {
		int winxi = winx / 20;
		int winyi = winy / 20;
		gui->Vpwidth = winxi * 12;
		gui->Vpwidth = winyi * 12;
	}
}