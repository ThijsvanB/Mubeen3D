#pragma once
#define UNICODE

#include <gl/glew.h>
#include <gl/wglew.h>
#include <Windows.h>

HGLRC CreateGLContext(HWND hwnd);

LRESULT CALLBACK DummyWndProc(HWND dhwnd, UINT dumsg, WPARAM dwparam, LPARAM dlparam);