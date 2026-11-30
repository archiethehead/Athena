#pragma once

#include <cstdint>
#include "script/script.h"

class athenaObject {

public:


	athenaObject();
	virtual ~athenaObject() = default;

	void queueDelete();
	void dequeueDelete();
	void forceDelete();
	void updateObject();
	bool isDeleteQueued();

private:

	bool deleteQueued = false;
	uint64_t id;
	script objectScript;

	uint64_t setid();

};