#pragma once

#include <vector>
#include "object/athenaObject.h"

class actor : public athenaObject {

public:

	actor();
	actor(actor* parent);
	virtual ~actor() override;
	virtual void forceDelete() override;

	actor* getParent();
	size_t getChildCount();
	actor* getChild(size_t index);

	void reparent(actor* newParent);
	void addChild(actor* newChild);
	void deleteChildByID(uint64_t childID);

	struct actorEditData : public objectEditData {

		void* newParentActor;

	};

	virtual objectEditData* getObjectData() override;
	virtual void setObjectData(objectEditData* newData) override;

private:

	void recursiveDeleteActors(actor* rootObject);
	std::vector<actor*> childActors;
	actor* parentActor;

};