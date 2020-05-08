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

void MB3_Shaders::AddShader(char FileNames[][260], int filecount) {
	std::ifstream file;
	std::string ShadStr;
	std::stringstream ShadSStr;

	GLuint Shaders[2];

	for (int i = 0; i < 2; i++) {
		char* check = strrchr(FileNames[i], '.');

		file.open(FileNames[i]);
		ShadSStr << file.rdbuf();
		ShadStr = ShadSStr.str();
		file.close();

		const char* ShadSrc = ShadStr.c_str();

		if (strcmp(check, ".vert") == 0) {
			Shaders[i] = glCreateShader(GL_VERTEX_SHADER);
		}
		else if (strcmp(check, ".frag") == 0) {
			Shaders[i] = glCreateShader(GL_FRAGMENT_SHADER);
		}

		glShaderSource(Shaders[i], 1, &ShadSrc, NULL);
		glCompileShader(Shaders[i]);

		glAttachShader(this->Program, Shaders[i]);

		ShadSStr.str(std::string());
		ShadStr.clear();
	}

	glLinkProgram(this->Program);

	for (int i = 0; i < 2; i++) {
		glDetachShader(this->Program, Shaders[i]);
		glDeleteShader(Shaders[i]);
	}
}