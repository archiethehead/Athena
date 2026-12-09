#include "object/actor/3d/actor3d.h"

athenaObject::objectEditData* actor3d::getObjectData() {
    
	return new actor3dEditData();

}

void actor3d::setObjectData(objectEditData* newData) {

	actor3dEditData* editData = (actor3dEditData*)newData;

	transform.setPosition(editData->position);
	transform.setScaling(editData->scaling);
	transform.setRotation(editData->rotation);

}
