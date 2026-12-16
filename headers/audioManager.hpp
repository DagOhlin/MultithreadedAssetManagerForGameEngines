#pragma once
#include <iostream>

#include "musicTrack.hpp"

class AudioManager
{
public:
	AudioManager() = default;
	~AudioManager() = default;

	void Initialize();
	void ShutDown();

private:
	ALCdevice* ALCDevice;
	ALCcontext* ALCContext;
};