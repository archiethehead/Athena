#include "renderer/renderer.h"
#include "renderer/opengl.h"
#include "SDL3/SDL.h"

baseRenderer::graphicsAPI baseRenderer::currentGraphicsAPI = baseRenderer::graphicsAPI::opengl;

baseRenderer* baseRenderer::createRenderer() {

	static baseRenderer* rendererSingleton = nullptr;

	if (rendererSingleton == nullptr) {

		switch (baseRenderer::currentGraphicsAPI) {

		case baseRenderer::graphicsAPI::opengl:

			rendererSingleton = new openGLRenderer();


		}

	}

	return rendererSingleton;

}

void baseRenderer::queueRender(mesh* mesh) {

	size_t currentHead = (head++) & RENDER_QUEUE_BUFFER_MASK;
	renderBuffer[currentHead].meshPtr = mesh;
	renderBuffer[currentHead].isReady = true;

}
