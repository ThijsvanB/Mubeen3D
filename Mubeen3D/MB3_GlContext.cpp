#include "MB3_GlContext.h"

HGLRC CreateGLContext(HWND hwnd) {
	WNDCLASS dwc = {};

	dwc.lpszClassName = L"Dummy Class";
	dwc.lpfnWndProc = DummyWndProc;

	RegisterClassW(&dwc);

	HWND dhwnd = CreateWindowExW(NULL, dwc.lpszClassName, L"",
		WS_CHILD,
		0, 0, 0, 0,
		hwnd, NULL, NULL, NULL);

	HDC hdc = GetDC(hwnd);
	HDC dhdc = GetDC(dhwnd);

	PIXELFORMATDESCRIPTOR pfd;
	memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));

	pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	pfd.nVersion = 1;
	pfd.dwFlags = PFD_DOUBLEBUFFER | PFD_SUPPORT_OPENGL | PFD_DRAW_TO_WINDOW;
	pfd.iPixelType = PFD_TYPE_RGBA;
	pfd.cColorBits = 32;
	pfd.cDepthBits = 24;
	pfd.iLayerType = PFD_MAIN_PLANE;

	int PixFor = ChoosePixelFormat(dhdc, &pfd);
	SetPixelFormat(dhdc, PixFor, &pfd);

	HGLRC dhrc = wglCreateContext(dhdc);
	wglMakeCurrent(dhdc, dhrc);

	glewInit();

	int attriblist[] = {
		WGL_DRAW_TO_WINDOW_ARB, GL_TRUE,
		WGL_SUPPORT_OPENGL_ARB, GL_TRUE,
		WGL_DOUBLE_BUFFER_ARB, GL_TRUE,
		WGL_PIXEL_TYPE_ARB, WGL_TYPE_RGBA_ARB,
		WGL_COLOR_BITS_ARB, 32,
		WGL_DEPTH_BITS_ARB, 24,
		WGL_STENCIL_BITS_ARB, 8,
		WGL_SAMPLE_BUFFERS_ARB, 1,
		WGL_SAMPLES_ARB, 4,
		0
	};

	int iPixFor;
	UINT numFor;

	wglChoosePixelFormatARB(hdc, attriblist, NULL, 1, &iPixFor, &numFor);
	SetPixelFormat(hdc, iPixFor, &pfd);

	int attribs[] = {
		WGL_CONTEXT_MAJOR_VERSION_ARB, 4,
		WGL_CONTEXT_MINOR_VERSION_ARB, 5,
		WGL_CONTEXT_FLAGS_ARB, 0,
		0
	};

	HGLRC hrc = wglCreateContextAttribsARB(hdc, 0, attribs);
	wglMakeCurrent(NULL, NULL);
	wglDeleteContext(dhrc);
	ReleaseDC(dhwnd, dhdc);
	DestroyWindow(dhwnd);

	return hrc;
}

LRESULT CALLBACK DummyWndProc(HWND dhwnd, UINT dumsg, WPARAM dwparam, LPARAM dlparam) {
	switch (dumsg) {
	}
	return DefWindowProcW(dhwnd, dumsg, dwparam, dlparam);
}