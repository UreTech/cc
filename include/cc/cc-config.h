#pragma once

#ifdef CC_DLL_LIBRARY
#define CCAPI __declspec(dllexport)
#else
#define CCAPI __declspec(dllimport)
#endif

// only plugins
#ifdef CC_PLUGIN_LIBRARY

#include<cc/ccpm/ccpm.h>

// visual effect requests call back
extern "C" __declspec(dllexport) void cc_plugin_manager_request_ves(ccveClass** effects, lsize* countOfEffects, std::string* plugin_c_prefix);

#endif