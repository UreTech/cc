#pragma once
#include<cc/util/ccompiler-util.h>
#include<cc/util/utypes.h>

CCAPI stringList parseToLines(std::string& input)
{
	stringList result;
	std::string tmp;

	for (lsize i = 0; i < input.size(); i++) {
		if (input[i] == '\n') {
			result.push_back(tmp);
			tmp.clear();
		}
		else if (input[i] == '\r') {
			// ignore
		}
		else {
			tmp.push_back(input[i]);
		}
	}
	
	if (!tmp.empty()) {
		result.push_back(tmp);
		tmp.clear();
	}

	return result;
}

CCAPI stringList parseToWithC(std::string& input, char c)
{
	stringList result;
	std::string tmp;

	for (lsize i = 0; i < input.size(); i++) {
		if (input[i] == c) {
			result.push_back(tmp);
			tmp.clear();
		}
		else {
			tmp.push_back(input[i]);
		}
	}

	if (!tmp.empty()) {
		result.push_back(tmp);
		tmp.clear();
	}

	return result;
}

CCAPI std::string mergeStringListWithSeperator(stringList& list, std::string separator)
{
	std::string result;

	for (lsize i = 0; i < list.size(); i++) {
		result.append(list[i]);

		if (i != list.size() - 1) {
			result.append(separator);
		}
	}

	return result;
}

CCAPI stringList parseToWithCWithNoEmpty(std::string& input, char c)
{
	stringList result;
	std::string tmp;

	for (lsize i = 0; i < input.size(); i++) {
		if (input[i] == c) {
			if (!tmp.empty()) {
				result.push_back(tmp);
				tmp.clear();
			}
		}
		else {
			tmp.push_back(input[i]);
		}
	}

	if (!tmp.empty()) {
		result.push_back(tmp);
		tmp.clear();
	}

	return result;
}

CCAPI argumentList parseArguments(int argc, char* argv[])
{
	argumentList result;

	commandLineArgument cmdLnArg;

	bool nextIsValue = false;

	for (int i = 0; i < argc; i++) {
		std::string argp;
		argp.assign(argv[i]);
		if (argp[0] == '-' && !nextIsValue) {
			cmdLnArg.arg = argp;
			nextIsValue = true;
		}
		else if (argp[0] != '-') {
			if (nextIsValue) {
				cmdLnArg.value = argp;
				result.push_back(cmdLnArg);
				nextIsValue = false;
			}
			else {
				cmdLnArg.arg = "NO_ARGUMENT_GIVEN";
				cmdLnArg.value = argp;
				result.push_back(cmdLnArg);
			}
		}
	}

	if (nextIsValue) {
		cmdLnArg.value = "NO_VALUE_GIVEN";
		result.push_back(cmdLnArg);
		nextIsValue = false;
	}

	return result;
}

CCAPI stringList findArgValues(std::string arg, argumentList& list)
{
	stringList result;

	for (lsize i = 0; i < list.size(); i++) {
		if (list[i].arg == arg) {
			result.push_back(list[i].value);
		}
	}

	return result;
}

CCAPI stringList findMacroValues(std::string macroName, macroList& list)
{
	stringList result;

	for (lsize i = 0; i < list.size(); i++) {
		if (list[i].macroName == macroName) {
			result.push_back(list[i].value);
		}
	}

	return result;
}

