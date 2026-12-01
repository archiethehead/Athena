#include "maths/maths.h"

transform3d::transform3d() {

	position = vector3(0.0f);
	scaling = vector3(1.0f);
	rotation = quaternion(1.0f, 0.0f, 0.0f, 0.0f);

}

vector3 transform3d::getPosition() {

	return position;

}

void transform3d::setPosition(vector3 newPosition) {

	position = newPosition;

}

vector3 transform3d::getScaling() {

	return scaling;

}

void transform3d::setScaling(vector3 newScaling) {

	scaling = newScaling;

}

quaternion transform3d::getRotation() {
	
	return rotation;

}

void transform3d::setRotation(quaternion newRotation) {

	rotation = newRotation;

}

void transform3d::move(vector3 amount) {

	position += amount;

}

void transform3d::rotate(quaternion amount) {

	rotation *= amount;

}

void transform3d::scale(float factor) {

	scaling *= factor;

}

vector3 transform3d::getLook() {
	
	return (rotation * vector3(0, 0, -1));

}

vector3 transform3d::getUp() {

	return (rotation * vector3(0, 1, 0));

}

vector3 transform3d::getRight() {

	return (rotation * vector3(1, 0	, 0));

}

void transform3d::lookAt(vector3 at) {

	float dot = glm::dot(vector3(0, 0, -1), at);

	if (dot > 0.999999 || dot < -0.999999) {
	
		rotation = quaternion(0.0f, 0.0f, 0.0f, 1.0f);
		return;

	}

	vector3 newRotation = glm::cross(vector3(0,0,-1), at);
	float v1len = glm::length(vector3(0, 0, -1));
	float v2len = glm::length(at);
	float w = glm::sqrt((v1len * v1len) * (v2len * v2len)) + dot;

	rotation.x = newRotation.x;
	rotation.y = newRotation.y;
	rotation.z = newRotation.z;
	rotation.w = w;

}

matrix4 transform3d::getMatrix() {
	
	matrix4 t = glm::translate(glm::mat4(1.0), position);
	matrix4 s = glm::scale(glm::mat4(1.0), scaling);
	matrix4 r = glm::toMat4(rotation);

	matrix4 modelMatrix = t * r * s;

	return(modelMatrix);

}