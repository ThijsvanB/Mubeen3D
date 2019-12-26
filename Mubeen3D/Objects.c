#include "Objects.h"

void DrawObj()
{
	GLuint triVBO;

	const GLfloat diamond[4][2] = {
	{  0.0,  1.0  }, /* Top point */
	{  1.0,  0.0  }, /* Right point */
	{  0.0, -1.0  }, /* Bottom point */
	{ -1.0,  0.0  } }; /* Left point */

	const GLfloat colors[4][3] = {
	{  1.0,  0.0,  0.0  }, /* Red */
	{  0.0,  1.0,  0.0  }, /* Green */
	{  0.0,  0.0,  1.0  }, /* Blue */
	{  1.0,  1.0,  1.0  } }; /* White */

	glGenBuffers(1, &triVBO);
	glBindBuffer(GL_ARRAY_BUFFER, triVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(diamond), diamond, GL_STATIC_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER, triVBO);

	glVertexPointer(3, GL_FLOAT, 0, NULL);

	glEnableClientState(GL_VERTEX_ARRAY);

	glDrawArrays(GL_TRIANGLES, 0, sizeof(diamond) / sizeof(float) / 3);

	glFlush();
}