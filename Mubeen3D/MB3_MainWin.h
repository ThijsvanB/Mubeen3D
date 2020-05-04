#pragma once
#define UNICODE

#include <Windows.h>

HWND CreateWin();

LRESULT CALLBACK WndProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam);