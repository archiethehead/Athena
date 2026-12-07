#include "debug/logger.h"
#include "mimalloc.h"
#include "object/memoryManager.h"

bool memoryManager::init() {

	if (mi_reserve_os_memory(GIGABYTE(RESERVED_MEMORY_GIGABYTES), false, true)) {

		DEBUG_OUT("Failed to reserve memory pool\n", outputOptions::error);
		return false;

	}

	DEBUG_OUT("Memory pool reservation success\n", outputOptions::none);
	mi_option_disable(mi_option_limit_os_alloc);
	return true;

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

bool memoryManager::searchForQueuedDeletes(actor* rootObject) {

	if (rootObject == nullptr)
		return false;

	if (rootObject->isDeleteQueued()) {
	
		rootObject->forceDelete();
		return true;
	
	}

	for (int i = 0; i < rootObject->getChildCount(); i++) {
	
		bool wasDeleted = searchForQueuedDeletes(rootObject->getChild(i));

		if (wasDeleted)
			i--;

	}

	return false;

}

size_t memoryManager::getBytesAllocated() {
	
	return bytesAllocated;

}

size_t memoryManager::getObjectsAllocated() {
	
	return objectsAllocated;

}
