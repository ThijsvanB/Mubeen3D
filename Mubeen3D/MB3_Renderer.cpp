#include "MB3_Renderer.h"

int ViewPortWidth = 1920, ViewPortHeight = 1080;

MB3_Renderer::MB3_Renderer() {

}

MB3_Renderer::~MB3_Renderer() {

}

void MB3_Renderer::Init() {
	glClearColor(0.0f, 0.0f, 0.2f, 0.0f);

	this->MainViewport.Set(0, 0, ViewPortWidth, ViewPortHeight);

	glEnable(GL_SCISSOR_TEST);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);

	glGenVertexArrays(1, &this->VAO);
	glBindVertexArray(this->VAO);

	float verts[] = {
		-1.0f, -1.0f, 1.0f,
		 1.0f, -1.0f, 1.0f,
		-1.0f,  1.0f, 1.0f,
		 1.0f,  1.0f, 1.0f,

		-1.0f, -1.0f, -1.0f,
		 1.0f, -1.0f, -1.0f,
		-1.0f,  1.0f, -1.0f,
		 1.0f,  1.0f, -1.0f
	};

	float colors[] = {
		1.0f, 0.0f, 0.0f,
		0.0f, 1.0f, 0.0f,
		0.0f, 0.0f, 1.0f,
		1.0f, 1.0f, 0.0f,

		1.0f, 0.0f, 1.0f,
		0.0f, 1.0f, 1.0f,
		0.0f, 0.0f, 0.0f,
		1.0f, 1.0f, 1.0f
	};

	short indices[] = {
		0, 1, 2,
		1, 2, 3,

		0, 4, 2,
		4, 2, 6,

		4, 5, 6,
		5, 6, 7,

		5, 1, 7,
		1, 7, 3,

		2, 3, 6,
		3, 6, 7,

		0, 1, 4,
		1, 4, 5
	};

	glGenBuffers(1, &this->VBO);
	glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);

	glGenBuffers(1, &this->CBO);
	glBindBuffer(GL_ARRAY_BUFFER, this->CBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(colors), colors, GL_STATIC_DRAW);

	glGenBuffers(1, &this->EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	this->shaders.Init();

	char shaders[][260] = {
		"VertShader.vert",
		"FragShader.frag"
	};

	this->shaders.AddShader(shaders, 2);

	this->Matrices();
	this->Matrix = glGetUniformLocation(this->shaders.Program, "MVP");
}

void MB3_Renderer::Render(HWND hwnd) {
	HDC hdc = GetDC(hwnd);

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glUseProgram(this->shaders.Program);

	glUniformMatrix4fv(this->Matrix, 1, GL_FALSE, &this->MVP[0][0]);

	glEnableVertexAttribArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

	glEnableVertexAttribArray(1);
	glBindBuffer(GL_ARRAY_BUFFER, this->CBO);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->EBO);
	glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_SHORT, (void*)0);

	glDisableVertexAttribArray(0);
	glDisableVertexAttribArray(1);

	SwapBuffers(hdc);
	ReleaseDC(hwnd, hdc);
}

void MB3_Renderer::Matrices() {
	glm::mat4 Proj = glm::perspective(glm::radians(45.0f), (float)ViewPortWidth / (float)ViewPortHeight, 0.1f, 100.0f);

	glm::mat4 View = glm::lookAt(
		glm::vec3(4, 3, 3),
		glm::vec3(0, 0, 0),
		glm::vec3(0, 1, 0)
	);

	glm::mat4 Model = glm::mat4(1.0f);

	this->MVP = Proj * View * Model;
}

void MB3_Renderer::Destroy() {
	this->MainViewport.Destroy();
	
	this->shaders.Destroy();

	glDisable(GL_SCISSOR_TEST);
	glDisable(GL_DEPTH_TEST);

	glDeleteBuffers(1, &this->VBO);
	glDeleteBuffers(1, &this->CBO);
	glDeleteBuffers(1, &this->EBO);
	glDeleteVertexArrays(1, &this->VAO);
}