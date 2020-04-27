#include "MainWin.h"

struct GUI {
	int Vpxpos, Vpypos, Vpwidth, Vpheight;
};

struct GUI MUB_CalcSizes();

/*Initialize the GUI function*/
void MUB_CreateGUI(struct GUI* gui, HINSTANCE hInst);