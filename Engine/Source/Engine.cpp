#include "engine.h"
#include "debug/logger.h"
#include "SDL3/SDL_messagebox.h"
#include "object/actor/actor.h"
#include <csignal>

#if ((defined _MSVC_LANG) && (_MSVC_LANG == 202302L) && (defined _DEBUG))

	#include <stacktrace>

#endif

#include <string>

actor a;

athenaEngine::athenaEngine() :	engineMemoryManager(memoryManager::getMemoryManager()),
								engineViewport(viewport::getViewport()),
								engineRenderer(baseRenderer::createRenderer()),
								sceneRoot(new actor()){

#ifdef _WIN32

	SetUnhandledExceptionFilter(handleExceptionCrash);
	AddVectoredContinueHandler(1, handleExceptionCrash);

#endif

	std::signal(SIGFPE, handleSignalCrash);
	std::signal(SIGILL, handleSignalCrash);
	std::signal(SIGSEGV, handleSignalCrash);	

};

void athenaEngine::update(float fDelta) {
	
	static float time = 0.0f;
	time += fDelta;

	engineMemoryManager->searchForQueuedDeletes(sceneRoot);

}

void athenaEngine::setCrashCallback(CrashCallbackFunction CrashCallback) {

	sandboxCrashCallback = CrashCallback;

}

bool athenaEngine::init(int x, int y) {

	DEBUG_OUT("ATHENA ENGINE\n", outputOptions::none);
	DEBUG_OUT("\nInitializing Engine\n", outputOptions::none);

	if (!engineViewport->init(x, y)) return false;
	if (!engineRenderer->init(engineViewport->getWindowHandle())) return false;
	if (!engineMemoryManager->init()) return false;

	actor* b = new actor(sceneRoot);
	actor* c = new actor(b);
	actor* d = new actor(sceneRoot);

	b->queueDelete();

	DEBUG_OUT("Engine initialization success\n", outputOptions::none);
	return true;



}

athenaEngine& athenaEngine::getEngine() {

	static athenaEngine engineSingleton;
	return engineSingleton;

}

#ifdef _WIN32

LONG WINAPI athenaEngine::handleExceptionCrash(struct _EXCEPTION_POINTERS* ExceptionInformation) {

	crashProcedure();

	const char* crashDescription = "An unkown exception has occured, terminating program.";
	DWORD exception = ExceptionInformation->ExceptionRecord->ExceptionCode;

	switch (exception) {

	case EXCEPTION_IN_PAGE_ERROR:
		crashDescription = "The application attempted to access a memory-page that doesn't exist. This can occur as a result of the storage medium the software exists on being removed during execution.\n";
		break;

	case EXCEPTION_INT_OVERFLOW:
	case EXCEPTION_FLT_OVERFLOW:
		crashDescription = "A floating-point/integer overflow ocurred.\n";
		break;
	
	case EXCEPTION_FLT_INVALID_OPERATION:
	case EXCEPTION_FLT_DIVIDE_BY_ZERO:
		crashDescription = "An illegal floating point operation (e.g., divide by 0) occured.\n";
		break;

	case EXCEPTION_INT_DIVIDE_BY_ZERO:
		crashDescription = "A integer divide by zero exception occured.\n";
		break;

	case EXCEPTION_ILLEGAL_INSTRUCTION:
		crashDescription = "An illegal instruction was encountered. This many be the result of installing the incorrect binaries for your machine's architecture.\n";
		break;

	case EXCEPTION_ACCESS_VIOLATION:
		crashDescription = "An illegal memory operation occured.\n";
		break;

	case EXCEPTION_ARRAY_BOUNDS_EXCEEDED:
		crashDescription = "The bounds of an array were exceeded.\n";

	case EXCEPTION_STACK_OVERFLOW:
		crashDescription = "A stack memory overflow occured.\n";
		break;

	}

#if _MSVC_LANG == 202302L

	std::stacktrace stackTrace = std::stacktrace::current();
	std::string crashMessage = std::to_string(stackTrace).insert(0, "\nStack Trace:\n").insert(0, crashDescription);
	SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Crash Report", crashMessage.c_str(), viewport::getViewport()->getWindowHandle());

#else

	SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Crash Report", CrashDescription, CViewport::GetViewport()->GetWindowHandle());

#endif // _MSVC_LANG == 202302L

	killProgram();

	return EXCEPTION_EXECUTE_HANDLER;

}

#endif // ifdef _WIN32


void athenaEngine::handleSignalCrash(int Signal) {

	crashProcedure();

	const char* crashDescription;

	switch (Signal) {
	
	case (SIGFPE):
		crashDescription = "A floating point exception was triggered.\n";
		break;

	case (SIGILL):
		crashDescription = "An illegal instruction was encountered. This many be the result of installing the incorrect binaries for your machine's architecture.\n";
		break;

	case (SIGSEGV):
		crashDescription = "An illegal memory operation occured.\n";
		break;

	default:
		crashDescription = "?";
		break;
	
	}

#if ((((defined __linux__) && (defined __cplusplus) && (__cplusplus == 202302L)) || ((defined _WIN32) && (defined _MSVC_LANG) && (_MSVC_LANG == 202302L))) && (defined _DEBUG))

	std::stacktrace stackTrace = std::stacktrace::current();
	std::string crashMessage = std::to_string(stackTrace).insert(0, "\nStack Trace:\n").insert(0, crashDescription);
	SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Crash Report", crashMessage.c_str(), viewport::getViewport()->getWindowHandle());

#else

	SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Crash Report", CrashDescription, CViewport::GetViewport()->GetWindowHandle());

#endif

	killProgram();

}

void athenaEngine::crashProcedure() {

	FLUSH_LOGGER();

}

void athenaEngine::killProgram() {

	if (sandboxCrashCallback != nullptr)
		sandboxCrashCallback();

};

#pragma warning(push)
#pragma warning(disable: 28251)

void* operator new(size_t size) {

	if (void* mem = memoryManager::getMemoryManager()->memmalloc(size))
		return mem;
	abort();

};

void* operator new[](size_t size) {

	if (void* mem = memoryManager::getMemoryManager()->memmalloc(size))
		return mem;
	abort();

}

#pragma warning(pop)

void operator delete(void* mem) {

	memoryManager::getMemoryManager()->memfree(mem);

};

void operator delete[](void* mem) {

	memoryManager::getMemoryManager()->memfree(mem);

};
