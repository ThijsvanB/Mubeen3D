#include <gl/glew.h>
#include <Windows.h>

struct Renderer {
	GLuint VAO, VBO, Program;
};

void MUB_InitRnd(struct Renderer* rnd);

/*Make the viewport display 3d things*/
void MUB_Render(struct Renderer* rnd, HDC g_hdc);