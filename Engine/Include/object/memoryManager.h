#pragma once

#include "actor/actor.h"

class memoryManager {

public:

	size_t getBytesAllocated();
	size_t getObjectsAllocated();

	bool init();

	static constexpr size_t GIGABYTE(size_t bytes) {
		return bytes << 30;
	}

	static constexpr size_t MEGABYTE(size_t bytes) {
		return bytes << 20;
	}

	static constexpr size_t KILOBYTE(size_t bytes) {
		return bytes << 10;
	}

	static memoryManager* getMemoryManager();

	void* memmalloc(size_t size);
	void memfree(void* mem);

	bool searchForQueuedDeletes(actor* rootObject);
	void recursiveDeleteActors(actor* parent);

private:

	memoryManager() = default;

	size_t bytesAllocated = 0;
	size_t objectsAllocated = 0;

	static constexpr size_t RESERVED_MEMORY_GIGABYTES = 2;

};