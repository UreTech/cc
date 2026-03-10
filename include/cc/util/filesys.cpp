#include "filesys.h"
#include<fstream>
#include <iostream>

CCAPI bool checkBuffer(Buffer buf)
{
    return !(buf.ptr == CC_NULL || buf.size == 0);
}

Buffer readFile(const char* fileName)
{
    Buffer result{};
    result.ptr = CC_NULL;
    result.size = 0;
    std::fstream file;
    file.open(fileName, std::ios::in | std::ios_base::binary);

	if (!file.is_open()) {
		// bruh
		return result;
	}

    file.seekg(0, std::ios::end);
    result.size = file.tellg();
    file.seekg(0, std::ios::beg);

    result.ptr = malloc(result.size);
    
    file.read((char*)(result.ptr), result.size);

    file.close();

    return result;
}
