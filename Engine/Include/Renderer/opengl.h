#pragma once
#include "SDL3/SDL.h"
#include "renderer/renderer.h"


class openGLRenderer : public baseRenderer {

public:

	gpuHandle* getGPUHandle() override;

	openGLRenderer() = default;
	bool init(SDL_Window* WindowHandle) override;

	void clearColour() override;
	void beginFrame() override;
	void endFrame() override;

private:

	struct glGPUHandle : public gpuHandle {

		uint32_t vao = 0;
		uint32_t vbo = 0;
		uint32_t ebo = 0;
		int32_t indexCount = 0;

	};

	virtual void draw(mesh* meshToRender) override;
	SDL_GLContext GLContext = nullptr;
	SDL_Window* windowHandle = nullptr;

};