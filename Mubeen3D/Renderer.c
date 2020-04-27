#include "Renderer.h"

void MUB_InitRnd(struct Renderer* rnd) {
	glEnable(GL_SCISSOR_TEST);
	glViewport(50, 100, 1552, 880);
	glScissor(50, 100, 1552, 880);
	glClearColor(0.0f, 0.0f, 0.2f, 0.0f);

	glGenVertexArrays(1, &rnd->VAO);
	glBindVertexArray(rnd->VAO);

	float verts[][3] = {
		-0.5f, -0.5f, 0.0f,
		0.5f, -0.5f, 0.0f,
		0.5f,  0.5f, 0.0f,
	};

	glGenBuffers(1, &rnd->VBO);
	glBindBuffer(GL_ARRAY_BUFFER, rnd->VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);
}

void MUB_Render(struct Renderer* rnd, HDC g_hdc)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glEnableVertexAttribArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, rnd->VBO);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

	glDrawArrays(GL_TRIANGLES, 0, 3);
	glDisableVertexAttribArray(0);

	SwapBuffers(g_hdc);
}