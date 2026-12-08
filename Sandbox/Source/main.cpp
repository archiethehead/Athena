#include "delta.h"
#include "engine.h"
#ifdef _WIN32

	#ifndef _DEBUG

		#pragma comment(linker, "/subsystem:windows /ENTRY:mainCRTStartup")

	#endif //ifdef _DEBUG

#endif // ifdef _WIN32

static void crash() {

	exit(EXIT_FAILURE);

}

int main() {
	
	athenaEngine engine = athenaEngine::getEngine();
	engine.setCrashCallback(crash);

	if (!engine.init(540, 480)) return -1;



	while (true) {

		engine.update(delta::getDeltaTime());

	}

	return 0;

}