#include<cc/cc-config.h>

// example effect handle
CCVE_RESULT __stdcall exampleEffectHandle(ccsb* buffer, std::string arguments) {
	return CCVE_SUCCESS;
}

std::vector<ccveClass> libEffects;

// this is called firstly for loading visual effects to program
void cc_plugin_manager_request_ves(ccveClass** effects, lsize* countOfEffects)
{
	// push back your effects here
	libEffects.push_back(ccveClass("exampleEffect", exampleEffectHandle));

	// set table
	*effects = libEffects.data();
	*countOfEffects = libEffects.size();
}