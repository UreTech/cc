#include<cc/ccve/ccve.h>

ccveClass::ccveClass(std::string _effectName, ccve_effect_apply_function_ptr _effect_apply_func_ptr)
{
	effectLib = CC_NULL;
	effectName = _effectName;
	effect_apply_function = _effect_apply_func_ptr;
}

std::string ccveClass::get_effect_name()
{
	return effectName;
}

cc_plugin* ccveClass::get_effect_lib()
{
	return effectLib;
}
