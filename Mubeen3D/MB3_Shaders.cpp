#include "MB3_Shaders.h"

MB3_Shaders::MB3_Shaders() {

}

MB3_Shaders::~MB3_Shaders() {

}

void MB3_Shaders::Init() {
	this->Program = glCreateProgram();
}

void MB3_Shaders::Destroy() {
	glDeleteProgram(this->Program);
}

void MB3_Shaders::AddShader(const char* VertFile, const char* FragFile) {
	std::ifstream file;
	std::streamsize size;

	std::string VertStr;
	std::string FragStr;

	std::stringstream VertSStr;
	std::stringstream FragSStr;

	file.open(VertFile);
	VertSStr << file.rdbuf();
	VertStr = VertSStr.str();
	file.close();

	file.open(FragFile);
	FragSStr << file.rdbuf();
	FragStr = FragSStr.str();
	file.close();

	const char* VertSrc = VertStr.c_str();
	const char* FragSrc = FragStr.c_str();

	GLuint VertShader = glCreateShader(GL_VERTEX_SHADER);
	GLuint FragShader = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(VertShader, 1, &VertSrc, NULL);
	glCompileShader(VertShader);

	glShaderSource(FragShader, 1, &FragSrc, NULL);
	glCompileShader(FragShader);

	glAttachShader(this->Program, VertShader);
	glAttachShader(this->Program, FragShader);

	glLinkProgram(this->Program);

	glDetachShader(this->Program, VertShader);
	glDetachShader(this->Program, FragShader);

	glDeleteShader(VertShader);
	glDeleteShader(FragShader);
}