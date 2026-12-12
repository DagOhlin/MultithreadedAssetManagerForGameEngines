#pragma once
#include <iostream>
#include <vector>

#include "musicTrack.hpp"
#include "poolAllocator.hpp"

class AudioManager
{
public:
	AudioManager() = default;
	~AudioManager() = default;

	void Initialize();
	void ShutDown();
	void Update();

	MusicTrack* LoadMusicTrack(std::string path);

private:
	ALCdevice* ALCDevice;
	ALCcontext* ALCContext;

	std::vector<MusicTrack*> tracks;
};