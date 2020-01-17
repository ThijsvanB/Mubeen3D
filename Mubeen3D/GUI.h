#include "MainWin.h"

struct GUI {
	int Vpxpos, Vpypos, Vpwidth, Vpheight;
};

void MUB_CalcSizes(struct GUI* gui, int winx, int winy);

/*Initialize the GUI function*/
void MUB_CreateGUI(struct GUI* gui, HINSTANCE hInst);