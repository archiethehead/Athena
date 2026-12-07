#pragma once

#include "object/actor/3d/actor3d.h"
#include "maths/maths.h"

class mesh : public actor3d {

public:

	std::vector<vertex> vertices;
	std::vector<uint16_t> indices;

private:

};