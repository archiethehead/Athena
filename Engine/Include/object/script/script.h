#pragma once

typedef void (*scriptFunction)();

class script {

public:

	script() = default;
	~script();

	enum scriptType : char {

		cpp,
		lua

	};

	scriptType type = cpp;

	enum functionName : char {

		ready = 0,
		process = 1,
		physicsProcess = 2,
		input = 3

	};

	static inline const char* functionNameLookupTable[4] = {

		"ready",
		"process",
		"physicsProcess",
		"input"

	};

	virtual bool init() { return false; };

	scriptFunction getFunction(char* name);

private:

};