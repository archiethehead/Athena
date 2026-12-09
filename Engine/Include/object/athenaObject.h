#pragma once

#include <cstdint>
#include "script/script.h"

class athenaObject {

public:

	athenaObject();
	virtual ~athenaObject() = default;

	uint64_t getID();

	void queueDelete();
	void dequeueDelete();
	virtual void forceDelete();
	void updateObject();
	bool isDeleteQueued();

	// Editor interface functions for editing object data. ALL
	// objects must implement.

	struct objectEditData {

		uint8_t newScriptType;

	};

	virtual objectEditData* getObjectData();
	virtual void setObjectData(objectEditData* newData);

private:

	bool deleteQueued = false;
	uint64_t id;
	script* objectScript = nullptr;

	uint64_t setid();

};