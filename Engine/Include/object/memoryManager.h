#pragma once

#include "actor/actor.h"

class memoryManager {

public:

	size_t getBytesAllocated();
	size_t getObjectsAllocated();

	bool init();

	static constexpr size_t gigabyte(size_t bytes);
	static constexpr size_t megabyte(size_t bytes);
	static constexpr size_t kilobyte(size_t bytes);

	static memoryManager* getMemoryManager();

	void* memmalloc(size_t size);
	void memfree(void* mem);

	bool searchForQueuedDeletes(actor* rootObject);
	void recursiveDeleteActors(actor* parent);

private:

	memoryManager() = default;

	size_t bytesAllocated = 0;
	size_t objectsAllocated = 0;

	static constexpr size_t reservedMemoryGigabytes = 2;

};