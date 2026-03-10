#include<cc/cc-config.h>
#include<cc/util/ccompiler-util.h>
#include<cc/wav/WAV.H>

#define LIB_TITLE "Visual Effects v0: "

// simple wave creator
CCVE_RESULT __stdcall ve_v0_wave_(ccsb* buffer, std::string arguments) {
	stringList parsedArgs;
	parsedArgs = parseToWithCWithNoEmpty(arguments, ' ');

	lsize freq = 0;
	double lenght = 0.0;

	if (parsedArgs.size() != 8) { // 4 pair (First pair is used by compiler. Ignore it.)
		LOG_ABORT(LIB_TITLE << "Only 3 arguments allowed. type & frq & len");
		return CCVE_FAIL;
	}

	bool stagePass = false;

	// find frq first
	for (int i = 2; i < parsedArgs.size(); i++) {
		if (parsedArgs[i] == "frq" && i != 5) {

			try {
				freq = std::stoull(parsedArgs[i + 1]);
			}
			catch (std::exception& e) {
				LOG_ABORT(LIB_TITLE << "Failed to read frequency argument: " << e.what());
				return CCVE_FAIL;
			}
			stagePass = true; // pass
		}
	}

	if (!stagePass) {
		LOG_ABORT(LIB_TITLE << "Argument \"frq\" is missing!");
		return CCVE_FAIL;
	}

	stagePass = false; // reset

	// after find len
	for (int i = 2; i < parsedArgs.size(); i++) {
		if (parsedArgs[i] == "len" && i != parsedArgs.size() - 1) {

			try {
				lenght = (double)std::stoull(parsedArgs[i + 1]) / 1000.0;
			}
			catch (std::exception& e) {
				LOG_ABORT(LIB_TITLE << "Failed to read lenght argument: " << e.what());
				return CCVE_FAIL;
			}
			stagePass = true; // pass
		}
	}

	if (!stagePass) {
		LOG_ABORT(LIB_TITLE << "Argument \"len\" is missing!");
		return CCVE_FAIL;
	}

	stagePass = false; // reset

	// lastly find type and apply it to buffer
	for (int i = 2; i < parsedArgs.size(); i++) {
		if (parsedArgs[i] == "typ" && i != parsedArgs.size() - 1) {
			
			lsize begin = buffer->expand_buffer(sToSi(lenght, SAMPLE_RATE_48K_DAT));

			if (parsedArgs[i + 1] == "square") {
				ccsb::fillWave(buffer, begin, sToSi(lenght, SAMPLE_RATE_48K_DAT), SAMPLE_RATE_48K_DAT, freq, S32_MAX, S32_MIN, FILLER_SQUARE_WAVE);
			}
			else if (parsedArgs[i + 1] == "sinus") {
				ccsb::fillWave(buffer, begin, sToSi(lenght, SAMPLE_RATE_48K_DAT), SAMPLE_RATE_48K_DAT, freq, S32_MAX, S32_MIN, FILLER_SINUS_WAVE);
			}
			else if (parsedArgs[i + 1] == "sawtooth") {
				ccsb::fillWave(buffer, begin, sToSi(lenght, SAMPLE_RATE_48K_DAT), SAMPLE_RATE_48K_DAT, freq, S32_MAX, S32_MIN, FILLER_SAWTOOTH_WAVE);
			}
			else if (parsedArgs[i + 1] == "triangle") {
				ccsb::fillWave(buffer, begin, sToSi(lenght, SAMPLE_RATE_48K_DAT), SAMPLE_RATE_48K_DAT, freq, S32_MAX, S32_MIN, FILLER_TRIANGLE_WAVE);
			}
			else {
				LOG_ABORT(LIB_TITLE << "Invalid type argument: " << parsedArgs[i + 1]);
				return CCVE_FAIL;
			}
			stagePass = true; // pass
		}
	}

	if (!stagePass) {
		LOG_ABORT(LIB_TITLE << "Argument \"type\" is missing!");
		return CCVE_FAIL;
	}

	stagePass = false; // reset

	return CCVE_SUCCESS;
}



std::vector<ccveClass> libEffects;

// this is called firstly for loading visual effects to program
void cc_plugin_manager_request_ves(ccveClass** effects, lsize* countOfEffects, std::string* plugin_c_prefix)
{
	// prefix in compiler
	plugin_c_prefix->assign("ve");

	// push back your effects here
	libEffects.push_back(ccveClass("wave", ve_v0_wave_));

	// set table
	*effects = libEffects.data();
	*countOfEffects = libEffects.size();
}