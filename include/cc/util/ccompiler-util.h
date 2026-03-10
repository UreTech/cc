#pragma once

#include<cc/cc-config.h>
#include<string>
#include<vector>

typedef std::vector<std::string> stringList;

struct commandLineArgument {
	std::string arg;
	std::string value;
};

struct macroDefinition {
	std::string macroName;
	std::string value;
};

typedef std::vector<commandLineArgument> argumentList;
typedef std::vector<macroDefinition> macroList;

CCAPI stringList parseToLines(std::string& input);

CCAPI stringList parseToWithC(std::string& input, char c);

CCAPI std::string mergeStringListWithSeperator(stringList& list, std::string separator);

CCAPI stringList parseToWithCWithNoEmpty(std::string& input, char c);

CCAPI argumentList parseArguments(int argc, char* argv[]);

CCAPI stringList findArgValues(std::string arg, argumentList& list);

CCAPI stringList findMacroValues(std::string macroName, macroList& list);
