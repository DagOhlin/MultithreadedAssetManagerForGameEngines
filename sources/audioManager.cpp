#include "audioManager.hpp"

void AudioManager::Initialize()
{
	this->ALCDevice = alcOpenDevice(nullptr);
	if (!this->ALCDevice) std::cout << "failed to get sound device!" << std::endl;

	this->ALCContext = alcCreateContext(this->ALCDevice, nullptr);
	if (!this->ALCContext) std::cout << "failed to create context!" << std::endl;

	if(!alcMakeContextCurrent(this->ALCContext)) std::cout << "failed to set this as current context!" << std::endl;

	const ALCchar* name = nullptr;
	if (alcIsExtensionPresent(this->ALCDevice, "ALC_ENUMERATE_ALL_EXT"))
	{
		name = alcGetString(this->ALCDevice, ALC_ALL_DEVICES_SPECIFIER);
	}
	if (!name || alcGetError(this->ALCDevice) != AL_NO_ERROR)
	{
		name = alcGetString(this->ALCDevice, ALC_DEVICE_SPECIFIER);
	}

	std::cout << "opened " << name << std::endl;
}

void AudioManager::ShutDown()
{
	for (int i = 0; i < this->tracks.size(); i++)
	{
		if(this->tracks[i] != nullptr)
		{
			this->tracks[i]->Delete();
			delete this->tracks[i];
		}
	}

	if (!alcMakeContextCurrent(nullptr)) std::cout << "failed to unset context during termination!" << std::endl;
	alcDestroyContext(this->ALCContext);

	if (!alcCloseDevice(this->ALCDevice)) std::cout << "failed to close sound device!" << std::endl;
}

void AudioManager::Update()
{
	for (int i = 0; i < this->tracks.size(); i++)
	{
		this->tracks[i]->UpdateBufferStream();
	}
}

MusicTrack *AudioManager::LoadMusicTrack(std::string path)
{
	//unzip the musicfile hee later

	MusicTrack* track = new MusicTrack();
	track->LoadFile(path);
	this->tracks.emplace_back(track);

    return this->tracks.back();
}
