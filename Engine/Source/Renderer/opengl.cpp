#include "renderer/openGL.h"
#include "debug/logger.h"
#include "glad/gl.h"

gpuHandle* openGLRenderer::getGPUHandle() {
	
	return new glGPUHandle();

}

bool openGLRenderer::init(SDL_Window* WindowHandle) {

	openGLRenderer::windowHandle = WindowHandle;
	openGLRenderer::GLContext = SDL_GL_CreateContext(openGLRenderer::windowHandle);

	if (!openGLRenderer::GLContext) goto Error;
	if(!SDL_GL_MakeCurrent(windowHandle, GLContext)) goto Error;
	gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress);

	DEBUG_OUT("OpenGL initialization success\n", outputOptions::none);

	return true;

Error:
	SDL_Quit();
	DEBUG_OUT("OpenGL init failed, %s\n", outputOptions::error, SDL_GetError());
	return false;

}

void openGLRenderer::clearColour() {

	glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

}

void openGLRenderer::beginFrame() {

	clearColour();

}

void openGLRenderer::endFrame() {

	SDL_GL_SwapWindow(windowHandle);

}

void openGLRenderer::draw(mesh* meshToRender) {

	if (meshToRender == nullptr || meshToRender->indices.size() == 0)
		return;

	glGPUHandle* glHandle = (glGPUHandle*)meshToRender->gpuHandlePtr;

	if (!glHandle->isUploaded) {
	
		glHandle->indexCount = (uint32_t)meshToRender->indices.size();

		glCreateVertexArrays(1, &(glHandle->vao));
		glCreateBuffers(1, &(glHandle->vbo));
		glCreateBuffers(1, &(glHandle->ebo));

		glNamedBufferStorage(glHandle->vbo, meshToRender->vertices.size() * sizeof(vertex), meshToRender->vertices.data(), 0);
		glNamedBufferStorage(glHandle->ebo, meshToRender->indices.size() * sizeof(uint16_t), meshToRender->indices.data(), 0);

		glVertexArrayVertexBuffer(glHandle->vao, 0, glHandle->vbo, 0, sizeof(vertex));
		glVertexArrayElementBuffer(glHandle->vao, glHandle->ebo);

		glEnableVertexArrayAttrib(glHandle->vao, 0);
		glVertexArrayAttribFormat(glHandle->vao, 0, 3, GL_FLOAT, GL_FALSE, offsetof(vertex, vertex::position));
		glVertexArrayAttribBinding(glHandle->vao, 0, 0);

		glEnableVertexArrayAttrib(glHandle->vao, 1);
		glVertexArrayAttribFormat(glHandle->vao, 1, 3, GL_FLOAT, GL_FALSE, offsetof(vertex, vertex::colour));
		glVertexArrayAttribBinding(glHandle->vao, 1, 0);

		glHandle->isUploaded = true;
	
	}

	glBindVertexArray(glHandle->vao);
	glDrawElements(GL_TRIANGLES, glHandle->indexCount, GL_UNSIGNED_SHORT, nullptr);

}
