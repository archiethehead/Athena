#include "object/actor/3d/mesh.h"
#include "renderer/renderer.h"

mesh::mesh() {

	gpuHandlePtr = baseRenderer::createRenderer()->getGPUHandle();
	vertices.reserve(PREALLOCATED_BUFFER_SIZE_BYTES);
	indices.reserve(PREALLOCATED_BUFFER_SIZE_BYTES);

}

athenaObject::objectEditData* mesh::getObjectData() {
    return nullptr;
}

void mesh::setObjectData(objectEditData* newData) {}
