#include<cc/wav/wav.h>
#include<memory>
#include<fstream>
#include <iostream>

void create_wav_from_sampleBuffer(ccsb* buf, u32 sampleRate, const char* fileName)
{
	void* tmpBuf = malloc(sizeof(wav_header) + buf->raw_size);

	if (tmpBuf == nullptr) return;

	wav_header* header = (wav_header*)tmpBuf;

	memcpy(header->magic, "RIFF", 4); // not including null terminator
	header->fileSize = sizeof(wav_header) + buf->raw_size;
	memcpy(header->magicWave, "WAVE", 4); // not including null terminator
	memcpy(header->fmtid, "fmt ", 4); // not including null terminator
	header->fmtChunkSize = 16ULL;

	// fmt chunk
	header->typeFormat = WAVE_FORMAT_PCM;
	header->channelCount = buf->channelCount;
	header->sampleRate = sampleRate;
	header->bytesPerSample = buf->bitsPerSample / 8;
	header->bitsPerSample = buf->bitsPerSample;

	memcpy(header->dataChunkMagic, "data ", 4); // not including null terminator
	header->dataSize = buf->raw_size;

	memcpy((char*)tmpBuf + sizeof(wav_header), buf->buffer, buf->raw_size);

	// DONE!
	std::fstream file;
	file.open(fileName, std::ios::out | std::ios_base::binary);
	if (!file.is_open()) {
		// bruh
		free(tmpBuf);
		std::cout << "failed to open file!\n";
		return;
	}
	file.write((char*)tmpBuf, sizeof(wav_header) + buf->raw_size);
	file.close();
	free(tmpBuf);
	// DONE!!
}
