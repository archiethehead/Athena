#pragma once

#include <chrono>

class delta {

private:
	static long long lastFrameUnixEpochMilliseconds;

public:
	static constexpr float MILLISECONDS_IN_SECONDS = 1000.0f;
	static float getDeltaTime();

};