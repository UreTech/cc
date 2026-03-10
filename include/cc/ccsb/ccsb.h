#pragma once

// cc sample buffer header

#include<cc/cc-config.h>
#include<cc/util/utypes.h>

#define FILLER_SQUARE_WAVE 0
#define FILLER_SINUS_WAVE 1
#define FILLER_SAWTOOTH_WAVE 2
#define FILLER_TRIANGLE_WAVE 3


class CCAPI ccsb {
private:
	friend CCAPI void create_wav_from_sampleBuffer(ccsb* buf, u32 sampleRate, const char* fileName);
	void* buffer = nullptr;
	lsize raw_size = 0;
	u8 bitsPerSample; // 8/16/32
	u8 channelCount;
	lsize totalSampleCount;
	bool isFloat = false; // not implemented
public:
	ccsb(u8 _bitsPerSample, u8 _channelCount, lsize _totalSampleCount);
	~ccsb();

	// WARNING: after calling this function you are no longer able to access buffer
	// do not call deconstructor after calling this
	void destroy_buffer();

	// returns begining index of expansion
	lsize expand_buffer(lsize expandCount);

	void resize_buffer(lsize newSampleCount);

	void setSample8(s8 value, lsize sampleIndex, u8 channel);
	void setSample16(s16 value, lsize sampleIndex, u8 channel);
	void setSample32(s32 value, lsize sampleIndex, u8 channel);

	s8 getSample8(lsize sampleIndex, u8 channel);
	s16 getSample16(lsize sampleIndex, u8 channel);
	s32 getSample32(lsize sampleIndex, u8 channel);

	static ccsb merge_sample_buffers(ccsb a, ccsb b);

	// ONLY 32BIT SAMPLES
	static void fillWave(ccsb* buf, lsize start, lsize lenght, lsize sampleRate, lsize frequency, s32 max, s32 min, u8 fillerType);

	lsize getSampleCount();

	void setSampleF32(f32 value, lsize sampleIndex, u8 channel); // not implemented
	void setSampleF64(f64 value, lsize sampleIndex, u8 channel); // not implemented

	f32 getSampleF32(lsize sampleIndex, u8 channel); // not implemented
	f64 getSampleF64(lsize sampleIndex, u8 channel); // not implemented
};

// seconds to sample index
inline lsize sToSi(double seconds, lsize sampleRate) {
	return (lsize)(((double)sampleRate) * seconds);
}