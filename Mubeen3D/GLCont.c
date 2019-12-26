#include "GLCont.h"

BOOL CreateGLCont(HDC hdc, HGLRC hrc, HWND hwndparent)
{
	PIXELFORMATDESCRIPTOR pfd;
	HWND dhwnd = CreateDummyWindow(hwndparent);
	if (dhwnd == NULL)
	{
		MessageBox(0, "Failed hwnd", "Failed hwnd", 0);
	}

	glewInit();

	const int attribList[] =
	{
		WGL_DRAW_TO_WINDOW_ARB, GL_TRUE,
		WGL_SUPPORT_OPENGL_ARB, GL_TRUE,
		WGL_DOUBLE_BUFFER_ARB, GL_TRUE,
		WGL_PIXEL_TYPE_ARB, WGL_TYPE_RGBA_ARB,
		WGL_COLOR_BITS_ARB, 32,
		WGL_DEPTH_BITS_ARB, 24,
		WGL_STENCIL_BITS_ARB, 8,
		WGL_SAMPLE_BUFFERS_ARB, 1,
		WGL_SAMPLES_ARB, 4,
		0,
	};

	int iPixFor;
	UINT numforms;

	wglChoosePixelFormatARB(hdc, attribList, NULL, 1, &iPixFor, &numforms);
	SetPixelFormat(hdc, iPixFor, &pfd);

	int attribs[] =
	{
		WGL_CONTEXT_MAJOR_VERSION_ARB, 2,
		WGL_CONTEXT_MINOR_VERSION_ARB, 1,
		WGL_CONTEXT_FLAGS_ARB, 0,
		0
	};

	hrc = wglCreateContextAttribsARB(hdc, NULL, attribs);
	wglMakeCurrent(hdc, hrc);

	DestroyWindow(dhwnd);
}

HWND CreateDummyWindow(HWND hwndparent)
{
	WNDCLASS dwc = { 0 };

	dwc.lpfnWndProc = DWndProc;
	dwc.lpszClassName = "Dummyclass";

	RegisterClass(&dwc);

	HWND dhwnd = CreateWindowEx(0, "Dummyclass", NULL,
		WS_CHILD | WS_BORDER,
		0, 0, 0, 0,
		hwndparent, (HMENU)1, NULL, NULL);

	return dhwnd;
}

LRESULT CALLBACK DWndProc(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam)
{
	static HDC hdc;
	static HGLRC hrc;
	switch (umsg)
	{
	case WM_CREATE:
		hdc = GetDC(hwnd);
		CreateDummyCont(hdc, hrc);
		break;
	}
	return DefWindowProc(hwnd, umsg, wparam, lparam);
}

BOOL CreateDummyCont(HDC hdc, HGLRC hrc)
{
	PIXELFORMATDESCRIPTOR pfd =
	{
		sizeof(PIXELFORMATDESCRIPTOR),
		1,
		PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER,    //Flags
		PFD_TYPE_RGBA,        // The kind of framebuffer. RGBA or palette.
		32,                   // Colordepth of the framebuffer.
		0, 0, 0, 0, 0, 0,
		0,
		0,
		0,
		0, 0, 0, 0,
		24,                   // Number of bits for the depthbuffer
		8,                    // Number of bits for the stencilbuffer
		0,                    // Number of Aux buffers in the framebuffer.
		PFD_MAIN_PLANE,
		0,
		0, 0, 0
	};

	int pixfor = ChoosePixelFormat(hdc, &pfd);
	SetPixelFormat(hdc, pixfor, &pfd);

	hrc = wglCreateContext(hdc);
	wglMakeCurrent(hdc, hrc);
}
