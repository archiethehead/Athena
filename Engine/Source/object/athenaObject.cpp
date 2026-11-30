#include "object/athenaObject.h"

athenaObject::athenaObject() : id(setid()) {}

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

uint64_t athenaObject::setid() {

	return (uint64_t)this;

}