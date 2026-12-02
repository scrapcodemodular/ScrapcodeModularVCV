#include "wonk_dsp.hpp"

#include <cassert>
#include <cmath>

static bool near(float actual, float expected) {
	return std::fabs(actual - expected) < 0.001f;
}

int main() {
	assert(near(wonk::mapTime(0.f, 0.002f, 1.2f), 0.002f));
	assert(near(wonk::mapTime(1.f, 0.002f, 1.2f), 1.2f));
	wonk::TimeMapCache timeCache;
	assert(near(timeCache.get(0.5f, 0.02f, 1.2f),
		wonk::mapTime(0.5f, 0.02f, 1.2f)));
	assert(near(timeCache.get(0.5f, 0.02f, 1.2f),
		wonk::mapTime(0.5f, 0.02f, 1.2f)));
	assert(near(timeCache.get(0.5f, 0.1f, 8.f),
		wonk::mapTime(0.5f, 0.1f, 8.f)));
	const float defaultReleasePosition = wonk::positionForTime(0.1f, 0.02f, 1.2f);
	assert(std::fabs(wonk::mapTime(defaultReleasePosition, 0.02f, 1.2f) - 0.1f)
		< 1e-6f);
	assert(near(wonk::controlValue(0.5f, 0.f, true), 0.5f));
	assert(near(wonk::controlValue(0.5f, 5.f, true), 1.f));
	assert(near(wonk::controlValue(0.5f, -5.f, true), 0.f));
	assert(near(wonk::controlValue(0.5f, 5.f, false), 0.5f));
	assert(near(wonk::controlValue(0.9f, 5.f, true), 1.f));
	assert(near(wonk::controlValue(0.1f, -5.f, true), 0.f));
	assert(near(wonk::wonkMultiplier(500.f / 1023.f, 0.25f, 4.f), 1.f));
	assert(near(wonk::wonkMultiplier(520.f / 1023.f, 0.25f, 4.f), 1.f));

	float normalizedInputs[4] = {3.f, 0.f, 0.f, 4.f};
	const bool connectedInputs[4] = {true, false, false, true};
	wonk::normalizeInputChain(normalizedInputs, connectedInputs);
	assert(near(normalizedInputs[0], 3.f));
	assert(near(normalizedInputs[1], 3.f));
	assert(near(normalizedInputs[2], 3.f));
	assert(near(normalizedInputs[3], 4.f));

	float branchInputs[4] = {1.f, 2.f, 0.f, 0.f};
	const bool branchConnections[4] = {true, true, false, false};
	wonk::normalizeInputChain(branchInputs, branchConnections);
	assert(near(branchInputs[0], 1.f));
	assert(near(branchInputs[1], 2.f));
	assert(near(branchInputs[2], 2.f));
	assert(near(branchInputs[3], 2.f));

	float unpatchedInputs[4] = {4.f, 0.f, 0.f, 0.f};
	const bool noConnectedInputs[4] = {false, false, false, false};
	wonk::normalizeInputChain(unpatchedInputs, noConnectedInputs);
	for (float voltage : unpatchedInputs) {
		assert(near(voltage, 0.f));
	}

	wonk::Envelope trigger;
	trigger.process(0.05f, true, true, wonk::Type::AR, false, 0.1f, 0.1f);
	assert(near(trigger.level, 0.5f));
	trigger.process(0.05f, false, false, wonk::Type::AR, false, 0.1f, 0.1f);
	assert(near(trigger.level, 1.f));
	assert(trigger.stage == wonk::Stage::RELEASE);
	trigger.process(0.05f, false, false, wonk::Type::AR, false, 0.1f, 0.1f);
	assert(near(trigger.level, 0.5f));
	trigger.process(0.05f, false, false, wonk::Type::AR, false, 0.1f, 0.1f);
	assert(near(trigger.level, 0.f));
	assert(trigger.stage == wonk::Stage::OFF);

	wonk::Envelope gate;
	gate.process(0.1f, true, true, wonk::Type::AR, true, 0.1f, 0.2f);
	assert(near(gate.level, 1.f));
	assert(gate.stage == wonk::Stage::HOLD);
	gate.process(0.1f, false, false, wonk::Type::AR, true, 0.1f, 0.2f);
	assert(near(gate.level, 0.5f));

	wonk::Envelope triggerJumper;
	triggerJumper.process(0.1f, true, true, wonk::Type::AR, false, 0.1f, 0.2f);
	assert(near(triggerJumper.level, 1.f));
	assert(triggerJumper.stage == wonk::Stage::RELEASE);
	triggerJumper.process(0.1f, false, false, wonk::Type::AR, false, 0.1f, 0.2f);
	assert(near(triggerJumper.level, 0.5f));

	wonk::Envelope hr;
	hr.process(0.01f, true, true, wonk::Type::HR, false, 0.05f, 0.1f);
	assert(near(hr.level, 1.f));
	assert(hr.stage == wonk::Stage::HOLD);
	hr.process(0.041f, false, false, wonk::Type::HR, false, 0.05f, 0.1f);
	assert(hr.stage == wonk::Stage::RELEASE);

	wonk::Envelope loop;
	loop.process(0.1f, false, false, wonk::Type::LOOP, false, 0.1f, 0.1f);
	assert(near(loop.level, 1.f));
	assert(loop.stage == wonk::Stage::RELEASE);
	loop.process(0.1f, false, false, wonk::Type::LOOP, false, 0.1f, 0.1f);
	assert(near(loop.level, 0.f));
	assert(loop.stage == wonk::Stage::ATTACK);
	loop.process(0.01f, true, true, wonk::Type::LOOP, false, 0.1f, 0.1f);
	assert(near(loop.level, 0.1f));

	return 0;
}
