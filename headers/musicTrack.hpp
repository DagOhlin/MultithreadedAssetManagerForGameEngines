#pragma once
#include <string>
#include <iostream>
#include <alc.h>
#include <al.h>
#include <sndfile.h>

class MusicTrack
{
public:
	MusicTrack() = default;
	~MusicTrack() = default;
	
	void Play();
	void Delete();
	void UpdateBufferStream();
	void LoadFile(std::string path);

private:
	ALuint source;
	float pitch = 1.0f;
	float gain = 1;
	float position[3] = { 0, 0, 0 };
	float velocity[3] = { 0, 0, 0 };

	static const int BUFFER_SAMPLES = 8192;
	static const int NUM_BUFFERS = 4;
	ALuint buffers[NUM_BUFFERS];
	SNDFILE* sndfile;
	SF_INFO sfInfo;
	short* membuf;
	ALenum format;
};