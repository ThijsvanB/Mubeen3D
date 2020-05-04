#pragma once
#define UNICODE

#include "MB3_GlContext.h"
#include "MB3_Renderer.h"

HWND CreateWin();

LRESULT CALLBACK WndProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam);