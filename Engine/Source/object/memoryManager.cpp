#include "object/memoryManager.h"

memoryManager* memoryManager::getMemoryManager() {

	static memoryManager memoryManagerSingleton;
	return &memoryManagerSingleton;

}

memoryManager::memoryManager() {



}
