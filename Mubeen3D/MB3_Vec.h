#pragma once

class MVec3 {
public:
	float x, y, z;

	MVec3();
	MVec3(float x, float y, float z);
	~MVec3();

	MVec3 operator += (MVec3 vec);
	MVec3 friend operator - (MVec3 vec1, MVec3 vec2);
};

MVec3 Cross(MVec3 vec1, MVec3 vec2);