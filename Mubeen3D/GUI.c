#include "GUI.h"

void MUB_CreateGUI(struct GUI* gui, HINSTANCE hInst)
{
	/*Create the Main Window*/
	HWND hwnd = MUB_CreateMainWin(hInst, "Mubeen3D");
}

struct GUI MUB_CalcSizes() {
	int winwidth = GetSystemMetrics(SM_CXSCREEN);
	int winheight = GetSystemMetrics(SM_CYSCREEN);

	int chunkwidth = winwidth / 14;
	int chunkheight = chunkwidth;

	struct GUI gui;

	gui.Vpxpos = chunkwidth * 1;
	gui.Vpwidth = chunkwidth * 7;
	gui.Vpypos = chunkheight * 1;
	gui.Vpheight = chunkheight * 5;

	return gui;
}