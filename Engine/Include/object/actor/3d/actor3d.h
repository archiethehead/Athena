#pragma once

#include "object/actor/actor.h"
#include "maths/maths.h"

class actor3d : public actor {

public:

	transform3d transform;

	struct actor3dEditData : public actorEditData {

		vector3 position;
		vector3 scaling;
		quaternion rotation;

	};

	virtual objectEditData* getObjectData() override;
	virtual void setObjectData(objectEditData* newData) override;

private:

};