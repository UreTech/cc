#include<cc/ccsb/ccsb.h>
#include<memory>

ccsb::ccsb(u8 _bitsPerSample, u8 _channelCount, lsize _totalSampleCount)
{
	raw_size = (_totalSampleCount * _channelCount * _bitsPerSample) / 8;
	buffer = malloc(raw_size);
	bitsPerSample = _bitsPerSample;
	channelCount = _channelCount;
	totalSampleCount = _totalSampleCount;
	isFloat = false;
}

ccsb::~ccsb()
{
	buffer = nullptr;
	raw_size = 0;
	bitsPerSample = 0;
	channelCount = 0;
	totalSampleCount = 0;
	isFloat = false;
}

void ccsb::destroy_buffer()
{
	if (buffer != nullptr) {
		raw_size = 0;
		free(buffer);
		buffer = nullptr;
		this->~ccsb();
	}
}

lsize ccsb::expand_buffer(lsize expandCount)
{
	this->resize_buffer(this->getSampleCount() + expandCount);
	return this->getSampleCount() - expandCount;
}

void ccsb::resize_buffer(lsize newSampleCount)
{
	lsize _raw_size = (newSampleCount * channelCount * bitsPerSample) / 8;
	void* newBuf = realloc(buffer, _raw_size);
	if (newBuf) {
		buffer = newBuf;
		totalSampleCount = newSampleCount;
		raw_size = _raw_size;
	}
	else {
		LOG_WARN("CCSB: Can not resize buffer!");
	}
}

void ccsb::setSample8(s8 value, lsize sampleIndex, u8 channel)
{
	if (totalSampleCount > sampleIndex && bitsPerSample == 8 && channel < channelCount) {
		*((s8*)buffer + (channelCount * sampleIndex) + channel) = value;
	}
}

void ccsb::setSample16(s16 value, lsize sampleIndex, u8 channel)
{
	if (totalSampleCount > sampleIndex && bitsPerSample == 16 && channel < channelCount) {
		*((s16*)buffer + (channelCount * sampleIndex) + channel) = value;
	}
}

void ccsb::setSample32(s32 value, lsize sampleIndex, u8 channel)
{
	if (totalSampleCount > sampleIndex && bitsPerSample == 32 && channel < channelCount) {
		*((s32*)buffer + (channelCount * sampleIndex) + channel) = value;
	}
}

s8 ccsb::getSample8(lsize sampleIndex, u8 channel)
{
	if (totalSampleCount > sampleIndex && bitsPerSample == 8 && channel < channelCount) {
		return *((s8*)buffer + (channelCount * sampleIndex) + channel);
	}
	else {
		return 0ULL;
	}
}

s16 ccsb::getSample16(lsize sampleIndex, u8 channel)
{
	if (totalSampleCount > sampleIndex && bitsPerSample == 8 && channel < channelCount) {
		return *((s16*)buffer + (channelCount * sampleIndex) + channel);
	}
	else {
		return 0ULL;
	}
}

s32 ccsb::getSample32(lsize sampleIndex, u8 channel)
{
	if (totalSampleCount > sampleIndex && bitsPerSample == 8 && channel < channelCount) {
		return *((s32*)buffer + (channelCount * sampleIndex) + channel);
	}
	else {
		return 0ULL;
	}
}

void ccsb::fillWave(ccsb* buf, lsize start, lsize lenght, lsize sampleRate, lsize frequency, s32 max, s32 min, u8 fillerType)
{
	s32 current = 0;
	bool goUp = true;

	lsize changeLenght = (double)(((double)sampleRate) / ((double)frequency));

	for (lsize i = start; i < (start + lenght) && i < buf->getSampleCount(); i++) {
		buf->setSample32(current, i, 0);
		buf->setSample32(current, i, 1);

		lsize currentIndexInPreiod = ((i - start) % changeLenght);

		if (currentIndexInPreiod == 0) {
			goUp = !goUp; // reverse direction
		}

		switch (fillerType) {
		case FILLER_SQUARE_WAVE:
			if (goUp) {
				current = max;
			}
			else {
				current = min;
			}
			break;

		case FILLER_SINUS_WAVE:
			current = min + (((double)max - (double)min)) * sin(((double)currentIndexInPreiod / (double)changeLenght) * M_PI * 2);
			break;

		case FILLER_SAWTOOTH_WAVE:
			if (currentIndexInPreiod == 0) {
				current = min;
			}
			else {
				current = (((double)max - (double)min)) * ((double)currentIndexInPreiod / (double)changeLenght) + min;
			}
			break;

		case FILLER_TRIANGLE_WAVE:
			if (goUp) {
				current = min + (((double)max - (double)min)) * ((double)currentIndexInPreiod / (double)changeLenght);
			}
			else {
				current = max - (((double)max - (double)min)) * ((double)currentIndexInPreiod / (double)changeLenght);
			}
			break;
		}
	}
}

lsize ccsb::getSampleCount()
{
	return totalSampleCount;
}