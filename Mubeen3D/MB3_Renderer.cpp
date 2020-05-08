#include "MB3_Renderer.h"

MB3_Renderer::MB3_Renderer() {

}

MB3_Renderer::~MB3_Renderer() {

}

void MB3_Renderer::Init() {
	glClearColor(0.0f, 0.0f, 0.2f, 0.0f);

	this->MainViewport.Set(100, 100, 1000, 800);

	glGenVertexArrays(1, &this->VAO);
	glBindVertexArray(this->VAO);

	float verts[] = {
		-1.0f, -1.0f, 0.0f,
		 1.0f, -1.0f, 0.0f,
		 0.0f,  1.0f, 0.0f,
	};

	glGenBuffers(1, &this->VBO);
	glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);

	this->shaders.Init();

	char shaders[][260] = {
		"VertShader.vert",
		"FragShader.frag"
	};

	this->shaders.AddShader(shaders, 2);
}

void MB3_Renderer::Render(HWND hwnd) {
	HDC hdc = GetDC(hwnd);

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glUseProgram(this->shaders.Program);

	glEnableVertexAttribArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

	glDrawArrays(GL_TRIANGLES, 0, 3);

	glDisableVertexAttribArray(0);

	SwapBuffers(hdc);
	ReleaseDC(hwnd, hdc);
}

void MB3_Renderer::Destroy() {
	this->MainViewport.Destroy();
	
	this->shaders.Destroy();

	glDeleteBuffers(1, &this->VBO);
	glDeleteVertexArrays(1, &this->VAO);
}