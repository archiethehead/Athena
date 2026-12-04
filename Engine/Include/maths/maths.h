#pragma once

#define GLM_FORCE_RADIANS
#define GLM_ENABLE_EXPERIMENTAL

#include "glm.hpp"
#include "gtx/quaternion.hpp"
#include "gtc/matrix_transform.hpp"

typedef glm::vec2 vector2;
typedef glm::vec3 vector3;
typedef glm::vec4 vector4;
typedef glm::quat quaternion;
typedef glm::mat3 matrix3;
typedef glm::mat4 matrix4;

class transform3d {

public:

	transform3d();
	~transform3d() = default;

	vector3 getPosition();
	void setPosition(vector3 newPosition);

	vector3 getScaling();
	void setScaling(vector3 newScaling);

	quaternion getRotation();
	void setRotation(quaternion newRotation);

	void move(vector3 amount);
	void rotate(quaternion amount);
	void scale(float factor);

	vector3 getLook();
	vector3 getUp();
	vector3 getRight();

	void lookAt(vector3 at);

	matrix4 getMatrix();

private:

	vector3 position;
	vector3 scaling;
	quaternion rotation;

};

struct vertex {

	vertex() = default;
	~vertex() = default;

	vector3 position;
	vector3 colour;

};