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

private:

	bool deleteQueued = false;
	uint64_t id;
	script objectScript;

	uint64_t setid();

};