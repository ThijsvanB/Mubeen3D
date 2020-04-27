#include <Windows.h>

struct GUI {
	int Vpxpos, Vpypos, Vpwidth, Vpheight;
};

struct GUI MUB_CreateGUI();

struct GUI MUB_GUICalcSizes();

void MUB_DestroyGUI(struct GUI* gui);