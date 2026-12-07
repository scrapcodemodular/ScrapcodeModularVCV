#pragma once

#include <cstring>

namespace faceplate {

enum class Mode {
	DEFAULT,
	CLASSIC,
	BLACKOUT
};

struct Policy {
	bool applyToAllModules = true;
	Mode sharedMode = Mode::DEFAULT;

	Mode effectiveMode(Mode moduleMode) const {
		return applyToAllModules ? sharedMode : moduleMode;
	}

	void chooseMode(Mode& moduleMode, Mode selectedMode) {
		if (applyToAllModules) {
			sharedMode = selectedMode;
		}
		else {
			moduleMode = selectedMode;
		}
	}

	void setApplyToAllModules(bool enabled, Mode sourceMode) {
		if (enabled && !applyToAllModules) {
			sharedMode = sourceMode;
		}
		applyToAllModules = enabled;
	}
};

extern Policy policy;

inline bool usesBlackout(Mode mode, bool preferDarkPanels) {
	return mode == Mode::BLACKOUT || (mode == Mode::DEFAULT && preferDarkPanels);
}

inline const char* modeName(Mode mode) {
	switch (mode) {
		case Mode::DEFAULT: return "default";
		case Mode::CLASSIC: return "classic";
		case Mode::BLACKOUT: return "blackout";
	}
	return "default";
}

inline bool modeFromName(const char* name, Mode& mode) {
	if (!name) {
		return false;
	}
	if (std::strcmp(name, "default") == 0) {
		mode = Mode::DEFAULT;
	}
	else if (std::strcmp(name, "classic") == 0) {
		mode = Mode::CLASSIC;
	}
	else if (std::strcmp(name, "blackout") == 0) {
		mode = Mode::BLACKOUT;
	}
	else {
		return false;
	}
	return true;
}

} // namespace faceplate
