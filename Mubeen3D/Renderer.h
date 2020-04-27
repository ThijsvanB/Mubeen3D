#include <gl/glew.h>
#include <Windows.h>

#include "GUI.h"
#include "SetShaders.h"

struct Renderer {
	struct GUI gui;
	GLuint VAO, VBO, Program;
};

/*Initialize the renderer*/
void MUB_InitRnd(struct Renderer* rnd);

/*Draw the viewport display 3d things*/
void MUB_Render(struct Renderer* rnd, HDC g_hdc);

/*Cleanup*/
void MUB_DestroyRnd(struct Renderer* rnd);