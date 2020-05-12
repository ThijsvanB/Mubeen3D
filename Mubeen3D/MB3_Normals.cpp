#include "MB3_Normals.h"

std::vector<MVec3> GenNormals(std::vector<MVec3> verts, std::vector<unsigned short> indices) {
	std::vector<MVec3> vertnormals = {
		MVec3(0.0f, 0.0f, 0.0f),
		MVec3(0.0f, 0.0f, 0.0f),
		MVec3(0.0f, 0.0f, 0.0f),
		MVec3(0.0f, 0.0f, 0.0f),

		MVec3(0.0f, 0.0f, 0.0f),
		MVec3(0.0f, 0.0f, 0.0f),
		MVec3(0.0f, 0.0f, 0.0f),
		MVec3(0.0f, 0.0f, 0.0f),
	};

	for (int i = 0; i < indices.size(); i += 3) {
		int v0 = indices[i];
		int v1 = indices[i + 1];
		int v2 = indices[i + 2];

		MVec3 edge1 = verts[v1] - verts[v0];
		MVec3 edge2 = verts[v2] - verts[v0];

		vertnormals[v0] += Cross(edge1, edge2);
		vertnormals[v1] += Cross(edge1, edge2);
		vertnormals[v2] += Cross(edge1, edge2);
	}

	return vertnormals;
}