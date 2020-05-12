#version 330 core

in vec3 FragCol;
in vec3 PosWS;
in vec3 NormCS;
in vec3 EyeDirCS;
in vec3 LightDirCS;

out vec3 color;

uniform vec3 LightPosWS;

void main() {
	vec3 LightCol = vec3(1, 1, 1);
	float LightPower = 50.0f;

	vec3 MatDiffCol = FragCol;
	vec3 MatAmbCol = vec3(0.1, 0.1, 0.1) * MatDiffCol;
	vec3 MatSpecCol = vec3(0.3, 0.3, 0.3);

	float dist = length(LightPosWS - PosWS);

	vec3 n = normalize(NormCS);
	vec3 l = normalize(LightDirCS);

	float costheta = clamp(dot(n,l), 0, 1);

	vec3 E = normalize(EyeDirCS);
	vec3 R = reflect(-l, n);

	float cosalpha = clamp(dot(E, R), 0, 1);

	color = 
	MatAmbCol + 
	MatDiffCol * LightCol * LightPower * costheta / (dist * dist) +
	MatSpecCol * LightCol * LightPower * pow(cosalpha, 5) / (dist * dist);

}