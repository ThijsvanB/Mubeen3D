#include "GUI.h"

struct GUI MUB_CreateGUI() {
	struct GUI gui;

	gui = MUB_GUICalcSizes();

	return gui;
}

struct GUI MUB_GUICalcSizes() {
	int winwidth = GetSystemMetrics(SM_CXSCREEN);
	int winheight = GetSystemMetrics(SM_CYSCREEN);

	int chunkwidth = winwidth / 16;
	int chunkheight = chunkwidth;

	struct GUI gui;

	gui.Vpxpos = chunkwidth * 0.8;
	gui.Vpwidth = chunkwidth * 11;
	gui.Vpypos = chunkheight * 1.8;
	gui.Vpheight = chunkheight * 6;

	return gui;
}

void MUB_DestroyGUI(struct GUI* gui) {

}