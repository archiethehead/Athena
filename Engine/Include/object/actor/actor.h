#pragma once

#include <vector>
#include "object/athenaObject.h"

class actor : public athenaObject {

public:

	actor();
	actor(actor* parent);
	virtual ~actor() = default;

	std::vector<actor> childActors;
	actor* parentActor;

private:


};