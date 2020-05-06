#include "MB3_Viewport.h"

MB3_Viewport::MB3_Viewport() {

}

MB3_Viewport::~MB3_Viewport() {

}

void MB3_Viewport::Set(int x, int y, int w, int h) {
	this->xpos = x;
	this->ypos = y;
	this->width = w;
	this->height = h;

	glEnable(GL_SCISSOR_TEST);
}

void MB3_Viewport::Draw() {
	glScissor(this->xpos, this->ypos, this->width, this->height);
	glViewport(this->xpos, this->ypos, this->width, this->height);
}

void MB3_Viewport::Destroy() {
	glDisable(GL_SCISSOR_TEST);
}