#include <crtdbg.h>

#include <cc/wav/wav.h>
#include<cc/util/random_type.h>
#include<cc/util/filesys.h>

#include<cc/ccpm/ccpm.h>

#include<cc/util/ccompiler-util.h>

ccpmClass ccpm;

macroList definedMacros;

int main(int argc, char* argv[]) {
	// buffer
	ccsb mainBuffer(32, 2, 0); // 0 seconds Stereo buffer

	// tokenize arguments
	argumentList args = parseArguments(argc, argv);

	stringList cf_file_path = findArgValues("-c", args);
	if (cf_file_path.size() != 1) {
		LOG_ABORT("Only 1 cf file is allowed! " << cf_file_path.size() << " provided.");
		exit(-1);
	}

	Buffer readBinCF = readFile(cf_file_path[0].c_str());
	if (!checkBuffer(readBinCF)) {
		LOG_ABORT("Failed to open cf file: " << cf_file_path[0]);
		exit(-1);
	}

	std::string readCF((char*)readBinCF.ptr, (char*)(readBinCF.ptr) + readBinCF.size);

	stringList lines;
	lines = parseToLines(readCF);
	stringList lineParse;

	for (lsize i = 0; i < lines.size(); i++) {
		lineParse = parseToWithCWithNoEmpty(lines[i], ' ');

		if (lineParse.empty())continue;

		// apply macros
		for (lsize j = 0; j < lineParse.size(); j++) {
			if (lineParse[j][0] == '*') {
				stringList matches = findMacroValues(lineParse[j].substr(1), definedMacros);

				if (matches.size() != 1) {
					LOG_ABORT("Zero or more than one definition found for requested macro: \"" << lineParse[j] << "\". Line " << i + 1);
					LOG_ERROR("Line " << i + 1 << ": " << lines[i]);
					exit(-1);
				}
				else {
					lineParse[j] = matches[0]; // update parse
					lines[i] = mergeStringListWithSeperator(lineParse, " "); // also update line
				}

			}
		}

		if (lineParse[0] == "#lib") {
			if (lineParse.size() != 2) {
				LOG_ABORT("Invalid usage of #lib at line " << i + 1);
				LOG_ERROR("Line " << i + 1 << ": " << lines[i]);
				exit(-1);
			}

			// try to load library
			Buffer readBin_cclibH = readFile(("cclibs\\" + lineParse[1] + "\\"+ lineParse[1] + ".cclibH").c_str());
			if (!checkBuffer(readBin_cclibH)) {
				LOG_ABORT("Library header not found: " << lineParse[1]);
				exit(-1);
			}
			std::string read_cclibH((char*)readBin_cclibH.ptr, (char*)(readBin_cclibH.ptr) + readBin_cclibH.size);

			// load library
			if (ccpm.load_plugin(("cclibs\\" + lineParse[1] + "\\" + read_cclibH).c_str()) != CCMP_LOAD_SUCCESS) {
				LOG_ERROR("Can not load library " << read_cclibH);
				exit(-1);
			}
		}
		else if (lineParse[0] == "#mac") {
			if (lineParse.size() != 3) {
				LOG_ABORT("Invalid usage of #mac at line " << i + 1);
				LOG_ERROR("Line " << i + 1 << ": " << lines[i]);
				exit(-1);
			}

			definedMacros.push_back({ lineParse[1],lineParse[2] }); // add to list
		}
		else {
			bool prefixFound = false;

			// search prefix
			if (lineParse.size() >= 2) {
				for (lsize j = 0; j < ccpm.loadedPlugins.size(); j++) {
					if (ccpm.loadedPlugins[j].plugin_c_prefix == lineParse[0]) {
						for (lsize h = 0; h < ccpm.loadedPlugins[j].visualEffects.size(); h++) {
							if (ccpm.loadedPlugins[j].visualEffects[h].get_effect_name() == lineParse[1]) {
								if (ccpm.loadedPlugins[j].visualEffects[h].effect_apply_function(&mainBuffer, lines[i]) != CCVE_SUCCESS) {
									LOG_ERROR("Plugin aborted at line " << i + 1);
									LOG_ERROR("Line " << i + 1 << ": " << lines[i]);
									exit(-1);
								}
								prefixFound = true; // its found, so we can end this cycle (otherwise its gonna hit error)
							}
						}
					}
				}

				if (!prefixFound) {
					LOG_ERROR("Uknown command at line " << i + 1);
					LOG_ERROR("Line " << i + 1 << ": " << lines[i]);
					exit(-1);
				}
			}
			else {
				LOG_ERROR("Uknown prefix at line " << i + 1);
				LOG_ERROR("Line " << i + 1 << ": " << lines[i]);
				exit(-1);
			}

		}
	}

	// ccsb randomBuf(32, 2, sToSi(20.0, SAMPLE_RATE_44_1K_CD)); // 20 seconds 44.1KHz Stereo buffer

	// fill with random bullshit
	//sampleBuffer::fillWave(&randomBuf, sToSi(0.0, SAMPLE_RATE_48K_DAT), sToSi(2.0, SAMPLE_RATE_48K_DAT), SAMPLE_RATE_48K_DAT, 1500, S32_MAX, S32_MIN, FILLER_SQUARE_WAVE);
	//sampleBuffer::fillWave(&randomBuf, sToSi(2.0, SAMPLE_RATE_48K_DAT), sToSi(4.0, SAMPLE_RATE_48K_DAT), SAMPLE_RATE_48K_DAT, 1500, S32_MAX, S32_MIN, FILLER_SAWTOOTH_WAVE);
	//sampleBuffer::fillWave(&randomBuf, sToSi(4.0, SAMPLE_RATE_48K_DAT), sToSi(6.0, SAMPLE_RATE_48K_DAT), SAMPLE_RATE_48K_DAT, 1500, S32_MAX, S32_MIN, FILLER_TRIANGLE_WAVE);
	//sampleBuffer::fillWave(&randomBuf, sToSi(6.0, SAMPLE_RATE_48K_DAT), sToSi(8.0, SAMPLE_RATE_48K_DAT), SAMPLE_RATE_48K_DAT, 1500, S32_MAX, S32_MIN, FILLER_SINUS_WAVE);
	
	_CrtCheckMemory();

	create_wav_from_sampleBuffer(&mainBuffer, SAMPLE_RATE_48K_DAT, "earrape.wav");

	return 0xFF;
}