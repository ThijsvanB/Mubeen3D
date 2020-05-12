#include "MB3_Vec.h"

MVec3::MVec3() {
	this->x = 0.0f;
	this->y = 0.0f;
	this->z = 0.0f;
}

MVec3::MVec3(float x, float y, float z) {
	this->x = x;
	this->y = y;
	this->z = z;
}

MVec3::~MVec3() {

}

MVec3 MVec3::operator += (MVec3 vec) {
	this->x += vec.x;
	this->y += vec.y;
	this->z += vec.z;

	return *this;
}

MVec3 operator - (MVec3 vec1, MVec3 vec2) {
	MVec3 vec(vec1.x - vec2.x, vec1.y - vec2.y, vec1.z - vec2.z);
	return vec;
}

MVec3 Cross(MVec3 vec1, MVec3 vec2) {
	MVec3 vec;
	
	vec.x = vec1.y * vec2.z - vec1.z * vec2.y;
	vec.y = vec1.z * vec2.x - vec1.x * vec2.z;
	vec.z = vec1.x * vec2.y - vec1.y * vec2.x;

	return vec;
}