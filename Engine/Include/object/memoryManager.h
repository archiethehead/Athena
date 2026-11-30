#pragma once

class memoryManager {

public:

	bool init();

	static constexpr size_t gigabyte(size_t bytes);
	static constexpr size_t megabyte(size_t bytes);
	static constexpr size_t kilobyte(size_t bytes);

	static memoryManager* getMemoryManager();

	void* memmalloc(size_t size);
	void memfree(void* mem);

	size_t getBytesAllocated();
	size_t getObjectsAllocated();

private:

	memoryManager() = default;

	static constexpr size_t reservedMemoryGigabytes = 2;

	size_t bytesAllocated = 0;
	size_t objectsAllocated = 0;

};