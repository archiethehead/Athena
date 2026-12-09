#pragma once

#include "object/actor/3d/actor3d.h"
#include "maths/maths.h"

struct gpuHandle;

class mesh : public actor3d {

public:

	mesh();
	~mesh() = default;

	std::vector<vertex> vertices;
	std::vector<uint16_t> indices;
	gpuHandle *gpuHandlePtr;

	struct meshEditData : public actor3dEditData {


	};

	virtual objectEditData* getObjectData() override;
	virtual void setObjectData(objectEditData* newData) override;

private:

	static constexpr size_t PREALLOCATED_BUFFER_SIZE_BYTES = 1024;

};