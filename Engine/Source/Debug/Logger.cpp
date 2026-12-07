#include "debug/logger.h"
#include <cstdio>
#include <cstdarg>
#include <windows.h>

logger::logger() {

	loggerListenerThread = std::thread(&logger::listenLoop, this);

}

logger::~logger() {

	if (loggerListenerThread.joinable())
		loggerListenerThread.join();

}

logger& logger::getLogger() {

	static logger loggerSingleton;
	return loggerSingleton;

}

void logger::out(const char* format, outputOptions option, ...) {

	size_t currentHead = (head++) & LOG_BUFFER_MASK;
	logBuffer[currentHead].option = option;
	
	va_list args;
	va_start(args, option);
	logBuffer[currentHead].len = vsnprintf(logBuffer[currentHead].log, sizeof(logBuffer[currentHead].log), format, args);
	va_end(args);

	logBuffer[currentHead].isReady = true;

}

void logger::flush() {

	while (tail < head) {
		
		log* currentLog = &(logBuffer[tail & LOG_BUFFER_MASK]);
		
		if (!currentLog->isReady)
			continue;

		formattedOutput(currentLog);
		tail++;

	}

}

void logger::listenLoop() {

	while (true) {
	
		if (!logBuffer[tail & LOG_BUFFER_MASK].isReady) {
		
			std::this_thread::yield();
			continue;

		}

		log* currentLog = &(logBuffer[tail & LOG_BUFFER_MASK]);
		formattedOutput(currentLog);
		tail++;

	}

}

void logger::formattedOutput(log* currentLog) {

	char outputBuffer[LOG_SIZE] = {0};

	if (currentLog->option != outputOptions::none) {

		const char* prefix = (currentLog->option == outputOptions::error) ? "ERROR: " : "WARNING: ";
		size_t prefixLen = strlen(prefix);
		memcpy_s(outputBuffer + prefixLen, LOG_SIZE, currentLog->log, currentLog->len);
		memcpy_s(outputBuffer, LOG_SIZE, prefix, prefixLen);

	}

	else
		memcpy_s(outputBuffer, LOG_SIZE, currentLog->log, currentLog->len);

#ifdef _WIN32

	if (IsDebuggerPresent())
		OutputDebugStringA(outputBuffer);

	else
		//	printf_s("%s", CurrentLog->Log);
		fputs(outputBuffer, stdout);

#else

	fputs(outputBuffer, stdout);

#endif // ifdef _WIN32

}