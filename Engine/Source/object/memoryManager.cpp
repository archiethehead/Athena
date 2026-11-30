#include "debug/logger.h"
#include "mimalloc.h"
#include "object/memoryManager.h"

bool memoryManager::init() {

	if (mi_reserve_os_memory(gigabyte(reservedMemoryGigabytes), false, true)) {

		DEBUG_OUT("Failed to reserve memory pool\n", outputOptions::error);
		return false;

	}

	DEBUG_OUT("Memory pool reservation success\n", outputOptions::none);
	mi_option_disable(mi_option_limit_os_alloc);
	return true;

}

constexpr size_t memoryManager::gigabyte(size_t bytes) {
	return bytes << 30;
}

constexpr size_t memoryManager::megabyte(size_t bytes) {
	return bytes << 20;
}

constexpr size_t memoryManager::kilobyte(size_t bytes) {
	return bytes << 10;
}

memoryManager* memoryManager::getMemoryManager() {

	static memoryManager memoryManagerSingleton;
	return &memoryManagerSingleton;

}

void* memoryManager::memmalloc(size_t size) {

	objectsAllocated++;
	bytesAllocated += size;
	return mi_malloc(size);
	
}

void memoryManager::memfree(void* mem) {

	objectsAllocated--;
	bytesAllocated -= mi_usable_size(mem);
	mi_free(mem);

}

size_t memoryManager::getBytesAllocated() {
	
	return bytesAllocated;

}

size_t memoryManager::getObjectsAllocated() {
	
	return objectsAllocated;

}
