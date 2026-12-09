#include "object/actor/actor.h"

actor::actor() {

	parentActor = nullptr;
	childActors.reserve(sizeof(actor) * 10);
	printf("Allocating Object %llu\n", this->getID());

}

actor::actor(actor* parent) {

	if (parent == nullptr)
		abort();

	this->reparent(parent);
	childActors.reserve(sizeof(actor) * 10);
	printf("Allocating Object %llu\n", this->getID());

}

actor::~actor() {

}

void actor::forceDelete() {

	recursiveDeleteActors(this);

}

actor* actor::getParent() {
	
	return parentActor;

}

size_t actor::getChildCount() {
	
	return childActors.size();

}

actor* actor::getChild(size_t index) {

	if (index + 1 > childActors.size() || index < 0)
		return nullptr;
	
	return (childActors[index]);

}

void actor::reparent(actor* newParent) {

	if (newParent == nullptr)
		abort();

	parentActor = newParent;
	parentActor->addChild(this);

}

void actor::addChild(actor* newChild) {

	if (newChild == nullptr)
		abort();

	childActors.push_back(newChild);

}

void actor::deleteChildByID(uint64_t childID) {

	for (int i = 0; i < childActors.size(); i++) {
	
		if (childActors[i]->getID() == childID) {
		
			std::swap(childActors[i], childActors.back());
			childActors.pop_back();
			return;

		}

	}

}

athenaObject::objectEditData* actor::getObjectData() {

	return new actorEditData();

}

void actor::setObjectData(objectEditData* newData) {

	actorEditData* editData = (actorEditData*)newData;
	parentActor = (actor*)editData->newParentActor;

}

void actor::recursiveDeleteActors(actor* rootObject) {

	if (rootObject == nullptr)
		return;

	while (rootObject->getChildCount() > 0)
		recursiveDeleteActors(rootObject->getChild(0));

	printf("Deleting Object %llu\n", rootObject->getID());

	if (rootObject->getParent() != nullptr)
		rootObject->getParent()->deleteChildByID(rootObject->getID());

	delete rootObject;

}