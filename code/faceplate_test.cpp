#include <cassert>

#include "faceplate.hpp"

int main() {
	assert(!faceplate::usesBlackout(faceplate::Mode::DEFAULT, false));
	assert(faceplate::usesBlackout(faceplate::Mode::DEFAULT, true));
	assert(!faceplate::usesBlackout(faceplate::Mode::CLASSIC, false));
	assert(!faceplate::usesBlackout(faceplate::Mode::CLASSIC, true));
	assert(faceplate::usesBlackout(faceplate::Mode::BLACKOUT, false));
	assert(faceplate::usesBlackout(faceplate::Mode::BLACKOUT, true));

	faceplate::Mode decoded = faceplate::Mode::DEFAULT;
	assert(faceplate::modeFromName("default", decoded));
	assert(decoded == faceplate::Mode::DEFAULT);
	assert(faceplate::modeFromName("classic", decoded));
	assert(decoded == faceplate::Mode::CLASSIC);
	assert(faceplate::modeFromName("blackout", decoded));
	assert(decoded == faceplate::Mode::BLACKOUT);

	faceplate::Mode unchanged = faceplate::Mode::CLASSIC;
	assert(!faceplate::modeFromName("unknown", unchanged));
	assert(unchanged == faceplate::Mode::CLASSIC);

	faceplate::Policy policy;
	faceplate::Mode moduleMode = faceplate::Mode::CLASSIC;
	assert(policy.applyToAllModules);
	assert(policy.effectiveMode(moduleMode) == faceplate::Mode::DEFAULT);
	policy.chooseMode(moduleMode, faceplate::Mode::BLACKOUT);
	assert(moduleMode == faceplate::Mode::CLASSIC);
	assert(policy.effectiveMode(moduleMode) == faceplate::Mode::BLACKOUT);

	policy.setApplyToAllModules(false, moduleMode);
	policy.chooseMode(moduleMode, faceplate::Mode::DEFAULT);
	assert(policy.sharedMode == faceplate::Mode::BLACKOUT);
	assert(policy.effectiveMode(moduleMode) == faceplate::Mode::DEFAULT);
	policy.setApplyToAllModules(true, moduleMode);
	assert(policy.sharedMode == faceplate::Mode::DEFAULT);
	assert(policy.effectiveMode(faceplate::Mode::BLACKOUT) == faceplate::Mode::DEFAULT);
}
