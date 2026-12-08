#pragma once

#include <atomic>
#include <thread>
#include "object/actor/3d/mesh.h"
#include "object/memoryManager.h"

struct SDL_Window;

struct gpuHandle {

	bool isUploaded = false;
	virtual ~gpuHandle() = default;

};

class baseRenderer {

public:

	virtual gpuHandle* getGPUHandle() = 0;
	
	virtual bool init(SDL_Window* windowHandle) { return false; }

	virtual void clearColour() = 0;
	virtual void beginFrame() = 0;
	virtual void endFrame() = 0;

	enum graphicsAPI : char {

		opengl

	};

	static graphicsAPI currentGraphicsAPI;
	static baseRenderer* createRenderer();

	void queueRenderTask(mesh* meshToQueue);

protected:
	baseRenderer();
	~baseRenderer();

private:

	struct renderTask {

		mesh* meshPtr;
		std::atomic<bool> isReady = false;

	};

	// Compiler limit for array size is 2GB exactly, which overlows by 1 with standard exponent maths,
	// so we subtract one or the compiler will throw an error for the render buffer.

	static constexpr size_t RENDER_BUFFER_SIZE = (memoryManager::GIGABYTE(2) / sizeof(renderTask)) - 1;
	static constexpr size_t RENDER_QUEUE_BUFFER_MASK = RENDER_BUFFER_SIZE - 1;

	renderTask renderBuffer[RENDER_BUFFER_SIZE];
	alignas(64) std::atomic<size_t> tail;
	alignas(64) std::atomic<size_t> head;
	std::thread rendererListenerThread;

	void listenLoop();
	virtual void draw(mesh* meshToRender) = 0;

};