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
	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);

	glGenVertexArrays(1, &this->VAO);
	glBindVertexArray(this->VAO);

	std::vector<MVec3> verts = {
		MVec3(1.0f,  1.0f, -1.0f),
		MVec3(1.0f, -1.0f, -1.0f),
		MVec3(1.0f,  1.0f,  1.0f),
		MVec3(1.0f, -1.0f,  1.0f),

		MVec3(-1.0f, 1.0f, -1.0f),
		MVec3(-1.0f,-1.0f, -1.0f),
		MVec3(-1.0f, 1.0f,  1.0f),
		MVec3(-1.0f,-1.0f,  1.0f),
	};

	std::vector<MVec3> colors = {
		MVec3(1.0f, 0.0f, 0.0f),
		MVec3(0.0f, 1.0f, 0.0f),
		MVec3(0.0f, 0.0f, 1.0f),
		MVec3(1.0f, 1.0f, 0.0f),

		MVec3(1.0f, 0.0f, 1.0f),
		MVec3(0.0f, 1.0f, 1.0f),
		MVec3(0.0f, 0.0f, 0.0f),
		MVec3(1.0f, 1.0f, 1.0f)
	};

	std::vector<unsigned short> indices = {
		4, 2, 0, 
		2, 7, 3,

		6, 5, 7,
		1, 7, 5,

		0, 3, 1,
		4, 1, 5,

		4, 6, 2,
		2, 6, 7,

		6, 4, 5,
		1, 3, 7,

		0, 2, 3, 
		4, 0, 1,
	};

	std::vector<MVec3> normals = GenNormals(verts, indices);

	glGenBuffers(1, &this->VBO);
	glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
	glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(MVec3), &verts[0], GL_STATIC_DRAW);

	glGenBuffers(1, &this->CBO);
	glBindBuffer(GL_ARRAY_BUFFER, this->CBO);
	glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(MVec3), &colors[0], GL_STATIC_DRAW);

	glGenBuffers(1, &this->NBO);
	glBindBuffer(GL_ARRAY_BUFFER, this->NBO);
	glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(MVec3), &normals[0], GL_STATIC_DRAW);

	glGenBuffers(1, &this->EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned short), &indices[0], GL_STATIC_DRAW);

	this->shaders.Init();

	char shaders[][260] = {
		"VertShader.vert",
		"FragShader.frag"
	};

	this->shaders.AddShader(shaders, 2);

	this->Matrices();

	glUseProgram(this->shaders.Program);

	this->Matrix = glGetUniformLocation(this->shaders.Program, "MVP");
	this->ModelMatrix = glGetUniformLocation(this->shaders.Program, "Model");
	this->ViewMatrix = glGetUniformLocation(this->shaders.Program, "View");
	this->Light = glGetUniformLocation(this->shaders.Program, "LightPosWS");
}

void MB3_Renderer::Render(HWND hwnd) {
	HDC hdc = GetDC(hwnd);

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glUseProgram(this->shaders.Program);

	glUniformMatrix4fv(this->Matrix, 1, GL_FALSE, &this->MVP[0][0]);
	glUniformMatrix4fv(this->ModelMatrix, 1, GL_FALSE, &this->Model[0][0]);
	glUniformMatrix4fv(this->ViewMatrix, 1, GL_FALSE, &this->View[0][0]);

	MVec3 LightPos(4.0f, 4.0f, 4.0f);
	glUniform3f(this->Light, LightPos.x, LightPos.y, LightPos.z);

	glEnableVertexAttribArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

	glEnableVertexAttribArray(1);
	glBindBuffer(GL_ARRAY_BUFFER, this->CBO);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

	glEnableVertexAttribArray(2);
	glBindBuffer(GL_ARRAY_BUFFER, this->NBO);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->EBO);
	glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_SHORT, (void*)0);

	glDisableVertexAttribArray(0);
	glDisableVertexAttribArray(1);
	glDisableVertexAttribArray(2);

	SwapBuffers(hdc);
	ReleaseDC(hwnd, hdc);
}

void MB3_Renderer::Matrices() {
	glm::mat4 Proj = glm::perspective(glm::radians(45.0f), (float)ViewPortWidth / (float)ViewPortHeight, 0.1f, 100.0f);

	this->View = glm::lookAt(
		glm::vec3(4, 3, 3),
		glm::vec3(0, 0, 0),
		glm::vec3(0, 1, 0)
	);

	this->Model = glm::mat4(1.0f);

	this->MVP = Proj * this->View * this->Model;
}

void MB3_Renderer::Destroy() {
	this->MainViewport.Destroy();
	
	this->shaders.Destroy();

	glDisable(GL_SCISSOR_TEST);
	glDisable(GL_CULL_FACE);
	glDisable(GL_DEPTH_TEST);

	glDeleteBuffers(1, &this->VBO);
	glDeleteBuffers(1, &this->CBO);
	glDeleteBuffers(1, &this->EBO);
	glDeleteBuffers(1, &this->NBO);
	glDeleteVertexArrays(1, &this->VAO);
}