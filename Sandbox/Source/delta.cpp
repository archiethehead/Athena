#include "delta.h"

int64_t  delta::lastFrameUnixEpochMilliseconds = 0;

float delta::getDeltaTime() {

	// https://gist.github.com/juniorcesarabreu/3800502afd96707ebffc337cab8d9185
	std::chrono::milliseconds milliseconds = duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch());

	long long currentUnixEpochMilliseconds = milliseconds.count();
	long long millisecondsPassed = currentUnixEpochMilliseconds - delta::lastFrameUnixEpochMilliseconds;
	float secondsPassed = millisecondsPassed / MILLISECONDS_IN_SECONDS;

	delta::lastFrameUnixEpochMilliseconds = currentUnixEpochMilliseconds;

	return secondsPassed;

}