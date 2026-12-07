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

	virtual const char* getFunctionString(functionName name) { return nullptr; }

	virtual void call(char* name) {}
	virtual bool init() { return false; }

private:

};