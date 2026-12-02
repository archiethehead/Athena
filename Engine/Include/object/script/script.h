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

	scriptType type = scriptType::cpp;

	enum functionName : char {

		ready = 0,
		process = 1,
		physicsProcess = 2,
		input = 3

	};

	const char* getFunctionString(functionName name);

	virtual void call(char* name) {};
	virtual bool init() { return false; };

private:

	static inline const char* functionNameLookupTable[4] = {

		"ready",
		"process",
		"physicsProcess",
		"input"

	};

};