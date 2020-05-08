#pragma once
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

	void AddShader(const char* VertFile, const char* FragFile);

	void Destroy();
};