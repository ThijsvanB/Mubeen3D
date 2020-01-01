#include <gl/glew.h>
#include <gl/wglew.h>

struct object
{
	/*type is the kind of object, like a polygon/light/bone etc, currently one 1 kind*/
	int type;
	/*Vertices, only for polygon*/
	GLfloat vertices[][3];
	
};

void MUB_DrawObj();