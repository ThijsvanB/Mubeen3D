#include "Objects.h"

void DrawObj()
{
	GLfloat vertices[][3] =
	{
		{-1.0f, -1.0f, -1.0f},
		{-1.0f, -1.0f, 1.0f},
		{-1.0f, 1.0f, -1.0f},
		{-1.0f, 1.0f, 1.0f},
		{1.0f, -1.0f, -1.0f},
		{1.0f, -1.0f, 1.0f},
		{1.0f, 1.0f, -1.0f},
		{1.0f, 1.0f, 1.0f}
	};

	GLubyte normals[][3] =
	{
		{0.0f, 0.0f, -1.0f},
		{-1.0f, 0.0f, 0.0f},
		{0.0f, 0.0f, 1.0f},
		{0.0f, 0.0f, 1.0f},
		{1.0f, 0.0f, 0.0f},
		{1.0f, 0.0f, 0.0f},
		{0.0f, 1.0f, 0.0f},
		{0.0f, -1.0f, 0.0f}
	};

	GLubyte indices[][3] =
	{
		{0, 2, 3},
		{0, 1, 3},
		{0, 1, 5},
		{0, 4, 5},
		{0, 4, 6},
		{0, 2, 6},
		{4, 5, 7},
		{4, 6, 7},
		{2, 3, 7},
		{2, 6, 7},
		{3, 7, 5},
		{3, 5, 1},
	};

	glEnableClientState(GL_VERTEX_ARRAY);
	glEnableClientState(GL_NORMAL_ARRAY);
	glVertexPointer(3, GL_FLOAT, 0, vertices);
	glNormalPointer(GL_FLOAT, 0, normals);

	glDrawElements(GL_TRIANGLES, sizeof(indices), GL_UNSIGNED_BYTE, indices);

	glDisableClientState(GL_VERTEX_ARRAY);
}