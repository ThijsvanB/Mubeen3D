#include "LoadShaders.h"
#include <stdio.h>

GLuint LoadProgram()
{
	FILE* vertfile;
	FILE* fragfile;
	long vlength, flength;
	const GLchar* vertsrc, * fragsrc;

	vertfile = fopen("Vertexshader.vert", "r");
	fseek(vertfile, 0, SEEK_END);
	vlength = ftell(vertfile);
	vertsrc = (char*)malloc(vlength + 1);
	fseek(vertfile, 0, SEEK_SET);
	fread(vertsrc, vlength, 1, vertfile);
	fclose(vertfile);

	fragfile = fopen("Fragmentshader.frag", "r");
	fseek(fragfile, 0, SEEK_END);
	flength = ftell(fragfile);
	fragsrc = (char*)malloc(flength + 1);
	fseek(fragfile, 0, SEEK_SET);
	fread(fragsrc, flength, 1, fragfile);
	fclose(fragfile);


}