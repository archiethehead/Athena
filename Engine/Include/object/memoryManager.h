#pragma once

#include <cstdlib>

class memoryManager {

public:

	bool init();

	static constexpr size_t gigabyte(size_t x);
	static constexpr size_t megabyte(size_t x);
	static constexpr size_t kilobyte(size_t x);

	static memoryManager* getMemoryManager();

	void* malloc(size_t size);
	void free(void* mem);

	size_t getBytesAllocated();

private:

	memoryManager() = default;

	static constexpr size_t reservedMemory = 2;

	size_t bytesAllocated = 0;
	size_t objectsAllocated = 0;

};