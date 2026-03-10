#pragma once

// cc visual effect header

#include <cc/cc-config.H>
#include<cc/util/utypes.h>
#include<cc/ccsb/ccsb.h>

#include<string>
#include<vector>
#include<Windows.h>

#define CCVE_SUCCESS 0
#define CCVE_FAIL 1
#define CCVE_UNKNOWN_HANDLE_UR_SELF_LOL 2

typedef u32 CCVE_RESULT;

typedef CCVE_RESULT(__stdcall *ccve_effect_apply_function_ptr)(ccsb* buffer, std::string arguments);

struct cc_plugin;

class CCAPI ccveClass {
public:
	ccveClass(std::string _effectName, ccve_effect_apply_function_ptr _effect_apply_func_ptr);
	std::string get_effect_name();
	cc_plugin* get_effect_lib();
	ccve_effect_apply_function_ptr effect_apply_function = CC_NULL;
private:
	friend class ccpmClass;
	cc_plugin* effectLib = CC_NULL;
	std::string effectName = "NULL";
};

struct cc_plugin {
	std::string plugin_lib_name;
	std::string plugin_c_prefix; // compiler prefix for command processing
	HMODULE moduleHandle;
	std::vector<ccveClass> visualEffects;
};