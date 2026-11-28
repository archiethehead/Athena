#pragma once

#include <cstdint>

class athenaObject {

public:
	
	uint64_t id;

	athenaObject();
	~athenaObject() = default;

	void queueDelete();
	void dequeueDelete();
	void forceDelete();
	void updateObject();
	bool isDeleteQueued();

private:

	bool deleteQueued = false;

	uint64_t setid();

};