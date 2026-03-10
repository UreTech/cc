#pragma once
#include<cc/util/utypes.h>
#include<cc/cc-config.h>

struct Buffer {
	void* ptr;
	lsize size;
};

// returns TRUE if buffer is valid
CCAPI bool checkBuffer(Buffer buf);

CCAPI Buffer readFile(const char* fileName);
