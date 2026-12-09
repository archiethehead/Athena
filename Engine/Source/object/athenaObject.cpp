#include "object/athenaObject.h"

athenaObject::athenaObject() : id(setid()) {}

uint64_t athenaObject::getID() {
    return id;
}

void athenaObject::queueDelete() {

	deleteQueued = true;

}

void athenaObject::dequeueDelete() {

	deleteQueued = false;

}

void athenaObject::forceDelete() {

	delete this;

}

bool athenaObject::isDeleteQueued() {
	
	return deleteQueued;

}

athenaObject::objectEditData* athenaObject::getObjectData() {
    
	return new objectEditData();

}

void athenaObject::setObjectData(athenaObject::objectEditData* newData) {

	delete objectScript;
	objectScript = script::createScript((script::scriptType)newData->newScriptType);

}

uint64_t athenaObject::setid() {

	return (uint64_t)this;

}