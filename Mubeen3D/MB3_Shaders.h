#pragma once
#pragma warning(disable : 4996)

#include <fstream>
#include <string>
#include <sstream>
#include <gl/glew.h>

class MB3_Shaders {
public:
	GLuint Program;

	MB3_Shaders();
	~MB3_Shaders();

	void Init();

	void AddShader(char FileNames[][260], int filecount);

	void Destroy();
};