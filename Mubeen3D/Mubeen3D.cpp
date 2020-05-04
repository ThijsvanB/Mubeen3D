#include "MB3_MainWin.h"

int main(int argc, char** argv[]) {
	HWND hwnd = CreateWin();

	MSG msg = {};
	while (GetMessage(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}

	return 0;
}