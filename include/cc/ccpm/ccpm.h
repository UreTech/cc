#pragma once

// cc plugin manager

#include <cc/cc-config.H>

#include<string>
#include<vector>
#include<Windows.h>

#include<cc/ccve/ccve.h>

#define CCMP_LOAD_SUCCESS 0
#define CCMP_LOAD_FAIL 1
#define CCMP_LOAD_UNKNOWN 2

typedef u8 ccmp_result;

class CCAPI ccpmClass {
public:
	std::vector<cc_plugin> loadedPlugins;
	ccmp_result load_plugin(const char* plugin_lib_name);
};