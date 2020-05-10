#version 330 core

layout(location = 0) in vec3 VertPos;
layout(location = 1) in vec3 VertCol;

uniform mat4 MVP;

out vec3 FragCol;

void main() {
	gl_Position = MVP * vec4(VertPos, 1);

	FragCol = VertCol;
}