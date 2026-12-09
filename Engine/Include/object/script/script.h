#pragma once

#include <cstdint>

typedef void (*scriptFunction)();

class script {

public:

	script() = default;
	virtual ~script() = default;

	enum scriptType : uint8_t {

		cpp,
		lua

	};

	scriptType type = scriptType::cpp;

	enum functionName : uint8_t {

		ready = 0,
		process = 1,
		physicsProcess = 2,
		input = 3

	};

	virtual const char* getFunctionString(functionName name) = 0;
	virtual void call(char* name) = 0;
	virtual bool init() = 0;

	static script* createScript(scriptType type);

private:

};