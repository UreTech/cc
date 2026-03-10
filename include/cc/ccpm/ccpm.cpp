#include<cc/ccpm/ccpm.h>

// used for loading visual effects
// more detail avilable on cc-config.h
#define _CC_PLUGIN_MANAGER_REQUEST_VES_CALL_BACK_FUNC_NOT_DECORATED_SYMBOL_NAME_ "cc_plugin_manager_request_ves"
typedef void(*_CC_PLUGIN_MANAGER_REQUEST_VES_CALL_BACK_FUNC_PTR_)(ccveClass** effects, lsize* countOfEffects, std::string* plugin_c_prefix);

ccmp_result ccpmClass::load_plugin(const char* plugin_lib_name)
{
	this->loadedPlugins.push_back(cc_plugin());

	cc_plugin* lib = &(this->loadedPlugins[this->loadedPlugins.size() - 1]);
	lib->moduleHandle = LoadLibraryA(plugin_lib_name);
	lib->plugin_lib_name = plugin_lib_name;

	if (lib->moduleHandle == CC_NULL) {
		LOG_ABORT("Failed to load library: " << plugin_lib_name);
		this->loadedPlugins.pop_back();
		return CCMP_LOAD_FAIL;
	}

	_CC_PLUGIN_MANAGER_REQUEST_VES_CALL_BACK_FUNC_PTR_ ves_call_back = (_CC_PLUGIN_MANAGER_REQUEST_VES_CALL_BACK_FUNC_PTR_)GetProcAddress(lib->moduleHandle, _CC_PLUGIN_MANAGER_REQUEST_VES_CALL_BACK_FUNC_NOT_DECORATED_SYMBOL_NAME_);
	ccveClass* effects = CC_NULL;
	lsize countOfEffects = 0;

	if (ves_call_back == CC_NULL) {
		LOG_ABORT("Can not load library: " << plugin_lib_name << " (Because cc_plugin_manager_request_ves symbol is not found)");
		this->loadedPlugins.pop_back();
		return CCMP_LOAD_FAIL;
	}

	// call ves call back
	ves_call_back(&effects, &countOfEffects, &(lib->plugin_c_prefix));

	// set owner lib pointers & push back to plugin
	for (lsize i = 0; i < countOfEffects; i++) {
		effects[i].effectLib = lib;
		lib->visualEffects.push_back(effects[i]);
	}

	LOG_INFO("Library: " << plugin_lib_name << " loaded! Total " << countOfEffects << " effects added.");

	return CCMP_LOAD_SUCCESS;
}
