#pragma once

#include <cstdlib>

class memoryManager {

public:

	memoryManager* getMemoryManager();


private:

	memoryManager();

	size_t bytesAllocated = 0;
	size_t objectsAllocated = 0;

};

class memoryTag {

public:

	bool isHead();
	bool isTail();

	memoryTag* getPrevious();
	memoryTag* getNext();

	size_t getSize();

	void splitMemory(size_t newSize);
	void combineMemory(memoryTag* newMemory);


private:
	memoryTag* previous;
	memoryTag* next;
	size_t size;

};