#pragma once

// UreTech .wav library
// WARNING: not tested on float / double sample types

#include<cc/util/utypes.h>
#include<cc/cc-config.h>
#include<cc/ccsb/ccsb.h>

#define SAMPLE_RATE_10K_SHT (10000ULL) // DO NOT USE THIS

#define SAMPLE_RATE_44_1K_CD (44100ULL)
#define SAMPLE_RATE_48K_DAT (48000ULL)

#define SAMPLE_RATE_128K_GIO (128000ULL) // DO NOT USE THIS
#define SAMPLE_RATE_1M_BRUH (1000000ULL) // DO NOT USE THIS
#define SAMPLE_RATE_10M_BRUH (SAMPLE_RATE_1M_BRUH * 10ULL) // DO NOT USE THIS
#define SAMPLE_RATE_100M_BRUH (SAMPLE_RATE_1M_BRUH * 100ULL) // DO NOT USE THIS

#define WAVE_FORMAT_PCM 1ULL
#define WAVE_FORMAT_ADPCM 2ULL
#define WAVE_FORMAT_IEEE_FLOAT 3ULL

struct wav_header {
	char magic[4]; // RIFF
	ssize fileSize;
	char magicWave[4]; // WAVE
	char fmtid[4]; // "fmt " without null terminator
	ssize fmtChunkSize; // fix 16byte
	// fmt chunk ...
	u16 typeFormat;
	u16 channelCount;
	u32 sampleRate;
	u32 byteRate; // bytes per second
	u16 bytesPerSample;
	u16 bitsPerSample;
	char dataChunkMagic[4];
	ssize dataSize;
};

CCAPI void create_wav_from_sampleBuffer(ccsb* buf, u32 sampleRate, const char* fileName);