#version 330 core

layout(location = 0) in vec3 VertPos;
layout(location = 1) in vec3 VertCol;
layout(location = 2) in vec3 VertNorm;

uniform mat4 MVP;
uniform mat4 Model;
uniform mat4 View;
uniform vec3 LightPosWS;

out vec3 FragCol;
out vec3 PosWS;
out vec3 NormCS;
out vec3 EyeDirCS;
out vec3 LightDirCS;

void main() {
	gl_Position = MVP * vec4(VertPos, 1);

	PosWS = (Model * vec4(VertPos, 1)).xyz;

	vec3 VertPosCS = (View * Model * vec4(VertPos, 1)).xyz;
	EyeDirCS = vec3(0,0,0) - VertPosCS;

	vec3 LightPosCS = (View * vec4(LightPosWS, 1)).xyz;
	LightDirCS = LightPosCS + EyeDirCS;

	NormCS = (View * Model * vec4(VertNorm,0)).xyz;

	FragCol = VertCol;
}